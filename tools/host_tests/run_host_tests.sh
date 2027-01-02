#!/usr/bin/env bash
# Build and run the native C++ host test suites for CI.
# Fails (exit 1) on any compilation error or suite failure.
set -euo pipefail

cd "$(dirname "$0")/../.."   # repo root

# Build outputs and logs live under the checkout, not ${TMPDIR:-/tmp}: a WSL
# restart wipes /tmp and silently destroyed the #210 host evidence twice
# (2026-11-30; the same class of loss as the 2026-11-22 %TEMP% cleanup).
# artifacts/ is gitignored, so the smoke dirty-tree guard cannot trip on them.
# HOST_ARTIFACTS_DIR / HOST_LOG_DIR / TMPDIR are overridable for a caller that
# wants them elsewhere.
#
# Default is a per-run directory (artifacts/run_<timestamp>_<pid>) so two
# concurrent invocations never share save slots 90/91 (Phase69PersistenceTests)
# or the compiled host_tests binary. Pass --shared to reuse artifacts/ across
# runs (faster when it is known no other run is active).
USE_SHARED_ARTIFACTS=0
KEEP_ARTIFACTS=0
# Direct-run arguments (--shared/--keep) are parsed after the
# HOST_TESTS_SOURCE_ONLY return below: when this file is sourced, "$@" belongs
# to the caller (run_fixture_parse.sh receives fixture paths positionally).
AUTO_ARTIFACTS_DIR=0
AUTO_TMPDIR=0
AUTO_HOST_LOG_DIR=0
if [ -z "${HOST_ARTIFACTS_DIR:-}" ]; then
  HOST_ARTIFACTS_DIR="$PWD/artifacts/run_$(date +%Y%m%d-%H%M%S)_$$"
  AUTO_ARTIFACTS_DIR=1
fi
if [ -z "${TMPDIR:-}" ]; then
  TMPDIR="$HOST_ARTIFACTS_DIR/tmp"
  AUTO_TMPDIR=1
fi
if [ -z "${HOST_LOG_DIR:-}" ]; then
  HOST_LOG_DIR="$HOST_ARTIFACTS_DIR/host_logs"
  AUTO_HOST_LOG_DIR=1
fi
export TMPDIR HOST_ARTIFACTS_DIR HOST_LOG_DIR
if [ "${HOST_TESTS_SOURCE_ONLY:-0}" = "1" ]; then
  mkdir -p "$TMPDIR" "$HOST_LOG_DIR"
fi

# Keep the HOST_LOG_KEEP most recent *.log (by mtime) and drop the rest, so an
# unattended loop cannot grow the directory without bound. Ends with `return 0`:
# the last loop body command is often a false `[ ]` test, which would otherwise
# make the function (and, under `set -e`, the whole script) exit non-zero.
HOST_LOG_KEEP="${HOST_LOG_KEEP:-20}"
host_prune_logs() {
  local _i=0 _f
  while IFS= read -r _f; do
    _i=$((_i + 1))
    if [ "$_i" -gt "$HOST_LOG_KEEP" ]; then
      rm -f -- "$_f"
    fi
  done < <(ls -1t "$HOST_LOG_DIR"/*.log 2>/dev/null || true)
  return 0
}

# On Windows the linked binary needs the compiler's own runtime DLLs
# (libstdc++-6, libgcc_s_seh-1, libwinpthread-1) on PATH at run time.
# Git Bash puts its bundled /mingw64/bin first, whose older copies shadow the
# ones matching the compiler we just built with (exec then fails with 127), so
# move the compiler's directory to the front of PATH.
if GXX_PATH="$(command -v g++ 2>/dev/null)"; then
  export PATH="$(dirname "$GXX_PATH"):$PATH"
fi

# The pure-logic asset/bsa/plugin/esm/nif/dds layers are Rust behind a C ABI (see
# CMakeLists.txt: OBLIVION_RUST_DIR). The host runner needs their headers to
# compile and their host-triple archives to link. Since the 2026-11-09 vendoring
# the workspace lives in-repo under rust/; before that, or when OBLIVION_RUST_DIR
# is set, an external checkout (e.g. the old sibling oblivion-re-tools) is used.
DEFAULT_RUST_DIR="$(pwd)/rust"
[ -f "$DEFAULT_RUST_DIR/Cargo.toml" ] || DEFAULT_RUST_DIR="$(cd .. && pwd)/oblivion-re-tools"
RUST_DIR="${OBLIVION_RUST_DIR:-$DEFAULT_RUST_DIR}"
RUST_HOST_TRIPLE="${OBLIVION_RUST_HOST_TRIPLE:-}"
if [ -z "$RUST_HOST_TRIPLE" ] && command -v rustc >/dev/null 2>&1; then
  RUST_HOST_TRIPLE="$(rustc -vV | sed -n 's/^host: //p')"
fi
# A non-login shell (this script under Git Bash) often lacks the shim directory
# that carries rustc, so probe the usual installs before giving up.
if [ -z "$RUST_HOST_TRIPLE" ]; then
  for _rustc in "$HOME/.cargo/bin/rustc" "/c/ProgramData/scoop/shims/rustc" "/usr/local/cargo/bin/rustc"; do
    if [ -x "$_rustc" ]; then
      RUST_HOST_TRIPLE="$("$_rustc" -vV | sed -n 's/^host: //p')"
      if [ -n "$RUST_HOST_TRIPLE" ]; then break; fi
    fi
  done
fi
# The Android build links exactly these three archives (CMakeLists.txt), so a
# candidate directory only counts when it carries all of them.
have_rust_archives() {
  for _a in libassets_ffi.a libbsa_ffi.a libplugin_ffi.a; do
    [ -f "$1/$_a" ] || return 1
  done
  return 0
}

# E0786 (`invalid metadata version`) の再発防止。
#   共有 target/ に **別ツールチェーン**の proc-macro 成果物が残っていると GNU ビルドが
#   落ちる（MSVC 製の thiserror_impl-*.dll を GNU が読む）。また PATH の rustc が
#   scoop(MSVC) だと GNU を指定しても .lib が出て、この後段の .a 探索に掛からない。
#   ホスト triple を実行時に取り、Windows は GNU を明示＋専用 target dir（target/gnu）、
#   それ以外は素通しで作る。staleness（古い .a でテストが緑）も同スクリプトが判定する。
#   詳細と既知の失敗例: scripts/build_host_rust.sh のヘッダ。
if [ -z "${OBLIVION_RUST_SKIP_BUILD:-}" ]; then
  # CI だけ --clean を付ける（MSVC 製 proc-macro の混入を保険で断つ）。ローカルは
  # 消さない: 全消しは遅く、WSL の bash で走ると target/ を全損させる（2026-11-26）。
  BUILD_ARGS=()
  if [ "${CI:-}" = "true" ]; then BUILD_ARGS=(--clean); fi
  bash scripts/build_host_rust.sh ${BUILD_ARGS[@]+"${BUILD_ARGS[@]}"} >&2 || {
    echo "warning: scripts/build_host_rust.sh に失敗。既存のアーカイブを探す" >&2
  }
fi

# NOTE (docs/gotchas.md §26): with OBLIVION_RUST_SKIP_BUILD=1 the archives above are
# NOT rebuilt. If rust/crates/*-ffi changed (e.g. nif-*) but rust/target/release is
# stale, the link fails with `undefined reference to <new symbol>`. Run
# `OBLIVION_ALLOW_WSL=1 bash scripts/build_host_rust.sh` once, then re-run this suite.

# The archives must match the compiler that will link them. Derive the expected
# Rust triple from the C++ compiler rather than hardcoding MinGW (#219): a scoop
# rustc reports an msvc host triple while g++ -dumpmachine reports
# x86_64-w64-mingw32, whose Rust spelling is x86_64-pc-windows-gnu.
_expected_triple=""
if _cxx="$(command -v "${CXX:-g++}" 2>/dev/null)" \
    && _machine="$("$_cxx" -dumpmachine 2>/dev/null)" && [ -n "$_machine" ]; then
  case "$_machine" in
    *-w64-mingw32) _expected_triple="${_machine%-w64-mingw32}-pc-windows-gnu" ;;
    *) _expected_triple="$_machine" ;;
  esac
fi

_cand_triples=()
if [ -n "$RUST_HOST_TRIPLE" ]; then _cand_triples+=("$RUST_HOST_TRIPLE"); fi
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*)
    # MinGW g++ cannot consume MSVC archives, which land in the triple-less
    # target/release; the gnu-built archives live under target/gnu/<gnu-triple>.
    _cand_triples+=("x86_64-pc-windows-gnu")
    ;;
esac

# Rank a candidate directory: 1 = the C++ compiler's own triple, 2 = a
# triple-qualified directory, 3 = the triple-less target/release (cargo's
# default output, and on Windows the MSVC archives). The first rank with a hit
# wins, so a stray MSVC build can never beat the gnu archives (#219).
rust_dir_rank() {
  case "$1" in
    "$RUST_DIR/target/release") echo 3 ;;
    */"$_expected_triple"/release) if [ -n "$_expected_triple" ]; then echo 1; else echo 2; fi ;;
    *) echo 2 ;;
  esac
}

_explicit=()
for _t in ${_cand_triples[@]+"${_cand_triples[@]}"}; do
  _explicit+=("$RUST_DIR/target/gnu/${_t}/release" "$RUST_DIR/target/${_t}/release")
done
_explicit+=("$RUST_DIR/target/release")

RUST_LIB_DIR=""
for _rank in 1 2 3; do
  for _cand in "${_explicit[@]}"; do
    [ "$(rust_dir_rank "$_cand")" = "$_rank" ] || continue
    if have_rust_archives "$_cand"; then
      RUST_LIB_DIR="$_cand"
      break 2
    fi
  done
done
# Still nothing: search, skipping the cross builds (android/cmake) and the
# intermediate deps/ copies, and accept only a directory with the full set
# (target/gnu/release, for instance, has no esm/nif but does carry the three).
# The same rank order applies, so the search cannot pick a worse directory than
# the explicit list above would have.
if [ -z "$RUST_LIB_DIR" ] && [ -d "$RUST_DIR/target" ]; then
  _found_all="$(find "$RUST_DIR/target" -name libassets_ffi.a -path '*/release/*' 2>/dev/null \
      | grep -vE '/(android|cmake|deps)/' | grep -vE '/(aarch64|armv7)-' | grep -v 'linux-android' || true)"
  for _rank in 1 2 3; do
    for _found in $_found_all; do
      _dir="$(dirname "$_found")"
      [ "$(rust_dir_rank "$_dir")" = "$_rank" ] || continue
      if have_rust_archives "$_dir"; then
        RUST_LIB_DIR="$_dir"
        break 2
      fi
    done
  done
fi
if [ -n "$RUST_LIB_DIR" ]; then echo "Rust FFI lib dir: $RUST_LIB_DIR" >&2; fi
if [ ! -f "$RUST_DIR/crates/assets-ffi/include/assets_ffi.h" ] || [ -z "$RUST_LIB_DIR" ]; then
  echo "error: Rust FFI not found under '$RUST_DIR' (needs crates/*/include headers and host-triple archives)." >&2
  if [ -n "$_expected_triple" ]; then
    echo "       expected '$RUST_DIR/target/gnu/$_expected_triple/release' (the C++ compiler's triple; build with scripts/build_host_rust.sh)." >&2
  fi
  echo "       Set OBLIVION_RUST_DIR, or OBLIVION_RUST_HOST_TRIPLE when rustc is not on PATH." >&2
  exit 1
fi

INCLUDES=(
  -Itools/host_tests/stubs          # android/log.h, asset_manager.h, jni.h
  -Iapp/src/main/cpp
  -Iapp/src/main/cpp/include
  -Iapp/src/main/cpp/assets
  -Iapp/src/main/cpp/third_party/JoltPhysics
  -I"$RUST_DIR/crates/assets-ffi/include"   # assets_ffi.h
  -I"$RUST_DIR/crates/bsa-ffi/include"      # bsa_ffi.h
  -I"$RUST_DIR/crates/plugin-ffi/include"   # plugin_ffi.h
  -I"$RUST_DIR/crates/esm-ffi/include"      # esm_ffi.h
  -I"$RUST_DIR/crates/nif-ffi/include"      # nif_ffi.h
  -I"$RUST_DIR/crates/dds-ffi/include"        # dds_ffi.h
)

# Flags mirroring the Android target (CMakeLists.txt):
#   AUDIO_SYSTEM_ENABLED  - audio_manager.h guards <AL/al.h>/<AL/alc.h> behind it
#   JPH_PROFILE_ENABLED   - physics_manager.h overrides Jolt's virtual
#   -include              - sources rely on transitive includes; be explicit
DEFINES=(
  -DAUDIO_SYSTEM_ENABLED
  -DJPH_PROFILE_ENABLED
  -include string
  -include cstring
  -include algorithm
  -include cstdint
  -include vector
  -include memory
  -include unordered_map
  -include cfloat
  # Ubuntu g++ does not hand these out transitively the way MinGW's libstdc++
  # does, so the sources that rely on a transitive include would break in CI.
  # Keep the workaround here, centrally, instead of editing each source.
  -include fstream
  -include sstream
  -include iostream
  -include istream
  -include ostream
  -include thread
  -include mutex
  -include atomic
  -include condition_variable
  -include future
  -include chrono
  -include functional
  -include array
  -include map
  -include set
  -include queue
  -include limits
  -include cmath
  -include cstdlib
  -include cstdio
  -include exception
  -include stdexcept
  -include utility
  -include type_traits
  -include iomanip
  -include new
)

SOURCES=(
  tools/host_tests/host_runner_main.cpp
  tools/host_tests/host_stub_syms.cpp
  tools/host_tests/host_gl_stubs.cpp
  tools/host_tests/host_physics_stubs.cpp
  tools/host_tests/stubs/host_text_renderer_stubs.cpp
  app/src/main/cpp/tests/script_vm_tests.cpp
  app/src/main/cpp/tests/phase45_unit_tests.cpp
  app/src/main/cpp/tests/phase48_stress_test.cpp
  app/src/main/cpp/tests/phase48_integration_test.cpp
  app/src/main/cpp/tests/phase30_integration_test.cpp
  app/src/main/cpp/tests/animation_u1_tests.cpp
  app/src/main/cpp/tests/animation_s234_tests.cpp
  app/src/main/cpp/tests/animation_s7810_tests.cpp
  app/src/main/cpp/tests/watr_decode_tests.cpp
  app/src/main/cpp/tests/xtel_decode_tests.cpp
  app/src/main/cpp/tests/clas_decode_tests.cpp
  app/src/main/cpp/tests/value_s32_decode_tests.cpp
  app/src/main/cpp/tests/race_decode_tests.cpp
  app/src/main/cpp/tests/weather_transition_tests.cpp
  app/src/main/cpp/tests/weather_water_v1023_tests.cpp
  app/src/main/cpp/tests/interior_cell_tests.cpp
  app/src/main/cpp/tests/gamestate_report_tests.cpp
  app/src/main/cpp/tests/asset_path_tests.cpp
  app/src/main/cpp/tests/archive_list_tests.cpp
  app/src/main/cpp/tests/asset_extension_tests.cpp
  app/src/main/cpp/tests/book_image_token_tests.cpp
  app/src/main/cpp/tests/dds_decode_tests.cpp
  app/src/main/cpp/tests/book_image_cache_tests.cpp
  app/src/main/cpp/tests/armor_biped_tests.cpp
  app/src/main/cpp/tests/app_ref_consistency_tests.cpp
  app/src/main/cpp/tests/armo_subrecords_tests.cpp
  app/src/main/cpp/tests/asset_priority_bsa_tests.cpp
  app/src/main/cpp/tests/facegen_sidecar_tests.cpp
  app/src/main/cpp/character/facegen_sidecar.cpp
  app/src/main/cpp/character/facegen_sictl.cpp
  app/src/main/cpp/character/facegen_chargen.cpp
  app/src/main/cpp/character/facegen_animation.cpp
  app/src/main/cpp/character/facegen_head.cpp
  app/src/main/cpp/character/facegen_texture.cpp
  app/src/main/cpp/tests/mesh_builder_tests.cpp
  app/src/main/cpp/tests/menu_xml_tests.cpp
  app/src/main/cpp/tests/menu_fade_tests.cpp
  app/src/main/cpp/tests/surface_rebuild_tests.cpp
  app/src/main/cpp/tests/fader_slot_array_tests.cpp
  app/src/main/cpp/tests/input_router_tests.cpp
  app/src/main/cpp/tests/race_sex_panel_tests.cpp
  app/src/main/cpp/tests/skills_menu_rows_tests.cpp
  app/src/main/cpp/tests/skills_menu_layout_tests.cpp
  app/src/main/cpp/tests/class_menu_rows_tests.cpp
  app/src/main/cpp/tests/class_menu_wizard_tests.cpp
  app/src/main/cpp/tests/menu_controller_tests.cpp
  app/src/main/cpp/tests/skills_menu_panel_tests.cpp
  app/src/main/cpp/ui/race_sex_panel.cpp
  app/src/main/cpp/ui/skills_menu_panel.cpp
  app/src/main/cpp/ui/ui_panel.cpp
  app/src/main/cpp/ui/ui_component.cpp
  app/src/main/cpp/ui/ui_dialogue.cpp
  app/src/main/cpp/ui/ui_button.cpp
  app/src/main/cpp/ui/ui_draw_helper.cpp
  app/src/main/cpp/ui/ui_slider.cpp
  app/src/main/cpp/ui/ui_toggle.cpp
  app/src/main/cpp/engine/texture_loader.cpp
  app/src/main/cpp/tests/fatigue_system_tests.cpp
  app/src/main/cpp/tests/combat_formulas_tests.cpp
  app/src/main/cpp/util/msvc_lcg.cpp
  app/src/main/cpp/tests/msvc_lcg_tests.cpp
  app/src/main/cpp/tests/phase69_persistence_tests.cpp
  app/src/main/cpp/tests/plugin_list_tests.cpp
  app/src/main/cpp/tests/formid_index_tests.cpp
  app/src/main/cpp/tests/lod_block_tests.cpp
  app/src/main/cpp/tests/object_lod_tests.cpp
  app/src/main/cpp/tests/enchanting_system_tests.cpp
  app/src/main/cpp/tests/oblivion_ini_tests.cpp
  app/src/main/cpp/tests/settings_manager_tests.cpp
  app/src/main/cpp/tests/merchant_tests.cpp
  app/src/main/cpp/tests/merchant_persistence_tests.cpp
  app/src/main/cpp/tests/condition_tests.cpp
  app/src/main/cpp/game/condition_system.cpp
  app/src/main/cpp/tests/ai_package_tests.cpp
  app/src/main/cpp/game/ai_package.cpp
  app/src/main/cpp/game/pack_state_machine.cpp
  app/src/main/cpp/tests/pack_state_machine_tests.cpp
  app/src/main/cpp/tests/dialogue_ai_tests.cpp
  app/src/main/cpp/dialogue/dialogue_ai_canon.cpp
  app/src/main/cpp/dialogue/dialogue_topic_result.cpp
  app/src/main/cpp/tests/barter_price_tests.cpp
  app/src/main/cpp/tests/blend_settings_tests.cpp
  app/src/main/cpp/system/blend_settings.cpp
  app/src/main/cpp/tests/gmst_string_tests.cpp
  app/src/main/cpp/tests/script_fn_tests.cpp
  app/src/main/cpp/tests/topic_resolve_tests.cpp
  app/src/main/cpp/dialogue/topic_resolver.cpp
  app/src/main/cpp/tests/player_character_state_tests.cpp
  app/src/main/cpp/tests/dds_upload_tests.cpp
  app/src/main/cpp/tests/esm_integrity_tests.cpp
  app/src/main/cpp/tests/esm_layout_tests.cpp
  app/src/main/cpp/tests/esm_behavior_tests.cpp
  app/src/main/cpp/tests/ui_button_tests.cpp
  app/src/main/cpp/tests/ui_component_tests.cpp
  app/src/main/cpp/tests/ui_widget_tests.cpp
  app/src/main/cpp/game/player_character_state.cpp
  app/src/main/cpp/ui/xml_parser.cpp
  app/src/main/cpp/ui/menu_xml_interpreter.cpp
  app/src/main/cpp/ui/menu_ui_builder.cpp
  app/src/main/cpp/ui/menu_fade_system.cpp
  app/src/main/cpp/ui/fader_slot_array.cpp
  app/src/main/cpp/quest/quest_flow_controller.cpp
  app/src/main/cpp/localization/localization_manager.cpp
  app/src/main/cpp/quest/quest_stage_manager.cpp
  app/src/main/cpp/quest/quest_objective_tracker.cpp
  app/src/main/cpp/quest/quest_rewards.cpp
  app/src/main/cpp/quest/quest_record.cpp
  app/src/main/cpp/game/npc.cpp
  app/src/main/cpp/game/npc_manager.cpp
  app/src/main/cpp/game/faction_manager.cpp
  app/src/main/cpp/dialogue/dialogue_record.cpp
  app/src/main/cpp/game/player.cpp
  app/src/main/cpp/game/chargen_commit.cpp
  app/src/main/cpp/game/player_controller.cpp
  app/src/main/cpp/game/spell_manager.cpp
  app/src/main/cpp/game/navmesh_manager.cpp
  app/src/main/cpp/game/crime_reputation_system.cpp
  app/src/main/cpp/game/lockpick_system.cpp
  app/src/main/cpp/game/enchanting_system.cpp
  app/src/main/cpp/assets/esm_reader.cpp
  app/src/main/cpp/assets/asset_manager.cpp
  app/src/main/cpp/assets/asset_path_resolver.cpp
  app/src/main/cpp/assets/plugin_list.cpp
  app/src/main/cpp/assets/formid_index.cpp
  app/src/main/cpp/assets/bsa_reader.cpp
  app/src/main/cpp/assets/dds_loader.cpp
  app/src/main/cpp/geometry/mesh.cpp
  app/src/main/cpp/geometry/material.cpp
  app/src/main/cpp/engine/shader.cpp
  app/src/main/cpp/engine/memory_pool.cpp
  app/src/main/cpp/engine/async_task_manager.cpp
  app/src/main/cpp/engine/cache_manager.cpp
  app/src/main/cpp/engine/event_bus.cpp
  app/src/main/cpp/engine/state_manager.cpp
  app/src/main/cpp/engine/input_router.cpp
  app/src/main/cpp/save_system/save_manager.cpp
  app/src/main/cpp/save_system/save_slot_manager.cpp
  app/src/main/cpp/script/script_context.cpp
  app/src/main/cpp/script/script_disasm.cpp
  app/src/main/cpp/script/script_vm.cpp
  app/src/main/cpp/script/script_functions.cpp
  app/src/main/cpp/script/script_manager.cpp
  app/src/main/cpp/script/native_scda_decoder.cpp
  app/src/main/cpp/script/native_scda_vm.cpp
  app/src/main/cpp/script/native_scda_bridge.cpp
  app/src/main/cpp/script/script_vm_trigger.cpp
  app/src/main/cpp/game/quest_manager.cpp
  app/src/main/cpp/game/inventory_manager.cpp
  app/src/main/cpp/game/inventory.cpp
  app/src/main/cpp/inventory/equipment_manager.cpp
  app/src/main/cpp/audio/audio_manager.cpp
  app/src/main/cpp/audio/audio_3d.cpp
  app/src/main/cpp/animation/skeleton.cpp
  app/src/main/cpp/animation/animation_player.cpp
  app/src/main/cpp/animation/anim_group.cpp
  app/src/main/cpp/animation/anim_controller.cpp
  app/src/main/cpp/animation/animation_blend.cpp
  app/src/main/cpp/animation/animation_actor_events.cpp
  app/src/main/cpp/animation/npc_animation.cpp
  app/src/main/cpp/assets/nif_parser.cpp
  app/src/main/cpp/assets/nif_block_type_map.cpp
  app/src/main/cpp/assets/mesh_builder.cpp
  app/src/main/cpp/assets/mesh_loader.cpp
  app/src/main/cpp/character/face_gen_morpher.cpp
  app/src/main/cpp/character/face_gen_cache.cpp
  app/src/main/cpp/geometry/skin_partition_packer.cpp
  app/src/main/cpp/collision/collision_world.cpp
  app/src/main/cpp/collision/aabb_tree.cpp
  app/src/main/cpp/collision/character_controller.cpp
  app/src/main/cpp/world/world_manager.cpp
  app/src/main/cpp/world/game_state_report.cpp
  app/src/main/cpp/world/cell.cpp
  app/src/main/cpp/world/door.cpp
  app/src/main/cpp/world/cell_transition_manager.cpp
  app/src/main/cpp/game/interactable.cpp
  app/src/main/cpp/game/container.cpp
  app/src/main/cpp/game/merchant.cpp
  app/src/main/cpp/game/merchant_factory.cpp
  app/src/main/cpp/game/barter.cpp
  app/src/main/cpp/game/item_catalog.cpp
  app/src/main/cpp/system/settings_manager.cpp
  app/src/main/cpp/system/oblivion_ini.cpp
  app/src/main/cpp/system/oblivion_ini_defaults.cpp
)

echo "::group::Build host tests" >&2
# Rust archives must follow the objects that reference them (link order).
# Rust's std drags in winsock/ntdll/userenv symbols on a MinGW host only, so
# keep those out of the Linux CI link line.
# Host tests are a correctness gate, not a performance artifact.  -O0 keeps
# compilation short without changing the assertions being executed.
RUST_LIBS=(
  "$RUST_LIB_DIR/libassets_ffi.a"
  "$RUST_LIB_DIR/libbsa_ffi.a"
  "$RUST_LIB_DIR/libplugin_ffi.a"
  "$RUST_LIB_DIR/libesm_ffi.a"    # esm_reader.cpp is an ESMFile shim over esm_ffi.h
)
# nif/dds are linked the same way for symmetry; their shims are in SOURCES, so a
# build directory missing libnif_ffi.a / libdds_ffi.a will fail at link.
for _opt in "$RUST_LIB_DIR/libnif_ffi.a" "$RUST_LIB_DIR/libdds_ffi.a"; do
  if [ -f "$_opt" ]; then
    RUST_LIBS+=("$_opt")
  fi
done
EXTRA_LIBS=()
case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*)
    # Windows + MinGW g++ linker (the only link path this script uses; the
    # archives are always lib*.a). `-lsynchronization` is MinGW-only: on Linux
    # CI there is no such library (`cannot find -lsynchronization`) and the
    # MSVC toolchain has no file of that name, so it must stay inside this
    # branch. Rust std for the gnu host reaches for the Windows futex
    # primitives (WaitOnAddress / WakeByAddressSingle), which MinGW keeps in
    # libsynchronization.a rather than libkernel32.a; without it every host
    # link dies with ~308 `undefined reference to WakeByAddressSingle`
    # (measured 2026-11-25). The rest cover std's sockets/ntdll/userenv paths.
    EXTRA_LIBS=(-lws2_32 -lntdll -luserenv -lbcrypt -ladvapi32 -lshell32 -lole32 -lsynchronization)
    ;;
esac
# Other host tools (run_smoke.sh) reuse this file's build environment
# (RUST_LIB_DIR, INCLUDES, DEFINES, SOURCES, RUST_LIBS, EXTRA_LIBS) without
# building or running the test binary: source it with HOST_TESTS_SOURCE_ONLY=1.
# The guard sits here, after every array is populated, so a sourced caller sees
# RUST_LIBS/EXTRA_LIBS too.
if [ "${HOST_TESTS_SOURCE_ONLY:-0}" = "1" ]; then
  return 0
fi

# Direct-run argument validation. It must stay after the SOURCE_ONLY return
# above: a sourced caller's "$@" is the caller's own positional arguments
# (run_fixture_parse.sh receives fixture paths, run_smoke.sh an optional ESM).
for _arg in "$@"; do
  case "$_arg" in
    --shared) USE_SHARED_ARTIFACTS=1 ;;
    --keep) KEEP_ARTIFACTS=1 ;;
    *)
      echo "run_host_tests.sh: unknown argument: $_arg" >&2
      echo "usage: run_host_tests.sh [--shared] [--keep]" >&2
      exit 2
      ;;
  esac
done
if [ "$USE_SHARED_ARTIFACTS" = "1" ] && [ "$AUTO_ARTIFACTS_DIR" = "1" ]; then
  AUTO_ARTIFACTS_DIR=0
  HOST_ARTIFACTS_DIR="$PWD/artifacts"
  export HOST_ARTIFACTS_DIR
  if [ "$AUTO_TMPDIR" = "1" ]; then
    TMPDIR="$HOST_ARTIFACTS_DIR/tmp"
    export TMPDIR
  fi
  if [ "$AUTO_HOST_LOG_DIR" = "1" ]; then
    HOST_LOG_DIR="$HOST_ARTIFACTS_DIR/host_logs"
    export HOST_LOG_DIR
  fi
fi
mkdir -p "$TMPDIR" "$HOST_LOG_DIR"
BIN="${TMPDIR:-/tmp}/host_tests/host_tests"
mkdir -p "$(dirname "$BIN")"

# Mirror this run into artifacts/host_logs so a forgotten (or /tmp) caller
# redirect cannot lose the evidence. stdout/stderr still reach the caller; the
# log is a second copy. Smoke (HOST_TESTS_SOURCE_ONLY) returns above and never
# reaches this, so its pure-JSON stdout is untouched.
HOST_LOG="$HOST_LOG_DIR/host_tests-$(date +%Y%m%d-%H%M%S)-$$.log"
exec 3>&1
exec > >(tee "$HOST_LOG" >&3) 2>&1
echo "host_tests log: $HOST_LOG"
host_prune_logs

# Data TSV gates (corpus index / value tables; D2): regenerated bytes must
# match docs/data, and the permanent integrity / precheck negative-control
# suites must stay green.
echo "::group::Data TSV checks" >&2
python3 scripts/gen_data_tsv.py --check
python3 scripts/gen_value_tables.py --check
python3 scripts/test_data_tsv.py
python3 scripts/test_precheck_v2.py
python3 scripts/test_precheck_frontmatter.py
python3 scripts/test_code_ref_audit.py
python3 scripts/gen_books_tsv.py --check
python3 scripts/gen_formids_tsv.py --check
python3 scripts/gen_pixel_runs_tsv.py --check
python3 scripts/gen_sound_records_tsv.py --check
python3 scripts/test_f_data_tables.py
# AI 読み取り用の派生索引（knowledge/<topic>/claims.jsonl）。原文 tmp/re/*.md から生成し、
# 生成物が最新かを検査する。原文を直したら gen_claims_jsonl.py を再実行する。
python3 scripts/gen_claims_jsonl.py --check
python3 scripts/test_claims_jsonl.py
echo "::endgroup::" >&2

# Emulator evidence environment rules (docs/evidence/_env/EMULATOR_RULES.md §10).
echo "::group::Evidence environment checks" >&2
python3 scripts/check_evidence_env.py
python3 scripts/test_check_evidence_env.py
echo "::endgroup::" >&2

# Static RE probe helper controls (synthetic PE fixture; no real EXE required).
echo "::group::RE probe controls" >&2
python3 scripts/test_re_probe.py
echo "::endgroup::" >&2

# Workflow helper controls (CI watcher / worktree preparation; temp fixtures only).
echo "::group::Workflow helper controls" >&2
python3 scripts/test_ci_watch.py
python3 scripts/test_worktree_prepare.py
echo "::endgroup::" >&2

# T-7: verify original EXE / ESM / dump md5 against scripts/data/original_artifacts.tsv.
# Missing real data is INCONCLUSIVE only with OBLIVION_ALLOW_NO_REAL_DATA=1
# (Ruling 22); an existing file with a mismatched md5 is always FAIL.
echo "::group::Original artifacts" >&2
python3 scripts/check_original_artifacts.py
python3 scripts/test_check_original_artifacts.py
echo "::endgroup::" >&2

# #325 T-1: content guard for tracked/staged evidence images and forbidden game
# data extensions. The full-history scan is heavy and stays behind --history
# (manual invocation): python3 scripts/content_guard.py --history
echo "::group::Content guard" >&2
python3 scripts/content_guard.py
python3 scripts/test_content_guard.py
echo "::endgroup::" >&2

# #215: compile each translation unit in its own process, then link the objects.
# A single g++ invocation over ~135 TUs is serial: on a 22-core host it took
# ~20 minutes at load average ~1.1 (measured 2026-11-30). The flags, include
# directories and object order are unchanged; only the compile is parallel.
# Objects are rebuilt on every run because headers are not tracked, so caching
# them could silently link stale code.
OBJ_DIR="${TMPDIR:-/tmp}/host_tests/obj"
rm -rf "$OBJ_DIR"
mkdir -p "$OBJ_DIR"

# The default stays modest (nproc/2 clamped to 2..6): spawning one g++ per
# TU on every core competes with other sessions and the final ld can sit in D
# state for 20+ minutes. Pass OBLIVION_HOST_JOBS explicitly to widen it.
JOBS="${OBLIVION_HOST_JOBS:-}"
if [ -z "$JOBS" ]; then
  if command -v nproc >/dev/null 2>&1; then
    JOBS=$(( $(nproc) / 2 ))
  elif command -v sysctl >/dev/null 2>&1; then
    JOBS=$(( $(sysctl -n hw.ncpu 2>/dev/null || echo 4) / 2 ))
  else
    JOBS=2
  fi
  [ "$JOBS" -ge 2 ] || JOBS=2
  [ "$JOBS" -le 6 ] || JOBS=6
fi
case "$JOBS" in
  ''|*[!0-9]*) JOBS=2 ;;
esac
[ "$JOBS" -ge 1 ] || JOBS=1

# The flags arrays cannot cross an xargs boundary, so write a one-TU compiler
# script next to the objects. %q keeps the quoting of each array element.
COMPILE_SH="$OBJ_DIR/compile_one.sh"
{
  echo '#!/usr/bin/env bash'
  echo 'set -euo pipefail'
  printf 'DEFINES=(%s)\n' "$(printf ' %q' "${DEFINES[@]}")"
  printf 'INCLUDES=(%s)\n' "$(printf ' %q' "${INCLUDES[@]}")"
  printf '%s\n' 'g++ -std=c++17 -O0 -ffunction-sections -fdata-sections "${DEFINES[@]}" "${INCLUDES[@]}" -c "$1" -o "$2"'
} > "$COMPILE_SH"

OBJ_LIST=()
for _src in "${SOURCES[@]}"; do
  _obj="$OBJ_DIR/${_src//\//_}.o"
  OBJ_LIST+=("$_obj")
  printf '%s\n%s\n' "$_src" "$_obj"
done > "$OBJ_DIR/tu.list"

echo "Compiling ${#SOURCES[@]} TU(s) with -j$JOBS" >&2
# Each TU writes its own log so parallel stderr does not interleave. xargs
# exits 123 when a child fails; `set -e` then stops the script, so a red TU
# cannot produce a green build. Only the logs of TUs with no object are
# replayed, which names the broken TU in the failure output.
# $0 is the placeholder, so the script sees COMPILE_SH=$1, src=$2, obj=$3.
if ! xargs -P "$JOBS" -n 2 bash -c 'bash "$1" "$2" "$3" > "$3.log" 2>&1' _ "$COMPILE_SH" < "$OBJ_DIR/tu.list"; then
  echo "error: compilation failed. Logs of TUs that produced no object:" >&2
  for _obj in "${OBJ_LIST[@]}"; do
    if [ ! -f "$_obj" ] && [ -f "$_obj.log" ]; then
      echo "--- ${_obj}.log" >&2
      cat "$_obj.log" >&2
    fi
  done
  exit 1
fi
rm -f "$OBJ_DIR"/*.log

echo "Linking host tests" >&2
g++ -O0 -o "$BIN" "${OBJ_LIST[@]}" \
    "${RUST_LIBS[@]}" ${EXTRA_LIBS[@]+"${EXTRA_LIBS[@]}"} \
    -Wl,--gc-sections -lz
echo "::endgroup::" >&2

echo "::group::Run host tests" >&2
set +e
"$BIN"
BIN_STATUS=$?
set -e
echo "::endgroup::" >&2

# Automatic per-run directories (the default) are cleaned on success: keep
# only summary.txt so the evidence of a green run survives without 100+ MB of
# objects/TUs. Failed runs and --keep keep everything; explicit
# HOST_ARTIFACTS_DIR and --shared are never cleaned.
if [ "$AUTO_ARTIFACTS_DIR" = "1" ] && [ "$KEEP_ARTIFACTS" = "0" ] && [ "$BIN_STATUS" = "0" ]; then
  {
    echo "result: ALL GREEN (exit 0)"
    echo "run_dir: $HOST_ARTIFACTS_DIR"
    echo "log: $HOST_LOG"
    echo "finished: $(date '+%Y-%m-%d %H:%M:%S %Z')"
    echo "--- suite results ---"
    grep -E 'SUITE RESULT|HOST RUNNER' "$HOST_LOG" 2>/dev/null || true
  } > "$HOST_ARTIFACTS_DIR/summary.txt"
  find "$HOST_ARTIFACTS_DIR" -mindepth 1 -maxdepth 1 ! -name summary.txt \
    -exec rm -rf -- {} + 2>/dev/null || true
fi
exit "$BIN_STATUS"
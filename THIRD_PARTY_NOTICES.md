# Third-Party Notices

This file lists third-party components included in, or used to build, the
Android application in this repository, together with their licenses.
It applies to the current tree (2027-01-01) and must be updated when a
dependency is added or removed.

The project's own license is in [LICENSE](LICENSE). That license does not
replace the third-party licenses below. Oblivion game assets (BSA/ESM and
videos) are **not** part of this repository and are not covered here; see
the Legal Notice in [README.md](README.md).

## Components compiled into or shipped with the app

| Component | Version | License | Location / notes |
| --- | --- | --- | --- |
| Jolt Physics | repository copy under `third_party/JoltPhysics` | MIT | `app/src/main/cpp/third_party/JoltPhysics/LICENSE`; statically compiled into `libnative-lib.so` (`CMakeLists.txt` adds `JoltPhysics/Build`) |
| stb_vorbis | 1.22 | MIT **or** Public Domain (dual, recipient chooses) | `app/src/main/cpp/third_party/stb/stb_vorbis.c`; license text at the end of the file |
| minimp3 | repository copy | CC0 1.0 Universal (public domain dedication) | `app/src/main/cpp/third_party/minimp3/minimp3.h` |
| AndroidX / Jetpack and Material libraries | see `app/build.gradle` | Apache-2.0 | Gradle dependencies: `androidx.appcompat:appcompat:1.6.1`, `androidx.constraintlayout:constraintlayout:2.1.4`, `androidx.core:core-ktx:1.12.0`, `androidx.documentfile:documentfile:1.0.1`, `androidx.recyclerview:recyclerview:1.3.2`, `androidx.viewpager2:viewpager2:1.0.0`, `androidx.fragment:fragment-ktx:1.6.2`, `com.google.android.material:material:1.10.0` |
| Android NDK C++ runtime (`libc++_shared.so`) | NDK 26.1.10909125 | Apache-2.0 WITH LLVM-exception | Bundled by the Android build into `lib/<abi>/libc++_shared.so` |

### Rust crates linked into the native libraries

The six static Rust libraries built for Android (`plugin_ffi`, `assets_ffi`,
`bsa_ffi`, `nif_ffi`, `dds_ffi`, `esm_ffi`) are in-repository workspace crates
(`rust/crates/*`). These in-repository crates have no per-crate LICENSE files; they are covered by the repository's own [LICENSE](LICENSE) (proprietary). Their transitive third-party dependencies, obtained
from `cargo metadata` on this tree, are:

| Crate | Version | License (SPDX) |
| --- | --- | --- |
| adler2 | 2.0.1 | 0BSD OR MIT OR Apache-2.0 |
| cfg-if | 1.0.5 | MIT OR Apache-2.0 |
| crc32fast | 1.5.3 | MIT OR Apache-2.0 |
| flate2 | 1.1.10 | MIT OR Apache-2.0 |
| miniz_oxide | 0.9.1 | MIT OR Zlib OR Apache-2.0 |
| proc-macro2 | 1.0.107 | MIT OR Apache-2.0 |
| quote | 1.0.47 | MIT OR Apache-2.0 |
| serde / serde_core / serde_derive | 1.0.229 | MIT OR Apache-2.0 |
| simd-adler32 | 0.3.10 | MIT |
| syn | 3.0.9 | MIT OR Apache-2.0 |
| thiserror / thiserror-impl | 2.0.21 | MIT OR Apache-2.0 |
| unicode-ident | 1.0.27 | (MIT OR Apache-2.0) AND Unicode-3.0 |
| zlib-rs | 0.6.8 | Zlib |

Crates used only by the workspace CLI/tests/RE tools (for example `clap`,
`anyhow`, `capstone`, `pelite`, `serde_json`, `scroll`) are not linked into
`libnative-lib.so`; they are listed in `rust/Cargo.lock` with their own
licenses.

### Notes on libraries that look like dependencies but are not

- **OpenAL / OpenAL-Soft is NOT linked or bundled in the current Android build.**
  `app/src/main/cpp/CMakeLists.txt` looks for OpenAL only optionally; the
  configured build has `OpenAL_DIR-NOTFOUND`, audio playback goes through the
  Android MediaPlayer/SoundPool JNI bridge (`jni_audio_bridge.cpp`), and
  `app/src/main/cpp/include/AL/{al.h,alc.h}` are inline no-op stubs. The
  built APK contains only `libc++_shared.so` and `libnative-lib.so`; there is
  no `libopenal*.so`/`.a` in the repository or APK. The in-tree `Audio3D` /
  `SoundEffectManager` distance-attenuation code is not connected to the Java
  MediaPlayer/SoundPool playback path (no source position or attenuation is
  passed to playback), so no 3D spatial audio is applied.
  **TODO (if OpenAL is enabled later):** if a future build links or bundles
  OpenAL-Soft (LGPL-2.1), add its notice here and provide relink means
  (shared library, or object files/source offer as required by LGPL §6)
  before distributing such a build.
- **GLM**: `app/src/main/cpp/include/glm/glm.hpp` is a small in-repository
  compatibility header (vec2/vec3/vec4/mat4 subset), not the upstream GLM
  library. No upstream GLM code is bundled.

## License texts and references

- MIT (Jolt Physics): Copyright (c) 2021 Jorrit Rouwe. Permission is hereby
  granted, free of charge, to any person obtaining a copy of this software
  and associated documentation files (the "Software"), to deal in the
  Software without restriction, including without limitation the rights to
  use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions: The above
  copyright notice and this permission notice shall be included in all
  copies or substantial portions of the Software. THE SOFTWARE IS PROVIDED
  "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
  NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
  PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
  HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
  ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
  CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
  Full text: `app/src/main/cpp/third_party/JoltPhysics/LICENSE`.
- MIT / Public Domain dual (stb_vorbis): full text at the end of
  `app/src/main/cpp/third_party/stb/stb_vorbis.c`.
- CC0 1.0 (minimp3): <https://creativecommons.org/publicdomain/zero/1.0/>;
  header text in `app/src/main/cpp/third_party/minimp3/minimp3.h`.
- Apache-2.0: <https://www.apache.org/licenses/LICENSE-2.0> (AndroidX,
  Material, and Apache-2.0 WITH LLVM-exception for libc++).
- Zlib: <https://opensource.org/license/zlib> (zlib-rs and the Zlib option of
  miniz_oxide).
- 0BSD: <https://opensource.org/license/0bsd> (adler2 option).
- Unicode-3.0: <https://www.unicode.org/license.txt> (unicode-ident).

## Verification notes

- `app/src/main/cpp/CMakeLists.txt:685-717` and
  `app/.cxx/Debug/*/CMakeCache.txt` (`OpenAL_DIR-NOTFOUND`) for the OpenAL
  status.
- `unzip -l` of a built debug APK shows only `lib/<abi>/libc++_shared.so` and
  `lib/<abi>/libnative-lib.so`.
- Rust dependency closure from `cargo metadata --offline --manifest-path
  rust/Cargo.toml --format-version 1`, 2027-01-01.

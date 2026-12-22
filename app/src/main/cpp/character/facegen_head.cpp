#include "facegen_head.h"

#include "../assets/asset_manager.h"
#include "../assets/esm_reader.h"
#include "../geometry/mesh.h"

#include <algorithm>
#include <cctype>

namespace facegen {

std::string normalizeHeadPartPath(const std::string& modelPath) {
    if (modelPath.empty()) return {};
    std::string norm = modelPath;
    for (char& c : norm) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    std::replace(norm.begin(), norm.end(), '\\', '/');
    if (norm.rfind("meshes/", 0) != 0) norm = "meshes/" + norm;
    return norm;
}

std::vector<HeadPartSpec> buildNpcHeadPartSpecs(const oblivion::RaceData& race,
                                                bool isFemale) {
    std::vector<HeadPartSpec> specs;
    specs.reserve(oblivion::RaceData::kHeadPartCount);
    for (int slot = 0; slot < static_cast<int>(oblivion::RaceData::kHeadPartCount);
         ++slot) {
        const auto& part = race.headParts[slot];
        std::string model = part.modelPath;
        std::string icon = part.iconPath;
        // FUN_0052bc50 / FUN_0052bd00: the duplicate FaceGenEars slots 1/2
        // fall back to the sibling when one side is empty.
        if (slot == 1) {
            if (model.empty()) model = race.headParts[2].modelPath;
            if (icon.empty()) icon = race.headParts[2].iconPath;
        } else if (slot == 2) {
            if (model.empty()) model = race.headParts[1].modelPath;
            if (icon.empty()) icon = race.headParts[1].iconPath;
        }
        // FUN_005547f0 (0x554f56): eyes without an ICON use EyeDefault.dds.
        if ((slot == 7 || slot == 8) && icon.empty()) {
            icon = "Textures\\Characters\\Eyes\\EyeDefault.dds";
        }
        HeadPartSpec spec;
        spec.slot = slot;
        spec.name = oblivion::RaceData::kHeadPartNames[slot];
        spec.modelPath = normalizeHeadPartPath(model);
        spec.iconPath = icon;
        bool active = !spec.modelPath.empty();
        // FUN_00555a80 0x555b40..0x555b60: skip slot 2 for gender 0 (male)
        // and slot 1 for gender 1 (female).
        if (slot == 2 && !isFemale) active = false;
        if (slot == 1 && isFemale) active = false;
        spec.active = active;
        specs.push_back(std::move(spec));
    }
    return specs;
}

bool loadNpcHeadPart(AssetManager& assets, const HeadPartSpec& spec,
                     const FaceGenCoefficients& coefficients,
                     HeadPartRuntime& out) {
    // #341: `spec` may alias `out.spec` (Renderer passes part.spec and part
    // as the same object). Copy it before clearing `out`, otherwise
    // `out = HeadPartRuntime{}` empties the model path and every slot fails.
    const HeadPartSpec specCopy = spec;
    out = HeadPartRuntime{};
    out.spec = specCopy;
    if (out.spec.modelPath.empty()) return false;
    auto cached = assets.loadNifBindPoseMesh(out.spec.modelPath);
    if (!cached) return false;
    out.mesh = cached->clone();
    if (!out.mesh) return false;
    loadSidecars(assets, out.spec.modelPath, out.sidecars);
    const std::vector<glm::vec3> positions = out.mesh->getVertexPositions();
    std::vector<std::array<float, 3>> morphed;
    morphed.reserve(positions.size());
    for (const glm::vec3& p : positions) {
        morphed.push_back({p.x, p.y, p.z});
    }
    if (out.sidecars.hasEgm) {
        const std::vector<std::array<float, 3>> baseCopy = morphed;
        if (applyEgm(out.sidecars.egm, coefficients.geometrySymmetric,
                     coefficients.geometryAsymmetric, morphed,
                     &out.egmStats)) {
            std::vector<glm::vec3> updated;
            updated.reserve(morphed.size());
            for (const auto& p : morphed) {
                updated.emplace_back(p[0], p[1], p[2]);
            }
            out.mesh->setVertexPositions(updated);
        } else {
            morphed = baseCopy;
        }
    }
    out.basePositions = std::move(morphed);
    out.loaded = true;
    return true;
}

}  // namespace facegen

#pragma once

// Bind-pose transform for skinned body parts (v940 §6).
//
// NiSkinData carries a root skin transform S (rotation, translation, scale).
// In Oblivion's bind pose every bone skinning matrix W_i ∘ inverse(S ∘ W_i)
// collapses to S^-1, so a skinned mesh's vertices map to skeleton space with
// S^-1 regardless of weights. Body-part NIFs are authored Z-up like the
// skeleton assets; this engine is Y-up, so the same -90 deg X axis fix used by
// the interior/static world passes is applied after S^-1.

#include "nif_types.h"
#include <glm/glm.hpp>
#include <cmath>
#include <vector>

namespace oblivion {

// S = T(rootTranslation) * R(rootRotation, row-major) * scale, then the
// returned matrix is axisFix * inverse(S). hasSkin=false yields axisFix alone.
inline glm::mat4 nifBindPoseMatrix(const NIFSkinData& skinData, bool hasSkin) {
    glm::mat4 s;
    if (hasSkin) {
        for (int row = 0; row < 3; ++row) {
            for (int col = 0; col < 3; ++col) {
                s[col][row] = skinData.rootRotation.m[row][col] * skinData.rootScale;
            }
        }
        s[3][0] = skinData.rootTranslation.x;
        s[3][1] = skinData.rootTranslation.y;
        s[3][2] = skinData.rootTranslation.z;
    }
    const glm::mat4 axisFix =
        glm::rotate(glm::mat4(), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    return axisFix * glm::inverse(s);
}

inline void applyBindPoseToGeometry(std::vector<NIFGeometry>& geometries,
                                    const NIFSkinData& skinData, bool hasSkin) {
    const glm::mat4 bind = nifBindPoseMatrix(skinData, hasSkin);
    for (NIFGeometry& geometry : geometries) {
        for (NIFVector3& vertex : geometry.vertices) {
            const glm::vec4 p = bind * glm::vec4(vertex.x, vertex.y, vertex.z, 1.0f);
            vertex.x = p.x;
            vertex.y = p.y;
            vertex.z = p.z;
        }
        for (NIFVector3& normal : geometry.normals) {
            // w=0 ignores the translation column; the inverse root scale is
            // uniform, so normalizing the transformed direction is exact.
            const glm::vec4 n = bind * glm::vec4(normal.x, normal.y, normal.z, 0.0f);
            const float len = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
            if (len > 1e-12f) {
                normal.x = n.x / len;
                normal.y = n.y / len;
                normal.z = n.z / len;
            }
        }
    }
}

}  // namespace oblivion

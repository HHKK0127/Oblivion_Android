#pragma once

// Book <IMG> -> decoded RGBA resolver for the book reader (#273).
//
// The layout resolver in Renderer::initGameSystems reads only the DDS header;
// the draw pass needs the pixels, so this wraps the same archive lookup (mapped
// "textures/menus/book/..." first, then the raw src for mods) and decodes the
// DXT3 / DXT5 payload. Kept as a free helper so the renderer wiring is a single
// call and the shared initGameSystems lambdas stay untouched.

#include <functional>
#include <string>
#include <vector>

#include "../assets/asset_manager.h"
#include "../assets/dds_decode.h"
#include "book_image_path.h"

namespace oblivion {

using BookImageTextureResolver =
    std::function<bool(const std::string& src, RgbaImage& out)>;

/// The AssetManager is created after initGameSystems() wires the panels, so the
/// resolver must look it up on every call instead of capturing it.
using BookImageAssetProvider = std::function<AssetManager*()>;

inline BookImageTextureResolver makeBookImageTextureResolver(BookImageAssetProvider provider) {
    return [provider = std::move(provider)](const std::string& src, RgbaImage& out) {
        AssetManager* assets = provider ? provider() : nullptr;
        if (assets == nullptr || src.empty()) {
            return false;
        }
        const std::string mapped = bookImageArchivePath(src);
        std::vector<uint8_t> data;
        if (!mapped.empty()) {
            data = assets->loadFileData(mapped);
        }
        if (data.empty() && mapped != src) {
            data = assets->loadFileData(src);
        }
        return !data.empty() && decodeDds(data.data(), data.size(), out);
    };
}

}  // namespace oblivion

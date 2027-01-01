#pragma once

#include <cstdint>

// Font face selector shared by TextRenderer, UIBookReader and the pure font
// metric helpers. Kept free of GL/asset includes so host tests can use it.
enum class FontType : uint8_t {
    Roboto = 0,
    Daedric = 1,
    KingthingsRegular = 2,
    KingthingsShadowed = 3,
    Handwritten = 4,
    TahomaBoldSmall = 5,
    COUNT = 6
};

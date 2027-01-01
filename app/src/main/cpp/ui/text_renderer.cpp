#include "text_renderer.h"
#include <android/log.h>
#include <android/asset_manager.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <glm/gtc/matrix_transform.hpp>

#define STB_TRUETYPE_IMPLEMENTATION
#include "../include/stb_truetype.h"

#undef LOG_TAG
#define LOG_TAG "TextRenderer"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

namespace {

// Decodes a UTF-8 byte string into Unicode codepoints. Malformed or incomplete
// sequences are skipped so a damaged byte never renders as mojibake in a string
// that mixes Latin (Latin-1 in request strings) with Japanese (UTF-8).
std::vector<unsigned int> decodeUtf8(const std::string& text) {
    std::vector<unsigned int> codepoints;
    codepoints.reserve(text.size());
    const size_t n = text.size();
    size_t i = 0;
    while (i < n) {
        unsigned char c = (unsigned char)text[i];
        size_t len = 0;
        unsigned int cp = 0;
        if (c < 0x80) {
            cp = c;
            len = 1;
        } else if ((c & 0xE0) == 0xC0) {
            cp = c & 0x1F;
            len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            cp = c & 0x0F;
            len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            cp = c & 0x07;
            len = 4;
        } else {
            ++i;  // invalid lead byte: skip
            continue;
        }
        if (i + len > n) {
            break;  // truncated sequence at end of string
        }
        bool valid = true;
        for (size_t k = 1; k < len; ++k) {
            unsigned char cc = (unsigned char)text[i + k];
            if ((cc & 0xC0) != 0x80) {
                valid = false;
                break;
            }
            cp = (cp << 6) | (cc & 0x3F);
        }
        if (!valid) {
            ++i;
            continue;
        }
        codepoints.push_back(cp);
        i += len;
    }
    return codepoints;
}

// Text is alpha-blended coverage, so the glyph quads are only transparent while
// GL_BLEND is on. Every 3D pass and most UI components leave blending in whatever
// state they finished with (the water pass ends on glDisable(GL_BLEND)), and the
// raw-text overlays (DebugHUD, console, NPC/world debug info) never enable it
// themselves. Without this the strings draw as solid rectangles in the text colour,
// which is the top-left block cluster in #137.
//
// Matches the existing convention (HUDRenderer::render, TitleScreen::render): set
// the blend state here rather than saving and restoring it, so no glGet round-trip
// runs per text line.
void enableTextBlending() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

}  // namespace

// Vertex shader: for 2D text
const char* textVertexShader = R"(#version 300 es
precision highp float;

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texCoord;

uniform mat4 projection;

out vec2 fragTexCoord;

void main() {
    gl_Position = projection * vec4(position, 0.0, 1.0);
    fragTexCoord = texCoord;
}
)";

// Fragment shader: texture-based text display
// useAlphaChannel: 0 = sample .r (GL_R8/Roboto), 1 = sample .a (RGBA8/Oblivion fonts)
// alphaRange/alphaCurveOn: contrast curve applied to Oblivion glyph coverage so the
// soft original atlases keep thin strokes readable over bright, busy backgrounds.
const char* textFragmentShader = R"(#version 300 es
precision mediump float;

in vec2 fragTexCoord;

uniform vec4 textColor;
uniform sampler2D fontTexture;
uniform int useAlphaChannel;
uniform vec2 alphaRange;
uniform int alphaCurveOn;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(fontTexture, fragTexCoord);
    float a;
    if (useAlphaChannel == 0) {
        a = texColor.r;
    } else {
        a = texColor.a;
        if (alphaCurveOn == 1) {
            float span = max(1.0e-5, alphaRange.y - alphaRange.x);
            float t = clamp((a - alphaRange.x) / span, 0.0, 1.0);
            a = t * t * (3.0 - 2.0 * t);
        }
    }
    FragColor = vec4(textColor.rgb, textColor.a * a);
}
)";

TextRenderer::TextRenderer()
    : vao(0), vbo(0), shaderProgram(0), projectionLoc(-1), colorLoc(-1),
      alphaChannelLoc(-1), alphaRangeLoc(-1), alphaCurveLoc(-1),
      fontTexture(0), fontTextureLoc(-1),
      screenWidth(1080), screenHeight(1920), fontData(nullptr),
      assetManager(nullptr), activeFont(FontType::Roboto) {
    memset(oblivionFonts, 0, sizeof(oblivionFonts));
    LOGD("TextRenderer created");
}

TextRenderer::~TextRenderer() {
    cleanup();
}

bool TextRenderer::initialize(AAssetManager* assetMgr) {
    LOGI("===== TextRenderer::initialize() START =====");

    if (!assetMgr) {
        LOGE("AssetManager is null");
        return false;
    }
    assetManager = assetMgr;
    LOGI("AssetManager set: %p", assetManager);

    // Shader compilation
    compileShaders();

    if (shaderProgram == 0) {
        LOGE("Failed to compile text shaders");
        return false;
    }

    // Get uniform locations
    projectionLoc = glGetUniformLocation(shaderProgram, "projection");
    colorLoc = glGetUniformLocation(shaderProgram, "textColor");
    alphaChannelLoc = glGetUniformLocation(shaderProgram, "useAlphaChannel");
    alphaRangeLoc = glGetUniformLocation(shaderProgram, "alphaRange");
    alphaCurveLoc = glGetUniformLocation(shaderProgram, "alphaCurveOn");
    fontTextureLoc = glGetUniformLocation(shaderProgram, "fontTexture");

        LOGI("Text shader program=%u compiled", shaderProgram);

    // Generate VAO/VBO
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // Vertex attributes: position (2D) and texture coordinates
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                         (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Initialize font data
    fontData = new FontData();
    fontData->fontData = nullptr;
    fontData->fontScale = 0.0f;
    fontData->fontHeight = FONT_SIZE;

    // Load font and create texture atlas
    // On failure, create texture atlas to avoid crash
    // Keep the font in app assets so text is available on clean installs.
    if (!loadFontFromAssets("fonts/KingthingsPetrockLight.ttf")) {
        LOGW("Font loading failed, using fallback");
    }

    if (!createFontTextureAtlas()) {
        LOGE("Failed to create font texture atlas");
        return false;
    }

        // #313: bundled CJK faces are parsed by loadCjkFonts(), which the
        // renderer schedules either synchronously for a Japanese session or as a
        // capped deferred startup frame for English. Latin text is usable
        // immediately either way.
        LOGI("TextRenderer initialized successfully (core; CJK fonts deferred)");
    return true;
}

void TextRenderer::loadCjkFonts() {
    if (cjkFontsLoaded_) return;
    cjkFontsLoaded_ = true;
    // Bundled CJK faces: the game's original fonts are Latin-only, so any Japanese
    // text falls back to SAIMOJI (all UI), with TKaisho kaisho used inside book
    // panels (setBookStyle). Failure is non-fatal: Latin still renders.
    if (loadCjkFontFromAssets("fonts/SAIMOJI_Hokkyoku.ttf",
                              &cjkFontInfo_, &cjkFontData_, &cjkFontScale_)) {
        cjkFontReady_ = true;
    } else {
        LOGW("CJK font (SAIMOJI) unavailable; Japanese text will advance as spaces");
    }
    if (loadCjkFontFromAssets("fonts/TKaisho-GT01.ttc",
                              &cjkBookFontInfo_, &cjkBookFontData_, &cjkBookFontScale_)) {
        cjkBookFontReady_ = true;
    } else {
        LOGW("Book style font (TKaisho) unavailable; books fall back to SAIMOJI");
    }
    LOGI("TextRenderer CJK fonts loaded (deferred)");
}

bool TextRenderer::loadFontFromAssets(const std::string& filename) {
    LOGI("Loading font: %s via AAssetManager", filename.c_str());

    if (!assetManager) {
        LOGE("AssetManager is null, cannot load font");
        return false;
    }

    // Open font file from assets using AAssetManager
    AAsset* asset = AAssetManager_open(assetManager, filename.c_str(), AASSET_MODE_STREAMING);
    if (!asset) {
        LOGE("Could not open font asset: %s", filename.c_str());
        return false;
    }

    LOGI("Font asset opened successfully");

    // Get file size
    off_t fontDataSize = AAsset_getLength(asset);
    LOGI("Font data size: %ld bytes", fontDataSize);

    if (fontDataSize <= 0) {
        LOGE("Invalid font file size: %ld", fontDataSize);
        AAsset_close(asset);
        return false;
    }

    // Load font data into memory
    fontData->fontData = new unsigned char[fontDataSize];
    int bytesRead = AAsset_read(asset, fontData->fontData, fontDataSize);

    if (bytesRead != fontDataSize) {
        LOGE("Failed to read font file: read %d bytes, expected %ld", bytesRead, fontDataSize);
        AAsset_close(asset);
        delete[] fontData->fontData;
        fontData->fontData = nullptr;
        return false;
    }

    AAsset_close(asset);

    LOGI("Font loaded successfully: %ld bytes", fontDataSize);
    return true;
}

bool TextRenderer::createFontTextureAtlas() {
    LOGI("Creating font texture atlas (%d x %d)", ATLAS_WIDTH, ATLAS_HEIGHT);

    // Create texture atlas bitmap
    unsigned char* atlasBuffer = new unsigned char[ATLAS_WIDTH * ATLAS_HEIGHT];
    memset(atlasBuffer, 0, ATLAS_WIDTH * ATLAS_HEIGHT);

    // Initialize stb_truetype font
    stbtt_fontinfo fontInfo;
    if (!fontData->fontData) {
        LOGW("Font data not loaded, using placeholder texture");
        // Create a simple 1x1 white texture as placeholder
        memset(atlasBuffer, 255, ATLAS_WIDTH * ATLAS_HEIGHT);
        glGenTextures(1, &fontTexture);
        glBindTexture(GL_TEXTURE_2D, fontTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, ATLAS_WIDTH, ATLAS_HEIGHT, 0, GL_RED, GL_UNSIGNED_BYTE, atlasBuffer);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        delete[] atlasBuffer;
        LOGI("Placeholder font texture created");
        return true;
    }

    if (!stbtt_InitFont(&fontInfo, fontData->fontData, 0)) {
        LOGE("Failed to initialize stb_truetype font");
        delete[] atlasBuffer;
        return false;
    }

    LOGI("stb_truetype font initialized successfully");

    // Calculate font scale
    float scale = stbtt_ScaleForPixelHeight(&fontInfo, FONT_SIZE);
    fontData->fontScale = scale;

    // Place glyphs
    int currentAtlasX = 0;
    int currentAtlasY = 0;
    int rowHeight = 0;

    // Render ASCII characters (32-126)
    for (int codepoint = 32; codepoint < 127; codepoint++) {
        int glyph_index = stbtt_FindGlyphIndex(&fontInfo, codepoint);

        // Get glyph bitmap
        int width, height, xoff, yoff;
        unsigned char* bitmap = stbtt_GetGlyphBitmap(&fontInfo, scale, scale,
                                                      glyph_index, &width, &height,
                                                      &xoff, &yoff);

        if (!bitmap) {
            // Use space if glyph not found
            if (codepoint == 32) {
                width = 8;
                height = FONT_SIZE;
            } else {
                continue;
            }
        }

        // Check if it fits in atlas
        if (currentAtlasX + width > ATLAS_WIDTH) {
            currentAtlasX = 0;
            currentAtlasY += rowHeight + 2;  // 2 pixel padding
            rowHeight = 0;
        }

        if (currentAtlasY + height > ATLAS_HEIGHT) {
            LOGW("Font atlas is full, cannot fit all glyphs");
            if (bitmap) {
                free(bitmap);
            }
            break;
        }

        // Copy bitmap to atlas
        if (bitmap) {
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    int atlasIdx = (currentAtlasY + y) * ATLAS_WIDTH + (currentAtlasX + x);
                    int bitmapIdx = y * width + x;
                    atlasBuffer[atlasIdx] = bitmap[bitmapIdx];
                }
            }
            free(bitmap);
        }

        // Register glyph info to cache
        Glyph g;
        g.x0 = (float)currentAtlasX / ATLAS_WIDTH;
        g.y0 = (float)currentAtlasY / ATLAS_HEIGHT;
        g.x1 = (float)(currentAtlasX + width) / ATLAS_WIDTH;
        g.y1 = (float)(currentAtlasY + height) / ATLAS_HEIGHT;

        // Get advance width
        int advance_width;
        stbtt_GetCodepointHMetrics(&fontInfo, codepoint, &advance_width, nullptr);
        g.advanceX = (float)advance_width * scale;

        g.bearingX = (float)xoff;
        g.bearingY = (float)yoff;

        fontData->glyphCache[codepoint] = g;

                currentAtlasX += width + 1;  // 1 pixel padding
        rowHeight = (height > rowHeight) ? height : rowHeight;
    }

    // Create as OpenGL texture
    glGenTextures(1, &fontTexture);
    glBindTexture(GL_TEXTURE_2D, fontTexture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, ATLAS_WIDTH, ATLAS_HEIGHT, 0,
                 GL_RED, GL_UNSIGNED_BYTE, atlasBuffer);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_2D, 0);

    delete[] atlasBuffer;

    LOGI("Font texture atlas created successfully with %zu glyphs cached",
         fontData->glyphCache.size());
    return true;
}

void TextRenderer::renderText(const std::string& text, float x, float y,
                              const glm::vec3& color, float scale) {
    enableTextBlending();
    // Route to Oblivion font renderer if active font is not Roboto
    if (activeFont != FontType::Roboto) {
        drawOblivionText(text, x, y, glm::vec4(color.x, color.y, color.z, 1.0f), scale, static_cast<int>(activeFont));
        return;
    }
    drawRobotoText(text, x, y, glm::vec4(color.x, color.y, color.z, 1.0f), scale);
}

void TextRenderer::renderText(const std::string& text, float x, float y,
                              const glm::vec4& color, float scale) {
    enableTextBlending();
    // Route to Oblivion font renderer if active font is not Roboto
    if (activeFont != FontType::Roboto) {
        drawOblivionText(text, x, y, color, scale, static_cast<int>(activeFont));
        return;
    }
    drawRobotoText(text, x, y, color, scale);
}

// Roboto/fallback text path. The string is decoded to codepoints first so ASCII
// (glyph cache) and Japanese (Noto Sans JP page atlas) mix in one call. Both metric
// spaces are authored at FONT_SIZE (32 px em), so they line up on the same baseline.
void TextRenderer::drawRobotoText(const std::string& text, float x, float y,
                                  const glm::vec4& color, float scale) {
    if (text.empty() || shaderProgram == 0 || fontTexture == 0) {
        return;
    }

    glUseProgram(shaderProgram);

    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f, -1.0f, 1.0f);
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, &projection[0][0]);
    glUniform4f(colorLoc, color.x, color.y, color.z, color.w);
    glUniform1i(alphaChannelLoc, 0);  // Roboto + CJK are both GL_R8 coverage (red channel)

    std::vector<unsigned int> codepoints = decodeUtf8(text);
    std::vector<CjkBatch> cjkBatches;

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    float currentX = x;
    float currentY = y;

    batchScratch_.clear();
    batchScratch_.reserve(codepoints.size() * 24);

    for (unsigned int codepoint : codepoints) {
        if (codepoint < 0x80 ||
            fontData->glyphCache.find(codepoint) != fontData->glyphCache.end()) {
            Glyph glyph = getGlyph(codepoint);

            float charWidth = (glyph.x1 - glyph.x0) * ATLAS_WIDTH * scale;
            float charHeight = (glyph.y1 - glyph.y0) * ATLAS_HEIGHT * scale;

            float posX = currentX + glyph.bearingX * scale;
            // stb_truetype bearingY is offset from baseline (usually negative).
            // Offset by FONT_SIZE here to align top-based drawing with baseline.
            float posY = currentY + (FONT_SIZE + glyph.bearingY) * scale;

            const float vertices[24] = {
                posX,             posY,              glyph.x0, glyph.y0,
                posX + charWidth, posY,              glyph.x1, glyph.y0,
                posX,             posY + charHeight, glyph.x0, glyph.y1,

                posX + charWidth, posY,              glyph.x1, glyph.y0,
                posX + charWidth, posY + charHeight, glyph.x1, glyph.y1,
                posX,             posY + charHeight, glyph.x0, glyph.y1,
            };
            batchScratch_.insert(batchScratch_.end(), vertices, vertices + 24);

            currentX += glyph.advanceX * scale;
        } else if (const CjkGlyph* g = getCjkGlyph(codepoint)) {
            // Japanese glyph: rasterized into a GL_R8 page atlas on demand.
            if (g->width > 0.0f && g->height > 0.0f) {
                CjkBatch* batch = nullptr;
                for (auto& b : cjkBatches) {
                    if (b.pageTextureId == cjkPages_[g->pageIndex].textureId) {
                        batch = &b;
                        break;
                    }
                }
                if (!batch) {
                    cjkBatches.push_back(CjkBatch{cjkPages_[g->pageIndex].textureId, {}});
                    batch = &cjkBatches.back();
                }

                float posX = currentX + g->bearingX * scale;
                float posY = currentY + (FONT_SIZE + g->bearingY) * scale;

                const float vertices[24] = {
                    posX,           posY,           g->u0, g->v0,
                    posX + g->width * scale,  posY,           g->u1, g->v0,
                    posX,           posY + g->height * scale, g->u0, g->v1,

                    posX + g->width * scale,  posY,           g->u1, g->v0,
                    posX + g->width * scale,  posY + g->height * scale, g->u1, g->v1,
                    posX,           posY + g->height * scale, g->u0, g->v1,
                };
                batch->vertices.insert(batch->vertices.end(), vertices, vertices + 24);
            }
            currentX += g->advanceX * scale;
        } else {
            // Neither the glyph cache nor the CJK face has it: advance like a space.
            currentX += FONT_SIZE * 0.5f * scale;
        }
    }

    if (!batchScratch_.empty()) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, fontTexture);
        glBufferData(GL_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(batchScratch_.size() * sizeof(float)),
                     batchScratch_.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(batchScratch_.size() / 4));
    }

    for (const CjkBatch& batch : cjkBatches) {
        if (batch.vertices.empty()) {
            continue;
        }
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, batch.pageTextureId);
        glBufferData(GL_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(batch.vertices.size() * sizeof(float)),
                     batch.vertices.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(batch.vertices.size() / 4));
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void TextRenderer::appendMixedRun(const std::vector<unsigned int>& codepoints, float x, float y,
                                  float fontScale, const OblivionFontAtlas& atlas,
                                  std::vector<CjkBatch>& cjkBatches) {
    float currentX = x;
    float currentY = y;
    // CJK metrics are authored at FONT_SIZE (32 px) while Oblivion metrics are authored
    // at atlas.fontSize, so scale the JP glyphs by their ratio to sit on the same em.
    const float cjkScale = fontScale * (atlas.fontSize / (float)FONT_SIZE);

    for (unsigned int codepoint : codepoints) {
        auto it = atlas.glyphs.find(codepoint);
        if (it != atlas.glyphs.end()) {
            const OblivionGlyph& g = it->second;

            // y is the top of a capital cell. Cells are tight boxes around their own ink,
            // so shift each glyph down until its ink bottom reaches the shared baseline.
            // Book body (#280): the original draws each glyph from z + g34 to
            // z + g34 - g28 (0x573f10), with y = the row's z face / baseline, so the
            // per-glyph .fnt +0x34 decides the top and +0x28 (g.height) the height.
            oblivion::ui::GlyphMetricSource source;
            source.usable = true;
            source.bearingX = g.bearing_x;
            source.width = g.width;
            source.height = g.height;
            source.topOffset = bookStrictGlyphs_
                                   ? -g.vertical_offset
                                   : (atlas.capBaseline - g.baseline_rel);
            source.atlasFontSize = atlas.fontSize;
            const oblivion::ui::GlyphMetrics gm =
                oblivion::ui::scaleGlyphMetrics(source, fontScale);
            float gw = gm.width;
            float gh = gm.height;
            float posX = currentX + gm.bearingX;
            float posY = currentY + gm.offsetY;

            const float vertices[24] = {
                posX,        posY,        g.u0, g.v0,
                posX + gw,   posY,        g.u1, g.v0,
                posX,        posY + gh,   g.u0, g.v1,
                posX + gw,   posY,        g.u1, g.v0,
                posX + gw,   posY + gh,   g.u1, g.v1,
                posX,        posY + gh,   g.u0, g.v1,
            };
            batchScratch_.insert(batchScratch_.end(), vertices, vertices + 24);

            currentX += g.advance * fontScale;
            continue;
        }

        // Not in the original Latin atlas (Japanese, or a glyph the face lacks):
        // fall back to the bundled CJK face, sharing the Latin baseline.
        // Book body keeps the original byte-indexed behaviour: a Latin or
        // punctuation codepoint with no record advances 0 and draws nothing.
        if (bookStrictGlyphs_ && !isCjkCodepoint(codepoint)) {
            continue;
        }
        if (const CjkGlyph* g = getCjkGlyph(codepoint)) {
            if (g->width > 0.0f && g->height > 0.0f) {
                CjkBatch* batch = nullptr;
                for (auto& b : cjkBatches) {
                    if (b.pageTextureId == cjkPages_[g->pageIndex].textureId) {
                        batch = &b;
                        break;
                    }
                }
                if (!batch) {
                    cjkBatches.push_back(CjkBatch{cjkPages_[g->pageIndex].textureId, {}});
                    batch = &cjkBatches.back();
                }

                float posX = currentX + g->bearingX * cjkScale;
                // baseline sits capBaseline rows below the cell top; bearingY is the
                // distance (negative) from that baseline up to the ink top.
                // Book body passes the baseline as y, so drop the capBaseline term.
                float posY = bookStrictGlyphs_
                                 ? currentY + g->bearingY * cjkScale
                                 : currentY + (atlas.capBaseline + g->bearingY) * cjkScale;

                const float vertices[24] = {
                    posX,           posY,           g->u0, g->v0,
                    posX + g->width * cjkScale,  posY,           g->u1, g->v0,
                    posX,           posY + g->height * cjkScale, g->u0, g->v1,

                    posX + g->width * cjkScale,  posY,           g->u1, g->v0,
                    posX + g->width * cjkScale,  posY + g->height * cjkScale, g->u1, g->v1,
                    posX,           posY + g->height * cjkScale, g->u0, g->v1,
                };
                batch->vertices.insert(batch->vertices.end(), vertices, vertices + 24);
            }
            currentX += g->advanceX * cjkScale;
        } else {
            auto spaceIt = atlas.glyphs.find(32);
            float spaceAdvance = (spaceIt != atlas.glyphs.end()) ? spaceIt->second.advance : atlas.fontSize * 0.5f;
            currentX += spaceAdvance * fontScale;
        }
    }
}

void TextRenderer::uploadAndDrawScratch(const std::vector<float>& vertices, GLuint textureId,
                                        int alphaChannel) {
    if (vertices.empty() || textureId == 0) {
        return;
    }
    glUniform1i(alphaChannelLoc, alphaChannel);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
                 vertices.data(), GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertices.size() / 4));
}

void TextRenderer::drawOblivionText(const std::string& text, float x, float y,
                                    const glm::vec4& color, float scale, int atlasIndex) {
    if (atlasIndex < 0 || atlasIndex >= static_cast<int>(FontType::COUNT)) {
        return;
    }
    const OblivionFontAtlas& atlas = oblivionFonts[atlasIndex];
    if (atlas.textureId == 0) {
        if (!fontMissingLogged_[atlasIndex]) {
            fontMissingLogged_[atlasIndex] = true;
            LOGW("Oblivion font %d not loaded", atlasIndex);
        }
        return;
    }
    if (text.empty() || shaderProgram == 0) {
        return;
    }

    std::vector<unsigned int> codepoints = decodeUtf8(text);
    std::vector<CjkBatch> cjkBatches;

    glUseProgram(shaderProgram);

    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f, -1.0f, 1.0f);
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, &projection[0][0]);
    glUniform1i(fontTextureLoc, 0);
    glUniform2f(alphaRangeLoc, fontAlphaLo_, fontAlphaHi_);
    glUniform1i(alphaCurveLoc, fontAlphaCurveEnabled_ ? 1 : 0);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    float fontScale = scale * (atlas.fontSize / 22.0f) * fontSizeMultiplier_;

    // Outline pass: stamp the same glyph batch several times, offset by a small ring of
    // screen pixels so the decorative faces stay separated from the background behind them.
    if (fontOutlineEnabled_ && fontOutlineColor_.w > 0.0f) {
        const float ring = std::clamp(fontScale * fontOutlineWidth_, 0.25f, 3.0f);
        const float offsets[9][2] = {
            {-ring, 0.0f}, {ring, 0.0f}, {0.0f, -ring}, {0.0f, ring},
            {-ring, -ring}, {ring, -ring}, {-ring, ring}, {ring, ring},
            {0.0f, 0.0f},   // centre pass: covers counters and the glyph risers
        };

        glUniform4f(colorLoc, fontOutlineColor_.x, fontOutlineColor_.y,
                    fontOutlineColor_.z, fontOutlineColor_.w * color.w);

        cjkBatches.clear();
        batchScratch_.clear();
        batchScratch_.reserve(codepoints.size() * 24 * 9);
        for (int i = 0; i < 9; ++i) {
            appendMixedRun(codepoints, x + offsets[i][0], y + offsets[i][1], fontScale, atlas, cjkBatches);
        }
        uploadAndDrawScratch(batchScratch_, atlas.textureId, atlas.useRgbChannel ? 0 : 1);
        for (const CjkBatch& batch : cjkBatches) {
            uploadAndDrawScratch(batch.vertices, batch.pageTextureId, 0);
        }
    }

    glUniform4f(colorLoc, color.x, color.y, color.z, color.w);

    cjkBatches.clear();
    batchScratch_.clear();
    batchScratch_.reserve(codepoints.size() * 24);
    appendMixedRun(codepoints, x, y, fontScale, atlas, cjkBatches);
    uploadAndDrawScratch(batchScratch_, atlas.textureId, atlas.useRgbChannel ? 0 : 1);
    for (const CjkBatch& batch : cjkBatches) {
        uploadAndDrawScratch(batch.vertices, batch.pageTextureId, 0);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

float TextRenderer::getTextWidth(const std::string& text, float scale) {
    return getTextWidth(text, scale, activeFont);
}

float TextRenderer::getTextWidth(const std::string& text, float scale, FontType font) {
    if (text.empty()) return 0.0f;

    // CJK strings are authored in UTF-8; measure by codepoint so a mixed
    // Latin/Japanese string is laid out exactly as it will be drawn.
    std::vector<unsigned int> codepoints = decodeUtf8(text);

    // Use Oblivion font metrics when the requested font is not Roboto and its
    // atlas is usable; an invalid or unloaded face falls back to Roboto below.
    const bool useOblivion = font != FontType::Roboto &&
                             oblivion::ui::isValidFontType(font) &&
                             oblivionFonts[static_cast<int>(font)].textureId != 0 &&
                             !oblivionFonts[static_cast<int>(font)].glyphs.empty();
    if (useOblivion) {
        int idx = static_cast<int>(font);
        const OblivionFontAtlas& atlas = oblivionFonts[idx];
        float fontScale = scale * (atlas.fontSize / 22.0f) * fontSizeMultiplier_;
        // CJK metrics are authored at FONT_SIZE; the Oblivion faces are not, so scale
        // the JP advances by the em ratio to keep a mixed string uniform.
        const float cjkScale = fontScale * (atlas.fontSize / (float)FONT_SIZE);
        float width = 0.0f;
        for (unsigned int codepoint : codepoints) {
            auto it = atlas.glyphs.find(codepoint);
            if (it != atlas.glyphs.end()) {
                width += it->second.advance * fontScale;
            } else if (bookStrictGlyphs_ && !isCjkCodepoint(codepoint)) {
                // Book body: the original's byte-indexed table has an empty record
                // here, so the advance is 0 (0x577120 returns record+0x24 == 0).
                // Do not borrow the CJK advance for Latin/punctuation.
                width += 0.0f;
            } else if (cjkFontReady_) {
                width += getCjkAdvance(codepoint, cjkScale);
            } else {
                auto spaceIt = atlas.glyphs.find(32);
                float spaceAdvance = (spaceIt != atlas.glyphs.end()) ? spaceIt->second.advance : atlas.fontSize * 0.5f;
                width += spaceAdvance * fontScale;
            }
        }
        return width;
    }

    if (fontData == nullptr) {
        return 0.0f;
    }
    float width = 0.0f;
    for (unsigned int codepoint : codepoints) {
        if (codepoint < 0x80 ||
            fontData->glyphCache.find(codepoint) != fontData->glyphCache.end()) {
            width += getGlyph(codepoint).advanceX * scale;
        } else if (cjkFontReady_) {
            width += getCjkAdvance(codepoint, scale);
        } else {
            width += getGlyph(32).advanceX * scale;
        }
    }
    return width;
}

    float TextRenderer::getTextHeight(float scale) const {
        if (!fontData) return 0.0f;
        return FONT_SIZE * scale;
    }

    float TextRenderer::getTextCapHeight(float scale) const {
        if (activeFont == FontType::Roboto) {
            return getTextHeight(scale);
        }
        const OblivionFontAtlas& atlas = oblivionFonts[static_cast<int>(activeFont)];
        if (atlas.textureId == 0) return 0.0f;
        return atlas.capBaseline * scale * (atlas.fontSize / 22.0f) * fontSizeMultiplier_;
    }

    TextRenderer::Glyph TextRenderer::getGlyph(unsigned int codepoint) {
    // Search from cache
    auto it = fontData->glyphCache.find(codepoint);
    if (it != fontData->glyphCache.end()) {
        return it->second;
    }

    // Return space if not found
    return fontData->glyphCache[32];  // ASCII 32 = space
}

oblivion::ui::GlyphMetrics TextRenderer::resolveActiveGlyphMetrics(
    unsigned int codepoint, float scale) const {
    oblivion::ui::GlyphMetricSource face;
    if (activeFont != FontType::Roboto &&
        oblivion::ui::isValidFontType(activeFont)) {
        const OblivionFontAtlas& atlas = oblivionFonts[static_cast<int>(activeFont)];
        if (atlas.textureId != 0 && !atlas.glyphs.empty()) {
            auto it = atlas.glyphs.find(codepoint);
            if (it != atlas.glyphs.end()) {
                const OblivionGlyph& g = it->second;
                face.usable = true;
                face.bearingX = g.bearing_x;
                face.width = g.width;
                face.height = g.height;
                face.topOffset = bookStrictGlyphs_
                                     ? -g.vertical_offset
                                     : (atlas.capBaseline - g.baseline_rel);
                face.atlasFontSize = atlas.fontSize;
            }
        }
    }

    oblivion::ui::GlyphMetricSource roboto;
    if (fontData != nullptr) {
        auto it = fontData->glyphCache.find(codepoint);
        if (it != fontData->glyphCache.end()) {
            const Glyph& g = it->second;
            roboto.usable = true;
            roboto.bearingX = g.bearingX;
            roboto.width = (g.x1 - g.x0) * ATLAS_WIDTH;
            roboto.height = (g.y1 - g.y0) * ATLAS_HEIGHT;
            roboto.topOffset = static_cast<float>(FONT_SIZE) + g.bearingY;
        }
    }

    return oblivion::ui::resolveGlyphMetrics(activeFont, face, roboto, scale,
                                             fontSizeMultiplier_);
}

float TextRenderer::getGlyphBearingX(char ch) const {
    // Caller contract: unscaled by the caller's scale (the caller multiplies
    // this by its label scale).
    return resolveActiveGlyphMetrics(static_cast<unsigned char>(ch), 1.0f)
        .bearingX;
}

float TextRenderer::getGlyphHeight(char ch, float scale) const {
    return resolveActiveGlyphMetrics(static_cast<unsigned char>(ch), scale)
        .height;
}

float TextRenderer::getGlyphOffsetY(char ch, float scale) const {
    // The y passed to renderText is interpreted as the baseline of the text area.
    // Returns the y offset (downward) where the glyph bitmap is placed relative to
    // that baseline. For Roboto glyphs, this is (FONT_SIZE + bearingY) * scale.
    return resolveActiveGlyphMetrics(static_cast<unsigned char>(ch), scale)
        .offsetY;
}

void TextRenderer::setScreenSize(int width, int height) {
    screenWidth = width;
    screenHeight = height;
    LOGD("TextRenderer screen size set to %d x %d", screenWidth, screenHeight);
}

void TextRenderer::compileShaders() {
    LOGD("Compiling text shaders");

    // Compile vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &textVertexShader, nullptr);
    glCompileShader(vertexShader);

    // Check vertex shader compilation
    GLint success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, sizeof(infoLog), nullptr, infoLog);
        LOGE("Vertex shader compilation failed: %s", infoLog);
        glDeleteShader(vertexShader);
        return;
    }

    // Compile fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &textFragmentShader, nullptr);
    glCompileShader(fragmentShader);

    // Check fragment shader compilation
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, sizeof(infoLog), nullptr, infoLog);
        LOGE("Fragment shader compilation failed: %s", infoLog);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return;
    }

    // Link program
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Check link status
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
        LOGE("Shader program linking failed: %s", infoLog);
        if (shaderProgram != 0 && glIsProgram(shaderProgram)) glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    LOGD("Shaders compiled and linked (program=%u)", shaderProgram);
}

// --- Oblivion .fnt font loading ---

// STB Image implementation is in texture_loader.cpp - only include declarations here
#include "../include/stb_image.h"

bool TextRenderer::loadOblivionFnt(const char* fntPath, const char* pngPath, FontType type) {
    int idx = static_cast<int>(type);
    LOGI("Loading Oblivion font: fnt=%s png=%s type=%d", fntPath, pngPath, idx);

    // 1. Load .fnt binary
    AAsset* fntAsset = AAssetManager_open(assetManager, fntPath, AASSET_MODE_BUFFER);
    if (!fntAsset) {
        LOGE("Cannot open fnt: %s", fntPath);
        return false;
    }
    off_t fntSize = AAsset_getLength(fntAsset);
    const uint8_t* fntBuf = (const uint8_t*)AAsset_getBuffer(fntAsset);
    if (!fntBuf || fntSize < 76) {
        LOGE("Invalid fnt file: %s (%ld bytes)", fntPath, (long)fntSize);
        AAsset_close(fntAsset);
        return false;
    }

    // Header: 296 bytes (only the float size and the texture name are used here)
    float fontSize;
    memcpy(&fontSize, fntBuf + 0, 4);
    char texName[65] = {0};
    memcpy(texName, fntBuf + 12, 64);

    oblivionFonts[idx].fontSize = fontSize;
    LOGI("  fontSize=%.1f texName='%s'", fontSize, texName);

    // Parse glyph records: 256 x 56 bytes starting at offset 296 (every shipped
    // .fnt is exactly 296 + 256*56 bytes).
    // Record layout (14 floats), confirmed against 0x577120 and the UV quad:
    //   [0]  padding
    //   [1]  u0   [2] v0   [3] u1     (top edge)
    //   [4]  v0   [5] u0   [6] v1     (bottom edge; [6] is the second v)
    //   [7]  u1   [8] v1
    //   [9]  ink width
    //   [10] ink height
    //   [11] left side bearing    (0 for 140 of tahoma's 141 glyphs)
    //   [12] right side bearing   (-1 for 140 of 141, -1 for the exception)
    //   [13] vertical offset (not part of the advance)
    // Record index = codepoint (0..255).
    //
    // The original advances by round(record+0x24 + record+0x2C + record+0x30):
    // ink width plus both side bearings (0x57715C..0x577173). tahoma's 'A' is
    // 17 wide with bearings 0/-1, so it advances 16, not 17.
    static const int GLYPH_START_OFFSET = 296;
    static const int GLYPH_STRIDE = 56;
    static const int GLYPH_COUNT = 256;

    oblivionFonts[idx].glyphs.clear();
    int parsedCount = 0;
    float spaceAdvance = 0.0f;   // space record's +0x30, moved to +0x24 by the loader
    for (int cp = 0; cp < GLYPH_COUNT; cp++) {
        int off = GLYPH_START_OFFSET + cp * GLYPH_STRIDE;
        if (off + GLYPH_STRIDE > (int)fntSize) break;

        const float* f = (const float*)(fntBuf + off);

        // The engine's font loader swaps the space record's +0x30 into +0x24
        // before the text code runs (0x574784..0x5747A1: flds 0x858 / fstps
        // 0x84C, i.e. record 0x828 +0x30 -> +0x24), so the space advance is
        // that value: 8 for tahoma, 11/14/17/19 for the other four fonts.
        if (cp == 32) spaceAdvance = f[12];

        // Empty record: no UV and no ink width (space is one of these).
        if (f[1] == 0.0f && f[2] == 0.0f && f[3] == 0.0f && f[9] == 0.0f)
            continue;

        OblivionGlyph g;
        g.bearing_x = 0.0f;
        g.advance   = f[9] + f[11] + f[12];
        g.u0        = f[1];
        g.v0        = f[2];
        g.u1        = f[3];
        g.v1        = f[6];
        g.width     = f[9];
        g.height    = f[10];
        g.baseline_rel = 0.0f;  // measured from the atlas below
        g.vertical_offset = f[13];  // .fnt +0x34 (g34)
        oblivionFonts[idx].glyphs[cp] = g;
        parsedCount++;
    }

    // Space (ASCII 32) has no glyph record; synthesize one so word spacing works.
    if (oblivionFonts[idx].glyphs.find(32) == oblivionFonts[idx].glyphs.end()) {
        OblivionGlyph space;
        space.bearing_x = 0.0f;
        space.advance   = spaceAdvance > 0.0f ? spaceAdvance : fontSize * 0.35f;
        space.u0 = space.v0 = space.u1 = space.v1 = 0.0f;
        space.width = space.height = 0.0f;
        space.baseline_rel = 0.0f;
        space.vertical_offset = 0.0f;
        oblivionFonts[idx].glyphs[32] = space;
    }
    LOGI("  Parsed %d glyph records (offset %d, stride %d)",
         parsedCount, GLYPH_START_OFFSET, GLYPH_STRIDE);
    AAsset_close(fntAsset);
    LOGI("  Loaded %zu glyphs", oblivionFonts[idx].glyphs.size());

    // 2. Load .png atlas
    AAsset* pngAsset = AAssetManager_open(assetManager, pngPath, AASSET_MODE_STREAMING);
    if (!pngAsset) {
        LOGE("Cannot open png: %s", pngPath);
        return false;
    }
    off_t pngSize = AAsset_getLength(pngAsset);
    uint8_t* pngBuf = new uint8_t[pngSize];
    AAsset_read(pngAsset, pngBuf, pngSize);
    AAsset_close(pngAsset);

    int w, h, ch;
    uint8_t* pixels = stbi_load_from_memory(pngBuf, (int)pngSize, &w, &h, &ch, 4);
    delete[] pngBuf;
    if (!pixels) {
        LOGE("stbi_load failed for %s: %s", pngPath, stbi_failure_reason());
        return false;
    }

    oblivionFonts[idx].texWidth = w;
    oblivionFonts[idx].texHeight = h;
    LOGI("  Atlas: %dx%d (requested RGBA8)", w, h);

    // Some original atlases (kingthings_shadowed) keep the crisp letter in RGB and a
    // blurred shadow/glow silhouette in alpha. Detect that split and read RGB instead
    // of rendering the glow alone.
    long alphaInk = 0, rgbInk = 0;
    for (int i = 0; i < w * h; i++) {
        if (pixels[i * 4 + 3] > 8) alphaInk++;
        if (pixels[i * 4 + 0] > 8) rgbInk++;
    }
    oblivionFonts[idx].useRgbChannel = alphaInk > (long)(rgbInk * 3 / 2);
    LOGI("  Ink: rgb=%ld alpha=%ld -> sample %s",
         rgbInk, alphaInk, oblivionFonts[idx].useRgbChannel ? "RGB" : "alpha");

    // The .fnt carries no vertical metrics (header offsets 76..344 are all zero), so
    // recover the baseline from the atlas itself: cells are tight boxes around their
    // own ink and every capital's ink stops on the baseline. Glyphs that stop above
    // that row (x-height letters, punctuation) get pushed down onto it, while
    // descenders keep their natural depth below it.
    {
        const bool useRgb = oblivionFonts[idx].useRgbChannel;
        const int stride = w * 4;
        std::map<unsigned int, int> inkBottom;
        int capHistogram[512] = {0};
        for (const auto& entry : oblivionFonts[idx].glyphs) {
            const OblivionGlyph& g = entry.second;
            int cw = (int)(g.width + 0.5f);
            int chh = (int)(g.height + 0.5f);
            if (cw <= 0 || chh <= 0) continue;
            int x0 = (int)(g.u0 * w + 0.5f);
            int y0 = (int)(g.v0 * h + 0.5f);
            if (x0 < 0 || y0 < 0 || x0 + cw > w || y0 + chh > h) continue;
            int last = -1;
            for (int y = 0; y < chh; y++) {
                const uint8_t* row = pixels + (size_t)(y0 + y) * stride + x0 * 4;
                bool ink = false;
                for (int x = 0; x < cw; x++) {
                    if (row[x * 4 + (useRgb ? 0 : 3)] > 60) { ink = true; break; }
                }
                if (ink) last = y;
            }
            if (last < 0) continue;
            inkBottom[entry.first] = last;
            if (entry.first >= 'A' && entry.first <= 'Z') capHistogram[last]++;
        }
        int capBaseline = -1, best = 0;
        for (int i = 0; i < 512; i++) {
            if (capHistogram[i] > best) { best = capHistogram[i]; capBaseline = i; }
        }
        if (capBaseline < 0) {
            // No capitals in this atlas: fall back to the deepest ink measured.
            for (const auto& e : inkBottom) capBaseline = std::max(capBaseline, e.second);
        }
        if (capBaseline < 0) capBaseline = 0;
        oblivionFonts[idx].capBaseline = (float)capBaseline;
        for (auto& entry : oblivionFonts[idx].glyphs) {
            auto it = inkBottom.find(entry.first);
            entry.second.baseline_rel = (it == inkBottom.end())
                ? (float)capBaseline
                : (float)std::min(it->second, capBaseline);
        }
        LOGI("  Baseline: cap rows=%d (%zu glyphs measured)", capBaseline, inkBottom.size());
    }

    // Upload as RGBA8 texture. A face can be requested again (font switch, or a retry
    // after a failed load) and this is the only place that allocates the atlas texture,
    // so release the previous name first or every reload leaks one (see shutdown()).
    if (oblivionFonts[idx].textureId != 0) {
        glDeleteTextures(1, &oblivionFonts[idx].textureId);
        oblivionFonts[idx].textureId = 0;
    }
    glGenTextures(1, &oblivionFonts[idx].textureId);
    glBindTexture(GL_TEXTURE_2D, oblivionFonts[idx].textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    // Mipmaps keep the smaller UI scales (0.5-0.7) from aliasing the thin strokes.
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(pixels);
    LOGI("Oblivion font loaded: type=%d texId=%u glyphs=%zu", idx, oblivionFonts[idx].textureId, oblivionFonts[idx].glyphs.size());
    return true;
}

bool TextRenderer::loadOblivionFont(FontType type) {
    // Map FontType to file paths
    struct { const char* fnt; const char* png; } fontFiles[] = {
        { "fonts/daedric_font.fnt",     "fonts/daedric_font_0_lod_a.png" },      // Roboto placeholder
        { "fonts/daedric_font.fnt",     "fonts/daedric_font_0_lod_a.png" },      // Daedric
        { "fonts/kingthings_regular.fnt", "fonts/kingthings_regular_0_lod_a.png" }, // KingthingsRegular
        { "fonts/kingthings_shadowed.fnt","fonts/kingthings_shadowed_0_lod_a.png" },// KingthingsShadowed
        { "fonts/handwritten.fnt",      "fonts/handwritten_0_lod_a.png" },       // Handwritten
        { "fonts/tahoma_bold_small.fnt","fonts/tahoma_bold_small_0_lod_a.png" }, // TahomaBoldSmall
    };
    int idx = static_cast<int>(type);
    if (idx < 1 || idx >= static_cast<int>(FontType::COUNT)) {
        LOGE("Invalid FontType %d for Oblivion font", idx);
        return false;
    }
    return loadOblivionFnt(fontFiles[idx].fnt, fontFiles[idx].png, type);
}

void TextRenderer::setActiveFont(FontType type) {
    // Menus wrap every text draw in a FontScope, so this runs several times per
    // frame with the same value; only the actual switches are worth logging.
    if (activeFont == type) {
        return;
    }
    activeFont = type;
    // Per-frame churn: FontScope alternates faces several times per rendered frame,
    // so keep this at debug level.
    LOGD("Active font set to %d (%s)", (int)type, getFontTypeName(type));
}

void TextRenderer::requestFont(FontType type) {
    // The DebugMenu and the console run on the input thread, which owns no GL context:
    // generating the atlas texture there silently yields textureId 0 and the face never
    // draws. Record the request and let the render thread do the upload.
    pendingFontRequest_ = type;
    hasPendingFontRequest_ = true;
    LOGI("Font switch requested: %d (%s)", (int)type, getFontTypeName(type));
}

void TextRenderer::processPendingFontRequest() {
    if (!hasPendingFontRequest_) {
        return;
    }
    hasPendingFontRequest_ = false;

    const FontType type = pendingFontRequest_;
    if (type != FontType::Roboto) {
        // Roboto has no Oblivion atlas; it is always available.
        if (!loadOblivionFont(type)) {
            LOGE("Font switch failed, keeping %s: %d (%s)",
                 getFontTypeName(activeFont), (int)type, getFontTypeName(type));
            return;
        }
        fontMissingLogged_[static_cast<int>(type)] = false;
    }
    setActiveFont(type);
}

const char* TextRenderer::getFontTypeName(FontType type) const {
    switch (type) {
        case FontType::Roboto:            return "Roboto";
        case FontType::Daedric:           return "Daedric";
        case FontType::KingthingsRegular: return "Kingthings Regular";
        case FontType::KingthingsShadowed:return "Kingthings Shadowed";
        case FontType::Handwritten:       return "Handwritten";
        case FontType::TahomaBoldSmall:   return "Tahoma Bold Small";
        default:                          return "Unknown";
    }
}

void TextRenderer::setFontAlphaCurve(float lo, float hi) {
    // Clamp so the curve can never invert or collapse to a hard cutoff.
    fontAlphaLo_ = std::clamp(lo, 0.0f, 0.95f);
    fontAlphaHi_ = std::clamp(hi, fontAlphaLo_ + 0.05f, 1.0f);
    LOGI("Font alpha curve: lo=%.3f hi=%.3f enabled=%d",
         fontAlphaLo_, fontAlphaHi_, fontAlphaCurveEnabled_ ? 1 : 0);
}

void TextRenderer::setFontAlphaCurveEnabled(bool enabled) {
    fontAlphaCurveEnabled_ = enabled;
    LOGI("Font alpha curve %s", enabled ? "enabled" : "disabled");
}

void TextRenderer::setFontSizeMultiplier(float mult) {
    fontSizeMultiplier_ = std::clamp(mult, 0.5f, 2.0f);
    LOGI("Font size multiplier: %.3f", fontSizeMultiplier_);
}

void TextRenderer::setFontOutlineEnabled(bool enabled) {
    fontOutlineEnabled_ = enabled;
    LOGI("Font outline %s", enabled ? "enabled" : "disabled");
}

void TextRenderer::setFontOutlineWidth(float atlasPixels) {
    fontOutlineWidth_ = std::clamp(atlasPixels, 0.0f, 4.0f);
    LOGI("Font outline width: %.2f", fontOutlineWidth_);
}

void TextRenderer::setFontOutlineColor(const glm::vec4& color) {
    fontOutlineColor_ = glm::vec4(std::clamp(color.x, 0.0f, 1.0f), std::clamp(color.y, 0.0f, 1.0f),
                                  std::clamp(color.z, 0.0f, 1.0f), std::clamp(color.w, 0.0f, 1.0f));
    LOGI("Font outline color: %.2f %.2f %.2f %.2f", fontOutlineColor_.x, fontOutlineColor_.y,
         fontOutlineColor_.z, fontOutlineColor_.w);
}

void TextRenderer::renderTextOblivion(const std::string& text, float x, float y,
                                       const glm::vec4& color, float scale) {
    // Superseded by the batched Oblivion path inside renderText(). Forwarding
    // here keeps the two entry points from drifting apart.
    renderText(text, x, y, color, scale);
}

void TextRenderer::cleanup() {
    if (shaderProgram != 0) {
        if (shaderProgram != 0 && glIsProgram(shaderProgram)) glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }

    if (fontTexture != 0) {
        glDeleteTextures(1, &fontTexture);
        fontTexture = 0;
    }

    // Cleanup Oblivion font textures
    for (int i = 0; i < static_cast<int>(FontType::COUNT); i++) {
        if (oblivionFonts[i].textureId != 0) {
            glDeleteTextures(1, &oblivionFonts[i].textureId);
            oblivionFonts[i].textureId = 0;
        }
        oblivionFonts[i].glyphs.clear();
    }

    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }

    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }

    if (fontData != nullptr) {
        if (fontData->fontData != nullptr) {
            delete[] fontData->fontData;
        }
        delete fontData;
        fontData = nullptr;
    }

    // Cleanup CJK page atlases and the bundled JP fonts
    cjkGlyphs_.clear();
    cjkBookGlyphs_.clear();
    for (CjkAtlasPage& page : cjkPages_) {
        if (page.textureId != 0) {
            glDeleteTextures(1, &page.textureId);
            page.textureId = 0;
        }
    }
    cjkPages_.clear();
    if (cjkFontData_ != nullptr) {
        delete[] cjkFontData_;
        cjkFontData_ = nullptr;
    }
    if (cjkBookFontData_ != nullptr) {
        delete[] cjkBookFontData_;
        cjkBookFontData_ = nullptr;
    }
    cjkFontReady_ = false;
    cjkBookFontReady_ = false;
    bookStyle_ = false;

    LOGD("TextRenderer cleaned up");
}

void TextRenderer::renderDebugQuad() {
    if (shaderProgram == 0 || vao == 0) {
        return;
    }

    glUseProgram(shaderProgram);

    glm::mat4 projection = glm::ortho(0.0f, (float)screenWidth, (float)screenHeight, 0.0f, -1.0f, 1.0f);
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, &projection[0][0]);
    glUniform4f(colorLoc, 1.0f, 1.0f, 1.0f, 1.0f);

    float vertices[] = {
        50.0f, 350.0f,   0.0f, 0.0f,
        250.0f, 350.0f,  1.0f, 0.0f,
        50.0f, 450.0f,   0.0f, 1.0f,
        250.0f, 450.0f,  1.0f, 1.0f,
    };

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
}

    // Loads a bundled CJK TTF (or the first face of a TTC collection) into memory
    // and initializes stb_truetype against it. Caller must own a GL context for
    // getCjkGlyph later.
    bool TextRenderer::loadCjkFontFromAssets(const std::string& filename,
                                             stbtt_fontinfo* outInfo,
                                             unsigned char** outData, float* outScale) {
        if (!assetManager) {
            LOGE("AssetManager is null, cannot load CJK font");
            return false;
        }

        AAsset* asset = AAssetManager_open(assetManager, filename.c_str(), AASSET_MODE_STREAMING);
        if (!asset) {
            LOGE("Could not open CJK font asset: %s", filename.c_str());
            return false;
        }

        off_t size = AAsset_getLength(asset);
        if (size <= 0) {
            LOGE("Invalid CJK font size: %ld", (long)size);
            AAsset_close(asset);
            return false;
        }

        unsigned char* buffer = new unsigned char[size];
        int bytesRead = AAsset_read(asset, buffer, (size_t)size);
        AAsset_close(asset);
        if (bytesRead != size) {
            LOGE("Failed to read CJK font: read %d of %ld bytes", bytesRead, (long)size);
            delete[] buffer;
            return false;
        }

        // Plain TTFs return offset 0; a .ttc collection resolves to its first face.
        int fontOffset = stbtt_GetFontOffsetForIndex(buffer, 0);
        if (fontOffset < 0 || !stbtt_InitFont(outInfo, buffer, fontOffset)) {
            LOGE("Failed to initialize stb_truetype for %s", filename.c_str());
            delete[] buffer;
            return false;
        }

        *outData = buffer;
        *outScale = stbtt_ScaleForPixelHeight(outInfo, (float)FONT_SIZE);
        LOGI("CJK font loaded: %s (%ld bytes)", filename.c_str(), (long)size);
        return true;
    }

    // Rasterizes the codepoint into the first free slot of the current page atlas,
    // caching the packed CjkGlyph. Blank glyphs (space, control chars) cache their
    // advance only, so they are never re-rasterized during shaping.
    // Book style rasterizes from TKaisho; codepoints TKaisho lacks fall back to the
    // SAIMOJI primary face so a book page never loses a character.
    const TextRenderer::CjkGlyph* TextRenderer::getCjkGlyph(unsigned int codepoint) {
        if (!cjkFontReady_) {
            return nullptr;
        }
        if (bookStyle_ && cjkBookFontReady_ &&
            stbtt_FindGlyphIndex(&cjkBookFontInfo_, (int)codepoint) != 0) {
            return getCjkGlyphForFace(codepoint, cjkBookFontInfo_, cjkBookFontScale_,
                                      cjkBookGlyphs_);
        }
        return getCjkGlyphForFace(codepoint, cjkFontInfo_, cjkFontScale_, cjkGlyphs_);
    }

    const TextRenderer::CjkGlyph* TextRenderer::getCjkGlyphForFace(
            unsigned int codepoint, const stbtt_fontinfo& info, float scale,
            std::map<unsigned int, CjkGlyph>& cache) {
        auto it = cache.find(codepoint);
        if (it != cache.end()) {
            return &it->second;
        }

        int advancePx = 0, lsb = 0;
        stbtt_GetCodepointHMetrics(&info, (int)codepoint, &advancePx, &lsb);

        int w = 0, h = 0, xoff = 0, yoff = 0;
        unsigned char* bitmap = stbtt_GetCodepointBitmap(&info, scale, scale,
                                                         (int)codepoint, &w, &h, &xoff, &yoff);

        CjkGlyph glyph;
        glyph.advanceX = (float)advancePx * scale;
        glyph.bearingX = (float)xoff;
        glyph.bearingY = (float)yoff;
        glyph.width = (float)w;
        glyph.height = (float)h;
        glyph.u0 = glyph.v0 = 0.0f;
        glyph.u1 = glyph.v1 = 0.0f;
        glyph.pageIndex = 0;

        if (bitmap != nullptr && w > 0 && h > 0) {
            if (cjkPages_.empty()) {
                cjkPages_.push_back(CjkAtlasPage{createCjkAtlasTexture(), 0, 0, 0});
            }
            // std::map references stay valid, but the vector of pages does not when it
            // grows, so address pages by index across the reservation points.
            size_t pageIdx = cjkPages_.size() - 1;
            if (cjkPages_[pageIdx].cursorX + w > CJK_ATLAS_SIZE) {
                cjkPages_[pageIdx].cursorX = 0;
                cjkPages_[pageIdx].cursorY += cjkPages_[pageIdx].rowHeight;
                cjkPages_[pageIdx].rowHeight = 0;
            }
            if (cjkPages_[pageIdx].cursorY + h > CJK_ATLAS_SIZE) {
                cjkPages_.push_back(CjkAtlasPage{createCjkAtlasTexture(), 0, 0, 0});
                pageIdx = cjkPages_.size() - 1;
            }

            CjkAtlasPage& page = cjkPages_[pageIdx];
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, page.textureId);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexSubImage2D(GL_TEXTURE_2D, 0, page.cursorX, page.cursorY, w, h,
                            GL_RED, GL_UNSIGNED_BYTE, bitmap);

            glyph.u0 = (float)page.cursorX / (float)CJK_ATLAS_SIZE;
            glyph.v0 = (float)page.cursorY / (float)CJK_ATLAS_SIZE;
            glyph.u1 = (float)(page.cursorX + w) / (float)CJK_ATLAS_SIZE;
            glyph.v1 = (float)(page.cursorY + h) / (float)CJK_ATLAS_SIZE;
            glyph.pageIndex = pageIdx;

            page.cursorX += w;
            if (h > page.rowHeight) {
                page.rowHeight = h;
            }
        }

        STBTT_free(bitmap, nullptr);

        return &cache.emplace(codepoint, glyph).first->second;
    }

    // Advance width without rasterizing; used by getTextWidth, which must not touch
    // the GL context. For an uncached codepoint the metric is queried directly from
    // the face, scaled by the FONT_SIZE-em factor.
    float TextRenderer::getCjkAdvance(unsigned int codepoint, float scale) const {
        if (!cjkFontReady_) {
            return 0.0f;
        }
        // Book style measures TKaisho when it covers the codepoint, matching
        // getCjkGlyph, so a shaped line and its measured width agree.
        const bool useBook = bookStyle_ && cjkBookFontReady_ &&
            stbtt_FindGlyphIndex(&cjkBookFontInfo_, (int)codepoint) != 0;
        const auto& cache = useBook ? cjkBookGlyphs_ : cjkGlyphs_;
        auto it = cache.find(codepoint);
        if (it != cache.end()) {
            return it->second.advanceX * scale;
        }
        const stbtt_fontinfo& info = useBook ? cjkBookFontInfo_ : cjkFontInfo_;
        const float faceScale = useBook ? cjkBookFontScale_ : cjkFontScale_;
        int advancePx = 0, lsb = 0;
        stbtt_GetCodepointHMetrics(&info, (int)codepoint, &advancePx, &lsb);
        return (float)advancePx * faceScale * scale;
    }

    // Allocates a cleared GL_R8 page atlas. Glyphs are uploaded later with
    // glTexSubImage2D by getCjkGlyph, so data stays null here.
    GLuint TextRenderer::createCjkAtlasTexture() {
        GLuint tex = 0;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, CJK_ATLAS_SIZE, CJK_ATLAS_SIZE, 0,
                     GL_RED, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        return tex;
    }

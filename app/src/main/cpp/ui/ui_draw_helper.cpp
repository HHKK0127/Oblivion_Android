#include "ui_draw_helper.h"
#include "../engine/texture_loader.h"
#include <algorithm>
#include <android/log.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace {

// glGetUniformLocation is a synchronous round-trip to the GL server. Resolving the same
// names on every UI draw call dominated the frame time, so each program's locations are
// memoized here. A location is stable for the lifetime of a linked program, and the
// program id is part of the key so a recreated program simply misses the cache.
std::unordered_map<GLuint, std::unordered_map<std::string, GLint>>& uniformLocationCache() {
    static std::unordered_map<GLuint, std::unordered_map<std::string, GLint>> cache;
    return cache;
}

GLint uniformLocation(GLuint program, const char* name) {
    auto& programCache = uniformLocationCache()[program];
    auto it = programCache.find(name);
    if (it != programCache.end()) {
        return it->second;
    }
    const GLint location = glGetUniformLocation(program, name);
    programCache.emplace(name, location);
    return location;
}

void clearUniformLocationCache() {
    uniformLocationCache().clear();
}

// UV denominator, faithful to the original filewidth = texW * (zoom/100) / [esi+0x40]:
// zoom is trait 0xFD2 (default 100.0f; edges leave <zoom> unset) and [esi+0x40] is the
// TileImage ctor field (0x581882, default 1.0f). Kept as named constants so the full
// formula is preserved; with the defaults fileScale == 1.0 and filewidth == texW.
constexpr float kGenericTextureZoom = 100.0f;
constexpr float kGenericTileScale = 1.0f;

// Unregistered textures (getTextureSize miss) are a safety net, not an expected path:
// every live caller loads the 9 slices through TextureLoader. Warn once per id so a
// mismatched load shows up in the log instead of silently falling back to 0..1.
std::unordered_map<GLuint, bool>& warnedTextureIds() {
    static std::unordered_map<GLuint, bool> ids;
    return ids;
}

}  // namespace

GLuint UIDrawHelper::s_colorProgram = 0;
GLuint UIDrawHelper::s_textureProgram = 0;
GLuint UIDrawHelper::s_gradientProgram = 0;
GLuint UIDrawHelper::s_radialProgram = 0;
GLuint UIDrawHelper::s_3dTextureProgram = 0;
GLuint UIDrawHelper::s_vao = 0;
GLuint UIDrawHelper::s_vbo = 0;
GLuint UIDrawHelper::s_ebo = 0;
GLuint UIDrawHelper::s_3dVbo = 0;
GLint  UIDrawHelper::s_savedViewport[4] = {0, 0, 0, 0};
bool   UIDrawHelper::s_viewportSaved = false;
bool UIDrawHelper::s_initialized = false;

static const char* s_uiVertexShader = R"(#version 300 es
precision mediump float;
layout(location = 0) in vec2 aPos;
uniform mat4 uProjection;
void main() {
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
}
)";

static const char* s_uiFragmentShader = R"(#version 300 es
precision mediump float;
uniform vec4 uColor;
out vec4 fragColor;
void main() {
    fragColor = uColor;
}
)";

// 3D textured quad shader: applies model-view-projection and lighting
static const char* s_3dTextureVertexShader = R"(#version 300 es
precision mediump float;
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;
out vec3 vNormal;
out vec3 vWorldPos;
out vec2 vTexCoord;
void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;
    vNormal = normalize(uNormalMatrix * aNormal);
    vTexCoord = aTexCoord;
    gl_Position = uProjection * uView * worldPos;
}
)";

static const char* s_3dTextureFragmentShader = R"(#version 300 es
precision mediump float;
in vec3 vNormal;
in vec3 vWorldPos;
in vec2 vTexCoord;
uniform vec4 uTintColor;
uniform vec3 uLightDir;
uniform vec3 uAmbientColor;
uniform vec3 uLightColor;
uniform vec3 uCameraPos;
uniform vec3 uSpecularColor;
uniform float uSpecularPower;
uniform float uRimStrength;
uniform vec3 uFogColor;
uniform float uFogNear;
uniform float uFogFar;
uniform sampler2D uTexture;
out vec4 fragColor;
void main() {
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(uLightDir);
    vec3 viewDir = normalize(uCameraPos - vWorldPos);
    vec3 halfDir = normalize(lightDir + viewDir);

    // Diffuse (Lambert)
    float diffuse = max(dot(normal, lightDir), 0.0);

    // Specular (Blinn-Phong)
    float specular = pow(max(dot(normal, halfDir), 0.0), uSpecularPower);

    // Rim light (Fresnel-like edge highlight)
    float rim = pow(1.0 - max(dot(normal, viewDir), 0.0), 2.0);
    vec3 rimLight = uSpecularColor * rim * uRimStrength;

    vec3 lighting = uAmbientColor + uLightColor * diffuse;
    vec3 texColor = texture(uTexture, vTexCoord).rgb;
    if (texture(uTexture, vTexCoord).a < 0.05) discard;

    vec3 result = texColor * lighting
                + uSpecularColor * specular * 0.6
                + rimLight;
    result *= uTintColor.rgb;

    // Fog (linear)
    float dist = length(uCameraPos - vWorldPos);
    float fogFactor = clamp((dist - uFogNear) / (uFogFar - uFogNear), 0.0, 1.0);
    result = mix(result, uFogColor, fogFactor);

    fragColor = vec4(result, uTintColor.a);
}
)";

static const char* s_uiTextureVertexShader = R"(#version 300 es
precision mediump float;
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTexCoord;
uniform mat4 uProjection;
out vec2 vTexCoord;
void main() {
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
    vTexCoord = aTexCoord;
}
)";

static const char* s_uiTextureFragmentShader = R"(#version 300 es
precision mediump float;
uniform vec4 uColor;
uniform sampler2D uTexture;
in vec2 vTexCoord;
out vec4 fragColor;
void main() {
    fragColor = texture(uTexture, vTexCoord) * uColor;
}
)";

// Gradient vertex shader: passes normalized y-coordinate [0,1] (vertical) or x (horizontal)
static const char* s_gradientVertexShader = R"(#version 300 es
precision mediump float;
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
uniform mat4 uProjection;
out vec2 vUV;
void main() {
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
    vUV = aUV;
}
)";

// Gradient fragment shader: 4 colors at 4 corners for full gradient interpolation
static const char* s_gradientFragmentShader = R"(#version 300 es
precision mediump float;
uniform vec4 uColorTL;
uniform vec4 uColorTR;
uniform vec4 uColorBL;
uniform vec4 uColorBR;
in vec2 vUV;
out vec4 fragColor;
void main() {
    vec4 top = mix(uColorTL, uColorTR, vUV.x);
    vec4 bottom = mix(uColorBL, uColorBR, vUV.x);
    fragColor = mix(bottom, top, vUV.y);
}
)";

// Radial glow vertex shader
static const char* s_radialVertexShader = R"(#version 300 es
precision mediump float;
layout(location = 0) in vec2 aPos;
uniform mat4 uProjection;
void main() {
    gl_Position = uProjection * vec4(aPos, 0.0, 1.0);
}
)";

// Radial glow fragment shader: distance from center -> smooth falloff
static const char* s_radialFragmentShader = R"(#version 300 es
precision mediump float;
uniform vec4 uInnerColor;
uniform vec4 uOuterColor;
uniform vec2 uCenter;
uniform vec2 uRadius;
uniform vec2 uScreenSize;
out vec4 fragColor;
void main() {
    vec2 px = gl_FragCoord.xy;
    vec2 d = (px - uCenter) / uRadius;
    float r = length(d);
    float t = clamp(r, 0.0, 1.0);
    // Smooth falloff with quadratic curve
    t = t * t * (3.0 - 2.0 * t);
    fragColor = mix(uInnerColor, uOuterColor, t);
}
)";

GLuint UIDrawHelper::compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint compiled;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        char log[512];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        __android_log_print(ANDROID_LOG_ERROR, "UIDrawHelper",
                            "Shader compile error: %s", log);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

float UIDrawHelper::canvasScale(int screenW, int screenH) {
    constexpr float kCanvasW = 1280.0f;
    constexpr float kCanvasH = 960.0f;
    if (screenW <= 0 || screenH <= 0) return 1.0f;
    const float s = std::min(static_cast<float>(screenW) / kCanvasW,
                             static_cast<float>(screenH) / kCanvasH);
    // The guard above leaves both ratios > 0, so s is always > 0 here; the
    // ternary is defensive only (no caller can reach the 1.0f arm).
    return s > 0.0f ? s : 1.0f;
}

void UIDrawHelper::initialize() {
    if (s_initialized) return;

    // Color shader program
    GLuint vs = compileShader(GL_VERTEX_SHADER, s_uiVertexShader);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, s_uiFragmentShader);
    if (vs && fs) {
        s_colorProgram = glCreateProgram();
        glAttachShader(s_colorProgram, vs);
        glAttachShader(s_colorProgram, fs);
        glLinkProgram(s_colorProgram);
        glDeleteShader(vs);
        glDeleteShader(fs);
    }

    // Texture shader program
    GLuint tvs = compileShader(GL_VERTEX_SHADER, s_uiTextureVertexShader);
    GLuint tfs = compileShader(GL_FRAGMENT_SHADER, s_uiTextureFragmentShader);
    if (tvs && tfs) {
        s_textureProgram = glCreateProgram();
        glAttachShader(s_textureProgram, tvs);
        glAttachShader(s_textureProgram, tfs);
        glLinkProgram(s_textureProgram);
        glDeleteShader(tvs);
        glDeleteShader(tfs);
    }

    // Gradient shader program
    GLuint gvs = compileShader(GL_VERTEX_SHADER, s_gradientVertexShader);
    GLuint gfs = compileShader(GL_FRAGMENT_SHADER, s_gradientFragmentShader);
    if (gvs && gfs) {
        s_gradientProgram = glCreateProgram();
        glAttachShader(s_gradientProgram, gvs);
        glAttachShader(s_gradientProgram, gfs);
        glLinkProgram(s_gradientProgram);
        glDeleteShader(gvs);
        glDeleteShader(gfs);
    }

    // Radial glow shader program
    GLuint rvs = compileShader(GL_VERTEX_SHADER, s_radialVertexShader);
    GLuint rfs = compileShader(GL_FRAGMENT_SHADER, s_radialFragmentShader);
    if (rvs && rfs) {
        s_radialProgram = glCreateProgram();
        glAttachShader(s_radialProgram, rvs);
        glAttachShader(s_radialProgram, rfs);
        glLinkProgram(s_radialProgram);
        glDeleteShader(rvs);
        glDeleteShader(rfs);
    }

    // 3D textured shader program (lit)
    GLuint tvs3 = compileShader(GL_VERTEX_SHADER, s_3dTextureVertexShader);
    GLuint tfs3 = compileShader(GL_FRAGMENT_SHADER, s_3dTextureFragmentShader);
    if (tvs3 && tfs3) {
        s_3dTextureProgram = glCreateProgram();
        glAttachShader(s_3dTextureProgram, tvs3);
        glAttachShader(s_3dTextureProgram, tfs3);
        glLinkProgram(s_3dTextureProgram);
        glDeleteShader(tvs3);
        glDeleteShader(tfs3);
    }

    // VAO/VBO
    glGenVertexArrays(1, &s_vao);
    glGenBuffers(1, &s_vbo);
    glGenBuffers(1, &s_ebo);
    glGenBuffers(1, &s_3dVbo);

    s_initialized = true;
}

void UIDrawHelper::cleanup() {
    if (!s_initialized) return;
    auto deleteProgram = [](GLuint& id) {
        if (id != 0 && glIsProgram(id)) glDeleteProgram(id);
        id = 0;
    };
    auto deleteBuffer = [](GLuint& id) {
        if (id != 0 && glIsBuffer(id)) glDeleteBuffers(1, &id);
        id = 0;
    };
    deleteProgram(s_colorProgram);
    deleteProgram(s_textureProgram);
    deleteProgram(s_gradientProgram);
    deleteProgram(s_radialProgram);
    deleteProgram(s_3dTextureProgram);
    deleteBuffer(s_vbo);
    deleteBuffer(s_ebo);
    deleteBuffer(s_3dVbo);
    if (s_vao != 0 && glIsVertexArray(s_vao)) glDeleteVertexArrays(1, &s_vao);
    s_vao = 0;
    s_initialized = false;

    clearUniformLocationCache();
    warnedTextureIds().clear();
}

void UIDrawHelper::ensureInit() {
    if (!s_initialized) initialize();
}

void UIDrawHelper::drawColoredQuad(float x, float y, float w, float h,
                                   const glm::vec4& color,
                                   int screenW, int screenH) {
    ensureInit();

    glUseProgram(s_colorProgram);

    // Orthographic projection (0,0 at top-left)
    float left = 0.0f;
    float right = static_cast<float>(screenW);
    float top = 0.0f;
    float bottom = static_cast<float>(screenH);

    float projection[16] = {
        2.0f / (right - left), 0.0f, 0.0f, 0.0f,
        0.0f, -2.0f / (bottom - top), 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -(right + left) / (right - left), (bottom + top) / (bottom - top), 0.0f, 1.0f
    };

    glUniformMatrix4fv(uniformLocation(s_colorProgram, "uProjection"), 1, GL_FALSE, projection);
    glUniform4f(uniformLocation(s_colorProgram, "uColor"), color.x, color.y, color.z, color.w);

    float vertices[8] = {
        x,     y,
        x + w, y,
        x,     y + h,
        x + w, y + h
    };

    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void UIDrawHelper::drawTexturedQuad(float x, float y, float w, float h,
                                    GLuint textureId,
                                    const glm::vec4& color,
                                    int screenW, int screenH) {
    drawTexturedQuad(x, y, w, h, textureId, color, screenW, screenH, 0.0f, 0.0f, 1.0f, 1.0f);
}

void UIDrawHelper::drawTexturedQuad(float x, float y, float w, float h,
                                    GLuint textureId,
                                    const glm::vec4& color,
                                    int screenW, int screenH,
                                    float uMin, float vMin, float uMax, float vMax) {
    ensureInit();

    glUseProgram(s_textureProgram);

    float left = 0.0f;
    float right = static_cast<float>(screenW);
    float top = 0.0f;
    float bottom = static_cast<float>(screenH);

    float projection[16] = {
        2.0f / (right - left), 0.0f, 0.0f, 0.0f,
        0.0f, -2.0f / (bottom - top), 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -(right + left) / (right - left), (bottom + top) / (bottom - top), 0.0f, 1.0f
    };

    glUniformMatrix4fv(uniformLocation(s_textureProgram, "uProjection"), 1, GL_FALSE, projection);
    glUniform4f(uniformLocation(s_textureProgram, "uColor"), color.x, color.y, color.z, color.w);
    glUniform1i(uniformLocation(s_textureProgram, "uTexture"), 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);

    float vertices[16] = {
        x,     y,     uMin, vMin,
        x + w, y,     uMax, vMin,
        x,     y + h, uMin, vMax,
        x + w, y + h, uMax, vMax
    };

    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

namespace {

// Data\Menus\prefabs\generic_background.xml: _border_thickness 44, tiles 64 px on the
// axis each border spans. Only the first 45 px of a tile carry the bevel (rows/cols
// 0..44); the rest is padding, and the bottom/right tiles append a soft drop shadow.
// Sampling 0..1 would stretch that padding into the panel and open a transparent seam
// between the border and the centre, so every slice samples exactly its painted span.
constexpr float kGenericBorder = 44.0f;
constexpr float kGenericTileAxis = 64.0f;
constexpr float kGenericSolidAxis = 45.0f;   // bevel, all tiles
constexpr float kGenericBottomAxis = 52.0f;  // bottom tiles: bevel + 7 px shadow
constexpr float kGenericRightAxis = 51.0f;   // right tiles: bevel + 6 px shadow

}  // namespace

void UIDrawHelper::drawGenericBackground(const GLuint slices[9],
                                         float x, float y, float w, float h,
                                         int screenW, int screenH, float alpha) {
    const glm::vec4 white(1.0f, 1.0f, 1.0f, alpha);
    // #004 Unit C / v681/v723/v767: _border_thickness = 44 is authored on the
    // 1280x960 canvas, so the device thickness is 44 * canvasScale(screenW, screenH).
    const float canvasScaleValue = canvasScale(screenW, screenH);
    const float solid = kGenericBorder * canvasScaleValue;
    const float solidU = kGenericSolidAxis / kGenericTileAxis;
    const float bottomV = kGenericBottomAxis / kGenericTileAxis;
    const float rightU = kGenericRightAxis / kGenericTileAxis;
    // The bevel keeps the authored 44 px thickness; the shadow spans are scaled by the
    // same ratio so the shadow keeps its authored width instead of being stretched.
    const float bottomSpan = solid * kGenericBottomAxis / kGenericSolidAxis;
    const float rightSpan = solid * kGenericRightAxis / kGenericSolidAxis;

    // Crop sub-rectangle UV (original: u0 = cropx/filewidth, du = width/filewidth,
    // 0x58F1AC / 0x58F1C6). Each slice in the port is a pre-split tile, so its own
    // texture is the crop region and filewidth/fileheight are that texture's size. The
    // original divides by filewidth = texW * (zoom/100) / [esi+0x40] (0x58F092 / 0x58F0BB);
    // the port keeps those two factors as constants (defaults 100 and 1.0 -> fileScale 1.0).
    // The length axis samples only the first w/h canvas px and is drawn 1:1, so
    // uMax/vMax is w/filewidth (or h/fileheight) in canvas units, never 1.0: 0..1 is
    // only right when w == filewidth. #241 D10: w/h arrive in device px, so convert
    // them back to canvas units before dividing by the canvas-space filewidth;
    // dividing device px would scale the sampled span by canvasScale (at s=1.25 a
    // 800-canvas span would sample 1000/1024 instead of 800/1024).
    const float deviceToCanvas = canvasScaleValue > 0.0f ? 1.0f / canvasScaleValue : 1.0f;
    // The size comes from TextureLoader's upload-time registry (all slices are loaded
    // via loadTextureFromAsset); a missing entry falls back to the stretched 0..1 UV.
    const float fileScale = (kGenericTextureZoom / 100.0f) / kGenericTileScale;
    auto textureAxis = [&](GLuint tex, bool useWidth) -> float {
        int tw = 0;
        int th = 0;
        if (tex != 0 && TextureLoader::getTextureSize(tex, tw, th)) {
            return static_cast<float>(useWidth ? tw : th);
        }
        if (tex != 0 && !warnedTextureIds()[tex]) {
            warnedTextureIds()[tex] = true;
            __android_log_print(ANDROID_LOG_WARN, "UIDrawHelper",
                                "drawGenericBackground: texture %u not registered; UV falls back to 0..1",
                                tex);
        }
        return 0.0f;  // unknown size -> sliceAxisUV falls back to the stretched 0..1 UV
    };
    auto sliceAxisUV = [&](GLuint tex, float length, bool useWidth) -> float {
        const float fileAxis = textureAxis(tex, useWidth) * fileScale;
        return fileAxis > 0.0f ? length / fileAxis : 1.0f;
    };
    const float topU = sliceAxisUV(slices[1], w * deviceToCanvas, true);
    const float bottomU = sliceAxisUV(slices[2], w * deviceToCanvas, true);
    const float leftV = sliceAxisUV(slices[3], h * deviceToCanvas, false);
    const float rightAxisV = sliceAxisUV(slices[4], h * deviceToCanvas, false);

    if (slices[0] != 0) {
        drawTexturedQuad(x, y, w, h, slices[0], white, screenW, screenH);
    }
    if (slices[1] != 0) {
        drawTexturedQuad(x, y - solid, w, solid, slices[1], white, screenW, screenH,
                         0.0f, 0.0f, topU, solidU);
    }
    if (slices[2] != 0) {
        drawTexturedQuad(x, y + h, w, bottomSpan, slices[2], white, screenW, screenH,
                         0.0f, 0.0f, bottomU, bottomV);
    }
    if (slices[3] != 0) {
        drawTexturedQuad(x - solid, y, solid, h, slices[3], white, screenW, screenH,
                         0.0f, 0.0f, solidU, leftV);
    }
    if (slices[4] != 0) {
        drawTexturedQuad(x + w, y, rightSpan, h, slices[4], white, screenW, screenH,
                         0.0f, 0.0f, rightU, rightAxisV);
    }
    if (slices[5] != 0) {
        drawTexturedQuad(x - solid, y - solid, solid, solid, slices[5], white, screenW,
                         screenH, 0.0f, 0.0f, solidU, solidU);
    }
    if (slices[6] != 0) {
        drawTexturedQuad(x + w, y - solid, rightSpan, solid, slices[6], white, screenW,
                         screenH, 0.0f, 0.0f, rightU, solidU);
    }
    if (slices[7] != 0) {
        drawTexturedQuad(x - solid, y + h, solid, bottomSpan, slices[7], white, screenW,
                         screenH, 0.0f, 0.0f, solidU, bottomV);
    }
    if (slices[8] != 0) {
        drawTexturedQuad(x + w, y + h, rightSpan, bottomSpan, slices[8], white,
                         screenW, screenH, 0.0f, 0.0f, rightU, bottomV);
    }
}

void UIDrawHelper::drawBorder(float x, float y, float w, float h,
                              float borderWidth, const glm::vec4& color,
                              int screenW, int screenH) {
    // Top
    drawColoredQuad(x, y, w, borderWidth, color, screenW, screenH);
    // Bottom
    drawColoredQuad(x, y + h - borderWidth, w, borderWidth, color, screenW, screenH);
    // Left
    drawColoredQuad(x, y, borderWidth, h, color, screenW, screenH);
    // Right
    drawColoredQuad(x + w - borderWidth, y, borderWidth, h, color, screenW, screenH);
}

bool UIDrawHelper::isInitialized() {
    return s_initialized;
}

// ============================================================================
// High-quality effects
// ============================================================================

void UIDrawHelper::drawVerticalGradient(float x, float y, float w, float h,
                                        const glm::vec4& topColor,
                                        const glm::vec4& bottomColor,
                                        int screenW, int screenH) {
    drawHorizontalGradient(x, y, w, h, topColor, bottomColor, screenW, screenH);
}

void UIDrawHelper::drawHorizontalGradient(float x, float y, float w, float h,
                                          const glm::vec4& leftColor,
                                          const glm::vec4& rightColor,
                                          int screenW, int screenH) {
    ensureInit();
    glUseProgram(s_gradientProgram);

    float left = 0.0f;
    float right = static_cast<float>(screenW);
    float top = 0.0f;
    float bottom = static_cast<float>(screenH);

    float projection[16] = {
        2.0f / (right - left), 0.0f, 0.0f, 0.0f,
        0.0f, -2.0f / (bottom - top), 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -(right + left) / (right - left), (bottom + top) / (bottom - top), 0.0f, 1.0f
    };

    glUniformMatrix4fv(uniformLocation(s_gradientProgram, "uProjection"), 1, GL_FALSE, projection);

    // For vertical gradient, top color = TL/TR, bottom color = BL/BR
    glUniform4f(uniformLocation(s_gradientProgram, "uColorTL"), leftColor.x, leftColor.y, leftColor.z, leftColor.w);
    glUniform4f(uniformLocation(s_gradientProgram, "uColorTR"), leftColor.x, leftColor.y, leftColor.z, leftColor.w);
    glUniform4f(uniformLocation(s_gradientProgram, "uColorBL"), rightColor.x, rightColor.y, rightColor.z, rightColor.w);
    glUniform4f(uniformLocation(s_gradientProgram, "uColorBR"), rightColor.x, rightColor.y, rightColor.z, rightColor.w);

    // 4 vertices with UV (0,0)-(1,1)
    float vertices[16] = {
        x,     y,     0.0f, 1.0f,  // TL
        x + w, y,     1.0f, 1.0f,  // TR
        x,     y + h, 0.0f, 0.0f,  // BL
        x + w, y + h, 1.0f, 0.0f   // BR
    };

    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void UIDrawHelper::drawRadialGlow(float cx, float cy, float radius,
                                  const glm::vec4& innerColor,
                                  const glm::vec4& outerColor,
                                  int screenW, int screenH) {
    ensureInit();
    glUseProgram(s_radialProgram);

    float left = 0.0f;
    float right = static_cast<float>(screenW);
    float top = 0.0f;
    float bottom = static_cast<float>(screenH);

    float projection[16] = {
        2.0f / (right - left), 0.0f, 0.0f, 0.0f,
        0.0f, -2.0f / (bottom - top), 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -(right + left) / (right - left), (bottom + top) / (bottom - top), 0.0f, 1.0f
    };

    glUniformMatrix4fv(uniformLocation(s_radialProgram, "uProjection"), 1, GL_FALSE, projection);

    // Note: gl_FragCoord origin is bottom-left in OpenGL ES.
    // The shader expects screen coords with origin at bottom-left, so pass as-is.
    // Our quad y is in top-left space; convert to bottom-left for shader.
    float cxShader = cx;
    float cyShader = static_cast<float>(screenH) - cy;
    glUniform2f(uniformLocation(s_radialProgram, "uCenter"), cxShader, cyShader);
    glUniform2f(uniformLocation(s_radialProgram, "uRadius"), radius, radius);
    glUniform2f(uniformLocation(s_radialProgram, "uScreenSize"),
                static_cast<float>(screenW), static_cast<float>(screenH));
    glUniform4f(uniformLocation(s_radialProgram, "uInnerColor"),
                innerColor.x, innerColor.y, innerColor.z, innerColor.w);
    glUniform4f(uniformLocation(s_radialProgram, "uOuterColor"),
                outerColor.x, outerColor.y, outerColor.z, outerColor.w);

    // Use a square that covers the glow area (2x radius)
    float r = radius * 2.0f;
    float vertices[8] = {
        cx - r, cy - r,
        cx + r, cy - r,
        cx - r, cy + r,
        cx + r, cy + r
    };

    glBindVertexArray(s_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glDisableVertexAttribArray(1);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void UIDrawHelper::drawGlowRect(float x, float y, float w, float h,
                                float glowSize,
                                const glm::vec4& innerColor,
                                const glm::vec4& outerColor,
                                int screenW, int screenH) {
    // Outer glow halo
    drawColoredQuad(x - glowSize, y - glowSize,
                    w + 2 * glowSize, glowSize,
                    glm::vec4(outerColor.x, outerColor.y, outerColor.z, outerColor.w * 0.6f),
                    screenW, screenH);
    drawColoredQuad(x - glowSize, y + h,
                    w + 2 * glowSize, glowSize,
                    glm::vec4(outerColor.x, outerColor.y, outerColor.z, outerColor.w * 0.6f),
                    screenW, screenH);
    drawColoredQuad(x - glowSize, y,
                    glowSize, h,
                    glm::vec4(outerColor.x, outerColor.y, outerColor.z, outerColor.w * 0.6f),
                    screenW, screenH);
    drawColoredQuad(x + w, y,
                    glowSize, h,
                    glm::vec4(outerColor.x, outerColor.y, outerColor.z, outerColor.w * 0.6f),
                    screenW, screenH);

    // Inner solid
    drawColoredQuad(x, y, w, h, innerColor, screenW, screenH);
}

void UIDrawHelper::drawSoftCircle(float cx, float cy, float radius,
                                  const glm::vec4& color,
                                  int screenW, int screenH) {
    drawRadialGlow(cx, cy, radius, color, glm::vec4(color.x, color.y, color.z, 0.0f),
                   screenW, screenH);
}

void UIDrawHelper::drawOrnateFrame(float x, float y, float w, float h,
                                   float borderWidth,
                                   const glm::vec4& outerColor,
                                   const glm::vec4& innerShadowColor,
                                   int screenW, int screenH) {
    // Inner shadow strip just inside the border
    UIDrawHelper::drawBorder(x + borderWidth, y + borderWidth,
                              w - 2 * borderWidth, h - 2 * borderWidth,
                              1.5f, innerShadowColor, screenW, screenH);
    // Outer gold border
    UIDrawHelper::drawBorder(x, y, w, h, borderWidth, outerColor, screenW, screenH);
    // Highlight (thinner, brighter inner line)
    glm::vec4 highlight(outerColor.x * 1.2f, outerColor.y * 1.2f, outerColor.z * 1.2f,
                        outerColor.w * 0.7f);
    highlight.x = std::min(highlight.x, 1.0f);
    highlight.y = std::min(highlight.y, 1.0f);
    highlight.z = std::min(highlight.z, 1.0f);
    UIDrawHelper::drawBorder(x + borderWidth * 0.5f, y + borderWidth * 0.5f,
                              w - borderWidth, h - borderWidth,
                              1.0f, highlight, screenW, screenH);
}

// ==================== 3D Drawing ====================

void UIDrawHelper::push3DViewport(int x, int y, int w, int h) {
    ensureInit();
    // Save current state
    glGetIntegerv(GL_VIEWPORT, s_savedViewport);
    s_viewportSaved = true;

    glViewport(x, y, w, h);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClear(GL_DEPTH_BUFFER_BIT);
}

void UIDrawHelper::popViewport() {
    if (s_viewportSaved) {
        glViewport(s_savedViewport[0], s_savedViewport[1],
                   s_savedViewport[2], s_savedViewport[3]);
        s_viewportSaved = false;
    }
    glDisable(GL_DEPTH_TEST);
}

void UIDrawHelper::drawTexturedQuad3D(GLuint textureId,
                                       const glm::mat4& model,
                                       const glm::mat4& view,
                                       const glm::mat4& projection,
                                       const glm::vec4& tintColor,
                                       int vertexCount,
                                       const float* positions,
                                       const float* normals,
                                       const float* texCoords,
                                       const unsigned short* indices,
                                       int indexCount,
                                       const glm::vec3& cameraPos) {
    ensureInit();
    if (!s_3dTextureProgram || vertexCount <= 0 || !positions || !normals || !texCoords) return;

    glUseProgram(s_3dTextureProgram);

    const GLint modelLoc = uniformLocation(s_3dTextureProgram, "uModel");
    const GLint viewLoc = uniformLocation(s_3dTextureProgram, "uView");
    const GLint projLoc = uniformLocation(s_3dTextureProgram, "uProjection");
    const GLint lightDirLoc = uniformLocation(s_3dTextureProgram, "uLightDir");
    const GLint ambientLoc = uniformLocation(s_3dTextureProgram, "uAmbientColor");
    const GLint lightColorLoc = uniformLocation(s_3dTextureProgram, "uLightColor");
    const GLint tintLoc = uniformLocation(s_3dTextureProgram, "uTintColor");
    const GLint normalMatLoc = uniformLocation(s_3dTextureProgram, "uNormalMatrix");
    const GLint texLoc = uniformLocation(s_3dTextureProgram, "uTexture");
    const GLint cameraLoc = uniformLocation(s_3dTextureProgram, "uCameraPos");
    const GLint specularColorLoc = uniformLocation(s_3dTextureProgram, "uSpecularColor");
    const GLint specularPowerLoc = uniformLocation(s_3dTextureProgram, "uSpecularPower");
    const GLint rimStrengthLoc = uniformLocation(s_3dTextureProgram, "uRimStrength");
    const GLint fogColorLoc = uniformLocation(s_3dTextureProgram, "uFogColor");
    const GLint fogNearLoc = uniformLocation(s_3dTextureProgram, "uFogNear");
    const GLint fogFarLoc = uniformLocation(s_3dTextureProgram, "uFogFar");

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projection[0][0]);

    // Normal matrix: transpose of the upper-left 3x3 of model. The custom
    // glm in this project does not expose glm::mat3, so we pass the 9
    // floats directly. For pure rotations the transpose is the inverse.
    float normalMat[9] = {
        model[0][0], model[0][1], model[0][2],
        model[1][0], model[1][1], model[1][2],
        model[2][0], model[2][1], model[2][2]
    };
    // Transpose in place so lighting uses the correct normal basis.
    float t;
    t = normalMat[1]; normalMat[1] = normalMat[3]; normalMat[3] = t;
    t = normalMat[2]; normalMat[2] = normalMat[6]; normalMat[6] = t;
    t = normalMat[5]; normalMat[5] = normalMat[7]; normalMat[7] = t;
    glUniformMatrix3fv(normalMatLoc, 1, GL_FALSE, normalMat);

    // Lighting + fog defaults tuned for the DebugMenu viewer
    glUniform3f(lightDirLoc, 0.4f, 0.7f, 0.5f);
    glUniform3f(ambientLoc, 0.30f, 0.30f, 0.36f);
    glUniform3f(lightColorLoc, 0.95f, 0.92f, 0.85f);
    glUniform4f(tintLoc, tintColor.x, tintColor.y, tintColor.z, tintColor.w);
    glUniform3f(cameraLoc, cameraPos.x, cameraPos.y, cameraPos.z);
    glUniform3f(specularColorLoc, 1.0f, 0.95f, 0.85f);
    glUniform1f(specularPowerLoc, 32.0f);
    glUniform1f(rimStrengthLoc, 0.5f);
    glUniform3f(fogColorLoc, 0.04f, 0.04f, 0.08f);
    glUniform1f(fogNearLoc, 4.0f);
    glUniform1f(fogFarLoc, 12.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glUniform1i(texLoc, 0);

    std::vector<float> interleaved(vertexCount * 8);
    for (int i = 0; i < vertexCount; ++i) {
        interleaved[i * 8 + 0] = positions[i * 3 + 0];
        interleaved[i * 8 + 1] = positions[i * 3 + 1];
        interleaved[i * 8 + 2] = positions[i * 3 + 2];
        interleaved[i * 8 + 3] = normals[i * 3 + 0];
        interleaved[i * 8 + 4] = normals[i * 3 + 1];
        interleaved[i * 8 + 5] = normals[i * 3 + 2];
        interleaved[i * 8 + 6] = texCoords[i * 2 + 0];
        interleaved[i * 8 + 7] = texCoords[i * 2 + 1];
    }

    glBindBuffer(GL_ARRAY_BUFFER, s_3dVbo);
    glBufferData(GL_ARRAY_BUFFER, interleaved.size() * sizeof(float),
                 interleaved.data(), GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    if (indices && indexCount > 0) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned short),
                     indices, GL_DYNAMIC_DRAW);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_SHORT, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    }

    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDisableVertexAttribArray(2);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

#pragma once

#include <GLES3/gl3.h>
#include <glm/glm.hpp>

/**
 * @brief UI drawing helper functions
 *
 * Phase 9: OpenGL ES 3.0 drawing helpers shared among UI components.
 * Provides shader programs, VAO/VBO, and solid/textured quad drawing.
 */
class UIDrawHelper {
public:
    /**
     * @brief Initialize shader and VAO/VBO (only on first call)
     */
    static void initialize();

    /**
     * @brief Release resources
     */
    static void cleanup();

    /**
     * @brief Draw solid color quad
     */
    static void drawColoredQuad(float x, float y, float w, float h,
                                const glm::vec4& color,
                                int screenW, int screenH);

    /**
     * @brief Draw textured quad
     */
    static void drawTexturedQuad(float x, float y, float w, float h,
                                 GLuint textureId,
                                 const glm::vec4& color,
                                 int screenW, int screenH);

    /**
     * @brief Draw textured quad (custom UV)
     */
    static void drawTexturedQuad(float x, float y, float w, float h,
                                 GLuint textureId,
                                 const glm::vec4& color,
                                 int screenW, int screenH,
                                 float uMin, float vMin, float uMax, float vMax);

    /**
     * @brief Draw the generic_background nine-slice panel.
     *
     * Slices are indexed centre, top, bottom, left, right, top-left, top-right,
     * bottom-left, bottom-right; a 0 id skips that slice. The body rect is the
     * XML "background" rect and the border is painted outside it.
     */
    static void drawGenericBackground(const GLuint slices[9],
                                      float x, float y, float w, float h,
                                      int screenW, int screenH, float alpha = 1.0f);

    /**
     * @brief Uniform canvas scale for the 1280x960 reference canvas.
     *
     * Returns the single multiplier that maps a canvas-space length to device px:
     *   device = canvas * canvasScale(screenW, screenH)
     * s = min(screenW / 1280, screenH / 960). A non-positive screenW or screenH
     * returns 1.0f.
     */
    static float canvasScale(int screenW, int screenH);

    /**
     * @brief Draw border (4-edge quad)
     */
    static void drawBorder(float x, float y, float w, float h,
                           float borderWidth, const glm::vec4& color,
                           int screenW, int screenH);

    /**
     * @brief Draw vertical gradient quad (top color -> bottom color)
     */
    static void drawVerticalGradient(float x, float y, float w, float h,
                                     const glm::vec4& topColor,
                                     const glm::vec4& bottomColor,
                                     int screenW, int screenH);

    /**
     * @brief Draw horizontal gradient quad (left color -> right color)
     */
    static void drawHorizontalGradient(float x, float y, float w, float h,
                                       const glm::vec4& leftColor,
                                       const glm::vec4& rightColor,
                                       int screenW, int screenH);

    /**
     * @brief Draw radial glow (centered circle with smooth falloff)
     */
    static void drawRadialGlow(float cx, float cy, float radius,
                               const glm::vec4& innerColor,
                               const glm::vec4& outerColor,
                               int screenW, int screenH);

    /**
     * @brief Draw outer-glow rect (rectangle with soft glow on edges)
     */
    static void drawGlowRect(float x, float y, float w, float h,
                             float glowSize,
                             const glm::vec4& innerColor,
                             const glm::vec4& outerColor,
                             int screenW, int screenH);

    /**
     * @brief Draw soft-edged circle (center+radius with falloff)
     */
    static void drawSoftCircle(float cx, float cy, float radius,
                               const glm::vec4& color,
                               int screenW, int screenH);

    /**
     * @brief Draw ornate frame: outer gold + inner inset shadow.
     * Provides an Oblivion-style ornamental border around an area.
     */
    static void drawOrnateFrame(float x, float y, float w, float h,
                                float borderWidth,
                                const glm::vec4& outerColor,
                                const glm::vec4& innerShadowColor,
                                int screenW, int screenH);

    /**
     * @brief Draw textured quad with 3D model-view transform (rotation + zoom).
     * Vertices must already be uploaded. Used by 3D viewer.
     *
     * @param textureId   Texture to bind
     * @param model       Model matrix (object/world transform)
     * @param view        View matrix (camera transform)
     * @param projection  Perspective projection matrix
     * @param tintColor   Multiplicative tint
     * @param vertexCount Number of vertices to draw
     * @param positions   Flat array of XYZ positions (size = vertexCount * 3)
     * @param normals     Flat array of XYZ normals (size = vertexCount * 3)
     * @param texCoords   Flat array of UV coordinates (size = vertexCount * 2)
     * @param indices     Flat array of indices (size = indexCount). If null,
     *                    the mesh is drawn as a non-indexed triangle list.
     * @param indexCount  Number of indices. If 0, drawArrays is used.
     */
    static void drawTexturedQuad3D(GLuint textureId,
                                    const glm::mat4& model,
                                    const glm::mat4& view,
                                    const glm::mat4& projection,
                                    const glm::vec4& tintColor,
                                    int vertexCount,
                                    const float* positions,
                                    const float* normals,
                                    const float* texCoords,
                                    const unsigned short* indices = nullptr,
                                    int indexCount = 0,
                                    const glm::vec3& cameraPos = glm::vec3(0.0f, 0.0f, 0.0f));

    /**
     * @brief Set up 3D viewport with depth testing.
     * Call before drawTexturedQuad3D, then restoreViewport after.
     */
    static void push3DViewport(int x, int y, int w, int h);

    /**
     * @brief Restore 2D viewport (no depth test).
     */
    static void popViewport();

    /**
     * @brief Is initialized
     */
    static bool isInitialized();

private:
    static GLuint s_colorProgram;
    static GLuint s_textureProgram;
    static GLuint s_gradientProgram;
    static GLuint s_radialProgram;
    static GLuint s_3dTextureProgram;
    static GLuint s_vao;
    static GLuint s_vbo;
    static GLuint s_ebo;
    static GLuint s_3dVbo;
    static GLint  s_savedViewport[4];
    static bool   s_viewportSaved;
    static bool s_initialized;

    static GLuint compileShader(GLenum type, const char* source);
    static void ensureInit();
};


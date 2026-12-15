#pragma once

#include "objects.hpp"

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.
    Mat3 R = rotation(-c.angle);
     Mat3 T = translation(-c.position.x, -c.position.y);
    return R* T;
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.
    float h = c.height / 2;
    float w = h * aspect;
    return scaling(1 / w, 1 / h);
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.

        const float moveSpeed = 3.0f;
        const float turnSpeed = 1.0f;
        const float zoomSpeed = 4.0f;
        const float minHeight = 2.0f;
        const float maxHeight = 20.0f;
        if (app.down(GLFW_KEY_UP)) c.position.y += moveSpeed * app.dt;
        if (app.down(GLFW_KEY_DOWN)) c.position.y -= moveSpeed * app.dt;
        if (app.down(GLFW_KEY_LEFT)) c.position.x -= moveSpeed * app.dt;
        if (app.down(GLFW_KEY_RIGHT)) c.position.x += moveSpeed * app.dt;
        if (app.down(GLFW_KEY_U)) c.angle += turnSpeed * app.dt;
        if (app.down(GLFW_KEY_J)) c.angle -= turnSpeed * app.dt;
        if (app.down(GLFW_KEY_EQUAL)) c.height -= zoomSpeed * app.dt;
        if (app.down(GLFW_KEY_MINUS)) c.height += zoomSpeed * app.dt;
        if (c.height < minHeight) c.height = minHeight;
        if (c.height > maxHeight) c.height = maxHeight;
        if (app.pressed(GLFW_KEY_C)) { c.position = { 0, 0 }; c.angle = 0; c.height = 6; }
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    return {
        {&mesh, {-3.0f,  1.5f}, 0.1f, {1.0f, 1.0f}},
        {&mesh, { 0.0f,  1.5f}, 0.0f, {1.2f, 1.2f}},
        {&mesh, { 3.0f,  1.5f}, -0.1f, {1.0f, 1.0f}},
        {&mesh, { 0.0f,  0.0f}, 0.0f, {1.0f, 1.0f}},
        {&mesh, {-3.0f, -1.5f}, 0.0f, {1.0f, 1.2f}},
        {&mesh, { 3.0f, -1.5f}, 0.0f, {1.2f, 1.0f}},
        {&mesh, {-7.0f,  0.0f}, 0.2f, {1.0f, 1.0f}},
        {&mesh, { 7.0f,  0.0f}, -0.2f, {1.0f, 1.0f}},
        {&mesh, { 0.0f,  5.0f}, 0.0f, {1.5f, 1.5f}},
        {&mesh, { 0.0f, -5.0f}, 0.0f, {1.5f, 1.5f}}, };
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.
    float aspect = float(width) / float(height);
    Mat3 v = viewMatrix(c);
    Mat3 p = cameraToClipSpace(c, aspect);
    GLint vLoc = glGetUniformLocation(program,"uView");
    GLint pLoc = glGetUniformLocation(program,"uCameraToClipSpace");
    glProgramUniformMatrix3fv(program, vLoc, 1, GL_FALSE, v.m.data());
    glProgramUniformMatrix3fv(program, pLoc, 1, GL_FALSE, p.m.data());
}

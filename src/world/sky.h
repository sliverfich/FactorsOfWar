#pragma once

#ifndef FOW_SKY_H
#define FOW_SKY_H
#include <array>
#include <string>
#include <GL/glew.h>
#include "../engine/util.h"
#include "../graphics/shader.h"
#include "../graphics/vao.h"
#include "../graphics/vbo.h"

typedef struct Sky {
    VAO vao;
    VBO vbo;
    GLuint cubemapTexture = 0;

    glm::vec3 color = glm::vec3(145.0f / 255.0f, 237.0f / 255.0f, 255.0f / 255.0f);
    glm::vec3 horizonColor = glm::vec3(145.0f / 255.0f, 237.0f / 255.0f, 255.0f / 255.0f);
    glm::vec3 zenithColor = glm::vec3(145.0f / 255.0f, 237.0f / 255.0f, 255.0f / 255.0f);

    bool useCubemap = false;
    bool useGradient = false;
    bool initialized = false;

    Sky();
    ~Sky();

    Sky(const Sky&) = delete;
    Sky& operator=(const Sky&) = delete;

    Sky(Sky&& other) noexcept;
    Sky& operator=(Sky&& other) noexcept;

    void init(const glm::vec3& rgbColor = glm::vec3(145.0f / 255.0f, 237.0f / 255.0f, 255.0f / 255.0f));
    void initFromRGB(unsigned char r, unsigned char g, unsigned char b);
    bool initFromCubemap(const std::array<std::string, 6>& facePaths);

    void setColor(const glm::vec3& rgbColor);
    void setColorRGB(unsigned char r, unsigned char g, unsigned char b);
    void setGradient(const glm::vec3& horizon, const glm::vec3& zenith);

    void render(Shader& skyboxShader, const glm::mat4& view, const glm::mat4& projection) const;
    void destroy();

private:
    void setupCubeMesh();
    void createSolidCubemap(unsigned char r, unsigned char g, unsigned char b);

} Sky;

#endif

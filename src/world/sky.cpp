#ifndef FOW_SKY_CPP
#define FOW_SKY_CPP
#include "sky.h"
#include <algorithm>
#include <iostream>
#include "stb_image.h"

namespace {
    constexpr float SKYBOX_VERTICES[] = {
        // -Z face
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        // -X face
        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
        // +X face
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        // +Z face
        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,
        // +Y face
        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,
        // -Y face
        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };

    unsigned char toByte(float c) {
        return static_cast<unsigned char>(std::clamp(c, 0.0f, 1.0f) * 255.0f + 0.5f);
    }
}

Sky::Sky() = default;

Sky::~Sky() {
    destroy();
}

Sky::Sky(Sky&& other) noexcept
    : vao(other.vao)
    , vbo(other.vbo)
    , cubemapTexture(other.cubemapTexture)
    , color(other.color)
    , horizonColor(other.horizonColor)
    , zenithColor(other.zenithColor)
    , useCubemap(other.useCubemap)
    , useGradient(other.useGradient)
    , initialized(other.initialized)
{
    other.vao.handle = 0;
    other.vbo.handle = 0;
    other.cubemapTexture = 0;
    other.initialized = false;
}

Sky& Sky::operator=(Sky&& other) noexcept {
    if (this != &other) {
        destroy();
        vao = other.vao;
        vbo = other.vbo;
        cubemapTexture = other.cubemapTexture;
        color = other.color;
        horizonColor = other.horizonColor;
        zenithColor = other.zenithColor;
        useCubemap = other.useCubemap;
        useGradient = other.useGradient;
        initialized = other.initialized;

        other.vao.handle = 0;
        other.vbo.handle = 0;
        other.cubemapTexture = 0;
        other.initialized = false;
    }
    return *this;
}

void Sky::setupCubeMesh() {
    if (vao.handle == 0) vao.gen();
    if (vbo.handle == 0) vbo.gen();

    vao.bind();
    vbo.bind(GL_ARRAY_BUFFER);
    glBufferData(GL_ARRAY_BUFFER, sizeof(SKYBOX_VERTICES), SKYBOX_VERTICES, GL_STATIC_DRAW);
    vao.attr(0, 3, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}

void Sky::createSolidCubemap(unsigned char r, unsigned char g, unsigned char b) {
    if (cubemapTexture == 0) {
        glGenTextures(1, &cubemapTexture);
    }

    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
    const unsigned char pixel[4] = { r, g, b, 255 };
    for (int i = 0; i < 6; ++i) {
        glTexImage2D(
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel
        );
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

void Sky::init(const glm::vec3& rgbColor) {
    setupCubeMesh();
    setColor(rgbColor);
    createSolidCubemap(toByte(rgbColor.r), toByte(rgbColor.g), toByte(rgbColor.b));
    useCubemap = true;
    useGradient = false;
    initialized = true;
}

void Sky::initFromRGB(unsigned char r, unsigned char g, unsigned char b) {
    setupCubeMesh();
    color = glm::vec3(r / 255.0f, g / 255.0f, b / 255.0f);
    horizonColor = color;
    zenithColor = color;
    createSolidCubemap(r, g, b);
    useCubemap = true;
    useGradient = false;
    initialized = true;
}

bool Sky::initFromCubemap(const std::array<std::string, 6>& facePaths) {
    setupCubeMesh();
    if (cubemapTexture == 0) {
        glGenTextures(1, &cubemapTexture);
    }

    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
    bool allLoaded = true;
    for (int i = 0; i < 6; ++i) {
        int width = 0, height = 0, channels = 0;
        unsigned char* data = stbi_load(facePaths[i].c_str(), &width, &height, &channels, 0);
        if (!data) {
            std::cerr << "Failed to load skybox cubemap face: " << facePaths[i] << std::endl;
            allLoaded = false;
            continue;
        }

        GLenum format = (channels == 4) ? GL_RGBA : (channels == 1 ? GL_RED : GL_RGB);
        glTexImage2D(
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
            0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data
        );
        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    if (!allLoaded) {
        createSolidCubemap(toByte(color.r), toByte(color.g), toByte(color.b));
    }

    useCubemap = true;
    useGradient = false;
    initialized = true;
    return allLoaded;
}

void Sky::setColor(const glm::vec3& rgbColor) {
    color = glm::clamp(rgbColor, 0.0f, 1.0f);
    horizonColor = color;
    zenithColor = color;
    if (initialized) {
        createSolidCubemap(toByte(color.r), toByte(color.g), toByte(color.b));
        useCubemap = true;
        useGradient = false;
    }
}

void Sky::setColorRGB(unsigned char r, unsigned char g, unsigned char b) {
    color = glm::vec3(r / 255.0f, g / 255.0f, b / 255.0f);
    horizonColor = color;
    zenithColor = color;
    if (initialized) {
        createSolidCubemap(r, g, b);
        useCubemap = true;
        useGradient = false;
    }
}

void Sky::setGradient(const glm::vec3& horizon, const glm::vec3& zenith) {
    horizonColor = glm::clamp(horizon, 0.0f, 1.0f);
    zenithColor = glm::clamp(zenith, 0.0f, 1.0f);
    useCubemap = false;
    useGradient = true;
}

void Sky::render(Shader& skyboxShader, const glm::mat4& view, const glm::mat4& projection) const {
    if (!initialized) return;

    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    skyboxShader.use();
    glm::mat4 viewNoTranslation = glm::mat4(glm::mat3(view));
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.program, "view"), 1, GL_FALSE, glm::value_ptr(viewNoTranslation));
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1i(glGetUniformLocation(skyboxShader.program, "useCubemap"), useCubemap ? 1 : 0);
    glUniform1i(glGetUniformLocation(skyboxShader.program, "useGradient"), useGradient ? 1 : 0);
    glUniform3fv(glGetUniformLocation(skyboxShader.program, "skyColor"), 1, glm::value_ptr(color));
    glUniform3fv(glGetUniformLocation(skyboxShader.program, "horizonColor"), 1, glm::value_ptr(horizonColor));
    glUniform3fv(glGetUniformLocation(skyboxShader.program, "zenithColor"), 1, glm::value_ptr(zenithColor));
    glUniform1i(glGetUniformLocation(skyboxShader.program, "skybox"), 0);

    glBindVertexArray(vao.handle);
    if (useCubemap && cubemapTexture != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
    }

    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
}

void Sky::destroy() {
    if (cubemapTexture != 0) {
        glDeleteTextures(1, &cubemapTexture);
        cubemapTexture = 0;
    }
    if (vbo.handle != 0) {
        glDeleteBuffers(1, &vbo.handle);
        vbo.handle = 0;
    }
    if (vao.handle != 0) {
        glDeleteVertexArrays(1, &vao.handle);
        vao.handle = 0;
    }
    initialized = false;
}

#endif

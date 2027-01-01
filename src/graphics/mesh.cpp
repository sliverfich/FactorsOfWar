#pragma once

#ifndef FOW_MESH_CPP
#define FOW_MESH_CPP
#include "mesh.h"
#include "../engine/util.h"
#include <cmath>

namespace {
constexpr float FOW_PI = 3.14159265358979323846f;

void pushFlatTriangle(
    std::vector<Vertex>& verts,
    std::vector<uint32_t>& inds,
    const glm::vec3& a,
    const glm::vec3& b,
    const glm::vec3& c,
    const glm::vec4& color,
    const glm::vec2& uvA = glm::vec2(0.0f, 0.0f),
    const glm::vec2& uvB = glm::vec2(1.0f, 0.0f),
    const glm::vec2& uvC = glm::vec2(0.5f, 1.0f))
{
    glm::vec3 normal = glm::cross(b - a, c - a);
    if (glm::length(normal) > 0.00001f) {
        normal = glm::normalize(normal);
    }
    else {
        normal = glm::vec3(0.0f, 1.0f, 0.0f);
    }

    uint32_t base = static_cast<uint32_t>(verts.size());
    Vertex va(a, color, normal); va.uv = uvA;
    Vertex vb(b, color, normal); vb.uv = uvB;
    Vertex vc(c, color, normal); vc.uv = uvC;
    verts.push_back(va);
    verts.push_back(vb);
    verts.push_back(vc);
    inds.push_back(base);
    inds.push_back(base + 1);
    inds.push_back(base + 2);
}

void buildPyramid(std::vector<Vertex>& verts, std::vector<uint32_t>& inds, const glm::vec4& color) {
    glm::vec3 apex(0.0f, 1.0f, 0.0f);
    glm::vec3 fl(-1.0f, -1.0f,  1.0f);
    glm::vec3 fr( 1.0f, -1.0f,  1.0f);
    glm::vec3 br( 1.0f, -1.0f, -1.0f);
    glm::vec3 bl(-1.0f, -1.0f, -1.0f);

    // 4 outward CCW sides
    pushFlatTriangle(verts, inds, fl, fr, apex, color);
    pushFlatTriangle(verts, inds, fr, br, apex, color);
    pushFlatTriangle(verts, inds, br, bl, apex, color);
    pushFlatTriangle(verts, inds, bl, fl, apex, color);

    // Base facing -Y
    pushFlatTriangle(verts, inds, bl, br, fr, color, {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f});
    pushFlatTriangle(verts, inds, bl, fr, fl, color, {0.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f});
}

void buildCylinder(std::vector<Vertex>& verts, std::vector<uint32_t>& inds, const glm::vec4& color, int segments = 12) {
    glm::vec3 topCenter(0.0f, 1.0f, 0.0f);
    glm::vec3 botCenter(0.0f, -1.0f, 0.0f);

    for (int i = 0; i < segments; ++i) {
        float t0 = static_cast<float>(i) / static_cast<float>(segments);
        float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
        float a0 = t0 * 2.0f * FOW_PI;
        float a1 = t1 * 2.0f * FOW_PI;

        float x0 = std::cos(a0), z0 = std::sin(a0);
        float x1 = std::cos(a1), z1 = std::sin(a1);

        glm::vec3 b0(x0, -1.0f, z0);
        glm::vec3 b1(x1, -1.0f, z1);
        glm::vec3 u0(x0,  1.0f, z0);
        glm::vec3 u1(x1,  1.0f, z1);

        // Outward CCW side quad
        pushFlatTriangle(verts, inds, b0, u1, b1, color, {t0, 0.0f}, {t1, 1.0f}, {t1, 0.0f});
        pushFlatTriangle(verts, inds, b0, u0, u1, color, {t0, 0.0f}, {t0, 1.0f}, {t1, 1.0f});

        // Top cap (+Y) and bottom cap (-Y)
        pushFlatTriangle(verts, inds, topCenter, u1, u0, color);
        pushFlatTriangle(verts, inds, botCenter, b0, b1, color);
    }
}

void buildCone(std::vector<Vertex>& verts, std::vector<uint32_t>& inds, const glm::vec4& color, int segments = 12) {
    glm::vec3 apex(0.0f, 1.0f, 0.0f);
    glm::vec3 botCenter(0.0f, -1.0f, 0.0f);

    for (int i = 0; i < segments; ++i) {
        float t0 = static_cast<float>(i) / static_cast<float>(segments);
        float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
        float a0 = t0 * 2.0f * FOW_PI;
        float a1 = t1 * 2.0f * FOW_PI;

        glm::vec3 b0(std::cos(a0), -1.0f, std::sin(a0));
        glm::vec3 b1(std::cos(a1), -1.0f, std::sin(a1));

        // Outward CCW side and -Y base
        pushFlatTriangle(verts, inds, b0, apex, b1, color, {t0, 0.0f}, {(t0 + t1) * 0.5f, 1.0f}, {t1, 0.0f});
        pushFlatTriangle(verts, inds, botCenter, b0, b1, color);
    }
}

void buildSphere(std::vector<Vertex>& verts, std::vector<uint32_t>& inds, const glm::vec4& color, int slices = 12, int stacks = 8) {
    for (int stack = 0; stack <= stacks; ++stack) {
        float v = static_cast<float>(stack) / static_cast<float>(stacks);
        float phi = v * FOW_PI;
        float y = std::cos(phi);
        float r = std::sin(phi);

        for (int slice = 0; slice <= slices; ++slice) {
            float u = static_cast<float>(slice) / static_cast<float>(slices);
            float theta = u * 2.0f * FOW_PI;
            glm::vec3 p(r * std::cos(theta), y, r * std::sin(theta));
            glm::vec3 n = glm::length(p) > 0.00001f ? glm::normalize(p) : glm::vec3(0.0f, 1.0f, 0.0f);
            Vertex vert(p, color, n);
            vert.uv = glm::vec2(u, v);
            verts.push_back(vert);
        }
    }

    int stride = slices + 1;
    for (int stack = 0; stack < stacks; ++stack) {
        for (int slice = 0; slice < slices; ++slice) {
            uint32_t p00 = static_cast<uint32_t>(stack * stride + slice);
            uint32_t p01 = p00 + 1;
            uint32_t p10 = p00 + static_cast<uint32_t>(stride);
            uint32_t p11 = p10 + 1;

            if (stack > 0) {
                inds.push_back(p00);
                inds.push_back(p01);
                inds.push_back(p11);
            }
            if (stack < stacks - 1) {
                inds.push_back(p00);
                inds.push_back(p11);
                inds.push_back(p10);
            }
        }
    }
}
}

Mesh::Mesh() {
    // Lazy GPU handle allocation happens in gen(), Mesh(MeshType, color), or upload()
}

Mesh::Mesh(MeshType shape, glm::vec4 color) {
    gen();
    this->shape = static_cast<short>(shape);
    bind();
    switch (shape) {
    case MeshType::PLANE:
        this->vertices = load2Dvertices(Shape::PLANE_VERTICES, color);
        this->indices = Shape::PLANE_INDICES;
        break;
    case MeshType::CUBE:
        this->vertices = load3Dvertices(Shape::CUBE_VERTICES, color);
        this->indices = Shape::CUBE_INDICES;
        break;
    case MeshType::PYRAMID:
        buildPyramid(this->vertices, this->indices, color);
        break;
    case MeshType::CYLINDER:
        buildCylinder(this->vertices, this->indices, color);
        break;
    case MeshType::CONE:
        buildCone(this->vertices, this->indices, color);
        break;
    case MeshType::SPHERE:
        buildSphere(this->vertices, this->indices, color);
        break;
    }
    buffer();
    attrib();
}

void Mesh::gen() {
    vao.gen();
    vbo.gen();
    ebo.gen();
}

void Mesh::destroy() {
    if (ebo.handle != 0) {
        glDeleteBuffers(1, &ebo.handle);
        ebo.handle = 0;
    }
    if (vbo.handle != 0) {
        glDeleteBuffers(1, &vbo.handle);
        vbo.handle = 0;
    }
    if (vao.handle != 0) {
        glDeleteVertexArrays(1, &vao.handle);
        vao.handle = 0;
    }
}

void Mesh::upload(std::vector<Vertex> verts, std::vector<uint32_t> inds) {
    if (vao.handle == 0) gen();
    this->vertices = std::move(verts);
    this->indices = std::move(inds);
    bind();
    buffer();
    attrib();
}

void Mesh::bind(GLenum target1, GLenum target2) {
    vao.bind();
    vbo.bind(target1);
    ebo.bind(target2);
}

void Mesh::color(glm::vec4 color) {
    for (Vertex &i : vertices) {
        i.color = color;
    }
}

std::vector<Vertex> Mesh::load2Dvertices(std::vector<glm::vec3> positions, glm::vec4 color) {
    std::vector<Vertex> allVertices;
    for (size_t i = 0; i < positions.size(); ++i) {
        Vertex v(positions[i], color, glm::vec3(0.0f, 1.0f, 0.0f));
        v.uv = glm::vec2(
            (i == 1 || i == 2) ? 1.0f : 0.0f,
            (i == 2 || i == 3) ? 1.0f : 0.0f
        );
        allVertices.push_back(v);
    }
    return allVertices;
}

std::vector<Vertex> Mesh::load3Dvertices(std::vector<glm::vec3> positions, glm::vec4 color) {
    std::vector<Vertex> allVertices;
    for (glm::vec3 position: positions) {
        //push 3 new vertex per position with normal as x then y then z
        allVertices.push_back(Vertex(position, color, glm::vec3(position[0], 0, 0)));
        allVertices.push_back(Vertex(position, color, glm::vec3(0, position[1], 0)));
        allVertices.push_back(Vertex(position, color, glm::vec3(0, 0, position[2])));
    }
    return allVertices;
}

void Mesh::uv(glm::vec2 uv) {
    for (Vertex &i : vertices) {
        i.uv = uv;
    }
}

void Mesh::buffer() {
    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW);

    ebo.bind(GL_ELEMENT_ARRAY_BUFFER);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(uint32_t),
        indices.data(),
        GL_STATIC_DRAW);
}

void Mesh::attrib() {
    // position (vec3)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);

    // color (vec4)
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(1);

    // normal (vec3)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);

    // uv (vec2)
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glEnableVertexAttribArray(3);
}

void Mesh::draw(GLenum mode) {
    glBindVertexArray(vao.handle);

    if (indices.size() > 0) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo.handle);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, 0);
    } else
        glDrawArrays(mode, 0, static_cast<GLsizei>(vertices.size()));
}
#endif
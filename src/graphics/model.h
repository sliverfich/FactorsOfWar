#pragma once

#ifndef FOW_MODEL_H
#define FOW_MODEL_H
#include <vector>
#include "../engine/util.h"
#include "mesh.h"
#include "material.h"
#include "node.h"

// CPU Side
typedef struct Model {
	std::vector<Mesh> meshes;
	std::vector<Node> nodes;
	std::vector<glm::vec3> skeleton; // fix type

	glm::mat4 translation = glm::mat4(1.0f);
	glm::mat4 rotation = glm::mat4(1.0f);
	glm::mat4 scale = glm::mat4(1.0f);
	glm::mat4 reflection = glm::mat4(1.0f);

	Model();

	void init(MeshType type = MeshType::CUBE, glm::vec4 color = Color::Red);
	void createNode(size_t meshIndex = 0);
	void render();
	glm::mat4 getModelMatrix() const;

	static Model createCube(const glm::vec4& color = Color::Red);
	static Model createPlane(const glm::vec4& color = Color::Green);
	static Model createPyramid(const glm::vec4& color = Color::Gray);
	static Model createCylinder(const glm::vec4& color = Color::Orange);
	static Model createCone(const glm::vec4& color = Color::Green);
	static Model createSphere(const glm::vec4& color = Color::Yellow);

} Model;

#endif
#pragma once

#ifndef FOW_MODEL_CPP
#define FOW_MODEL_CPP
#include "model.h"

Model::Model() {

}

void Model::init(MeshType type, glm::vec4 color) {
	meshes.clear();
	nodes.clear();
	Mesh mesh(type, color);
	meshes.push_back(std::move(mesh));
	createNode(0);
}

void Model::createNode(size_t meshIndex) {
	Node newNode;
	newNode.setMeshIndex(meshIndex);
	nodes.push_back(newNode);
}

void Model::render() {
	for (const Node& node : nodes) {
		if (node.useMeshIndex && node.meshIndex < meshes.size()) {
			meshes[node.meshIndex].draw();
		}
		else if (node.mesh) {
			node.mesh->draw();
		}
	}
}

glm::mat4 Model::getModelMatrix() const {
	return translation * rotation * scale * reflection;
}

Model Model::createCube(const glm::vec4& color) {
	Model model;
	model.init(MeshType::CUBE, color);
	return model;
}

Model Model::createPlane(const glm::vec4& color) {
	Model model;
	model.init(MeshType::PLANE, color);
	return model;
}

#endif
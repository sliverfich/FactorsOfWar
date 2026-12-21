#pragma once

#ifndef FOW_NODE_CPP
#define FOW_NODE_CPP
#include "node.h"

Node::Node() {

}

void Node::init() {
	
}

void Node::setMesh(Mesh* meshPtr) {
	mesh = meshPtr;
	useMeshIndex = false;
}

void Node::setMeshIndex(size_t index) {
	meshIndex = index;
	useMeshIndex = true;
}

#endif
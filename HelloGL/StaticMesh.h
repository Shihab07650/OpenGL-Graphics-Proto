#pragma once

#include "SceneObject.h"

class StaticMesh : public SceneObject
{
private:
	static Vertex* indexedVertices;
	static Vector3* indexedNormals;
	static GLushort* indices;

	static int numVertices, numColours, numIndices;

	Vector3 position;

public:
	StaticMesh(Mesh* mesh, float x = 0, float y = 0, float z = 0);
	~StaticMesh();

	void Draw();
};


#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "GL/freeglut.h"
#include "Structures.h"
#include "SceneObject.h"

class Cube : public SceneObject
{
private:
	static Vertex* indexedVertices;
	static Vector3* normals;
	static GLushort* indices;

	static int numVertices, numColours, numIndices;

	Vector3 position;

	GLfloat movement = 3.0f;
	GLfloat rotation = 0.0f;

public:
	Cube(Mesh* mesh, Texture2D* texture, float x = 0, float y = 0, float z = 0);
	~Cube();

	void Draw();
	void Update();
};


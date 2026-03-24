#pragma once
#include <windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include "GL\freeglut.h"
#include "Structures.h"
#include "Texture2D.h"
#include "Cube.h"
#include "MeshLoader.h"
#include "SceneObject.h"
#include "StaticMesh.h"

class OpenGLRenderer
{
public:

	Vector4* lightPosition;
	Lighting* lightData;

	OpenGLRenderer(int argc, char* argv[]);

	~OpenGLRenderer();

	void Display();
	void Update();
	void Keyboard(unsigned char key, int x, int y);
	void Keyboard(int key, int x, int y);

	void DrawString(const char* text, Vector3* position, Colour* colour);

	void InitObjects();
	void InitGL(int argc, char* argv[]);

private:

	Camera* _camera;
	float camDistance = 1.0f;

	GLfloat _positionX = 0;
	GLfloat _positionY = 0;
	GLfloat _positionZ = 0;

	SceneObject* objects[60];
};




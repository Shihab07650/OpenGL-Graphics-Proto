#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <fstream>
#include <iostream>
#include "GL/freeglut.h"
#include "Structures.h"

namespace MeshLoader
{
	Mesh* Load(char* path);
	Mesh* LoadTex(char* path);
};


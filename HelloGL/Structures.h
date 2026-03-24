#pragma once

#include "Texture2D.h"

struct Vector3
{
	GLfloat x, y, z;
};

struct Vector4
{
	float x, y, z, w;
};

struct Lighting
{
	Vector4 ambient, diffuse, specular;
};

struct Material
{
	Vector4 ambient, diffuse, specular;
	float shininess;
};

struct Camera
{
	Vector3 eye, center, up;
};

struct Vertex
{
	GLfloat x, y, z;
};

struct Colour
{
	GLfloat r, g, b;
};

struct TexCoord
{
	float u, v;
};

struct Mesh
{
	Vertex* Vertices;
	Vector3* Normals;
	GLushort* Indices;
	TexCoord* TexCoords;
	int VertexCount, NormalCount, IndexCount, TexCoordsCount;

	Material* material = nullptr;
};
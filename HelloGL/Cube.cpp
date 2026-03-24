#include "Cube.h"

Vertex* Cube::indexedVertices = nullptr;
Vector3* Cube::normals = nullptr;
GLushort* Cube::indices = nullptr;

int Cube::numVertices = 0;
int Cube::numColours = 0;
int Cube::numIndices = 0;



Cube::Cube(Mesh* mesh, Texture2D* texture, float x, float y, float z) : SceneObject(mesh, texture)
{
	indexedVertices = mesh->Vertices;
	normals = mesh->Normals;
	indices = mesh->Indices;

	numVertices = mesh->VertexCount;
	numColours = mesh->NormalCount;
	numIndices = mesh->IndexCount;

	position.x = x;
	position.y = y;
	position.z = z;
}

void Cube::Update()
{
	rotation += 0.5f;

	position.z -= movement;

	if (position.z <= -150)
	{
		position.z = 50;
	}
}

void Cube::Draw()
{
	if (indexedVertices != nullptr && normals != nullptr && indices != nullptr)
	{
		glBindTexture(GL_TEXTURE_2D, texture->GetID());
		glEnableClientState(GL_TEXTURE_COORD_ARRAY);

		glEnableClientState(GL_VERTEX_ARRAY);
		glEnableClientState(GL_NORMAL_ARRAY);
		glVertexPointer(3, GL_FLOAT, 0, indexedVertices);
		glNormalPointer(GL_FLOAT, 0, normals);

		glTexCoordPointer(2, GL_FLOAT, 0, mesh->TexCoords);

		glMaterialfv(GL_FRONT, GL_AMBIENT, &(Cube::mesh->material->ambient.x));
		glMaterialfv(GL_FRONT, GL_DIFFUSE, &(Cube::mesh->material->diffuse.x));
		glMaterialfv(GL_FRONT, GL_AMBIENT, &(Cube::mesh->material->ambient.x));

		glMaterialf(GL_FRONT, GL_SHININESS, Cube::mesh->material->shininess);

		glPushMatrix();

		glTranslatef(position.x, position.y, position.z);
		glRotatef(rotation, 1.0f, 0.8f, 0.1f);
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, indices);

		glPopMatrix();

		glDisableClientState(GL_NORMAL_ARRAY);
		glDisableClientState(GL_VERTEX_ARRAY);

		glDisableClientState(GL_TEXTURE_COORD_ARRAY);
	}
	
}

Cube::~Cube() 
{

}
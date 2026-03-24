#include "StaticMesh.h"

Vertex* StaticMesh::indexedVertices = nullptr;
Vector3* StaticMesh::indexedNormals = nullptr;
GLushort* StaticMesh::indices = nullptr;

int StaticMesh::numVertices = 0;
int StaticMesh::numColours = 0;
int StaticMesh::numIndices = 0;

StaticMesh::StaticMesh(Mesh* mesh, float x, float y, float z) : SceneObject(mesh, nullptr)
{
	indexedVertices = mesh->Vertices;
	indexedNormals = mesh->Normals;
	indices = mesh->Indices;

	numVertices = mesh->VertexCount;
	numColours = mesh->NormalCount;
	numIndices = mesh->IndexCount;

	position.x = x;
	position.y = y;
	position.z = z;
}

void StaticMesh::Draw()
{
	if (indexedVertices != nullptr && indexedNormals != nullptr && indices != nullptr)
	{
		glEnableClientState(GL_VERTEX_ARRAY);
		glEnableClientState(GL_COLOR_ARRAY);
		glVertexPointer(3, GL_FLOAT, 0, indexedVertices);
		glColorPointer(3, GL_FLOAT, 0, indexedNormals);

		glPushMatrix();

		glTranslatef(position.x, position.y, position.z);
		glDrawElements(GL_TRIANGLES, mesh->IndexCount, GL_UNSIGNED_SHORT, indices);

		glPopMatrix();

		glDisableClientState(GL_COLOR_ARRAY);
		glDisableClientState(GL_VERTEX_ARRAY);
	}
}

StaticMesh::~StaticMesh()
{

}

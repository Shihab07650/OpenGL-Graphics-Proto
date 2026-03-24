#include "SceneObject.h"

SceneObject::SceneObject(Mesh* mesh, Texture2D* texture)
{
	SceneObject::mesh = mesh;
	SceneObject::texture = texture;

	SceneObject::mesh->material = new Material();
	SceneObject::mesh->material->ambient.x = 1;
	SceneObject::mesh->material->ambient.y = 1;
	SceneObject::mesh->material->ambient.z = 1;
	SceneObject::mesh->material->ambient.w = 1;

	SceneObject::mesh->material->diffuse.x = 1;
	SceneObject::mesh->material->diffuse.y = 1;
	SceneObject::mesh->material->diffuse.z = 1;
	SceneObject::mesh->material->diffuse.w = 1;

	SceneObject::mesh->material->specular.x = 1;
	SceneObject::mesh->material->specular.y = 1;
	SceneObject::mesh->material->specular.z = 1;
	SceneObject::mesh->material->specular.w = 1;

	SceneObject::mesh->material->shininess = 100;
}

void SceneObject::Update()
{

}

void SceneObject::Draw()
{

}

SceneObject::~SceneObject()
{

}
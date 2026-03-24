
#include "HelloGL.h"
#include "GLUTCallBacks.h"
#include <vector>

OpenGLRenderer::OpenGLRenderer(int argc, char* argv[])
{
	glutInit(&argc, argv);
	InitGL(argc, argv);

	InitObjects();

	glutMainLoop();
}

void OpenGLRenderer::InitGL(int argc, char* argv[])
{
	GLUTCallBacks::Init(this);

	glutInitDisplayMode(GLUT_DOUBLE);

	glutInitWindowSize(1080, 1080);
	glutCreateWindow("Single OpenGL Program");

	glutDisplayFunc(GLUTCallBacks::Display);
	glutTimerFunc(16, GLUTCallBacks::Timer, 16);

	glutKeyboardFunc(GLUTCallBacks::Keyboard);
	glutSpecialFunc(GLUTCallBacks::Keyboard_Special);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, 1080, 1080);
	gluPerspective(45, 1, 1, 1000);

	glMatrixMode(GL_MODELVIEW);

	glEnable(GL_DEPTH_TEST);
	
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);


	glEnable(GL_TEXTURE_2D);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
}

void OpenGLRenderer::InitObjects()
{
	Mesh* cubeMesh = MeshLoader::LoadTex((char*)"cube.txt");
	Mesh* pyramidMesh = MeshLoader::Load((char*)"pyramid.txt");

	Texture2D* texture = new Texture2D();
	if (texture->Load((char*)"penguins.raw", 512, 512))
	{
		glBindTexture(GL_TEXTURE_2D, texture->GetID());
	}

	for (int i = 0; i < 50; i++)
	{
		objects[i] = new Cube(cubeMesh, texture, ((rand() % 400) / 10.0f) - 20.0f, ((rand() % 400) / 10.0f) - 10.0f, -(rand() % 3000) / 10.0f);
	}
	for (int i = 50; i < 60; i++)
	{
		objects[i] = new StaticMesh(pyramidMesh, ((rand() % 400) / 10.0f) - 20.0f, ((rand() % 400) / 10.0f) - 10.0f, -(rand() % 3000) / 10.0f);

	}

	_camera = new Camera();
	_camera->eye.x = 0.0f; _camera->eye.y = 0.0f; _camera->eye.z = -150.0f;
	_camera->center.x = 0.0f; _camera->center.y = 0.0f; _camera->center.z = 0.0f;
	_camera->up.x = 0.0f; _camera->up.y = 1.0f; _camera->up.z = 0.0f;

	lightPosition = new Vector4();
	lightPosition->x = 0;
	lightPosition->y = 0;
	lightPosition->z = 1;
	lightPosition->w = 0;

	lightData = new Lighting();
	lightData->ambient.x = 0.2;
	lightData->ambient.y = 0.1;
	lightData->ambient.z = 0.1;
	lightData->ambient.w = 1.0;

	lightData->diffuse.x = 0.8;
	lightData->diffuse.y = 0.8;
	lightData->diffuse.z = 0.8;
	lightData->diffuse.w = 1.0;

	lightData->specular.x = 0.2;
	lightData->specular.y = 0.2;
	lightData->specular.z = 0.2;
	lightData->specular.w = 1.0;
}

void OpenGLRenderer::Display()
{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glClearColor(0.1, 0.4, 0.4, 0);

		for (int i = 0; i < 60; i++)
		{
			objects[i]->Draw();
		}

		Vector3 v = { -1.4f, 0.7f, -1.0f };
		Colour c = { 1, 1, 0 };

		DrawString("Test", &v, &c);

		glFlush();
		glutSwapBuffers();
}

void OpenGLRenderer::DrawString(const char* text, Vector3* position, Colour* colour)
{
	glPushMatrix();

	glTranslatef(position->x, position->y, position->z);
	glColor3fv(&colour->r);
	glRasterPos2f(0, 0);
	glutBitmapString(GLUT_BITMAP_HELVETICA_18, (unsigned char*)text);

	glPopMatrix();
}

void OpenGLRenderer::Update()
{
	glLoadIdentity();
	glLightfv(GL_LIGHT0, GL_AMBIENT, &(lightData->ambient.x));
	glLightfv(GL_LIGHT0, GL_DIFFUSE, &(lightData->diffuse.x));
	glLightfv(GL_LIGHT0, GL_SPECULAR, &(lightData->specular.x));

	glLightfv(GL_LIGHT0, GL_POSITION, &(lightPosition->x));

	gluLookAt(_camera->eye.x, _camera->eye.y, _camera->eye.z,
		_camera->center.x, _camera->center.y, _camera->center.z,
		_camera->up.x, _camera->up.y, _camera->up.z);


	for (int i = 0; i < 60; i++)
	{
		objects[i]->Update();
	}

	glutPostRedisplay();
}

void OpenGLRenderer::Keyboard(unsigned char key, int x, int y)
{
	// camDistance = Vector3::Distance(_camera->eye, _camera->center);

	if (key == 'w')
	{
		_camera->eye.y += camDistance * 0.2f;
		if (_camera->eye.y > camDistance)
		{
			_camera->eye.y = camDistance;
		}

		if (_camera->eye.z > _camera->center.z)
		{
			_camera->eye.z = cos(asin(_camera->eye.y / camDistance)) * camDistance;
		}
		else
		{
			_camera->eye.z = -(cos(asin(_camera->eye.y / camDistance)) * camDistance);
		}
	}
	if (key == 's')
	{
		if (_camera->eye.z - _camera->center.z != 0 && _camera->eye.y > -camDistance)
		{
			_camera->eye.y -= camDistance * 0.2f;
			if (_camera->eye.y < -camDistance)
			{
				_camera->eye.y = -camDistance;
			}

			if (_camera->eye.z - _camera->center.z > 0)
			{
				_camera->eye.z = cos(asin(_camera->eye.y / camDistance)) * camDistance;
			}
			else
			{
				_camera->eye.z = -(cos(asin(_camera->eye.y / camDistance)) * camDistance);
			}
		}
	}
	if (key == 'd') 
	{
		if ((_camera->eye.z > _camera->center.z && _camera->eye.x < camDistance) || (_camera->eye.z <= _camera->center.z && _camera->eye.x == -camDistance))
		{
			_camera->eye.x += camDistance * 0.2f;
		}
		else
		{
			_camera->eye.x -= camDistance * 0.2f;
		}

		if (_camera->eye.x > camDistance)
		{
			_camera->eye.x = camDistance;
		}
		else if (_camera->eye.x < -camDistance)
		{
			_camera->eye.x = -camDistance;
		}

		if (_camera->eye.x < camDistance && _camera->eye.z > _camera->center.z)
		{
			_camera->eye.z = sin(acos(_camera->eye.x / camDistance)) * camDistance;
		}
		else
		{
			_camera->eye.z = -(sin(acos(_camera->eye.x / camDistance)) * camDistance);
		}

	}
	if (key == 'a')
	{
		_camera->eye.x -= 0.2f;
	}
	if (key == 'e')
	{
		_camera->eye.z += 0.2f;
	}
	if (key == 'q')
	{
		_camera->eye.z -= 0.2f;
	}
}

void OpenGLRenderer::Keyboard(int key, int x, int y)
{
	if (key == GLUT_KEY_UP)
	{
		_camera->eye.y = camDistance;
		_camera->eye.z = _camera->center.z;
	}
	else if (key == GLUT_KEY_DOWN)
	{
		_camera->eye.y = 0;
		_camera->center.z = camDistance;
	}
	if (key == GLUT_KEY_RIGHT)
	{
		_camera->eye.x += 0.2f;
	}
	else if (key == GLUT_KEY_LEFT)
	{
		_camera->eye.x -= 0.2f;
	}
}

OpenGLRenderer::~OpenGLRenderer()
{
	delete _camera;
	_camera = nullptr;
}
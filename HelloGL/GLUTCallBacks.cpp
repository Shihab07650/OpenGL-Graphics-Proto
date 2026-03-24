#include "GLUTCallBacks.h"
#include "HelloGL.h"

namespace GLUTCallBacks
{
	namespace
	{
		OpenGLRenderer* helloGL = nullptr;
	}

	void Init(OpenGLRenderer* gl)
	{
		helloGL = gl;
	}

	void Display()
	{
		helloGL->Display();
	}

	void Timer(int preferredRefresh)
	{
		if (helloGL != nullptr)
		{
			int updateTime = glutGet(GLUT_ELAPSED_TIME);
			helloGL->Update();
			updateTime = glutGet(GLUT_ELAPSED_TIME) - updateTime;
			glutTimerFunc(preferredRefresh - updateTime, GLUTCallBacks::Timer, preferredRefresh);
		}
	}

	void Keyboard(unsigned char key, int x, int y)
	{
		if (helloGL != nullptr)
		{
			helloGL->Keyboard(key, x, y);
		}
	}

	void Keyboard_Special(int key, int x, int y)
	{
		if (helloGL != nullptr)
		{
			helloGL->Keyboard(key, x, y);
		}
	}
}
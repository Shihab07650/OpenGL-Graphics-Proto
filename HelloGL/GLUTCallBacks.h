#pragma once
class OpenGLRenderer;

namespace GLUTCallBacks
{
	void Init(OpenGLRenderer* gl);
	void Display();
	void Timer(int preferredRefresh);
	void Keyboard(unsigned char key, int x, int y);
	void Keyboard_Special(int key, int x, int y);
}
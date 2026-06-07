#pragma once

class GraphicsHelper
{
public:
	void Initialize();
	void Finalize();

	void SwapBuffers();
	void Resize(int width, int height);
};
#include "main.h"

#include <cstdio>
#include <cstring>

namespace
{
	FILE* OpenTextureFile(const char* fileName)
	{
		FILE* file = nullptr;
		fopen_s(&file, fileName, "rb");
		if (file != nullptr)
		{
			return file;
		}

		if (std::strncmp(fileName, "rom:/", 5) == 0)
		{
			char localPath[260];
			snprintf(localPath, sizeof(localPath), "rom/%s", fileName + 5);
			fopen_s(&file, localPath, "rb");
		}
		return file;
	}
}

unsigned int LoadTexture(const char* fileName)
{
	FILE* file = OpenTextureFile(fileName);
	if (file == nullptr)
	{
		ASSERT(false, "OpenFile: %s", fileName);
		return 0;
	}

	unsigned int texture;
	unsigned char header[18];
	unsigned char* image;
	unsigned int width, height;
	unsigned char depth;
	unsigned int bpp;
	unsigned int format;

	fread(header, 1, sizeof(header), file);

	width = header[13] * 256 + header[12];
	height = header[15] * 256 + header[14];
	depth = header[16];

	if (depth == 32)
	{
		bpp = 4;
		format = GL_RGBA;
	}
	else if (depth == 24)
	{
		bpp = 3;
		format = GL_RGB;
	}
	else
	{
		fclose(file);
		ASSERT(false, "LoadTexture: %s", fileName);
		return 0;
	}

	image = new unsigned char[width * height * bpp];
	fread(image, 1, width * height * bpp, file);
	fclose(file);

	// TGA stores pixels as BGR/BGRA, so swap red and blue before uploading.
	for (unsigned int y = 0; y < height; y++)
	{
		for (unsigned int x = 0; x < width; x++)
		{
			unsigned char c = image[(y * width + x) * bpp + 0];
			image[(y * width + x) * bpp + 0] = image[(y * width + x) * bpp + 2];
			image[(y * width + x) * bpp + 2] = c;
		}
	}

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, image);

	glBindTexture(GL_TEXTURE_2D, 0);
	delete[] image;

	return texture;
}

void UnloadTexture(unsigned int texture)
{
	glDeleteTextures(1, &texture);
}

void SetTexture(unsigned int texture)
{
	if (texture == 0)
	{
		glUniform1i(glGetUniformLocation(GetShaderProgramId(), "uTextureEnable"), 0);
	}
	else
	{
		glUniform1i(glGetUniformLocation(GetShaderProgramId(), "uTextureEnable"), 1);
		glBindTexture(GL_TEXTURE_2D, texture);
	}
}
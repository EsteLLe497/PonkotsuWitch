#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <gl/GL.h>

#include <cassert>
#include <cmath>
#include <cstdio>
#include "GraphicsHelper.h"

#define UNUSED(value) (void)(value)
#define LOG(...) std::printf(__VA_ARGS__)
#define ASSERT(condition, ...) assert(condition)
#define ASSERT_EQUAL(left, right) assert((left) == (right))
#define ABORT_UNLESS(condition, ...) assert(condition)
#define ABORT_UNLESS_RESULT_SUCCESS(result) assert(result)

constexpr float PI = 3.14159265358979323846f;
#ifndef M_PI
#define M_PI PI
#endif

struct Float2
{
	float x;
	float y;
};

struct Float3
{
	float x;
	float y;
	float z;
};

struct Float4
{
	float x;
	float y;
	float z;
	float w;
};

struct Float4x4
{
	float m[4][4];
};

inline Float2 MakeFloat2(float x, float y)
{
	return { x, y };
}

inline Float3 MakeFloat3(float x, float y, float z)
{
	return { x, y, z };
}

inline Float4 MakeFloat4(float x, float y, float z, float w)
{
	return { x, y, z, w };
}

struct Matrix4x4f
{
	float m[4][4];

	static Matrix4x4f OrthographicRightHanded(float width, float height, float nearZ, float farZ)
	{
		Matrix4x4f matrix = {};
		matrix.m[0][0] = 2.0f / width;
		matrix.m[1][1] = 2.0f / height;
		matrix.m[2][2] = 1.0f / (nearZ - farZ);
		matrix.m[3][2] = nearZ / (nearZ - farZ);
		matrix.m[3][3] = 1.0f;
		return matrix;
	}
};

inline void MatrixStore(Float4x4* dst, const Matrix4x4f& src)
{
	for (int row = 0; row < 4; row++)
	{
		for (int col = 0; col < 4; col++)
		{
			dst->m[row][col] = src.m[row][col];
		}
	}
}

#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_ARRAY_BUFFER 0x8892
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_DEBUG_TYPE_ERROR 0x824C
#define GL_SHADING_LANGUAGE_VERSION 0x8B8C
#endif

using GLchar = char;
using GLsizeiptr = ptrdiff_t;
using GLintptr = ptrdiff_t;
using GLDEBUGPROC = void (APIENTRY*)(GLenum, GLenum, GLuint, GLenum, GLsizei, const GLchar*, const void*);

#define DECLARE_GL_FUNCTION(returnType, name, ...) extern returnType (APIENTRY* name)(__VA_ARGS__)
DECLARE_GL_FUNCTION(void, glDebugMessageCallback, GLDEBUGPROC callback, const void* userParam);
DECLARE_GL_FUNCTION(GLuint, glCreateShader, GLenum type);
DECLARE_GL_FUNCTION(void, glShaderSource, GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
DECLARE_GL_FUNCTION(void, glCompileShader, GLuint shader);
DECLARE_GL_FUNCTION(void, glGetShaderiv, GLuint shader, GLenum pname, GLint* params);
DECLARE_GL_FUNCTION(void, glGetShaderInfoLog, GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
DECLARE_GL_FUNCTION(GLuint, glCreateProgram, void);
DECLARE_GL_FUNCTION(void, glAttachShader, GLuint program, GLuint shader);
DECLARE_GL_FUNCTION(void, glLinkProgram, GLuint program);
DECLARE_GL_FUNCTION(void, glUseProgram, GLuint program);
DECLARE_GL_FUNCTION(GLint, glGetUniformLocation, GLuint program, const GLchar* name);
DECLARE_GL_FUNCTION(void, glUniformMatrix4fv, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
DECLARE_GL_FUNCTION(void, glUniform1i, GLint location, GLint v0);
DECLARE_GL_FUNCTION(void, glDetachShader, GLuint program, GLuint shader);
DECLARE_GL_FUNCTION(void, glDeleteShader, GLuint shader);
DECLARE_GL_FUNCTION(void, glDeleteProgram, GLuint program);
DECLARE_GL_FUNCTION(void, glGenVertexArrays, GLsizei n, GLuint* arrays);
DECLARE_GL_FUNCTION(void, glBindVertexArray, GLuint array);
DECLARE_GL_FUNCTION(void, glEnableVertexArrayAttrib, GLuint vaobj, GLuint index);
DECLARE_GL_FUNCTION(void, glVertexAttribFormat, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset);
DECLARE_GL_FUNCTION(void, glVertexAttribBinding, GLuint attribindex, GLuint bindingindex);
DECLARE_GL_FUNCTION(void, glGenBuffers, GLsizei n, GLuint* buffers);
DECLARE_GL_FUNCTION(void, glBindBuffer, GLenum target, GLuint buffer);
DECLARE_GL_FUNCTION(void, glBufferData, GLenum target, GLsizeiptr size, const void* data, GLenum usage);
DECLARE_GL_FUNCTION(void, glBufferSubData, GLenum target, GLintptr offset, GLsizeiptr size, const void* data);
DECLARE_GL_FUNCTION(void, glBindVertexBuffer, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride);
DECLARE_GL_FUNCTION(void, glDeleteVertexArrays, GLsizei n, const GLuint* arrays);
DECLARE_GL_FUNCTION(void, glDeleteBuffers, GLsizei n, const GLuint* buffers);
#undef DECLARE_GL_FUNCTION

bool LoadOpenGlFunctions();
bool ShouldCloseWindow();
void PollWindowEvents();
LRESULT CALLBACK GameWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

GLuint GetShaderProgramId();

void InitSystem();
void UninitSystem();
void SwapBuffers();

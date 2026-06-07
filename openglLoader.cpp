#include "system.h"


#include <cstring>

#define DEFINE_GL_FUNCTION(returnType, name, ...) returnType (APIENTRY* name)(__VA_ARGS__) = nullptr
DEFINE_GL_FUNCTION(void, glDebugMessageCallback, GLDEBUGPROC callback, const void* userParam);
DEFINE_GL_FUNCTION(GLuint, glCreateShader, GLenum type);
DEFINE_GL_FUNCTION(void, glShaderSource, GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
DEFINE_GL_FUNCTION(void, glCompileShader, GLuint shader);
DEFINE_GL_FUNCTION(void, glGetShaderiv, GLuint shader, GLenum pname, GLint* params);
DEFINE_GL_FUNCTION(void, glGetShaderInfoLog, GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
DEFINE_GL_FUNCTION(GLuint, glCreateProgram, void);
DEFINE_GL_FUNCTION(void, glAttachShader, GLuint program, GLuint shader);
DEFINE_GL_FUNCTION(void, glLinkProgram, GLuint program);
DEFINE_GL_FUNCTION(void, glUseProgram, GLuint program);
DEFINE_GL_FUNCTION(GLint, glGetUniformLocation, GLuint program, const GLchar* name);
DEFINE_GL_FUNCTION(void, glUniformMatrix4fv, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
DEFINE_GL_FUNCTION(void, glUniform1i, GLint location, GLint v0);
DEFINE_GL_FUNCTION(void, glDetachShader, GLuint program, GLuint shader);
DEFINE_GL_FUNCTION(void, glDeleteShader, GLuint shader);
DEFINE_GL_FUNCTION(void, glDeleteProgram, GLuint program);
DEFINE_GL_FUNCTION(void, glGenVertexArrays, GLsizei n, GLuint* arrays);
DEFINE_GL_FUNCTION(void, glBindVertexArray, GLuint array);
DEFINE_GL_FUNCTION(void, glEnableVertexArrayAttrib, GLuint vaobj, GLuint index);
DEFINE_GL_FUNCTION(void, glVertexAttribFormat, GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset);
DEFINE_GL_FUNCTION(void, glVertexAttribBinding, GLuint attribindex, GLuint bindingindex);
DEFINE_GL_FUNCTION(void, glGenBuffers, GLsizei n, GLuint* buffers);
DEFINE_GL_FUNCTION(void, glBindBuffer, GLenum target, GLuint buffer);
DEFINE_GL_FUNCTION(void, glBufferData, GLenum target, GLsizeiptr size, const void* data, GLenum usage);
DEFINE_GL_FUNCTION(void, glBufferSubData, GLenum target, GLintptr offset, GLsizeiptr size, const void* data);
DEFINE_GL_FUNCTION(void, glBindVertexBuffer, GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride);
DEFINE_GL_FUNCTION(void, glDeleteVertexArrays, GLsizei n, const GLuint* arrays);
DEFINE_GL_FUNCTION(void, glDeleteBuffers, GLsizei n, const GLuint* buffers);
#undef DEFINE_GL_FUNCTION

namespace
{
	void* GetOpenGlProcAddress(const char* name)
	{
		void* proc = reinterpret_cast<void*>(wglGetProcAddress(name));
		if (proc != nullptr)
		{
			return proc;
		}

		HMODULE module = GetModuleHandleA("opengl32.dll");
		return reinterpret_cast<void*>(GetProcAddress(module, name));
	}
}

bool LoadOpenGlFunctions()
{
#define LOAD_GL_FUNCTION(name) \
	name = reinterpret_cast<decltype(name)>(GetOpenGlProcAddress(#name)); \
	if (name == nullptr) { LOG("OpenGL function load failed: %s\n", #name); return false; }

	LOAD_GL_FUNCTION(glCreateShader);
	LOAD_GL_FUNCTION(glShaderSource);
	LOAD_GL_FUNCTION(glCompileShader);
	LOAD_GL_FUNCTION(glGetShaderiv);
	LOAD_GL_FUNCTION(glGetShaderInfoLog);
	LOAD_GL_FUNCTION(glCreateProgram);
	LOAD_GL_FUNCTION(glAttachShader);
	LOAD_GL_FUNCTION(glLinkProgram);
	LOAD_GL_FUNCTION(glUseProgram);
	LOAD_GL_FUNCTION(glGetUniformLocation);
	LOAD_GL_FUNCTION(glUniformMatrix4fv);
	LOAD_GL_FUNCTION(glUniform1i);
	LOAD_GL_FUNCTION(glDetachShader);
	LOAD_GL_FUNCTION(glDeleteShader);
	LOAD_GL_FUNCTION(glDeleteProgram);
	LOAD_GL_FUNCTION(glGenVertexArrays);
	LOAD_GL_FUNCTION(glBindVertexArray);
	LOAD_GL_FUNCTION(glEnableVertexArrayAttrib);
	LOAD_GL_FUNCTION(glVertexAttribFormat);
	LOAD_GL_FUNCTION(glVertexAttribBinding);
	LOAD_GL_FUNCTION(glGenBuffers);
	LOAD_GL_FUNCTION(glBindBuffer);
	LOAD_GL_FUNCTION(glBufferData);
	LOAD_GL_FUNCTION(glBufferSubData);
	LOAD_GL_FUNCTION(glBindVertexBuffer);
	LOAD_GL_FUNCTION(glDeleteVertexArrays);
	LOAD_GL_FUNCTION(glDeleteBuffers);

	glDebugMessageCallback = reinterpret_cast<decltype(glDebugMessageCallback)>(GetOpenGlProcAddress("glDebugMessageCallback"));

#undef LOAD_GL_FUNCTION
	return true;
}


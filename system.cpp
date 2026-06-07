#include "main.h"

GraphicsHelper g_GraphicsHelper;

GLuint g_VertexShaderId;
GLuint g_FragmentShaderId;
GLuint g_ShaderProgramId;

GLuint GetShaderProgramId()
{
	return g_ShaderProgramId;
}

const char* VertexShaderSource =
"#version 330\n"
"uniform mat4 uProjection;\n"
"layout( location = 0 ) in vec3 inPosition;\n"
"layout( location = 1 ) in vec4 inColor;\n"
"layout( location = 2 ) in vec2 inTexCoord;\n"
"out vec4 vColor;\n"
"out vec2 vTexCoord;\n"
"void main() {\n"
"    vColor = inColor;\n"
"    vTexCoord = inTexCoord;\n"
"    gl_Position = vec4(inPosition, 1.0) * uProjection;\n"
"}\n";

const char* FragmentShaderSource =
"#version 330\n"
"uniform sampler2D uSampler;\n"
"uniform bool uTextureEnable;\n"
"in vec4 vColor;\n"
"in vec2 vTexCoord;\n"
"out vec4 outColor;\n"
"void main() {\n"
"    if(uTextureEnable)\n"
"        outColor = vColor * texture(uSampler, vTexCoord);\n"
"    else\n"
"        outColor = vColor;\n"
"}\n";

void DebugCallbackFunc(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* message, const void* userParam)
{
	UNUSED(length);
	UNUSED(userParam);

	LOG("GL Debug Callback:\n");
	LOG("  source:       0x%08x\n", source);
	LOG("  type:         0x%08x\n", type);
	LOG("  id:           0x%08x\n", id);
	LOG("  severity:     0x%08x\n", severity);
	LOG("  message:      %s\n", message);

	ASSERT(type != GL_DEBUG_TYPE_ERROR, "GL Error occurs.");
}

void InitSystem()
{
	g_GraphicsHelper.Initialize();

	LOG("GL_VERSION: %s\n", glGetString(GL_VERSION));
	LOG("GL_SHADING_LANGUAGE_VERSION: %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));

	if (glDebugMessageCallback != nullptr)
	{
		glDebugMessageCallback(DebugCallbackFunc, NULL);
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDisable(GL_DEPTH_TEST);

	GLint result;
	GLchar shaderLog[1024];
	GLsizei shaderLogSize;

	g_VertexShaderId = glCreateShader(GL_VERTEX_SHADER);
	ASSERT(g_VertexShaderId != 0, "Failed to create vertex shader\n");
	glShaderSource(g_VertexShaderId, 1, &VertexShaderSource, 0);
	glCompileShader(g_VertexShaderId);
	glGetShaderiv(g_VertexShaderId, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(g_VertexShaderId, sizeof(shaderLog), &shaderLogSize, shaderLog);
		ASSERT(false, "Failed to compile vertex shader: %s\n", shaderLog);
	}

	g_FragmentShaderId = glCreateShader(GL_FRAGMENT_SHADER);
	ASSERT(g_FragmentShaderId != 0, "Failed to create fragment shader\n");
	glShaderSource(g_FragmentShaderId, 1, &FragmentShaderSource, 0);
	glCompileShader(g_FragmentShaderId);
	glGetShaderiv(g_FragmentShaderId, GL_COMPILE_STATUS, &result);
	if (!result)
	{
		glGetShaderInfoLog(g_FragmentShaderId, sizeof(shaderLog), &shaderLogSize, shaderLog);
		ASSERT(false, "Failed to compile fragment shader: %s\n", shaderLog);
	}

	g_ShaderProgramId = glCreateProgram();
	ASSERT(g_ShaderProgramId != 0, "Failed to create shader program\n");

	glAttachShader(g_ShaderProgramId, g_VertexShaderId);
	glAttachShader(g_ShaderProgramId, g_FragmentShaderId);
	glLinkProgram(g_ShaderProgramId);
	glUseProgram(g_ShaderProgramId);

	Matrix4x4f projection = Matrix4x4f::OrthographicRightHanded(SCREEN_WIDTH, -SCREEN_HEIGHT, 0.0f, 1.0f);
	Float4x4 fprojection;
	MatrixStore(&fprojection, projection);
	glUniformMatrix4fv(glGetUniformLocation(g_ShaderProgramId, "uProjection"), 1, GL_TRUE, (float*)&fprojection);
}

void UninitSystem()
{
	glDetachShader(g_ShaderProgramId, g_VertexShaderId);
	glDetachShader(g_ShaderProgramId, g_FragmentShaderId);

	glDeleteShader(g_VertexShaderId);
	glDeleteShader(g_FragmentShaderId);
	glDeleteProgram(g_ShaderProgramId);

	g_GraphicsHelper.Finalize();
}

void SwapBuffers()
{
	g_GraphicsHelper.SwapBuffers();
}
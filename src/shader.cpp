#include "shader.h"
#include "spdlog/spdlog.h"
#include "GL/glew.h"
#include <string.h>

Shader::Shader()
{
    shaderID = 0;
    uniformModel = 0;
    uniformProjection = 0;
}

Shader::~Shader()
{
    ClearShader();
}

/// @brief Uses the shader program.
void Shader::CreateFromString(const char *vertexCode,
                              const char *fragmentCode)
{
    CompileShader(vertexCode, fragmentCode);
}

/// CompileShader
/// @param vertexCode The source code for the vertex shader.
/// @param fragmentCode The source code for the fragment shader.
/// @brief Creates and compiles the vertex and fragment shaders, links them into a shader program, and deletes the individual shaders.
void Shader::CompileShader(const char *vertexCode,
                           const char *fragmentCode)
{
    // | 1 | Create the shader program
    //
    shaderID = glCreateProgram();
    if (!shaderID)
    {
        spdlog::error("Failed to create shader program\n");
        return;
    }

    // | 2 | Add the vertex and fragment shaders to the program
    //
    AddShader(shaderID,
              vertexCode,
              GL_VERTEX_SHADER);

    AddShader(shaderID,
              fragmentCode,
              GL_FRAGMENT_SHADER);

    GLint result = 1;
    GLchar elog[1024];

    // | 3 | Link and validate the shader program
    //
    glLinkProgram(shaderID);
    glGetProgramiv(shaderID,
                   GL_LINK_STATUS,
                   &result);
    if (!result)
    {
        glGetProgramInfoLog(shaderID,
                            sizeof(elog),
                            NULL,
                            elog);

        spdlog::error("Shader program linking failed: {}\n", elog);
        return;
    }

    // | 4 | Validate the shader program
    //
    glValidateProgram(shaderID);
    glGetProgramiv(shaderID,
                   GL_VALIDATE_STATUS,
                   &result);
    if (!result)
    {
        glGetProgramInfoLog(shaderID,
                            sizeof(elog),
                            NULL,
                            elog);

        spdlog::error("Shader program validation failed: {}\n", elog);
        return;
    }

    uniformModel = glGetUniformLocation(shaderID, "model");
    uniformProjection = glGetUniformLocation(shaderID, "projection");
    uniformView       = glGetUniformLocation( shaderID, "view" );
}

/// @brief Adds a shader to the specified shader program.
/// @param program The shader program to which the shader will be added.
/// @param shaderCode The source code for the shader.
/// @param shaderType The type of shader (e.g., GL_VERTEX_SHADER or GL_FRAGMENT_SHADER).
void Shader::AddShader(GLuint program,
                       const char *shaderCode,
                       GLenum shaderType)
{
    // | 1 | Create the shader object
    //
    GLuint theShader = glCreateShader(shaderType);
    const char *theCode[1];
    theCode[0] = shaderCode;

    GLint codelength = static_cast<GLint>(strlen(shaderCode));

    // | 2 | Attach the shader source code to the shader object
    // Attach the shader source code to the shader object and compile it
    glShaderSource(theShader,
                   1,
                   theCode,
                   &codelength);
    glCompileShader(theShader);

    // | 3 | Check for compilation errors
    // Get the compilation status and log any errors
    GLint result = 0;
    GLchar elog[1024];
    glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
    if (!result)
    {
        glGetShaderInfoLog(theShader,
                           sizeof(elog),
                           NULL,
                           elog);
        spdlog::error( "Shader compilation failed (type {}): {}\n", shaderType, elog );
        return;
    }

    // | 4 | Attach the compiled shader to the program
    // Attach the compiled shader to the program and retur
    glAttachShader(program, theShader);

    return;
}

void Shader::UseShader()
{
    glUseProgram(shaderID);
}

void Shader::ClearShader()
{
    if (shaderID != 0)
    {
        glDeleteProgram(shaderID);
        shaderID = 0;
    }

    uniformModel = 0;

    uniformProjection = 0;
}

GLuint Shader::GetProjectionLocation()
{
    return uniformProjection;
}

GLuint Shader::GetModelLocation()
{
    return uniformModel;
}

GLuint Shader::GetViewLocation()
{
  return uniformView;
}

void Shader::CreateFromFiles(const char *vertexPath,
                             const char *fragmentPath)
{
    std::string vertexString = ReadFile(vertexPath);
    std::string fragmentString = ReadFile(fragmentPath);

    if (vertexString.empty() || fragmentString.empty())
    {
        spdlog::error("Failed to read shader files: {} or {}", vertexPath, fragmentPath);
        return;
    }

    const char *vertexCode   = vertexString.c_str();
    const char *fragmentCode = fragmentString.c_str();

    CreateFromString( vertexCode, fragmentCode );
}

std::string Shader::ReadFile(const char *filePath)
{
    std::string content;
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        spdlog::error("Failed to open file: {}", filePath);
        return "";
    }

    std::string line = "";
    while (std::getline(file, line))
    {
        content += line + "\n";
    }
    file.close();
    return content;
}
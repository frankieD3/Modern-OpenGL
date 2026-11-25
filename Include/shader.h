#pragma once

#include <stdio.h>
#include <string>
#include <iostream>
#include <fstream>

#include "GL/glew.h"

extern GLint uniformModel;
extern GLint uniformProjection;
extern GLuint shader;
extern const char *vShader;
extern const char *fShader;

class Shader
{
public:
    Shader();

    ~Shader();

    void CreateFromFiles(const char *vertexPath,
                         const char *fragmentPath);

    void CreateFromString(const char *vertexCode,
                          const char *fragmentCode);

    std::string ReadFile(const char *filePath);

    GLuint GetProjectionLocation();

    GLuint GetModelLocation();

    void UseShader();

    void ClearShader();

private:
    GLuint shaderID;

    GLuint uniformModel;

    GLuint uniformProjection;

    void CompileShader(const char *vertexCode,
                        const char *fragmentCode);

    void AddShader(GLuint program,
                   const char *shaderCode,
                   GLenum shaderType);
};

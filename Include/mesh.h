#pragma once

#include "GL/glew.h"

#if !defined(GL_VERSION_1_0)
using GLfloat = float;
using GLuint = unsigned int;
#endif

class Mesh {
public:
    Mesh();

    void CreateMesh(GLfloat* vertices,
                    unsigned int* indices,
                    unsigned int numOfVertices,
                    unsigned int numOfIndices);

    void RenderMesh();
    
    void ClearMesh();

    ~Mesh();

    void CreateTriangle();

    void Draw();
private:
    GLuint VAO;
    GLuint VBO;
    [[maybe_unused]] GLuint IBO;

    GLsizei indexCount;

};
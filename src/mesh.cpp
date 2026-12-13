#include "mesh.h"
#include <utility>

/// @brief Constructor for the Mesh class.
/// @details This constructor initializes the vertex array object (VAO), vertex buffer object (VBO),
/// and index buffer object (IBO) to zero, and sets the index count to zero as well.
Mesh::Mesh() : VAO(0),
               VBO(0),
               IBO(0),
               indexCount(0) {}

/// @brief Move constructor for the Mesh class.
/// @details This constructor transfers ownership of the OpenGL buffers from another Mesh instance
/// to this one, leaving the other instance in a valid but empty state.
Mesh::Mesh( Mesh &&other ) noexcept
    : VAO( std::exchange( other.VAO,
                          0 ) ),
      VBO( std::exchange( other.VBO,
                          0 ) ),
      IBO( std::exchange( other.IBO,
                          0 ) ),
      indexCount( std::exchange( other.indexCount,
                                 0 ) )
{
}

/// @brief Move assignment operator for the Mesh class.
/// @details This operator transfers ownership of the OpenGL buffers from another Mesh instance to
/// this one, leaving the other instance in a valid but empty state.
Mesh &Mesh::operator=( Mesh &&other ) noexcept
{
  if ( this != &other )
  {
    ClearMesh();
    VAO        = std::exchange( other.VAO, 0 );
    VBO        = std::exchange( other.VBO, 0 );
    IBO        = std::exchange( other.IBO, 0 );
    indexCount = std::exchange( other.indexCount, 0 );
  }

  return *this;
}

/// @brief Destructor for the Mesh class.
/// @details This destructor calls ClearMesh() to delete the mesh's buffers and reset its state.
Mesh::~Mesh() {
    ClearMesh();
}

/// @brief Creates a mesh by generating and binding the necessary OpenGL buffers.
/// @param vertices Pointer to the array of vertex data.
/// @param indices Pointer to the array of index data.
/// @param numOfVertices Number of vertices in the vertex array.
/// @param numOfIndices Number of indices in the index array.
/// @note The vertex data should be organized as an array of GLfloat values, with 
/// each vertex consisting of 3 components (x, y, z).
void Mesh::CreateMesh(GLfloat* vertices,
                      unsigned int* indices,
                      unsigned int numOfVertices,
                      unsigned int numOfIndices) {

    // set the index count for the mesh when it is drawn
    indexCount = numOfIndices;

    // | 1 | Generate and bind the Vertex Array Object
    //
    glGenVertexArrays(1,
                      &VAO);

    glBindVertexArray(VAO);

    // | 2 | Generate and bind the Index Buffer Object
    //
    glGenBuffers(1,
                 &IBO);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,
                 IBO);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 sizeof(indices[0]) * numOfIndices,
                 indices,
                 GL_STATIC_DRAW);

    // | 3 | Generate and bind the Vertex Buffer Object
    //
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER,
                 VBO);

    glBufferData(GL_ARRAY_BUFFER,
                 sizeof(vertices[0]) * numOfVertices,
                 vertices,
                 GL_STATIC_DRAW);

    // | 4 | Specify the layout of the vertex data
    //
    glVertexAttribPointer(0,            // Attribute index (location = 0 in the vertex shader)
                          3,            // Number of components per vertex (x, y, z)
                          GL_FLOAT,     // Data type of each component
                          GL_FALSE,     // Whether the data should be normalized
                          0,            // Stride (byte offset between consecutive vertices)
                          (GLvoid *)0); // Offset of the first component

    // | 5 | Enable the vertex attribute array for the specified attribute index
    // (location = 0 in the vertex shader)
    //
    glEnableVertexAttribArray(0);
    // Unbind the VBO and VAO to prevent accidental modification
    //
    glBindBuffer(GL_ARRAY_BUFFER,
                 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,
                 0);
    // Unbind the VAO to prevent accidental modification
    //
    glBindVertexArray(0);
}

/// @brief Clears the mesh by deleting its buffers and resetting its state.
/// @details This function deletes the vertex array object (VAO), vertex buffer object (VBO),
/// and index buffer object (IBO) associated with the mesh, and resets the index count to zero
void Mesh::ClearMesh() {
    if (IBO != 0) {
        glDeleteBuffers(1, &IBO);
        IBO = 0;
    }
    if (VBO != 0) {
        glDeleteBuffers(1, &VBO);
        VBO = 0;
    }
    if (VAO != 0) {
        glDeleteVertexArrays(1, &VAO);
        VAO = 0;
    }
    indexCount = 0;
}

/// @brief Renders the mesh by binding its vertex array object and drawing its elements.
/// @details This function binds the vertex array object (VAO) and index buffer object (IBO) associated with the mesh,
/// and issues a draw call using glDrawElements to render the mesh.
void Mesh::RenderMesh() {

    // | 1 | Bind the vertex array object
    //
    glBindVertexArray(VAO);           // Bind the vertex array object for the triangle
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);

    // | 2 | Draw the triangle using the index buffer
    glDrawElements(GL_TRIANGLES,
                   indexCount,
                   GL_UNSIGNED_INT,
                   0);

    // | 3 | Unbind the index buffer after drawing
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    // | 4 | Unbind the VAO after drawing
    glBindVertexArray(0); 

}

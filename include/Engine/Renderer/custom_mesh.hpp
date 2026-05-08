#pragma once

#include <vector> 
#include "Components/vertex.hpp"


class CustomMesh {
public:

    CustomMesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);

    ~CustomMesh() = default ;

    unsigned int getVAO() const { return VAO_; }
    unsigned int getVBO() const { return VBO_; }
    unsigned int getEBO() const { return EBO_; }
    unsigned int GetIndicesSize() const { return indices_size_;}

private:
    //  render data
    unsigned int VAO_, VBO_, EBO_;

    unsigned int indices_size_;

};


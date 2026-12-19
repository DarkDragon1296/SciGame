#pragma once

#include "geometry/Triangle.hpp"
#include "glad.hpp"

namespace render
{

template <typename T, GLenum MODE> 
class RenderableBatch {
    GLuint ivbo = 0;
    GLuint vbo = 0, vao = 0;
};

} // namespace render

#include "InstancedBatch.tpp"
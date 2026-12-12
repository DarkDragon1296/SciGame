#pragma once

#include "geometry/Triangle.hpp"
#include "glad.hpp"

#include <glm/fwd.hpp>
#include <glm/detail/type_vec3.hpp>
#include <vector>
#include <iostream>

namespace render {

/// T must be a type that consists ONLY and ONLY of glm::vec3's
/// Since T will be interpreted as an array of float coordinates in 3D
template <typename T, GLenum MODE> 
class RenderableBatch {
    std::vector<T> batch;
    GLuint vbo = 0, vao = 0;

    public:
    RenderableBatch(const std::vector<T> &batch_);          // Default ctor
    RenderableBatch(std::vector<T> &&_batch);               // Move ctor from
                                                            // vec
    RenderableBatch(const RenderableBatch &rhs);            // Copy ctor
    RenderableBatch(RenderableBatch &&rhs);                 // Move ctor
    RenderableBatch &operator=(const RenderableBatch &rhs); // Copy assign
    RenderableBatch &operator=(RenderableBatch &&rhs);      // Move assign
    ~RenderableBatch();                                     // Dtor

    void draw(GLsizei tr_amount) const;

    private:
    void init_gl_handles();
    void bind_buffer_data();
    void delete_gl_handles();
};

} // namespace render

#include "RenderableBatch.tpp"
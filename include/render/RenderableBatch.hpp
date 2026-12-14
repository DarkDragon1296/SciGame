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
    std::vector<T> batch{};
    GLuint vbo = 0, vao = 0;

    public:
    RenderableBatch();
    RenderableBatch(const RenderableBatch &rhs);
    RenderableBatch(RenderableBatch &&rhs) noexcept;
    RenderableBatch &operator=(const RenderableBatch &rhs);
    RenderableBatch &operator=(RenderableBatch &&rhs) noexcept;
    ~RenderableBatch();

    void set(const std::vector<T> &batch_);
    void draw(GLsizei tr_amount) const;

    private:
    void init_gl_handles();
    void bind_buffer_data();
    void cleanup_gl_handles() noexcept;
};

} // namespace render

#include "RenderableBatch.tpp"
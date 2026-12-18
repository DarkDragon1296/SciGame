#pragma once

#include "geometry/Triangle.hpp"
#include "glad.hpp"

#include <glm/fwd.hpp>
#include <glm/detail/type_vec3.hpp>
#include <vector>
#include <iostream>

namespace render {

// T must be a type that consists ONLY and ONLY of glm::vec3's
template <typename T, GLenum MODE> 
class RenderableBatch {
    //std::vector<T> batch{};
    GLuint vbo = 0, vao = 0;

    public:
    RenderableBatch();
    RenderableBatch(const RenderableBatch &rhs) = delete;
    RenderableBatch(RenderableBatch &&rhs) noexcept;
    RenderableBatch &operator=(const RenderableBatch &rhs) = delete;
    RenderableBatch &operator=(RenderableBatch &&rhs) noexcept;
    ~RenderableBatch();

    void draw(const std::vector<T> &batch, const GLsizei tr_amount);

    private:
    void init_gl_handles();
    void bind_buffer_data(const std::vector<T> &batch);
    void cleanup_gl_handles() noexcept;
};

} // namespace render

#include "RenderableBatch.tpp"
#pragma once

#include <utility>

namespace render
{

template <typename T, GLenum MODE> 
RenderableBatch<T, MODE>::RenderableBatch() {
    init_gl_handles();
    bind_buffer_data();
}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::RenderableBatch(RenderableBatch &&rhs) noexcept
    : batch{std::exchange(rhs.batch, {})},
      vbo{std::exchange(rhs.vbo, 0)}, 
      vao{std::exchange(rhs.vao, 0)} {}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE> &RenderableBatch<T, MODE>::
                          operator=(RenderableBatch &&rhs) noexcept
{
    if (this == &rhs)
        return *this;

    cleanup_gl_handles();

    batch = std::exchange(rhs.batch, {});
    vao = std::exchange(rhs.vao, 0);
    vbo = std::exchange(rhs.vbo, 0);

    return *this;
}

template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::~RenderableBatch() {
    cleanup_gl_handles();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::set(const std::vector<T> &batch_) {
    batch = batch_;
    bind_buffer_data();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::draw(GLsizei tr_amount) const {
    assert(vao != 0 && vbo != 0);

    GLsizei vertices_amount = static_cast<GLsizei>(batch.size());

    switch (MODE)
    {
    case GL_POINTS:
        break;
    case GL_LINES:
        vertices_amount *= 2;
        break;
    case GL_LINE_STRIP:
        vertices_amount *= 2;
        break;
    case GL_LINE_LOOP:
        vertices_amount *= 2;
        break;
    case GL_TRIANGLES:
        vertices_amount *= 3;
        break;
    case GL_TRIANGLE_STRIP:
        vertices_amount *= 3;
        break;
    case GL_TRIANGLE_FAN:
        vertices_amount *= 3;
        break;
    default:
        std::cout << "Unknown render type" << std::endl;
    }

    glBindVertexArray(vao);
    glDrawArrays(MODE, 0, vertices_amount * tr_amount);
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::init_gl_handles() {
    assert(vao == 0 && vbo == 0);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::bind_buffer_data() {
    assert(vbo != 0);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 
                    (GLsizeiptr)(batch.size() * sizeof(T)), 
                    batch.data(), GL_STATIC_DRAW);

    glBindVertexArray(vao);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(gmt::Verticle),
                            reinterpret_cast<void *>(offsetof(gmt::Verticle,
                                                            pos)));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(gmt::Verticle),
                            reinterpret_cast<void *>(offsetof(gmt::Verticle,
                                                            texture_pos)));
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(gmt::Verticle),
                            reinterpret_cast<void *>(offsetof(gmt::Verticle,
                                                            layer)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
}


template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::cleanup_gl_handles() noexcept {
    if (vao != 0) {
        glDeleteVertexArrays(1, &vao);
        vao = 0;
    }
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        vbo = 0;
    }
}

} // namespace render

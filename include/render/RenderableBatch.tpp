#pragma once

namespace render
{

// Default ctor
template <typename T, GLenum MODE> 
RenderableBatch<T, MODE>::RenderableBatch() {
    init_gl_handles();
}

// Copy ctor
template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::RenderableBatch(const RenderableBatch &rhs)
    : batch{rhs.batch} 
{
    init_gl_handles();
}

// Move ctor
template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::RenderableBatch(RenderableBatch &&rhs)
    : batch{std::move(rhs.batch)}, 
      vbo{rhs.vbo}, 
      vao{rhs.vao}
{
    rhs.vbo = 0;
    rhs.vao = 0;
}

// Copy assign
template <typename T, GLenum MODE>
RenderableBatch<T, MODE> &RenderableBatch<T, MODE>::
                          operator=(const RenderableBatch &rhs)
{
    if (this == &rhs)
        return *this;

    batch = rhs.batch;
    if (vao == 0 || vbo == 0) { // Moved-from state, needs init for gl
        init_gl_handles();      // handles. Also change buffer data
                                // according the new vec
    } else { // We already have allocated vao and vbo, just
                // change buffer data to reflect current vec
        bind_buffer_data(); 
    }

    return *this;
}

// Move assign
template <typename T, GLenum MODE>
RenderableBatch<T, MODE> &RenderableBatch<T, MODE>::
                          operator=(RenderableBatch &&rhs)
{
    if (this == &rhs)
        return *this;

    batch = std::move(rhs.batch);
    delete_gl_handles();
    vbo = rhs.vbo;
    rhs.vbo = 0;
    vao = rhs.vao;
    rhs.vao = 0;

    return *this;
}

// Dtor
template <typename T, GLenum MODE>
RenderableBatch<T, MODE>::~RenderableBatch() {
    delete_gl_handles();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::set(const std::vector<T> &batch_) {
    delete_gl_handles(); // TODO: [optimization] delete and init is so stupid
    batch = batch_;      // fix it
    init_gl_handles();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::draw(GLsizei tr_amount) const {
    if (vao == 0 || vbo == 0)
        return;

    glBindVertexArray(vao);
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

    glDrawArrays(MODE, 0, vertices_amount * tr_amount);
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::init_gl_handles() {
    assert(vao == 0 && vbo == 0);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    bind_buffer_data();
}

template <typename T, GLenum MODE>
void RenderableBatch<T, MODE>::bind_buffer_data() {
    assert(vbo);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, 
                    (GLsizeiptr)(batch.size() * sizeof(T)), 
                    batch.data(), GL_STATIC_DRAW);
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
void RenderableBatch<T, MODE>::delete_gl_handles() {
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    vao = 0;
    vbo = 0;
}

} // namespace render

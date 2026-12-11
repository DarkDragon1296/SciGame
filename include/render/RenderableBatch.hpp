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
    // Default ctor
    RenderableBatch(const std::vector<T> &batch_) // TODO: .cpp?
        : batch{batch_}
    {
        init_gl_handles();
    }

    // Move ctor from vec
    RenderableBatch(std::vector<T> &&_batch) 
        : batch{std::move(_batch)} 
    {
        init_gl_handles();
    }

    // Copy ctor
    RenderableBatch(const RenderableBatch &rhs) 
        : batch{rhs.batch} 
    {
        init_gl_handles();
    }

    // Move ctor
    RenderableBatch(RenderableBatch &&rhs) 
        : batch{std::move(rhs.batch)}, 
          vbo{rhs.vbo}, 
          vao{rhs.vao}
    {
        rhs.vbo = 0;
        rhs.vao = 0;
    }

    // Copy assign
    RenderableBatch &operator=(const RenderableBatch &rhs) {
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
    RenderableBatch &operator=(RenderableBatch &&rhs) {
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
    ~RenderableBatch() {
        delete_gl_handles();
    }

    void draw(GLsizei tr_amount) const {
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
    
    private:
    void init_gl_handles() {        
        assert(vao == 0 && vbo == 0);

        // Any way to reduce the occurence of magic numbers?
        glGenVertexArrays(1, &vao);
        glBindVertexArray(vao);

        glGenBuffers(1, &vbo);
        bind_buffer_data();
    }

    void bind_buffer_data() {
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

    void delete_gl_handles() {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
    }
};

} // namespace render
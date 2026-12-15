#pragma once

#include "glad.hpp"
#include <cassert>
#include <string>

namespace render {

class Shader {
    GLuint id = 0;

    public:
    Shader(const char *vertex_path, const char *fragment_path);
    Shader(const Shader &rhs) = delete;
    Shader(Shader &&rhs) noexcept;
    Shader &operator=(const Shader &rhs) = delete;
    Shader &operator=(Shader &&rhs) noexcept; 
    ~Shader(); 

    inline void use() const;
    inline GLint get_uniform_location(const char *name) const;

    private:
    std::string get_code(const char *path) const;
    uint load_shader(const char *code, const GLenum &type, int &success) const;

    void compile_shader(const uint &vertex_shader,
                        const uint &fragment_shader,
                        int &success);

    void delete_shader();
};
    
inline void Shader::use() const {
    glUseProgram(id);
}

inline GLint Shader::get_uniform_location(const char *name) const {
    assert(name);
    return glGetUniformLocation(id, name);
}

} // namespace render
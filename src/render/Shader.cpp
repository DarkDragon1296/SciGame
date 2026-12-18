#include "render/Shader.hpp"

#include <fstream>
#include <sstream>
#include <iostream>

namespace render {

Shader::Shader(const char *vertex_path, const char *fragment_path) {
    std::string vertex_code   = get_code(vertex_path);
    std::string fragment_code = get_code(fragment_path);

    const char *vshader_code = vertex_code.c_str();
    const char *fshader_code = fragment_code.c_str();

    int success;
    char info_log[512];
    uint vertex = load_shader(vshader_code, GL_VERTEX_SHADER, success);

    if (!success) {
        glGetShaderInfoLog(vertex, 512, NULL, info_log);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << info_log
                  << std::endl;
    }

    uint fragment = load_shader(fshader_code, GL_FRAGMENT_SHADER, success);

    if (!success) {
        glGetShaderInfoLog(fragment, 512, NULL, info_log);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
                  << info_log
                  << std::endl;
    }

    compile_shader(vertex, fragment, success);

    if (!success) {
        glGetProgramInfoLog(id, 512, NULL, info_log);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
                  << info_log
                  << std::endl;
    }

    glUniform1i(get_uniform_location("isTextured"), false);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::Shader(Shader &&rhs) noexcept : id{rhs.id} {
    rhs.id = 0;
}

Shader &Shader::operator=(Shader &&rhs) noexcept {
    if (this == &rhs)
        return *this;

    delete_shader();
    id = rhs.id;
    rhs.id = 0;

    return *this;
}

Shader::~Shader() {
    delete_shader();
}

std::string Shader::get_code(const char *path) const {
    std::ifstream file;
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    file.open(path);

    std::stringstream stream;
    stream << file.rdbuf();

    file.close();
    return stream.str();
}

uint Shader::load_shader(const char *code, const GLenum &type, int &success) const {
    uint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, NULL);
    glCompileShader(shader);
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    return shader;
}

void Shader::compile_shader(const uint &vertex_shader,
                            const uint &fragment_shader,
                            int &success)
{
    id = glCreateProgram();
    glAttachShader(id, vertex_shader);
    glAttachShader(id, fragment_shader);
    glLinkProgram(id);
    glGetProgramiv(id, GL_LINK_STATUS, &success);
}

void Shader::delete_shader() {
    glDeleteProgram(id);
}

} // namespace render
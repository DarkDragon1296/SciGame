#pragma once

#include "glad.hpp"
#include <string>

namespace render {

class Texture {
    std::string file_name;
    GLuint id = 0;

    public:
    Texture(const std::string &&file_name_); // Default ctor
    Texture(const Texture &rhs);             // Copy ctor
    Texture(Texture &&rhs);                  // Move ctor
    Texture &operator=(const Texture &rhs);  // Copy assign
    Texture &operator=(Texture &&rhs);       // Move assign
    ~Texture();                              // Dtor

    void bind() const;
    GLuint get() const;
    void set(const std::string &&file_name_);

    private:
    void init_texture();
    void delete_texture();
};

} // namespace render

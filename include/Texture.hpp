#pragma once

#include "glad.hpp"
#include "stb_image.hpp"

#include <string>
#include <vector>
#include <iostream>

namespace render {
// TODO: .cpp
class Texture {
    std::string file_name;
    GLuint id = 0;

    public:
    // Default ctor
    Texture(const std::string &&file_name_)
        : file_name{file_name_}
    {
        init_texture();
    };

    // Copy ctor
    Texture(const Texture &rhs)
        : file_name{rhs.file_name}
    {
        init_texture();
    }

    // Move ctor
    Texture(Texture &&rhs)
        : file_name{rhs.file_name},
          id{rhs.id}
    {
        rhs.id = 0;
    }

    // Copy assign
    Texture &operator=(const Texture &rhs) {
        if (this == &rhs)
            return *this;

        file_name = rhs.file_name;

        if (id == 0) {
            init_texture();
        } else {
            bind();
        }

        return *this;
    }

    // Move assign
    Texture &operator=(Texture &&rhs) {
        if (this == &rhs)
            return *this;

        file_name = std::move(rhs.file_name);
        delete_texture();
        id = rhs.id;
        rhs.id = 0;

        return *this;
    }

    // Dtor
    ~Texture() {
        delete_texture();
    }

    void bind() const {
        glBindTexture(GL_TEXTURE_2D, id);
    }

    GLuint get() const {
        return id;
    }

    void set(const std::string &&file_name_) {
        file_name = file_name_;
        delete_texture();
        init_texture();
    }

    private:
    void init_texture() {
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        int width, height, nr_channels;
        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load(file_name.data(), &width, &height,
                                                          &nr_channels, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                         GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
        } else {
            std::cout << "Failed to load texture" << std::endl;
        }

        stbi_image_free(data);
    }

    void delete_texture() {
        glDeleteTextures(1, &id);
    }
};

} // namespace render

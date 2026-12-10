#include "Texture.hpp"

#include "stb_image.hpp"

#include <vector>
#include <iostream>

namespace render
{
    // Default ctor
    Texture::Texture(const std::string &&file_name_)
        : file_name{file_name_}
    {
        init_texture();
    };

    // Copy ctor
    Texture::Texture(const Texture &rhs)
        : file_name{rhs.file_name}
    {
        init_texture();
    }

    // Move ctor
    Texture::Texture(Texture &&rhs)
        : file_name{rhs.file_name},
          id{rhs.id}
    {
        rhs.id = 0;
    }

    // Copy assign
    Texture &Texture::operator=(const Texture &rhs) {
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
    Texture &Texture::operator=(Texture &&rhs) {
        if (this == &rhs)
            return *this;

        file_name = std::move(rhs.file_name);
        delete_texture();
        id = rhs.id;
        rhs.id = 0;

        return *this;
    }

    // Dtor
    Texture::~Texture() {
        delete_texture();
    }

    void Texture::bind() const {
        glBindTexture(GL_TEXTURE_2D, id);
    }

    GLuint Texture::get() const {
        return id;
    }

    void Texture::set(const std::string &&file_name_) {
        file_name = file_name_;
        delete_texture();
        init_texture();
    }

    void Texture::init_texture() {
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
            glGenerateMipmap(GL_TEXTURE_2D); // TODO: I don't need in it
        } else {
            std::cout << "Failed to load texture" << std::endl;
        }
        // TODO: Maybe I should unbind texture
        stbi_image_free(data);
    }

    void Texture::delete_texture() {
        glDeleteTextures(1, &id);
    }
} // namespace render

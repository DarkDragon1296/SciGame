#pragma once

#include "glad.hpp"
#include "stb_image.hpp"
#include <iostream>
#include <string>

namespace render {
// TODO: .cpp
class Texture { // TODO: Big V
    std::string file_name;
    GLuint id = 0;

    public:
    Texture(const std::string &&file_name_)
        : file_name{file_name_}
    {
        init_texture();
    };

    GLuint get() const {
        return id;
    }

    void set();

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

    void delete_texture();
};

} // namespace render

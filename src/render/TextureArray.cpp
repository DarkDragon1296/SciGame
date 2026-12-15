#include "render/TextureArray.hpp"

#include "stb_image.hpp"

#include <vector>
#include <iostream>

namespace render
{
// TODO: del comments at Big V
//       del copy_*
//       Move constructor std::move -> std::exchange()
    // Default ctor
    TextureArray::TextureArray(const int &&width_,
                               const int &&height_,
                               const int &&layers_amount_)
        : width{width_},
          height{height_},
          layers_amount{layers_amount_}
    {
        init_texture_array();
    };

    // Copy ctor
    TextureArray::TextureArray(const TextureArray &rhs)
        : textures{rhs.textures}, width{rhs.width},
          height{rhs.height}, layers_amount{rhs.layers_amount}
    {
        init_texture_array();
    }

    // Move ctor
    TextureArray::TextureArray(TextureArray &&rhs)
        : width{rhs.width}, height{rhs.height},
          layers_amount{rhs.layers_amount}, id{rhs.id}
    {
        textures = std::move(rhs.textures);
        rhs.id = 0;
    }

    // Copy assign
    TextureArray &TextureArray::operator=(const TextureArray &rhs) {
        if (this == &rhs)
            return *this;

        textures = rhs.textures;
        width = rhs.width;
        height = rhs.height;
        layers_amount = rhs.layers_amount;

        init_texture_array();

        return *this;
    }

    // Move assign
    TextureArray &TextureArray::operator=(TextureArray &&rhs) {
        if (this == &rhs)
            return *this;

// TODO: if id != 0
        delete_texture();

// TODO: std::move -> std::exchange()
        textures = std::move(rhs.textures);
        width = rhs.width;
        height = rhs.height;
        layers_amount = rhs.layers_amount;

// TODO: std::exchange
        id = rhs.id;
        rhs.id = 0;

        return *this;
    }

    // Dtor
    TextureArray::~TextureArray() {
        delete_texture();
    }

    void TextureArray::init_texture_array() {
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D_ARRAY, id);
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8,
                     width, height, layers_amount,
                     0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
        glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
    }

// TODO: Add field of std::vector of each layer and save all data there
    void TextureArray::add_layer(int type, std::string file_name) {
        int w, h, nr_channels;

        stbi_set_flip_vertically_on_load(true);
        unsigned char *data = stbi_load(file_name.data(),
                                        &w, &h, &nr_channels, 0);

        if (w != width  || h != height) {
            std::cout << "Mismatch in texture resolutions" << std::endl;
        }

        if (type >= layers_amount) {
            std::cout << "Error!"
                      << "TextureType index is greater than the array size"
                      << std::endl;
            return;
        }

        glBindTexture(GL_TEXTURE_2D_ARRAY, id);
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0,
                        static_cast<GLint>(type), width, height,
                        1, GL_RGBA, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
    }

    void TextureArray::delete_texture() {
// TODO: if id != 0
        glDeleteTextures(1, &id);
        id = 0;
    }
} // namespace render

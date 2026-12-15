#pragma once

#include "texture_settings.hpp"
#include "glad.hpp"

#include <string>
#include <utility>
#include <vector>

namespace render {

class TextureArray {
    std::vector<std::pair<TileTypes, std::string>> textures = {};
    int width, height;
    int layers_amount;
    GLuint id = 0;

    public:
// TODO:
// Gig V move_* is noexcept
//       copy_* is = delete
// Delete comments at Big V 
    TextureArray(const int &&width_,
                 const int &&height_,
                 const int &&layers_amount_);         // Default ctor

    TextureArray(const TextureArray &rhs);            // Copy ctor
    TextureArray(TextureArray &&rhs);                 // Move ctor
    TextureArray &operator=(const TextureArray &rhs); // Copy assign
    TextureArray &operator=(TextureArray &&rhs);      // Move assign
    ~TextureArray();                                  // Dtor

    inline GLuint get_id() const;
    inline void get_size(int &w, int &h) const;
    inline int get_layers_amount() const;

    void add_layer(int type, std::string file_name);

    private:
    void init_texture_array();
    void delete_texture();
    bool is_layer_exist(TileTypes type);
};

inline GLuint TextureArray::get_id() const {
    return id;
}

inline void TextureArray::get_size(int &w, int &h) const {
    w = width;
    h = height;
}

inline int TextureArray::get_layers_amount() const {
    return layers_amount;
}

} // namespace render

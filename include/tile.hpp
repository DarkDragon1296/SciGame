#pragma once

#include "Triangle.hpp"
#include <array>

namespace gmt {

// TODO: Maybe it should be moved to Texture.hpp
enum class TileTypes {
    TT_NONE = -1,
    TT_PLANKS = 0,
    TT_STONE = 1
};

enum class TileProperties {
    TP_TILE_SIZE = 1,
    TP_CHUNK_SIZE = 8
};

struct Tile {
    TileTypes type{TileTypes::TT_NONE};
};

class Chunk {
    std::array<std::array<Tile,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)>,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)> tiles; // TODO: Why? I can use 1D array
    public:

    Chunk();

    inline void set(size_t x, size_t y, TileTypes type);
    inline TileTypes get(size_t x, size_t y);
    void append_to(TrData &tr_data);
};

inline void Chunk::set(size_t x, size_t y, TileTypes type) { // TODO: check if x and y > CHUNK_SIZE
    tiles[x][y].type = type;
}

inline TileTypes Chunk::get(size_t x, size_t y) {
    return tiles[x][y].type;
}

} // namespace gmt
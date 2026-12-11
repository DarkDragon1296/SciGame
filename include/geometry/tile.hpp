#pragma once

#include "Triangle.hpp"
#include "render/texture_settings.hpp"
#include <array>

namespace gmt {

enum class TileProperties {
    TP_TILE_SIZE = 1,
    TP_CHUNK_SIZE = 8
};

struct Tile {
    render::TileTypes type{render::TileTypes::NONE};
};

struct TileData {
    std::array<TrData, 2> data;
};

class Chunk {
    std::array<std::array<Tile,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)>,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)> tiles; // TODO: Why? I can use 1D array
    public:

    Chunk();

    inline void set(size_t x, size_t y, render::TileTypes type);
    inline render::TileTypes get(size_t x, size_t y);
    void append_to(TrData &tr_data);
};

inline void Chunk::set(size_t x, size_t y, render::TileTypes type) { // TODO: check if x and y > CHUNK_SIZE
    tiles[x][y].type = type;
}

inline render::TileTypes Chunk::get(size_t x, size_t y) {
    return tiles[x][y].type;
}

} // namespace gmt
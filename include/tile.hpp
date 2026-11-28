// TODO: rename file
#pragma once

#include "Triangle.hpp"
#include <array>

namespace gmt {

enum class TileTypes {
    TT_NONE,
    TT_GREEN,
    TT_RED
};

enum class TileProperties {
    TP_TILE_SIZE = 1,
    TP_CHUNK_SIZE = 8
};

struct Tile { // TODO: add rotation, animation
    TileTypes type{TileTypes::TT_NONE};
};

class Chunk {
    std::array<std::array<Tile,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)>,
               static_cast<size_t>(TileProperties::TP_CHUNK_SIZE)> tiles;

    public:

    Chunk() : tiles{} {}

    inline void set(size_t x, size_t y, TileTypes type);
    inline TileTypes get(size_t x, size_t y);
    inline void append_to(TrData &tr_data);
};

inline void Chunk::set(size_t x, size_t y, TileTypes type) { // TODO: check if x and y > CHUNK_SIZE
    tiles[x][y].type = type;
}

inline TileTypes Chunk::get(size_t x, size_t y) {
    return tiles[x][y].type;
}

inline void Chunk::append_to(TrData &tr_data) {
    const float TS = static_cast<float>(TileProperties::TP_TILE_SIZE);
    const size_t CS = static_cast<size_t>(TileProperties::TP_CHUNK_SIZE);
    Triangle tr;

    for (size_t i = 0; i < CS; i++) {
        for (size_t j = 0; j < CS; j++) {
            if (tiles[i][j].type != TileTypes::TT_NONE) {
                float i_f = static_cast<float>(i);
                float j_f = static_cast<float>(j);

                tr.dots[0] = glm::vec3(TS * (i_f + 0.5f),
                                       TS * (j_f - 0.5f), 0.0f);
                tr.dots[1] = glm::vec3(TS * (i_f - 0.5f),
                                       TS * (j_f + 0.5f), 0.0f);
                tr.dots[2] = glm::vec3(TS * (i_f - 0.5f),
                                       TS * (j_f - 0.5f), 0.0f);
                tr_data.push_tr(tr);

                tr.dots[2] = glm::vec3(TS * (i_f + 0.5f),
                                       TS * (j_f + 0.5f), 0.0f);
                tr_data.push_tr(tr);
            }
        }
    }
}

} // namespace gmt
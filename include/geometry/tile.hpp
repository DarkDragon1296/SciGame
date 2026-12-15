#pragma once

#include "Triangle.hpp"
#include "render/texture_settings.hpp"
#include <array>
#include <vector>

namespace gmt {

enum class TileProperties {
    TILE_SIZE = 1,
    CHUNK_SIZE = 8
};

struct TileInfo {
    render::TileTypes type{render::TileTypes::NONE};
};

struct TileData {
    std::array<Triangle, 2> tr;
};

class Chunk {
    int chunk_pos_x{}, chunk_pos_y{};
    std::vector<TileInfo> info{static_cast<size_t>(TileProperties::CHUNK_SIZE) *
                               static_cast<size_t>(TileProperties::CHUNK_SIZE)};

    std::vector<TileData> data{static_cast<size_t>(TileProperties::CHUNK_SIZE) *
                               static_cast<size_t>(TileProperties::CHUNK_SIZE)};
    public:

    Chunk();

    void set_chunk_pos(int x, int y);
    void set_tile(size_t x, size_t y, render::TileTypes type);
    render::TileTypes get_type(size_t x, size_t y) const; // TODO: rename to "get_tile_type"
    void append_to(std::vector<TileData> &tile_data_dest) const; // TODO: it should be smarter,
                                                                 //       add smart checking of
                                                                 //       changes

    private:
    void calc_tile(size_t x, size_t y);
};

// TODO: I want to see class of Level or Map
//       it should to contain array of chunks, checking of their changing,
//       smart changes upload etc

} // namespace gmt
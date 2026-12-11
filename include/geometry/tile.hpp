#pragma once

#include "Triangle.hpp"
#include "render/texture_settings.hpp"
#include <array>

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

// TODO: add chunk_coords
class Chunk {
    std::array<TileInfo,
               static_cast<size_t>(TileProperties::CHUNK_SIZE) *
               static_cast<size_t>(TileProperties::CHUNK_SIZE)> info{};

    std::array<TileData,
               static_cast<size_t>(TileProperties::CHUNK_SIZE) *
               static_cast<size_t>(TileProperties::CHUNK_SIZE)> data{};

    public:

    Chunk();

    void set(size_t x, size_t y, render::TileTypes type);
    render::TileTypes get_type(size_t x, size_t y) const;
    void append_to(std::vector<TileData> &tile_data_dest) const;

    private:
    void calc_tile(size_t x, size_t y);
};

} // namespace gmt
#include "geometry/tile.hpp"

namespace gmt {

Chunk::Chunk() {
    const size_t CHUNK_SZ = static_cast<size_t>(TileProperties::CHUNK_SIZE);
    for (size_t i = 0; i < CHUNK_SZ * CHUNK_SZ; i++)
        info[i].type = render::TileTypes::NONE;
}

void Chunk::set(size_t x, size_t y, render::TileTypes type) {
    const size_t CHUNK_SZ = static_cast<size_t>(TileProperties::CHUNK_SIZE);

    info[x + y * CHUNK_SZ].type = type;
    calc_tile(x, y);
}

render::TileTypes Chunk::get_type(size_t x, size_t y) const {
    const size_t CHUNK_SZ = static_cast<size_t>(TileProperties::CHUNK_SIZE);
    return info[x + y * CHUNK_SZ].type;
}

void Chunk::append_to(std::vector<TileData> &tile_data_dest) const {
    tile_data_dest.insert(tile_data_dest.end(), data.begin(), data.end());
}

void Chunk::calc_tile(size_t x, size_t y) {
    const float TILE_SZ = static_cast<float>(TileProperties::TILE_SIZE);
    const size_t CHUNK_SZ = static_cast<size_t>(TileProperties::CHUNK_SIZE);

    size_t index = x + y * CHUNK_SZ;

    for (size_t i = 0; i < 2; i++) {
        for (size_t j = 0; j < 3; j++) {
            data[index].tr[i].dots[j].layer = static_cast
                                              <float>(info[index].type);
        }
    }

    data[index].tr[0].dots[0].texture_pos = glm::vec2(0.0f, 0.0f);
    data[index].tr[0].dots[1].texture_pos = glm::vec2(0.0f, 1.0f);
    data[index].tr[0].dots[2].texture_pos = glm::vec2(1.0f, 0.0f);
    data[index].tr[1].dots[0].texture_pos = glm::vec2(1.0f, 1.0f);
    data[index].tr[1].dots[1].texture_pos = glm::vec2(1.0f, 0.0f);
    data[index].tr[1].dots[2].texture_pos = glm::vec2(0.0f, 1.0f);

    float x_f = static_cast<float>(x);
    float y_f = static_cast<float>(y);

    data[index].tr[0].dots[0].pos = glm::vec3(x_f, y_f, 0.0f);
    data[index].tr[0].dots[1].pos = glm::vec3(x_f, y_f + TILE_SZ, 0.0f);
    data[index].tr[0].dots[2].pos = glm::vec3(x_f + TILE_SZ, y_f, 0.0f);
    data[index].tr[1].dots[0].pos = glm::vec3(x_f + TILE_SZ,
                                              y_f + TILE_SZ, 0.0f);
    data[index].tr[1].dots[1].pos = glm::vec3(x_f + TILE_SZ, y_f, 0.0f);
    data[index].tr[1].dots[2].pos = glm::vec3(x_f, y_f + TILE_SZ, 0.0f);
}

} // namespace gmt
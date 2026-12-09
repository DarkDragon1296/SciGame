#include "tile.hpp"

namespace gmt {

Chunk::Chunk() : tiles{} {}

void Chunk::append_to(TrData &tr_data) {
    const float TS = static_cast<float>(TileProperties::TP_TILE_SIZE);
    const size_t CS = static_cast<size_t>(TileProperties::TP_CHUNK_SIZE);
    Triangle tr;

    for (size_t i = 0; i < CS; i++) {
        for (size_t j = 0; j < CS; j++) {
            if (tiles[i][j].type != TileTypes::TT_NONE) {
                float i_f = static_cast<float>(i);
                float j_f = static_cast<float>(j);

                tr.dots[0].texture_pos = glm::vec2(1.0f, 0.0f);
                tr.dots[1].texture_pos = glm::vec2(0.0f, 1.0f);
                tr.dots[2].texture_pos = glm::vec2(0.0f, 0.0f);

                tr.dots[0].pos = glm::vec3(TS * (i_f + 0.5f),
                                           TS * (j_f - 0.5f), 0.0f);
                tr.dots[1].pos = glm::vec3(TS * (i_f - 0.5f),
                                           TS * (j_f + 0.5f), 0.0f);
                tr.dots[2].pos = glm::vec3(TS * (i_f - 0.5f),
                                           TS * (j_f - 0.5f), 0.0f);

                tr_data.push_tr(tr);

                tr.dots[2].texture_pos = glm::vec2(1.0f, 1.0f);
                tr.dots[2].pos = glm::vec3(TS * (i_f + 0.5f),
                                           TS * (j_f + 0.5f), 0.0f);

                tr_data.push_tr(tr);
            }
        }
    }
}

} // namespace gmt
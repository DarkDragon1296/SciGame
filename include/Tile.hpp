// TODO: rename file
#pragma once

#include "Triangle.hpp"

namespace gmt {

enum TileTypes {
    TT_GREEN,
    TT_RED
};

enum TileProperties {
    TP_TILE_SIZE = 1,
    TP_CHUNK_SIZE = 8
};

struct Tile {
    TileTypes type;
};

class Chunk {
    public:
    Tile tile[TP_CHUNK_SIZE][TP_CHUNK_SIZE];
    
    void append_to(TrData &tr_data) {
        
    }
};

} // namespace gmt
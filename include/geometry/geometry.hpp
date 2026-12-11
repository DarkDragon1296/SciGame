#pragma once

#include "Polygon.hpp"
#include "tile.hpp"

namespace gmt { 

struct ObjsData { // TODO: I think that it should have different types of data
    TrData tr_data; // TODO: del
    std::vector<TileData> tiles;
};

} // namespace gmt
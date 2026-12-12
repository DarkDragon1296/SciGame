#pragma once

#include "Polygon.hpp"
#include "tile.hpp"
#include "entity_geometry.hpp"

namespace gmt { 

enum class TrPerObj {
    TILE = 2,
    ENTITY = 2
};

struct ObjsData {
    std::vector<TileData> tiles;
    std::vector<EntityData> entities;
};

} // namespace gmt
#pragma once

#include "Polygon.hpp"
#include "tile.hpp"
#include "entity_geometry.hpp"

namespace gmt { 

struct ObjsData {
    std::vector<EntityData> entities;
    std::vector<TileData> tiles;
};

} // namespace gmt
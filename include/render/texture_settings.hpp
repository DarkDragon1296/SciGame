#pragma once

namespace render
{

enum class TextureParameters {
    SPRITE_RESOLUTION = 16 // TODO: rename to "TILE_RESOLUTION"
};

enum class TileTypes {
    NONE = -1,
    PLANKS,
    STONE,
    AMOUNT // Must be the last element
};

enum class EntityTypes {
    NONE = -1,
    PLAYER,
    AMOUNT // Must be the last element
};

} // namespace render
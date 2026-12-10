#pragma once

namespace render
{

enum class TextureParameters {
    SPRITE_RESOLUTION = 16
};

enum class TextureTypes {
    NONE = -1,
    PLANKS,
    STONE,
    AMOUNT // Must be the last element
};

} // namespace render
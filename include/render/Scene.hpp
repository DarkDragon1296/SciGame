#pragma once

#include "geometry/geometry.hpp"
#include "render/Shader.hpp"
#include "Window.hpp"
#include "Player.hpp"
#include "render/Renderer.hpp"
#include "render/TextureArray.hpp"

namespace render // TODO: rename to "namespace scene"
{

class Scene {
    player::Player player{glm::vec2(0.0f, 0.0f)};
    Renderer renderer;
    //gmt::ObjsData data{};

// TODO: I'd want to see that field at timer
//       and process_logic() should takes const ref of Timer
    size_t frame_number;

// TODO: I'd want to move all TextureArrays to some struct (or class) to reduce
//       amount of variables with that
    TextureArray tile_tex_arr{static_cast
                              <int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast
                              <int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast<int>(TileTypes::AMOUNT)};

    TextureArray entity_tex_arr{static_cast
                                <int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast
                                <int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast<int>(TileTypes::AMOUNT)};

    gmt::Chunk chunk{}; // TODO: tmp
    public:
    Scene(Shader &&shader_);

    void set_shader();
    void process_logic(GLFWwindow *window, float delta_time);
    void update();
    void render(Window &window);

    private:
    void init_player();
    void init_tiles();
    void init_textures();
    void init_objs_data();
};

} // namespace render

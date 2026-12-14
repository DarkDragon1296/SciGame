#pragma once

#include "geometry/geometry.hpp"
#include "render/Shader.hpp"
#include "Window.hpp"
#include "Player.hpp"
#include "render/Renderer.hpp"
#include "render/TextureArray.hpp"

namespace render // TODO: namespace scene
{

class Scene {
    player::Player player{glm::vec2(0.0f, 0.0f)};
    Renderer renderer;
    gmt::ObjsData data{};
    size_t frame_number; // TODO: move to timer

    TextureArray tile_tex_arr{static_cast // TODO: remove
                              <int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast
                              <int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast<int>(TileTypes::AMOUNT)};

    TextureArray entity_tex_arr{static_cast
                                <int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast
                                <int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast<int>(TileTypes::AMOUNT)};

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

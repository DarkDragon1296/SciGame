#include "render/Scene.hpp"

namespace render
{

Scene::Scene(Shader &&shader_)
    : renderer{std::move(shader_), player.camera}
{
    init_player();
    init_textures();
}

void Scene::process_logic(GLFWwindow *window, float delta_time) {
    player::process_input(window, player, delta_time);
}

void Scene::update() {

    gmt::Chunk chunk; // TODO: tmp
    chunk.set_chunk_pos(0, 0);
    const size_t CS = static_cast<size_t>(gmt::TileProperties::CHUNK_SIZE);
    for (size_t i = 0; i < CS; i++) {
        for (size_t j = 0; j < CS; j++) {
            if (i * i + j * j < CS * CS) {
                if (i < j) {
                    chunk.set_tile(i, j, TileTypes::PLANKS);
                } else {
                    chunk.set_tile(i, j, TileTypes::STONE);
                }
            }
        }
    }

    data.entities.clear();
    data.tiles.clear();

    player.entity.append_to(data.entities); // TODO: It's not good, too slow
    chunk.append_to(data.tiles);
    renderer.set_entities(data.entities);
    renderer.set_tiles(data.tiles);
}

void Scene::render(Window &window) {
    renderer.clear();
    renderer.update_viewport(window, player.camera);
    renderer.draw(player.camera, tile_tex_arr.get_id(),
                                 entity_tex_arr.get_id());
}

void Scene::init_player() {
    player.camera.set_zoom(7.5f);
}

void Scene::init_textures() {
// TODO: add default checking of size of array
    tile_tex_arr.add_layer(static_cast<int>(TileTypes::PLANKS),
                           "textures/planks_1.png");
    tile_tex_arr.add_layer(static_cast<int>(TileTypes::STONE),
                           "textures/stone_1.png");

    entity_tex_arr.add_layer(static_cast<int>(EntityTypes::PLAYER),
                             "textures/person_1.png");
}

} // namespace render

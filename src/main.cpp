#include "render/Renderer.hpp"
#include "render/TextureArray.hpp"
#include "render/texture_settings.hpp"
#include "Player.hpp"
#include "Window.hpp"
#include "Timer.hpp"

#include "stb_image.hpp"

#include <iostream>

const char *vshader_path = "src/shaders/vertex_shader.vs";
const char *fshader_path = "src/shaders/fragment_shader.fs";

using namespace render;
using namespace player;
using namespace timer;
using namespace gmt;

int run_app();

/* TODO: Add lua scripts (~ o ~) */

int main() {
    if (glfwInit() == GLFW_FALSE) {
        std::cout << "Failed to inialialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }

    int exit_code = run_app();
    glfwTerminate();
    return exit_code;
}

int run_app() {
    ObjsData objs{};

// TODO: I'd add some class of all scene

    std::optional<Window> opt = Window::create(WINDOW_INIT_WIDTH,
                                               WINDOW_INIT_HEIGHT, "SciGame",
                                               AspectRatio::AR_16_9);

    if (!opt.has_value()) {
        std::cout << "Failed to initialize window" << std::endl;
        return EXIT_FAILURE;
    }

    Window &window = *opt;

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return EXIT_FAILURE;
    }

    player::Player player(glm::vec2{0.0f, 0.0f});

    // TODO: tmp
    #if 1
    Chunk chunk; // TODO: tmp
    chunk.set_chunk_pos(0, 0);
    const size_t CS = static_cast<size_t>(TileProperties::CHUNK_SIZE);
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

    chunk.append_to(objs.tiles);
    #endif

    Entity entity(glm::vec2(0.0f, 0.0f), EntityTypes::PLAYER);
    entity.set_size(1.0f, 1.0f);
    entity.append_to(objs.entities);

    Renderer renderer = {
        Shader{vshader_path, fshader_path},
        player.camera
    };

    renderer.set_tiles(objs.tiles);
    player.camera.set_zoom(5.0f);

    Timer timer;

// TODO: add default checking of it
    GLint max_layers, max_size;
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &max_layers);
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_size);
    std::cout << "Max layers = "         << max_layers <<
                 ", max texture size = " << max_size << std::endl;

    TextureArray tile_tex_arr(static_cast<int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast<int>(TextureParameters::SPRITE_RESOLUTION),
                              static_cast<int>(TileTypes::AMOUNT));

    tile_tex_arr.add_layer(static_cast<int>(TileTypes::PLANKS),
                           "textures/planks_1.png");
    tile_tex_arr.add_layer(static_cast<int>(TileTypes::STONE),
                           "textures/stone_1.png");

    TextureArray entity_tex_arr(static_cast<int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast<int>(TextureParameters::SPRITE_RESOLUTION),
                                static_cast<int>(TileTypes::AMOUNT));

    entity_tex_arr.add_layer(static_cast<int>(EntityTypes::PLAYER),
                             "textures/person_1.png");


    while (!glfwWindowShouldClose(window.get())) {
        timer.update_accumulator();

        objs.entities.clear();

        while(timer.can_step()) {
            process_input(window, player, timer.get_delta_time());
            timer.take_step();
        }

        player.entity.append_to(objs.entities);
        renderer.set_entities(objs.entities);

        renderer.clear();
        renderer.update_camera(window, player.camera);
        renderer.draw(player.camera, tile_tex_arr.get_id(), entity_tex_arr.get_id());

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }

    return EXIT_SUCCESS;
}
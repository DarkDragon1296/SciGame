#include "Renderer.hpp"
#include "Player.hpp"
#include "Window.hpp"
#include "Texture.hpp"

#include <algorithm>
#include <iostream>

const char *vshader_path = "src/shaders/vertex_shader.vs";
const char *fshader_path = "src/shaders/fragment_shader.fs";

using namespace render;
using namespace player;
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
    Chunk chunk; // TODO: tmp
    ObjsData objs{};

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
    const size_t CS = static_cast<size_t>(TileProperties::TP_CHUNK_SIZE);
    for (size_t i = 0; i < CS; i++) {
        for (size_t j = 0; j < CS; j++) {
            if (i * i + j * j < CS * CS)
                chunk.set(i, j, TileTypes::TT_PLANKS);
        }
    }
    #endif

    Texture texture("textures/planks_1.png");
    texture.set("textures/stone_1.png");

    chunk.append_to(objs.tr_data);

    Renderer renderer = {
        std::move(objs.tr_data.move_tr()),
        Shader{vshader_path, fshader_path},
        player.camera
    };

    player.camera.set_zoom(5.0f);

    const double FIXED_DT = 1.0f / 60.0f;
    double previous_time = glfwGetTime();
    double accumulator = 0.0f;

    while (!glfwWindowShouldClose(window.get())) {
        double current_time = glfwGetTime();
        double frame_time = current_time - previous_time;
        previous_time = current_time;
        frame_time = std::min(frame_time, static_cast<double>(0.25f));
        accumulator += frame_time;

        glfwPollEvents();

        while(accumulator >= FIXED_DT) {
            process_input(window, player, static_cast<float>(FIXED_DT));
            accumulator -= FIXED_DT;
        }

        renderer.clear();
        renderer.update_camera(window, player.camera);
        renderer.draw(player.camera, texture.get());

        glfwSwapBuffers(window.get());
    }

    return EXIT_SUCCESS;
}
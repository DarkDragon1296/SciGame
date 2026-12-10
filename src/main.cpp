#include "Renderer.hpp"
#include "Player.hpp"
#include "Window.hpp"
#include "Texture.hpp"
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
            if (i * i + j * j < CS * CS) {
                chunk.set(i, j, TileTypes::TT_STONE);
            } else {
                chunk.set(i, j, TileTypes::TT_PLANKS);
            }
        }
    }
    #endif

    //Texture texture_1("textures/planks_1.png");
    //Texture texture_2("textures/stone_1.png");

    chunk.append_to(objs.tr_data);

    Renderer renderer = {
        std::move(objs.tr_data.move_tr()),
        Shader{vshader_path, fshader_path},
        player.camera
    };

    player.camera.set_zoom(5.0f);

    Timer timer;

// TODO: add default checking of it
    GLint max_layers, max_size;
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &max_layers);
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_size);
    std::cout << "Max layers = "         << max_layers <<
                 ", max texture size = " << max_size << std::endl;

// TODO: I should use GL_RGBA8
// TODO: TEXTURE ARRAY:

    int width, height, nr_channels;
    unsigned char *data_1 = stbi_load("textures/planks_1.png", &width, &height, &nr_channels, 0);
    unsigned char *data_2 = stbi_load("textures/stone_1.png", &width, &height, &nr_channels, 0);

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA, width, height, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glBindTexture(GL_TEXTURE_2D_ARRAY, 0); // unbind

    glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, static_cast<GLint>(TileTypes::TT_PLANKS), width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, data_1);
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, static_cast<GLint>(TileTypes::TT_STONE), width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, data_2);

    stbi_image_free(data_1);
    stbi_image_free(data_2);

    while (!glfwWindowShouldClose(window.get())) {
        timer.update_accumulator();

        while(timer.can_step()) {
            process_input(window, player, timer.get_delta_time());
            timer.take_step();
        }

        renderer.clear();
        renderer.update_camera(window, player.camera);
        renderer.draw(player.camera, texture);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }

    return EXIT_SUCCESS;
}
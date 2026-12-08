#include "Renderer.hpp"
#include "Player.hpp"
#include "Window.hpp"

#include "stb_image.hpp"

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
    #if 0
    const size_t CS = static_cast<size_t>(TileProperties::TP_CHUNK_SIZE);
    for (size_t i = 0; i < CS; i++) {
        for (size_t j = 0; j < CS; j++) {
            if (i * i + j * j < CS * CS)
                chunk.set(i, j, TileTypes::TT_GREEN);
        }
    }
    #endif

    // TODO: I prefer another style
    float vertices[] = {
        // positions          // colors           // texture coords
         0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f, // top right
         0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f, // bottom right
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f  // bottom left
    };

    Triangle tr;
#if 0
    tr.depth = 0.0f;
    tr.dots[0] = glm::vec2(0.0f, 0.0f);
    tr.dots[1] = glm::vec2(1.0f, 0.0f);
    tr.dots[2] = glm::vec2(0.0f, 1.0f);
    tr.dots[0] = glm::vec2(0.0f, 0.0f);
    tr.texture[0] = glm::vec2(0.0f, 0.0f);
    tr.texture[1] = glm::vec2(1.0f, 0.0f);
    tr.texture[2] = glm::vec2(0.0f, 1.0f);
    tr.colors[0] = glm::vec3(1.0f, 0.0f, 0.0f);
    tr.colors[1] = glm::vec3(0.0f, 1.0f, 0.0f);
    tr.colors[2] = glm::vec3(0.0f, 0.0f, 1.0f);
#endif

    tr.dots[0].pos = glm::vec3(0.0f, 0.0f, 0.0f);
    tr.dots[1].pos = glm::vec3(1.0f, 0.0f, 0.0f);
    tr.dots[2].pos = glm::vec3(0.0f, 1.0f, 0.0f);

    objs.tr_data.push_tr(tr);

    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nr_channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load("textures/blue.png", &width, &height, &nr_channels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture" << std::endl;
    }

    stbi_image_free(data);

    chunk.append_to(objs.tr_data);

    Renderer renderer = {
        std::move(objs.tr_data.move_tr()),
        Shader{vshader_path, fshader_path},
        player.camera
    };

    player.camera.set_zoom(5.0f);

    while (!glfwWindowShouldClose(window.get())) {
        process_input(window, player);

        renderer.clear();
        renderer.update_camera(window, player.camera);
        renderer.draw(player.camera);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }

    return EXIT_SUCCESS;
}
#include "Renderer.hpp"
#include "Player.hpp"
#include "Window.hpp"
#include <iostream>

const char *vshader_path = "src/shaders/vertex_shader.vs";
const char *fshader_path = "src/shaders/fragment_shader.fs";

using namespace render;
using namespace player;
using namespace gmt;

int run_app();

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
    Triangle tr1{};
    tr1.dots[0] = glm::vec3(0.0f, 0.0f, 0.0f);
    tr1.dots[1] = glm::vec3(1.0f, 0.0f, 0.0f);
    tr1.dots[2] = glm::vec3(0.0f, 1.0f, 0.0f);
    Triangle tr2{};
    tr2.dots[0] = glm::vec3(1.0f, 1.0f, 0.0f);
    tr2.dots[1] = glm::vec3(1.0f, 0.0f, 0.0f);
    tr2.dots[2] = glm::vec3(0.0f, 1.0f, 0.0f);

    ObjsData objs{};
    objs.tr_data.push_tr(tr1);
    objs.tr_data.push_tr(tr2);

    std::optional<Window> opt = Window::create(WINDOW_INIT_WIDTH,
                                               WINDOW_INIT_HEIGHT, "SciGame",
                                               HDTV::HDTV_16_9);

    if (!opt.has_value()) {
        std::cout << "Failed to initialize window" << std::endl;
        return EXIT_FAILURE;
    }

    Window &window = *opt;

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return EXIT_FAILURE;
    }

    player::Player player = {
        Camera{},
        glm::vec3{}
    };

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
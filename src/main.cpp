#include "render/Scene.hpp"
#include "Window.hpp"
#include "Timer.hpp"

#include "stb_image.hpp"

#include <iostream>

// TODO: char *?
const char *vshader_path = "src/shaders/vertex_shader.vs";
const char *fshader_path = "src/shaders/fragment_shader.fs";

using namespace render;
using namespace timer;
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

    std::cout << GLM_VERSION << std::endl;
    std::cout << glfwGetVersionString() << std::endl;

    #if 0
        glfwSwapInterval(0);
    #endif

    float time;
    const int iterations = 10000;
    Timer timer;
    Scene scene(Shader{vshader_path, fshader_path});

    while (!glfwWindowShouldClose(window.get())) {
        timer.update_accumulator();

        while(timer.can_step()) {
            scene.process_logic(window.get(), timer.get_delta_time());
            timer.take_step();
        }

        if (timer.get_frames() % iterations == iterations - 1) {
            std::cout << static_cast<float>(iterations - 1) / time
                      << "\n" << std::flush;
            time = 0.0f;
        } else {
            time += timer.get_frame_time();
        }

        scene.update();
        scene.render(window);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }

    return EXIT_SUCCESS;
}
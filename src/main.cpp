#include "Window.hpp"
#include <iostream>

using namespace render;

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
    std::optional<Window> opt = Window::create(WIDTH, HEIGHT, "triangles");
    return 0;
}
#include "Camera.hpp"

#include <GLFW/glfw3.h>

namespace render {

void process_input(Window &window, Camera &cam) {
    if (glfwGetKey(window.get(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window.get(), true);

    glm::vec3 mv_dir(0.0f);
    glm::vec3 up = cam.get_up();
    glm::vec3 right = cam.get_right();

    if (glfwGetKey(window.get(), GLFW_KEY_W) == GLFW_PRESS)
        mv_dir += up;
    if (glfwGetKey(window.get(), GLFW_KEY_S) == GLFW_PRESS)
        mv_dir -= up;
    if (glfwGetKey(window.get(), GLFW_KEY_D) == GLFW_PRESS)
        mv_dir += right;
    if (glfwGetKey(window.get(), GLFW_KEY_A) == GLFW_PRESS)
        mv_dir -= right;

    if (glm::length(mv_dir) > 0.001f)
        cam.mv(cam.get_speed() * glm::normalize(mv_dir)); // TODO: (*) add multiplier (frame_time / 1s)
                                                          // use glfwGetTime()
}

}
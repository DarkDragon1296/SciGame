#include "Player.hpp"
#include <GLFW/glfw3.h>

namespace player {

void process_input(render::Window &window, Player &player) {
    if (glfwGetKey(window.get(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window.get(), true);

    glm::vec3 mv_dir(0.0f);
    glm::vec3 up = player.camera.get_up();
    glm::vec3 right = player.camera.get_right();

    if (glfwGetKey(window.get(), GLFW_KEY_W) == GLFW_PRESS)
        mv_dir += up;
    if (glfwGetKey(window.get(), GLFW_KEY_S) == GLFW_PRESS)
        mv_dir -= up;
    if (glfwGetKey(window.get(), GLFW_KEY_D) == GLFW_PRESS)
        mv_dir += right;
    if (glfwGetKey(window.get(), GLFW_KEY_A) == GLFW_PRESS)
        mv_dir -= right;

    if (glm::length(mv_dir) > 0.001f)
        player.camera.mv(player.get_speed() * glm::normalize(mv_dir)); // TODO: (*) add multiplier (frame_time / 1s)
                                                                       // use glfwGetTime()
}

} // namespace player
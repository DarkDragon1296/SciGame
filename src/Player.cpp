#include "Player.hpp"
#include <GLFW/glfw3.h>

namespace player {

// TODO: rewrite to player
// TODO: connect camera and player
// TODO: add ability to read clicks
// TODO: add enum to different keys (like KEYS_MOVE_UP = GLWF_KEY_W)
void process_input(render::Window &window, Player &player) {
    if (glfwGetKey(window.get(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window.get(), true);

    glm::vec2 mv_dir(0.0f);
    glm::vec2 up{0.0f, 1.0f};
    glm::vec2 right{1.0f, 0.0f};

    if (glfwGetKey(window.get(), GLFW_KEY_W) == GLFW_PRESS)
        mv_dir += up;
    if (glfwGetKey(window.get(), GLFW_KEY_S) == GLFW_PRESS)
        mv_dir -= up;
    if (glfwGetKey(window.get(), GLFW_KEY_D) == GLFW_PRESS)
        mv_dir += right;
    if (glfwGetKey(window.get(), GLFW_KEY_A) == GLFW_PRESS)
        mv_dir -= right;

    if (glfwGetKey(window.get(), GLFW_KEY_SPACE) == GLFW_PRESS)
        player.camera.set_zoom(1.015f * player.camera.get_zoom());
    if (glfwGetKey(window.get(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        player.camera.set_zoom(1.0f / 1.015f * player.camera.get_zoom());

    if (glm::length(mv_dir) > 0.001f)
        player.camera.mv(player.get_speed() * glm::normalize(mv_dir)); // TODO: (*) add multiplier (frame_time / 1s)
                                                                       // use glfwGetTime()
}

} // namespace player
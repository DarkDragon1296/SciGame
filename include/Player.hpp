#pragma once

#include "Camera.hpp"
#include "Window.hpp"

namespace player {

class Player { // TODO: add constructor
    public:
    render::Camera camera;
    glm::vec3 pos{0.0f, 0.0f, 0.0f}; //TODO: Rewrite to 2d
    float speed{0.1f};

    inline void mv(glm::vec3 vec);
    inline void tp(glm::vec3 vec);
    inline void set_speed(float speed_);
    inline float get_speed() const;
};

void process_input(render::Window &window, Player &player);

inline void Player::mv(glm::vec3 vec) {
    pos += vec;
}

inline void Player::tp(glm::vec3 vec) {
    pos = vec;
}

inline void Player::set_speed(float speed_) {
    speed = speed_;
}

inline float Player::get_speed() const {
    return speed;
}

} // namespace player

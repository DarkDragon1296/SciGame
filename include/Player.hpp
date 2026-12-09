#pragma once

#include "Camera.hpp"
#include "Window.hpp"

namespace player {

class Player {
    glm::vec2 pos;
    float speed;

    public:
    render::Camera camera; // TODO: hide to private

    // TODO: .cpp
    Player(glm::vec2 &&pos_) : pos{pos_}, speed{5.0f}, camera {pos_} {}

    inline void mv(glm::vec2 vec);
    inline void tp(glm::vec2 vec);
    inline void set_speed(float speed_);
    inline float get_speed() const;
};

void process_input(render::Window &window, Player &player,
                   const float delta_time);

inline void Player::mv(glm::vec2 vec) {
    pos += vec;
}

inline void Player::tp(glm::vec2 vec) {
    pos = vec;
}

inline void Player::set_speed(float speed_) {
    speed = speed_;
}

inline float Player::get_speed() const {
    return speed;
}

} // namespace player

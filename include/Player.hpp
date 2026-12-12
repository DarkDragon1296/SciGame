#pragma once

#include "Camera.hpp"
#include "Window.hpp"
#include "geometry/entity_geometry.hpp"

namespace player {

class Player {
    glm::vec2 pos;
    float speed;

    public:
    render::Camera camera;
    gmt::Entity entity; // Must be a derived class

// TODO: .cpp
    Player(const glm::vec2 &pos_)
        : pos{pos_}, speed{5.0f}, camera{pos_},
          entity{pos_, render::EntityTypes::PLAYER}
{
    entity.set_size(1.0f, 1.0f);
}

    inline void mv(glm::vec2 vec);
    inline void tp(glm::vec2 vec);
    inline void set_speed(float speed_);
    inline float get_speed() const;
};

void process_input(render::Window &window, Player &player,
                   const float delta_time);

inline void Player::mv(glm::vec2 vec) { // TODO: not inline
    pos += vec;
    camera.tp(pos); // TODO: make camera movement smarter
    entity.set_pos(pos);
}

inline void Player::tp(glm::vec2 vec) { // TODO: mot inline
    pos = vec;
    camera.tp(pos);
    entity.set_pos(pos);
}

inline void Player::set_speed(float speed_) {
    speed = speed_;
}

inline float Player::get_speed() const {
    return speed;
}

} // namespace player

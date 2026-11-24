#pragma once

#include "Window.hpp"
#include <glm/ext.hpp>

namespace render {

class Camera {
    float zoom{1.0f};

    glm::vec3 abs_up{0.0f, 1.0f, 0.0f};
    glm::vec3 target{0.0f, 0.0f, 1.0f}; // TODO: del
    glm::vec3 pos   {0.0f, 0.0f, 10.0f};
    glm::vec3 dir;
    glm::vec3 right;
    glm::vec3 up;
    glm::mat4 view;

    public:
    float speed{0.1f};
    Camera() :   dir(glm::normalize(target - pos)),
               right(glm::normalize(glm::cross(dir, abs_up))),
                  up(glm::normalize(glm::cross(right, dir))),
                view(glm::lookAt(pos, pos + dir, up)) {}

    inline const glm::vec3 &get_pos() const;
    inline const glm::vec3 &get_up() const;
    inline const glm::vec3 &get_right() const;
    inline const glm::mat4 &get_view_mat() const;
    inline float get_speed() const;
    inline void set_speed(float speed_);
    inline float get_zoom() const;
    inline void set_zoom(float zoom_);
    inline void mv(glm::vec3 vec);
    inline void tp(glm::vec3 vec);
};

void process_input(Window &window, Camera &cam);

inline const glm::vec3 &Camera::get_pos() const {
    return pos;
}

inline const glm::vec3 &Camera::get_up() const {
    return abs_up;
}

inline const glm::vec3 &Camera::get_right() const {
    return right;
}

inline const glm::mat4 &Camera::get_view_mat() const {
    return view;
}

inline float Camera::get_speed() const {
    return speed;
}

inline void Camera::set_speed(float speed_) {
    speed = speed_;
}

inline float Camera::get_zoom() const {
    return zoom;
}

inline void Camera::set_zoom(float zoom_) {
    zoom = zoom_;
}

inline void Camera::mv(glm::vec3 vec) {
    pos += vec;
    view = glm::lookAt(pos, pos + dir, up); 
}

inline void Camera::tp(glm::vec3 vec) {
    pos = vec;
    view = glm::lookAt(pos, pos + dir, up); 
}

}
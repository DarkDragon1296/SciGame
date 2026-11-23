#pragma once

#include "Window.hpp"
#include <glm/ext.hpp>

namespace render {

class Camera {
    float speed{0.1f};
    float zoom{1.0f};

    glm::vec3 abs_up{0.0f, 1.0f, 0.0f};
    glm::vec3 target{0.0f, 0.0f, 1.0f}; // TODO: del
    glm::vec3 pos   {0.0f, 0.0f, 10.0f};
    glm::vec3 dir;
    glm::vec3 right;
    glm::vec3 up;
    glm::mat4 view;

    public:
    Camera() :   dir(glm::normalize(target - pos)),
               right(glm::normalize(glm::cross(dir, abs_up))),
                  up(glm::normalize(glm::cross(right, dir))),
                view(glm::lookAt(pos, pos + dir, up)) {}

    inline const glm::vec3 get_up() {
        return abs_up;
    }

    inline const glm::vec3 get_right() {
        return right;
    }

    inline const glm::mat4 &get_view_mat() const {
        return view;
    }

    inline const float &get_speed() const {
        return speed;
    }

    inline void mv(glm::vec3 mv) {
        pos += mv;
        view = glm::lookAt(pos, pos + dir, up); 
    }

    inline void tp(glm::vec3 tp_pos) {
        pos = tp_pos;
        view = glm::lookAt(pos, pos + dir, up); 
    }

    inline void set_zoom(float n) {
        zoom = n;
    }

    inline float get_zoom() const {
        return zoom;
    }
};

void process_input(Window &window, Camera &cam);

}
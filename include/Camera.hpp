#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
namespace render { // TODO: change namespace

class Camera {
    float zoom{1.0f};
    glm::vec2 pos;
    glm::mat4 view;

    glm::mat4 calc_view(const glm::vec2 &pos_) {
        return glm::lookAt(glm::vec3{pos_, 1.0f},
                           glm::vec3(pos_, 1.0f) + glm::vec3{0.0f, 0.0f, -1.0f},
                           glm::vec3{0.0f, 1.0f, 0.0f});
    }

    public:
    Camera(glm::vec2 pos_) : pos{pos_}, view{calc_view(pos)} {}

    inline const glm::vec2 &get_pos() const;
    inline const glm::mat4 &get_view_mat() const;
    inline float get_zoom() const;
    inline void set_zoom(float zoom_);
    inline void mv(glm::vec2 vec);
    inline void tp(glm::vec2 vec);
};

inline const glm::vec2 &Camera::get_pos() const {
    return pos;
}

inline const glm::mat4 &Camera::get_view_mat() const {
    return view;
}

inline float Camera::get_zoom() const {
    return zoom;
}

inline void Camera::set_zoom(float zoom_) {
    zoom = zoom_;
}

inline void Camera::mv(glm::vec2 vec) {
    pos += vec;
    view = calc_view(pos);
}

inline void Camera::tp(glm::vec2 vec) { // TODO: set_pos
    pos = vec;
    view = calc_view(pos);
}

} // namespace render
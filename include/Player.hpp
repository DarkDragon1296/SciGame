#pragma once

#include "Camera.hpp"
#include <glm/ext.hpp>

namespace player {

class Player {
    public:
    render::Camera camera;
    glm::vec3 pos{0.0f};
};

}

#pragma once

#include <vector>
#include <glm/glm.hpp>

namespace gmt {

struct Verticle {
    glm::vec3 pos;
    glm::vec2 texture_pos;
    float layer;
};

struct Triangle {
    Verticle dots[3];
};

// TODO: I don't know if I need in this class
class TrData {
    public:

    std::vector<Triangle> tr{};
    void push_tr(Triangle triangle) {
        tr.push_back(triangle);
    }

    std::vector<Triangle> &&move_tr(void) { // TODO: DEL IT
        return std::move(tr);
    }

    size_t get_size(void) const {
        return tr.size();
    }
};

} // namespace gmt
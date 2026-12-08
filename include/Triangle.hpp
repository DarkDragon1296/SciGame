#pragma once

#include <vector>
#include <glm/glm.hpp>

namespace gmt {

struct Verticle { // TODO: 
    glm::vec3 pos;
};

struct Triangle { // TODO: default values
    Verticle dots[3];
    //float depth;
    //glm::vec3 dots[3];
    //glm::vec2 texture[3];
    //glm::vec3 colors[3];
};

class TrData {
    public:

    std::vector<Triangle> tr{};
    void push_tr(Triangle triangle) {
        tr.push_back(triangle);
    }

    std::vector<Triangle> &&move_tr(void) {
        return std::move(tr);
    }

    size_t get_size(void) const {
        return tr.size();
    }
};

} // namespace gmt
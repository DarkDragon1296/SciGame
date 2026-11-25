#pragma once

#include <glm/glm.hpp>
#include <glm/fwd.hpp>
#include <glm/detail/type_vec3.hpp>
#include <vector>
#include <algorithm>
#include <utility>

namespace gmt {

struct Triangle {
    glm::vec3 dots[3];
};

class Polygon { // TODO: Big V ?
    Triangle tr[2];
    glm::vec3 pos;
    float width;
    float height;

    public:
    Polygon(glm::vec3 &&pos_, float width_, float height_) // TODO: .cpp
           : pos{pos_}, width{width_}, height{height_}
    {
        float w_hf = width  / 2.0f;
        float h_hf = height / 2.0f;
        tr[0].dots[0] = glm::vec3{pos[0] - w_hf, pos[1] + h_hf, pos[2]};
        tr[0].dots[1] = glm::vec3{pos[0] - w_hf, pos[1] - h_hf, pos[2]};
        tr[0].dots[2] = glm::vec3{pos[0] + w_hf, pos[1] - h_hf, pos[2]};
        tr[1].dots[0] = glm::vec3{pos[0] + w_hf, pos[1] - h_hf, pos[2]};
        tr[1].dots[1] = glm::vec3{pos[0] + w_hf, pos[1] + h_hf, pos[2]};
        tr[1].dots[2] = glm::vec3{pos[0] - w_hf, pos[1] + h_hf, pos[2]};

    }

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

struct ObjsData {
    TrData tr_data;
};

}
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
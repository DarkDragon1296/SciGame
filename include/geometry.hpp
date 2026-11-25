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
class Polygon {
    Triangle tr[2];
    glm::vec3 pos;
    float width;
    float height;
    float rotr;

    public:
    Polygon(glm::vec3 &&pos_, float width_, float height_, float rotr_) // TODO: .cpp
           : pos{pos_}, width{width_}, height{height_}, rotr{rotr_}
    {
        set_polygon(width, height, rotr); // TODO: I don't like it
    }

    inline float get_width() const; // TODO: write realization
    inline float get_height() const;
    inline float get_rot() const;
    inline void set_width(float width);
    inline void set_height(float height);
    inline void set_size(float width, float height);

    inline void set_polygon(float w, float h, float r) {
        width = w;
        height = h;
        rotr = r;

        float w_hf = width  / 2.0f;
        float h_hf = height / 2.0f;
        float cos_w_hf = w_hf * std::cos(rotr);
        float cos_h_hf = h_hf * std::cos(rotr);
        float sin_w_hf = w_hf * std::sin(rotr);
        float sin_h_hf = h_hf * std::sin(rotr);

        // Math for rotated rectangle
        tr[0].dots[0] = glm::vec3{pos[0] - cos_w_hf - sin_h_hf,
                                  pos[1] + sin_w_hf - cos_h_hf, pos[2]};
        tr[0].dots[1] = glm::vec3{pos[0] - cos_w_hf + sin_h_hf,
                                  pos[1] + sin_w_hf + cos_h_hf, pos[2]};
        tr[0].dots[2] = glm::vec3{pos[0] + cos_w_hf - sin_h_hf,
                                  pos[1] - sin_w_hf - cos_h_hf, pos[2]};
        tr[1].dots[0] = glm::vec3{pos[0] + cos_w_hf + sin_h_hf,
                                  pos[1] - sin_w_hf + cos_h_hf, pos[2]};
        tr[1].dots[1] = tr[0].dots[2];
        tr[1].dots[2] = tr[0].dots[1];
    }

    inline void set_rot(float rot);

    inline void add_rot(float rot) {
        set_polygon(width, height, rotr + rot);
    }

    void append_to(TrData &tr_data) const {
        tr_data.push_tr(tr[0]);
        tr_data.push_tr(tr[1]);
    }
};

struct ObjsData {
    TrData tr_data;
};

}
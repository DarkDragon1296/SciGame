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

    inline void calc_trs() {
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

    public:
    Polygon(glm::vec3 &&pos_, float width_, float height_, float rotr_) // TODO: .cpp
           : pos{pos_}, width{width_}, height{height_}, rotr{rotr_}
    {
        calc_trs();
    }

    inline glm::vec3 get_pos() const {
        return pos;
    }
    inline float get_width() const {
        return width;
    }
    inline float get_height() const {
        return height;
    }
    inline float get_rot() const {
        return rotr;
    }
    inline void set_width(float w) {
        width = w;
        calc_trs();
    }
    inline void set_height(float h) {
        height = h;
        calc_trs();
    }
    inline void set_size(float w, float h) {
        width = w;
        height = h;
        calc_trs();
    }
    inline void set_rot(float r) {
        rotr = r;
        calc_trs();
    }
    inline void add_rot(float dr) {
        rotr += dr;
        calc_trs();
    }
    inline void set_pos(const glm::vec3 &p) {
        pos = p;
        calc_trs();
    }
    inline void add_pos(const glm::vec3 &p) {
        pos += p;
        calc_trs();
    }
    inline void set_geometry(float w, float h, float r) {
        width = w;
        height = h;
        rotr = r;
        calc_trs();
    }
    inline void set_polygon(const glm::vec3 &p, float w, float h, float r) {
        pos = p;
        width = w;
        height = h;
        rotr = r;
        calc_trs();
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
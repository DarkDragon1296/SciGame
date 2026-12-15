// TODO: Maybe I don't want to see that file here, I'd want to remove it
#pragma once

#include "Triangle.hpp"

namespace gmt {

class Polygon {
    Triangle tr[2];
    glm::vec3 pos;
    float width;
    float height;
    float rotr;

    inline void calc_trs();

    public:
    Polygon(glm::vec3 &&pos_, float width_, float height_, float rotr_)
           : pos{pos_}, width{width_}, height{height_}, rotr{rotr_}
    {
        calc_trs();
    }

    inline const glm::vec3 &get_pos() const;
    inline float get_width() const;
    inline float get_height() const;
    inline float get_rot() const;
    inline void set_width(float w);
    inline void set_height(float h);
    inline void set_size(float w, float h);
    inline void set_rot(float r);
    inline void add_rot(float dr);
    inline void set_pos(const glm::vec3 &p);
    inline void add_pos(const glm::vec3 &p);
    inline void set_geometry(float w, float h, float r);
    inline void set_polygon(const glm::vec3 &p, float w, float h, float r);

    void append_to(TrData &tr_data) const {
        tr_data.push_tr(tr[0]);
        tr_data.push_tr(tr[1]);
    }
};

inline void Polygon::calc_trs() {
    float w_hf = width  / 2.0f;
    float h_hf = height / 2.0f;
    float cos_w_hf = w_hf * std::cos(rotr);
    float cos_h_hf = h_hf * std::cos(rotr);
    float sin_w_hf = w_hf * std::sin(rotr);
    float sin_h_hf = h_hf * std::sin(rotr);

    // TODO: texture coordinates
    // Math for rotated rectangle
    tr[0].dots[0].pos = glm::vec3{pos[0] - cos_w_hf - sin_h_hf,
                                  pos[1] + sin_w_hf - cos_h_hf, pos[2]};
    tr[0].dots[1].pos = glm::vec3{pos[0] - cos_w_hf + sin_h_hf,
                                  pos[1] + sin_w_hf + cos_h_hf, pos[2]};
    tr[0].dots[2].pos = glm::vec3{pos[0] + cos_w_hf - sin_h_hf,
                                  pos[1] - sin_w_hf - cos_h_hf, pos[2]};
    tr[1].dots[0].pos = glm::vec3{pos[0] + cos_w_hf + sin_h_hf,
                                  pos[1] - sin_w_hf + cos_h_hf, pos[2]};
    tr[1].dots[1] = tr[0].dots[2];
    tr[1].dots[2] = tr[0].dots[1];
}

inline const glm::vec3 &Polygon::get_pos() const {
    return pos;
}

inline float Polygon::get_width() const {
    return width;
}
inline float Polygon::get_height() const {
    return height;
}
inline float Polygon::get_rot() const {
    return rotr;
}
inline void Polygon::set_width(float w) {
    width = w;
    calc_trs();
}
inline void Polygon::set_height(float h) {
    height = h;
    calc_trs();
}
inline void Polygon::set_size(float w, float h) {
    width = w;
    height = h;
    calc_trs();
}
inline void Polygon::set_rot(float r) {
    rotr = r;
    calc_trs();
}
inline void Polygon::add_rot(float dr) {
    rotr += dr;
    calc_trs();
}
inline void Polygon::set_pos(const glm::vec3 &p) {
    pos = p;
    calc_trs();
}
inline void Polygon::add_pos(const glm::vec3 &p) {
    pos += p;
    calc_trs();
}
inline void Polygon::set_geometry(float w, float h, float r) {
    width = w;
    height = h;
    rotr = r;
    calc_trs();
}
inline void Polygon::set_polygon(const glm::vec3 &p, float w, float h, float r)
{
    pos = p;
    width = w;
    height = h;
    rotr = r;
    calc_trs();
}

} // namespace gmt
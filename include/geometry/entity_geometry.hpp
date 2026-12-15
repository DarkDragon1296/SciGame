#pragma once

#include "Triangle.hpp"
#include "render/texture_settings.hpp"
#include <glm/glm.hpp>
#include <array>

namespace gmt
{

struct EntityData {
    std::array<Triangle, 2> tr;
};

// TODO: maybe I mark that class like basic
class Entity {
    glm::vec2 pos;
    render::EntityTypes type;
    EntityData data{};
    float width{1.0f};
    float height{1.0f};

    public:
    Entity(const glm::vec2 &pos_, const render::EntityTypes &type_);

    void set_size(float w, float h);
    void set_pos(const glm::vec2 &pos_);
    void get_size(float &w, float &h) const;
    const glm::vec2 &get_pos() const;
    void append_to(std::vector<EntityData> &entity_data_dest) const;

    private:
    void calc_entity();
};

} // namespace gmt
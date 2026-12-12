#include "geometry/entity_geometry.hpp"

namespace gmt
{
    Entity::Entity(const glm::vec2 &&pos_, const render::EntityTypes &&type_)
        : pos{pos_}, type{type_}
    {
        calc_entity();
    }

    void Entity::set_size(float w, float h) {
        width = w;
        height = h;
        calc_entity();
    }

    void Entity::set_pos(const glm::vec2 &pos_) {
        pos = pos_;
        calc_entity();
    }

    void Entity::get_size(float &w, float &h) const {
        w = width;
        h = height;
    }

    const glm::vec2 &Entity::get_pos() const {
        return pos;
    }

    void Entity::append_to(std::vector<EntityData> &entity_data_dest) const {
        entity_data_dest.push_back(data);
    }

    void Entity::calc_entity() {
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < 3; j++) {
                data.tr[i].dots[j].layer = static_cast<float>(type);
            }
        }

        data.tr[0].dots[0].texture_pos = glm::vec2(0.0f, 0.0f);
        data.tr[0].dots[1].texture_pos = glm::vec2(0.0f, 1.0f);
        data.tr[0].dots[2].texture_pos = glm::vec2(1.0f, 0.0f);
        data.tr[1].dots[0].texture_pos = glm::vec2(1.0f, 1.0f);
        data.tr[1].dots[1].texture_pos = glm::vec2(1.0f, 0.0f);
        data.tr[1].dots[2].texture_pos = glm::vec2(0.0f, 1.0f);

        data.tr[0].dots[0].pos = glm::vec3(pos[0] - width / 2.0f,
                                           pos[1],
                                           1.0f);
        data.tr[0].dots[1].pos = glm::vec3(pos[0] - width / 2.0f,
                                           pos[1] + height,
                                           1.0f);
        data.tr[0].dots[2].pos = glm::vec3(pos[0] + width / 2.0f,
                                           pos[1],
                                           1.0f);
        data.tr[1].dots[0].pos = glm::vec3(pos[0] + width / 2.0f,
                                           pos[1] + height,
                                           1.0f);
        data.tr[1].dots[1].pos = glm::vec3(pos[0] + width / 2.0f,
                                           pos[1],
                                           1.0f);
        data.tr[1].dots[2].pos = glm::vec3(pos[0] - width / 2.0f,
                                           pos[1] + height,
                                           1.0f);
    }
} // namespace gmt
#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "geometry/geometry.hpp"

namespace render {

class Renderer {
    struct Viewport {
        float aspect{};
        float zoom{};
    };

    using TileBatch   = RenderableBatch<gmt::TileData,   GL_TRIANGLES>;
    using EntityBatch = RenderableBatch<gmt::EntityData, GL_TRIANGLES>;

    TileBatch tiles{};
    EntityBatch entities{};
    Shader shader;
    Viewport saved_viewport{};

    public:
    Renderer(Shader &&shader_, const Camera &camera_);

    Shader set_shader(Shader shader_);

// TODO: If we set smth like entity, tiles etc, we should to save it at ObjsData
//       object. You should to del TileBatch and EntityBatch objs from that
//       class and add ObjsData and save all data there
    void set_entities(const std::vector<gmt::EntityData> &entities_);
    void set_tiles(const std::vector<gmt::TileData> &tiles_); // TODO: TileRegions
    void draw(const Camera &camera,
              const GLuint tile_texture,
              const GLuint entity_texture) const;

    // TODO: rename that method to update_viewport()
    void update_viewport(Window &window, const Camera &camera);
    void clear() const;

    private:
    void configure_gl_state() const;
    void init_matrices(const Camera &camera) const;
    void apply_camera(const Camera &camera) const;
};

} // namespace render
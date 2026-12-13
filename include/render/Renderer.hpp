#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "geometry/geometry.hpp"

namespace render {

class Renderer {
    using TileBatch   = RenderableBatch<gmt::TileData,   GL_TRIANGLES>;
    using EntityBatch = RenderableBatch<gmt::EntityData, GL_TRIANGLES>;

    TileBatch tiles{};
    EntityBatch entities{};
    Shader shader;
    float saved_window_aspect;
    float saved_window_zoom;
    public:

    Renderer(Shader &&shader_, const Camera &camera_); // TODO:  

// TODO: set_shader()

// TODO: I'd want to have comfortable system for working with batches, figure
//       out smth with it
    void set_entities(const std::vector<gmt::EntityData> &entities_);
    void set_tiles(const std::vector<gmt::TileData> &tiles_); // TODO: TileRegions
    void draw(const Camera &camera,
              const GLuint tile_texture,
              const GLuint entity_texture) const;

    // TODO: maybe it should to be renamed and maybe I should to put here 
    //       realization of texture update
    void update_camera(Window &window, const Camera &camera);
    void clear() const;

    private:
    void configure_gl_state() const;
    void init_matrices(const Camera &camera) const;
    void apply_camera(const Camera &camera) const;
};

} // namespace render
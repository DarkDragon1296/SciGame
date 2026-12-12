#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "geometry/geometry.hpp"

namespace render {

class Renderer {
    // TODO: Add dots and segments
    using TileBatch   = RenderableBatch<gmt::TileData,   GL_TRIANGLES>;
    using EntityBatch = RenderableBatch<gmt::EntityData, GL_TRIANGLES>;

    public:
    TileBatch tiles;
    EntityBatch entities;
    Shader shader;
    float saved_window_aspect; // TODO: hide it
    float saved_window_zoom;

// TODO: Move TileBatch and EntityBatch from here
    Renderer(TileBatch &&tiles_, EntityBatch &&entities_,
             Shader &&shader_, const Camera &camera_); 

    //void set_entities(const EntityBatch &entities);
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
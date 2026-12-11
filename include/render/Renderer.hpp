#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "geometry/geometry.hpp"

namespace render {

class Renderer {
    // TODO: Add dots and segments
//    using TrBatch = RenderableBatch<gmt::Triangle, GL_TRIANGLES>; // TODO: del
    using TileBatch = RenderableBatch<gmt::TileData, GL_TRIANGLES>;

    public:
//    TrBatch triangles; // TODO: del
    TileBatch tiles;
    Shader shader;
    float saved_window_aspect; // TODO: hide it
    float saved_window_zoom;

    Renderer(TileBatch &&tiles_, Shader &&shader_, const Camera &camera_); 

    void draw(const Camera &camera, const GLuint texture) const;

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
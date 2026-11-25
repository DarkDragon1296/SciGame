#pragma once

#include "RenderableBatch.hpp"
#include "Camera.hpp"
#include "Shader.hpp"
#include "Window.hpp"
#include "geometry.hpp"

namespace render {

class Renderer {

    using TrBatch    = RenderableBatch<gmt::Triangle,  GL_TRIANGLES>;
    using IntTrBatch = RenderableBatch<gmt::Triangle,  GL_TRIANGLES>;
    using IntSegBatch  = RenderableBatch<gmt::Segment3D, GL_LINES>;

    public:
    TrBatch triangles;
    IntTrBatch int_tr;
    IntSegBatch int_seg;
    Shader shader;
    float saved_window_aspect; // TODO: hide it
    float saved_window_zoom;

    Renderer(TrBatch &&triangles_, IntTrBatch &&int_tr_, IntSegBatch &&int_seg_,
             Shader &&shader_, const Camera &camera_); 

    void draw(const Camera &camera) const;
    void update_camera(Window &window, const Camera &camera);
    void clear() const;

    private:
    void configure_gl_state() const;
    void init_matrices(const Camera &camera) const;
    void apply_camera(const Camera &camera) const;
};

}
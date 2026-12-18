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

    using ChunkBatch   = RenderableBatch<gmt::TileData,   GL_TRIANGLES>;
    using EntityBatch = RenderableBatch<gmt::EntityData, GL_TRIANGLES>;

    ChunkBatch chunk_batch{};
    //EntityBatch entities{};
    Shader shader;
    Viewport saved_viewport{};


    public:
    Renderer(Shader &&shader_, const Camera &camera_);

    Shader set_shader(Shader shader_);

// TODO: If we set smth like entity, tiles etc, we should to save it at ObjsData
//       object. You should to del TileBatch and EntityBatch objs from that
//       class and add ObjsData and save all data there
#if 0
    void set_entities(const std::vector<gmt::EntityData> &entities_);
    void set_tiles(const std::vector<gmt::TileData> &tiles_); // TODO: TileRegions
    void draw(const Camera &camera,
              const GLuint tile_texture,
              const GLuint entity_texture) const;
#endif

#if 1
    void draw_chunk(const std::vector<gmt::TileData> &data,
                    const Camera &camera,
                    const GLuint &texture);
#endif

    void update_viewport(Window &window, const float zoom);
    void clear() const;

    private:
    void configure_gl_state() const;
    void init_matrices(const Camera &camera) const;
    void apply_camera(const Camera &camera) const;
};

} // namespace render
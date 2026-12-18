#include "render/Renderer.hpp"
#include "geometry/additional_math.hpp"
#include <glm/gtc/type_ptr.hpp>

namespace render {

Renderer::Renderer(Shader &&shader_, const Camera &camera_) 
    : shader{std::move(shader_)},
      saved_viewport{static_cast<float>(WINDOW_INIT_WIDTH) /
                     static_cast<float>(WINDOW_INIT_HEIGHT),
                     camera_.get_zoom()}
{
    configure_gl_state();
    shader.use();
    init_matrices(camera_);
}

Shader Renderer::set_shader(Shader shader_) {
    Shader old_shader = std::move(shader);
    old_shader = std::move(shader_);
    return old_shader;
}

void Renderer::draw_chunk(const std::vector<gmt::TileData> &data,
                          const Camera &camera,
                          const GLuint &texture)
{
    shader.use();
    apply_camera(camera);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
    // TODO: [optimization] lifetime long, I can don't update it every frame
    glUniform1i(shader.get_uniform_location("isTextured"), true);
    glUniform1i(shader.get_uniform_location("uTiles"), 0);
    chunk_batch.draw(data, static_cast<GLsizei>(gmt::TrPerObj::TILE));
}

void Renderer::clear() const {
  glClearColor(0.2f, 0.3f, 0.4f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

#if 0
void Renderer::set_entities(const std::vector<gmt::EntityData> &entities_) {
    entities.set(entities_);
}

void Renderer::set_tiles(const std::vector<gmt::TileData> &tiles_) {
    tiles.set(tiles_);
}

void Renderer::draw(const Camera &camera, const GLuint tile_texture,
                    const GLuint entity_texture) const {
    shader.use();
    apply_camera(camera);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D_ARRAY, tile_texture);
    // TODO: [optimization] lifetime long, I can don't update it every frame
    glUniform1i(shader.get_uniform_location("isTextured"), true);
    glUniform1i(shader.get_uniform_location("uTiles"), 0);
    tiles.draw(static_cast<GLsizei>(gmt::TrPerObj::TILE));

    glBindTexture(GL_TEXTURE_2D_ARRAY, entity_texture);
    entities.draw(static_cast<GLsizei>(gmt::TrPerObj::ENTITY));
}
#endif

void Renderer::configure_gl_state() const {
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glLineWidth(10.0f);
    glEnable(GL_LINE_SMOOTH);
}

void Renderer::apply_camera(const Camera &camera) const {
    glUniformMatrix4fv(shader.get_uniform_location("view"), 
                       1, GL_FALSE, glm::value_ptr(camera.get_view_mat()));
}

void Renderer::init_matrices(const Camera &camera) const {
    const float aspect = static_cast<float>(WINDOW_INIT_HEIGHT) /
                         static_cast<float>(WINDOW_INIT_WIDTH);
    const float zoom = camera.get_zoom();
    const float resolution = 9.0f / 16.0f;
    const float zoom_resolution = zoom * resolution;

    glm::mat4 projection = glm::ortho(-zoom_resolution / aspect,
                                       zoom_resolution / aspect,
                                      -zoom_resolution, zoom_resolution,
                                      -100.0f, 100.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    apply_camera(camera);
    glUniformMatrix4fv(shader.get_uniform_location("model"), 
                       1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(shader.get_uniform_location("projection"), 
                       1, GL_FALSE, glm::value_ptr(projection));
}

void Renderer::update_viewport(Window &window, const float zoom) {
    int width, height;
    glfwGetWindowSize(window.get(), &width, &height);

    const float aspect = static_cast<float>(width) / static_cast<float>(height);

    if (!gmt::is_zero(aspect - saved_viewport.aspect) ||
        !gmt::is_zero(zoom - saved_viewport.zoom))
    {
        saved_viewport.aspect = aspect;
        saved_viewport.zoom = zoom;

        const float zoom_aspect = zoom / aspect;
        float resolution;

        switch (window.get_aspect_ratio())
        {
        case AspectRatio::AR_NONE:
            return;
        case AspectRatio::AR_16_10:
            resolution = 16.0f / 10.0f;
            break;
        case AspectRatio::AR_16_9:
            resolution = 16.0f / 9.0f;
            break;
        case AspectRatio::AR_21_9:
            resolution = 21.0f / 9.0f;
            break;
        case AspectRatio::AR_32_9:
            resolution = 32.0f / 9.0f;
            break;
        case AspectRatio::AR_3_2:
            resolution = 3.0f / 2.0f;
            break;
        case AspectRatio::AR_4_3:
            resolution = 4.0f / 3.0f;
            break;
        default:
            return;
        }

        glm::mat4 projection;
        const float zoom_resolution = zoom / resolution;

        if (aspect < resolution) {
            projection = glm::ortho(-zoom_resolution * aspect,
                                     zoom_resolution * aspect, -zoom_resolution,
                                     zoom_resolution, -100.0f, 100.0f);
        } else {
            projection = glm::ortho(-zoom, zoom, -zoom_aspect, zoom_aspect,
                                    -100.0f, 100.0f);
        }

        glUniformMatrix4fv(shader.get_uniform_location("projection"), 
                           1, GL_FALSE, glm::value_ptr(projection));
    }
}

} // namespace render
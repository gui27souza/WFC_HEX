#ifndef HEX_RENDERER_H
#define HEX_RENDERER_H

#include "models/hexmap.h"
#include "engine/render/IRender.h"
#include "engine/render/camera.h"

#include <array>
#include <cmath>
#include <external/glad/glad.h>
#include <external/glm/glm.hpp>
#include <external/glm/gtc/matrix_transform.hpp>

class HexRenderer : public IRender {

public:

    HexRenderer(float hex_radius, const Camera& camera);

    static constexpr int VERTICES_PER_HEX = 6;
    static std::array<glm::vec2, VERTICES_PER_HEX> hex_vertices_offset_from_hex_center;
    float radius;
    const Camera& h_camera;

    void draw_hex_map_frame(
        const HexMap& hex_map,
        int width,
        int height,
        float elapsed_time_seconds
    );

private:

    unsigned int VAO, VBO, EBO_LINES;
    unsigned int shader_program;

    void setup_geometry();
    void setup_shaders();
    unsigned int compile_shader(unsigned int type, const char* source);
};

#endif

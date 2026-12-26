#ifndef HEX_RENDERER_H
#define HEX_RENDERER_H

#include "models/hexmap.h"
#include "engine/render/IRender.h"
#include "engine/render/3d/camera.h"

#include <array>
#include <cmath>
#include <external/glad/glad.h>
#include <external/glm/glm.hpp>
#include <external/glm/gtc/matrix_transform.hpp>

struct MouseState {
    double x_last = 0.0;
    double y_last = 0.0;
    // Used to avoid crazy jump on first mouse read
    bool is_first_read = true;
};

class HexRenderer : public IRender {

public:

    HexRenderer(GLFWwindow* window, float hex_radius);

    static constexpr int VERTICES_PER_HEX = 6;
    static std::array<glm::vec2, VERTICES_PER_HEX> hex_vertices_offset_from_hex_center;
    float radius;

    void draw_hex_map_frame(
        const HexMap& hex_map, int width, int height
    ) override;

    void input(GLFWwindow* window, float delta_time) override;

private:

    unsigned int VAO, VBO, EBO_LINES;
    unsigned int shader_program;

    Camera h_camera;
    float h_init_time;
    MouseState h_mouse;

    void setup_geometry();
    void setup_shaders();
    unsigned int compile_shader(unsigned int type, const char* source);

    void input_mouse_process(GLFWwindow* window);
    void input_keyboard_process(GLFWwindow* window, float delta_time);
};

#endif

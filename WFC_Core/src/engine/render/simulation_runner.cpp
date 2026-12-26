#include "engine/render/simulation_runner.h"

#include <iostream>

struct MouseState {
    double x_last = 0.0;
    double y_last = 0.0;
    // Used to avoid crazy jump on first mouse read
    bool is_first_read = true;
};

// Processes all keyboard input
void input_keyboard_process(GLFWwindow* window, Camera& camera, float delta_time) {
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
        return;
    }

    // In relation to hexmap surface in initial orientation:
    // x: right, y: up, z: forward
    glm::vec3 direction = {0.0f, 0.0f, 0.0f};
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        direction.y += 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        direction.y -= 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        direction.x -= 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        direction.x += 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        direction.z -= 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        direction.z += 1.0f;
    }
    camera.translate(direction, delta_time);
}

// Rotates the camera based on how much the mouse moved since the last read
void input_mouse_process(GLFWwindow* window, Camera& camera, MouseState& mouse) {
    double x_current, y_current;
    glfwGetCursorPos(window, &x_current, &y_current);

    if (mouse.is_first_read) {
        mouse.x_last = x_current;
        mouse.y_last = y_current;
        mouse.is_first_read = false;
    }

    constexpr float MOUSE_SENSITIVITY = 0.1f;

    const float yaw_change = (x_current - mouse.x_last) * MOUSE_SENSITIVITY;
    // y offset would normally be inverted to match OpenGL coordinate system,
    // but projection matrix is flipped vertically during hexmap rendering
    const float pitch_change = (y_current - mouse.y_last) * MOUSE_SENSITIVITY;

    camera.rotate(yaw_change, pitch_change);
    mouse.x_last = x_current;
    mouse.y_last = y_current;
}

void run_step_visual_simulation(
    GLFWwindow* window,
    IRender& renderer,
    unsigned int step_counter,
    HexMap& hex_map,
    IStepGenerator& step_generator,
    Camera& camera,
    bool persist_after_generator_finished
) {

    int window_height, window_width;
    unsigned int counter = 0;
    double last_frame_timestamp = glfwGetTime();

    MouseState mouse;
    // The config menu releases the cursor, so it must be captured again
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (
        !glfwWindowShouldClose(window) &&
        step_generator.step()
    ) {
        const double current_frame_timestamp = glfwGetTime();
        const auto delta_time = static_cast<float>(
            current_frame_timestamp - last_frame_timestamp
        );
        last_frame_timestamp = current_frame_timestamp;

        input_keyboard_process(window, camera, delta_time);
        input_mouse_process(window, camera, mouse);
        if (counter >= step_counter) {
            clear_window(window, &window_width, &window_height);
            renderer.draw_hex_map_frame(
                hex_map,
                window_width,
                window_height
            );
            update_window(window);
            counter = 0;
        }

        else counter++;
    }
    // This output isnt't visible when app is run through the bash script
    std::cout << "WFC finished" << '\n';

    // Sorry for this ugly boolean argument workaround
    if (persist_after_generator_finished) {
        while(!glfwWindowShouldClose(window)) {
            const double current_frame_timestamp = glfwGetTime();
            const auto delta_time = static_cast<float>(
                current_frame_timestamp - last_frame_timestamp
            );
            last_frame_timestamp = current_frame_timestamp;

            input_keyboard_process(window, camera, delta_time);
            input_mouse_process(window, camera, mouse);
            clear_window(window, &window_width, &window_height);
            renderer.draw_hex_map_frame(
                hex_map,
                window_width,
                window_height
            );
            update_window(window);
        }
    }
}

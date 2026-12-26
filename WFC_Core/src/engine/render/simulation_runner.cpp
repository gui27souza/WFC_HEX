#include "engine/render/simulation_runner.h"

#include <iostream>

void close_on_quit_keys(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
        return;
    }
}

void run_step_visual_simulation(
    GLFWwindow* window,
    IRender& renderer,
    unsigned int step_counter,
    HexMap& hex_map,
    IStepGenerator& step_generator,
    bool persist_after_generator_finished
) {

    int window_height, window_width;
    unsigned int counter = 0;
    double last_frame_timestamp = glfwGetTime();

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

        close_on_quit_keys(window);
        renderer.input(window, delta_time);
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

            close_on_quit_keys(window);
            renderer.input(window, delta_time);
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

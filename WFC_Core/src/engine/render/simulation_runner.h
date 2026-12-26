#ifndef SIMULATION_RUNNER_H
#define SIMULATION_RUNNER_H

#include "engine/generators/IStepGenerator.h"

#include <functional>
#include "engine/render/window_manager.h"
#include "engine/render/IRender.h"
#include "engine/render/3d/camera.h"

void run_step_visual_simulation(
    GLFWwindow *window,
    IRender &renderer,
    unsigned int step_counter,
    HexMap &hex_map,
    IStepGenerator &step_generator,
    Camera &camera,
    bool persist_after_generator_finished);

#endif

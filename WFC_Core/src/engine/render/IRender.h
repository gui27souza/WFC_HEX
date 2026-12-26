#ifndef I_RENDER_H
#define I_RENDER_H

#include "models/hexmap.h"

struct GLFWwindow;

class IRender {
public:
    virtual ~IRender() = default;

    virtual void draw_hex_map_frame(
        const HexMap& hex_map, int width, int height
    ) = 0;

    virtual void input(GLFWwindow* window, float delta_time) {}
};

#endif

#include <external/glad/glad.h>

#include "engine/render/2d/iso_2d_render.h"

void Iso2DRender::draw_hex_map_frame(
    const HexMap& hex_map, int width, int height
) {

    // Sets a color
    if (h_color_swap) glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
    else glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

    // Use the set color to paint the screen (removes old one)
    glClear(GL_COLOR_BUFFER_BIT);

    if (h_counter >= 100) {
        h_color_swap = !h_color_swap;
        h_counter = 0;
    }

    h_counter++;
}

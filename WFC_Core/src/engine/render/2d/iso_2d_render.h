#ifndef ISO_2D_RENDER_H
#define ISO_2D_RENDER_H

#include "engine/render/IRender.h"

class Iso2DRender : public IRender {

public:

    Iso2DRender() {};

    void draw_hex_map_frame(
        const HexMap& hex_map, int width, int height
    ) override;

private:

    int h_counter = 0;
    bool h_color_swap = false;

};

#endif
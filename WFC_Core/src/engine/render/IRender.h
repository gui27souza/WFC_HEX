#ifndef I_RENDER_H
#define I_RENDER_H

#include "src/models/hexmap.h"

class IRender {
public:
    virtual void draw_hex_map_frame(
        const HexMap& hex_map, int width, int height
    ) = 0;
};

#endif

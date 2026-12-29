

#include "RectangleGeo.h"

inline void drawSine (game_vertex *vertices,
                      uint32_t *vertexCount,
                      float width,
                      float height,
                      vector_float4 color,
                      float offsetX,
                      float offsetY,
                      float amplitude,
                      float cycles)
{
    constexpr int numPoints = 250;

    for (int i = 0; i < numPoints; i++) {

        const float phase = static_cast<float>(i) / static_cast<float>(numPoints); // 0 to 1
        const float x     = offsetX + static_cast<float>(i) * width;
        const float y     = offsetY + amplitude * std::sin(2.0f * static_cast<float>(M_PI) * cycles * phase); //frequency

        drawRect(vertices, vertexCount, width, height, color, x, y);
    }
}

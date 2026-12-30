//
// Created by Erik Jourgensen on 12/30/26.
//

#ifndef DSPANDSHADERS_LINEGEO_H
#define DSPANDSHADERS_LINEGEO_H


#include "SquareGeo.h"
#include "../UI/Common.h"

inline void generateLine (game_vertex *vertices,
                        uint32_t *vertexCount,
                        const uint32_t pointCount,
                        const vector_float4 color,
                        const float width,
                        const float offsetX,
                        const float offsetY) {
    //Calculate the beginning and end positions
    const float minX = offsetX;

    const float step = width / static_cast<float>(pointCount - 1);

    //for each index from 0 to pointCount -1, write a vertex at vertexCount + index
    for (uint32_t i = 0; i < pointCount; i++) {
        const game_vertex newVertex = {{minX + i * step,
                                                    offsetY, 0.0f, 1.0f },
                                                    color,
                                                    {static_cast<float>(i) / (pointCount - 1), 0.0f} };

        vertices[(*vertexCount)++] = newVertex;
    }
}



#endif //DSPANDSHADERS_LINEGEO_H
//
// Created by Erik Jourgensen on 12/30/26.
//

#ifndef DSPANDSHADERS_LINEGEO_H
#define DSPANDSHADERS_LINEGEO_H


#include "SquareGeo.h"
#include "../UI/Common.h"

inline void generateLine (animated_vertex *vertices,
                        uint32_t *vertexCount,
                        const uint32_t pointCount,
                        const vector_float4 color,
                        const float width,
                        const float startX,
                        const float offsetY) {

    //Step is line width / number of points
    const float step = width / static_cast<float>(pointCount - 1);

    //for each index from 0 to pointCount -1, write a vertex at vertexCount + index
    for (uint32_t i = 0; i < pointCount; i++) {
        const float xPosition       = startX + static_cast<float>(i) * step;

        const animated_vertex newVertex = {{xPosition, offsetY, 0.0f, 1.0f },
                                                    color,
                                                    {static_cast<float>(i) / static_cast<float>(pointCount - 1), 0.0f } };

        vertices[(*vertexCount)++] = newVertex;

        const animated_vertex newVertexTwo = {{xPosition, offsetY + 3, 0.0f, 1.0f },
                                                   color,
                                                   {static_cast<float>(i) / static_cast<float>(pointCount - 1), 0.0f} };

        vertices[(*vertexCount)++] = newVertexTwo;
    }
}



#endif //DSPANDSHADERS_LINEGEO_H
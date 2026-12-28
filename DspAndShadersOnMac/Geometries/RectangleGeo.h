//
// Created by Erik Jourgensen on 12/1/26.
//

#ifndef DSPANDSHADERS_RECTANGLEGEO_H
#define DSPANDSHADERS_RECTANGLEGEO_H

#include "SquareGeo.h"
#include "../UI/Common.h"

inline void drawRect (game_vertex *vertices,
                        uint32_t *vertexCount,
                        float width,
                        float height,
                        vector_float4 color,
                        float offsetX,
                        float offsetY)
{
    // float centerX     = GLOBAL_WIDTH  * scale + offsetX; //350
    // float centerY     = GLOBAL_HEIGHT * scale + offsetY; //197

    //Calculate the four indices
    float minX = GLOBAL_WIDTH  * scale + offsetX;
    float maxX = minX + width;
    float minY = GLOBAL_HEIGHT * scale + offsetY;
    float maxY = minY + height;

    //Create two triangles that form a square
    game_vertex v1 = {{minX, minY, 0.0f, 1.0f }, color, {0.0f, 0.0f} };
    vertices[(*vertexCount)++] = v1;

    game_vertex v2 = {{minX, maxY, 0.0f, 1.0f }, color, {0.0f, 1.0f} };
    vertices[(*vertexCount)++] = v2;

    game_vertex v3 = {{maxX, maxY, 0.0f, 1.0f }, color, {1.0f, 1.0f} };
    vertices[(*vertexCount)++] = v3;

    game_vertex v4 = {{minX, minY, 0.0f, 1.0f }, color, {0.0f, 0.0f} };
    vertices[(*vertexCount)++] = v4;

    game_vertex v5 = {{maxX, minY, 0.0f, 1.0f }, color, {1.0f, 0.0f} };
    vertices[(*vertexCount)++] = v5;

    game_vertex v6 = {{maxX, maxY, 0.0f, 1.0f }, color, {1.0f, 1.0f} };
    vertices[(*vertexCount)++] = v6;
}

#endif //DSPANDSHADERS_RECTANGLEGEO_H

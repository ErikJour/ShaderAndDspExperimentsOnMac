//
//  CircleGeo.h
//  DspAndShadersOnMacApp
//
//  Created by Erik Jourgensen on 11/27/26.
//
#include <numbers>

constexpr double PI = std::numbers::pi;

#ifndef HOMEMADELPG_CIRCLEGEO_H
#define HOMEMADELPG_CIRCLEGEO_H

#include "../UI/Common.h"
constexpr float circleScale = 0.5f;

inline void drawCircle (game_vertex *vertices,
                        uint32_t *vertexCount,
                        float side,
                        vector_float4 color,
                        float xOffset,
                        float yOffset)
{
    //1 -> Get center of our circle============================================
    float centerX     = GLOBAL_WIDTH  * scale + xOffset; //Offset allows us to actually move the circle around
    float centerY     = GLOBAL_HEIGHT * scale + yOffset;

    //2 -> Compute N perimater coordinates for the circle=====================
    int numPoints = 32;
    std::array<vector_float2, 32> points;
    
    for (int i = 0; i < numPoints; i++) {
        
        float angle = i * 2.0f * PI / numPoints;
        float x     = centerX + side * std::cos(angle);
        float y     = centerY + side * std::sin(angle);
        points[i]   = { x, y };
    }
    
    //3 -> Create the triangle loop fan
    //The triangles will always be current vertex, vertex + 1, and center
    //Remember, you are writing lines, so you will end up with 3 * numPoints
    
    //in the loop, we need to set a game vertex to pointA, pointB, and 0.0, 1.0, color, uv
    //then, do the vertices[(*vertexCount)++] = current
        
    //Set our positions in the game_vertex
//    game_vertex v1 = {{minX, minY, 0.0f, 1.0f }, color, {0.0f, 0.0f} };
//    vertices[(*vertexCount)++] = v1;
//
//    game_vertex v2 = {{minX, maxY, 0.0f, 1.0f }, color, {0.0f, 1.0f} };
//    vertices[(*vertexCount)++] = v2;
//
//    game_vertex v3 = {{maxX, maxY, 0.0f, 1.0f }, color, {1.0f, 1.0f} };
//    vertices[(*vertexCount)++] = v3;
//
//    game_vertex v4 = {{minX, minY, 0.0f, 1.0f }, color, {0.0f, 0.0f} };
//    vertices[(*vertexCount)++] = v4;
//
//    game_vertex v5 = {{maxX, minY, 0.0f, 1.0f }, color, {1.0f, 0.0f} };
//    vertices[(*vertexCount)++] = v5;
//
//    game_vertex v6 = {{maxX, maxY, 0.0f, 1.0f }, color, {1.0f, 1.0f} };
//    vertices[(*vertexCount)++] = v6;
}

#endif //HOMEMADELPG_CIRCLEGEO_H

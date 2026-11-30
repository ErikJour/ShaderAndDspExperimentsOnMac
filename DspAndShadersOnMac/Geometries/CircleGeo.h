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
constexpr float circleScale = 0.15f;

inline void drawCircle (game_vertex *vertices,
                        uint32_t *vertexCount,
                        float side,
                        vector_float4 color,
                        float xOffset,
                        float yOffset)
{
    //1 -> Get center of our circle============================================
    //Offset allows us to actually move the circle around
    float centerX     = GLOBAL_WIDTH  * scale + xOffset;
    float centerY     = GLOBAL_HEIGHT * scale + yOffset;
    vector_float2 centerPoint = { centerX,
                                  centerY };

    side *= circleScale;

    //2 -> Compute N perimeter coordinates for the circle=====================
    int numPoints = 64;
    std::array<vector_float2, 64> points{};
    
    for (int i = 0; i < numPoints; i++) {
        
        float angle = static_cast<float>(i) * 2.0f * static_cast<float>(PI) / static_cast<float>(numPoints);
        float x     = centerX + side * std::cos(angle);
        float y     = centerY + side * std::sin(angle);
        points[static_cast<size_t>(i)]   = { x, y };
    }
    
    //3 -> Create the triangle loop fan with vertices
    //EJ Note -> UVS are not correctly calculated here
    for (int i = 0; i < numPoints; i++) {
        //Vertex 1
        vector_float2 one = points[static_cast<size_t>(i)];
        game_vertex v1 = {{one.x,
                                    one.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    {0.0f, 0.0f} };
        vertices[(*vertexCount)++] = v1;

        //Handle wrap around on vertex 2
        vector_float2 two = points[(static_cast<size_t>(i) + 1) % static_cast<size_t>(numPoints)];
        game_vertex v2 = {{two.x,
                                    two.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    {0.0f, 1.0f} };
        vertices[(*vertexCount)++] = v2;

        //Vertex 3 is the center of the circle
        game_vertex v3 = {{centerPoint.x,
                                    centerPoint.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    {1.0f, 1.0f} };
        vertices[(*vertexCount)++] = v3;
    }
}

#endif //HOMEMADELPG_CIRCLEGEO_H

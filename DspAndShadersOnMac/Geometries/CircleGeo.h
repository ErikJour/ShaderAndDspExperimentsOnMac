//
//  CircleGeo.h
//  DspAndShadersOnMacApp
//
//  Created by Erik Jourgensen on 11/27/26.
//

#ifndef HOMEMADELPG_CIRCLEGEO_H
#define HOMEMADELPG_CIRCLEGEO_H
#include <numbers>
constexpr double PI = std::numbers::pi;

#include "../UI/Common.h"
constexpr float scaleB = 0.5f;
constexpr float circleScale = 0.15f;

inline vector_float2 getUv(vector_float2 vec,
                           vector_float2 center,
                           float side)
{
    //Decouple shader logic from pixel space
    //Normalize vector and scale to 0 - 1 -> make this a function
    float u = 0.5f + 0.5f * ((vec.x - center.x) / side); // 0 to 1
    float v = 0.5f + 0.5f * ((vec.y - center.y) / side);
    return vector_float2 { u, v};
}

inline void drawCircle (animated_vertex *vertices,
                        uint32_t *vertexCount,
                        float side,
                        vector_float4 color,
                        float xOffset,
                        float yOffset)
{
    //1 -> Get center of our circle============================================
    //Offset allows us to actually move the circle around
    float centerX     = GLOBAL_WIDTH  * scaleB + xOffset;
    float centerY     = GLOBAL_HEIGHT * scaleB + yOffset;

    vector_float2 centerPoint = { centerX,
                                  centerY };

    vector_float2 centerUv = { 0.5f,
                               0.5f };

    side *= circleScale;

    //2 -> Compute N perimeter coordinates for the circle=====================
    constexpr int numPoints = 128;

    std::array<vector_float2, numPoints> points{};
    
    for (int i = 0; i < numPoints; i++) {

        const float angle = static_cast<float>(i) * 2.0f * static_cast<float>(PI) / static_cast<float>(numPoints);
        float x     = centerX + side * std::cos(angle);
        float y     = centerY + side * std::sin(angle);
        points[static_cast<size_t>(i)]   = { x, y };
    }
    
    //3 -> Create the triangle loop fan with vertices
    for (int i = 0; i < numPoints; i++) {
        //Vertex 1
        vector_float2 one = points[static_cast<size_t>(i)];
        vector_float2 uV = getUv(one, centerPoint, side);
        animated_vertex v1 = {{one.x,
                                    one.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    uV };
        vertices[(*vertexCount)++] = v1;

        //Handle wrap around on vertex 2
        vector_float2 two = points[(static_cast<size_t>(i) + 1) % static_cast<size_t>(numPoints)];
        uV = getUv(two, centerPoint, side);
        animated_vertex v2 = {{two.x,
                                    two.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    uV };
        vertices[(*vertexCount)++] = v2;

        //Vertex 3 is the center of the circle
        animated_vertex v3 = {{centerPoint.x,
                                    centerPoint.y,
                                    0.0f,
                                    1.0f },
                                    color,
                                    centerUv };
        vertices[(*vertexCount)++] = v3;
    }
}

#endif //HOMEMADELPG_CIRCLEGEO_H

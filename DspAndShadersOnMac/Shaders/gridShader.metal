//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_GRIDSHADER_H
#define DSPANDSHADERS_GRIDSHADER_H

#include <simd/vector_types.h>
//===============================================================================================
inline float4 fragmentGrid(RasterizerData in,
                            constant Uniforms &uniforms)
{
    //Uv and color
    float2 vUv          = in.uv;
    float lineThickness = 0.97f;
    float numSquares    = 10.0f;

    float strength = step(lineThickness, fract(vUv.x * numSquares));
    strength += step(lineThickness, fract(vUv.y * numSquares));


    return simd::float4(float3(strength), 1.0);
}

#endif //DSPANDSHADERS_GRIDSHADER_H
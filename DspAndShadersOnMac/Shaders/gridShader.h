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
    float3 color        = float3(1.0f,
                                 1.0f,
                                 1.0);

    color               = float3(color);

    return simd::float4(color, 1.0);
}

#endif //DSPANDSHADERS_GRIDSHADER_H
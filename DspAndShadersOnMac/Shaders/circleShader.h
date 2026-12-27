//
// Created by Erik Jourgensen on 11/30/26.
//

#include <simd/packed.h>
//===============================================================================================
inline float4 fragmentCircle(RasterizerData in,
                            constant Uniforms &uniforms)
{
//Uv and color
float2 vUv          = in.uv;
float3 color        = float3(vUv.x,
                             vUv.y,
                             1.0);

color               = float3(color);

return simd::packed::float4(color, 1.0);
}



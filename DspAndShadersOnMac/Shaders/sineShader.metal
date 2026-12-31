#pragma once

inline float4 fragmentSine(RasterizerData in,
                            constant Uniforms &uniforms)
{
    //Uv and color
    /*float2 vUv          = in.uv*/

    return float4(1.0, 0.0, 0.0, 1.0);
}

//To replace with buffer and sample-based sin generation via the audio data
inline float4 vertexSine(float2 uv, float2 position)
{
    const float amplitude = .714; //height of grid
    const float twoPi     = 2.0 * M_PI_F;

    position.y += amplitude * sin(twoPi * uv.x);

    return float4(position, 0.0, 1.0);
}

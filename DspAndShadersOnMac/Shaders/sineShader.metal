#pragma once

inline float4 fragmentSine(RasterizerData in,
                            constant Uniforms &uniforms)
{
    return float4(1.0,
                    0.0,
                    0.0,
                    1.0);
}

inline float4 vertexSine(float2 uv, float2 position, constant float* samples)
{
    //Index which is uv.x * (buffer size - 1) -> this should really be a uniform of window size
    const uint index = uint(uv.x * 255.0);

    //output, position.y, is amplitude times window[index]
    position.y += samples[index];

    return float4(position, 0.0, 1.0);
}

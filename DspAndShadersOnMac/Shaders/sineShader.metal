#pragma once

//The idea here is to modulate a single filter coefficient with some user input (probably mouse),
//and modify this worley noise shader effect by updating valueToMod with a uniform value.
//Cutoff as 0 to 1 could be multiplied with valueToMod to start.

//===============================================================================================
inline float4 fragmentSine(RasterizerData in,
                            constant Uniforms &uniforms)
{
    //Uv and color
    /*float2 vUv          = in.uv*/

    return float4(1.0, 0.0, 0.0, 1.0);
}
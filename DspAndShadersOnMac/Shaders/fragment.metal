#include "sharedShader.metal"
#include "squareShader.metal"
#include "circleShader.metal"
#include "gridShader.metal"
#include "sineShader.metal"


fragment float4 fragmentMain(RasterizerData in [[stage_in]],
                                constant Uniforms &uniforms [[buffer(11)]])
{
    if (uniforms.materialId == MAT_BOTTOM_LEFT)  { return fragmentPlane  (in, uniforms); }
    if (uniforms.materialId == BUTTON)           { return fragmentCircle (in, uniforms); }
    if (uniforms.materialId == MAT_GRID)         { return fragmentGrid   (in, uniforms); }
    if (uniforms.materialId == MAT_TEXT)         { return in.color; }
    if (uniforms.materialId == MAT_SINE)         { return fragmentSine   (in, uniforms); }
    
    return in.color;
}

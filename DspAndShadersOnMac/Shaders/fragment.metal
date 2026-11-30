#include "sharedShader.h"
#include "squareShader.h"
#include "circleShader.h"


fragment float4 fragmentMain(RasterizerData in [[stage_in]],
                                constant Uniforms &uniforms [[buffer(11)]])
{
    if (uniforms.materialId == MAT_BOTTOM_LEFT)  { return fragmentPlane  (in, uniforms); }
    if (uniforms.materialId == BUTTON)           { return fragmentCircle  (in, uniforms); }
    
    return in.color;
}

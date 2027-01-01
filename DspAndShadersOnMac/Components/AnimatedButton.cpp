//
// Created by Erik Jourgensen on 12/28/26.
//

#include "AnimatedButton.h"
void AnimatedButton::init(const Uniforms& uniforms)
{
    mUniforms             = uniforms;
}

void AnimatedButton::BuildButton(animated_vertex *vertices, uint32_t& vCount)
{
    //==============================================
    //Button Circle
    //==============================================
    const uint32_t circleStart = vCount;//6

    mUniforms.materialId        = BUTTON;
    constexpr float buttonSize   = 96.f;
    drawCircle(vertices,
               &vCount,
               buttonSize,
               circleBlue,
               -GLOBAL_WIDTH * 0.5f + buttonSize * 0.43f,
               -GLOBAL_HEIGHT * 0.5f + buttonSize * 0.43f);

    const uint32_t circleCount = vCount - circleStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          circleStart,
                                          circleCount);
}

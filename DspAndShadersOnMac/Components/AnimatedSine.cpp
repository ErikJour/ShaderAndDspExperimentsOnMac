//
// Created by Erik Jourgensen on 12/29/26.
//

#include "AnimatedSine.h"

void AnimatedSine::init(const Uniforms& uniforms)
{
    mUniforms             = uniforms;
}

void AnimatedSine::BuildSine(game_vertex *vertices, uint32_t& vCount)
{
    //==============================================
    //Button Circle
    //==============================================
    const uint32_t circleStart = vCount;//6

    mUniforms.materialId        = BUTTON;

    drawSine(vertices,
               &vCount,
               2.0,
               6.0,
               sineBlue,
               -250,
               -3.0,
               250.0,
               2.0);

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

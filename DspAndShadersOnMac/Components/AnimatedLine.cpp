//
// Created by Erik Jourgensen on 12/30/26.
//

#include "AnimatedLine.h"

#include <_inttypes.h>


void AnimatedLine::init(const Uniforms& uniforms)
{
    mUniforms = uniforms;
}

void AnimatedLine::SetMaterial()
{
    mUniforms.materialId = MAT_SINE;
}

void AnimatedLine::BuildLine(animated_vertex *vertices, uint32_t& vCount)
{
    const uint32_t lineStart = vCount;

    SetMaterial();

    generateLine(vertices,
               &vCount,
               500,
               sineBlue,
               500,
               100,
               GLOBAL_WIDTH * 0.5);

    const uint32_t lineCount = vCount - lineStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeLineStrip,
                                          lineStart,
                                          lineCount);
}
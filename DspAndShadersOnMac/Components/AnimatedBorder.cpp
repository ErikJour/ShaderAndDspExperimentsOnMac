//
// Created by Erik Jourgensen on 12/28/26.
//

#include "AnimatedBorder.h"

void AnimatedBorder::init(const Uniforms& uniforms)
{
    mUniforms             = uniforms;
}
void AnimatedBorder::BuildBorder(animated_vertex *vertices, uint32_t& vCount)
{
    //==============================================
    //Left bar
    //==============================================
    constexpr float columnWidth  = 20.f;
    constexpr float columnHeight = GLOBAL_HEIGHT;
    const uint32_t leftBarStart  = vCount;
    mUniforms.materialId         = MAT_BOTTOM_LEFT;


    drawRect(vertices,
               &vCount,
               columnWidth,
               columnHeight,
               borderBlue,
               -GLOBAL_WIDTH * 0.5f,
               -GLOBAL_HEIGHT * 0.5f);

    const uint32_t squareACount = vCount - leftBarStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          leftBarStart,
                                          squareACount);
    //==============================================
    //Right bar
    //==============================================
    const uint32_t squareBStart = vCount;

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                columnWidth,
                columnHeight,
               borderBlue,
               (GLOBAL_WIDTH * 0.5f) - columnWidth,
               -GLOBAL_HEIGHT * 0.5f);


    const uint32_t squareBCount = vCount - squareBStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          squareBStart,
                                          squareBCount);

    //==============================================
    //Top Bar
    //==============================================
    const uint32_t topBarStart   = vCount;
    constexpr float topBarHeight = 20.f;
    constexpr float topBarWidth  = GLOBAL_WIDTH - (topBarHeight * 2.0f);

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                topBarWidth,
                topBarHeight,
               borderBlue,
               (-GLOBAL_WIDTH * 0.5f) + topBarHeight,
               GLOBAL_HEIGHT * 0.5f - topBarHeight);


    const uint32_t topBarCount = vCount - topBarStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          topBarStart,
                                          topBarCount);

    //==============================================
    //Bottom Bar
    //==============================================
    const uint32_t bottomBarStart   = vCount;
    constexpr float bottomBarHeight = 20.f;
    constexpr float bottomBarWidth  = GLOBAL_WIDTH - (bottomBarHeight * 2.0f);

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                bottomBarWidth,
                bottomBarHeight,
               borderBlue,
               (-GLOBAL_WIDTH * 0.5f) + topBarHeight,
               (-GLOBAL_HEIGHT * 0.5f));


    const uint32_t bottomBarCount = vCount - bottomBarStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          bottomBarStart,
                                          bottomBarCount);
}
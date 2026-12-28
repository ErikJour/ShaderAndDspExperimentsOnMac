//
// Created by Erik Jourgensen on 12/28/26.
//

#include "AnimatedGraph.h"

void AnimatedGraph::init(const Uniforms& uniforms)
{
    mUniforms             = uniforms;
}
void AnimatedGraph::BuildXYAxes(game_vertex *vertices, uint32_t& vCount)
{
    constexpr float axisLength = 500.f;
    constexpr float axisWidth  = 2.0f;

    //==================================
    //X Axis
    //==================================
    const uint32_t xAxisStart  = vCount;
    constexpr float widthDiff  = GLOBAL_WIDTH - axisLength;

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                axisLength,
                axisWidth,
               graphBlue,
               (-GLOBAL_WIDTH * 0.5f) + widthDiff * 0.5f,
               0.f);


    const uint32_t xAxisCount = vCount - xAxisStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          xAxisStart,
                                          xAxisCount);

    //==================================
    //Y Axis
    //==================================
    const uint32_t yAxisStart   = vCount;
    constexpr float heightDiff  = GLOBAL_HEIGHT - axisLength;

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                axisWidth,
                axisLength,
               graphBlue,
               (-GLOBAL_WIDTH * 0.5f) + widthDiff * 0.5f,
               (-GLOBAL_HEIGHT * 0.5f) + heightDiff * 0.5f);


    const uint32_t yAxisCount = vCount - xAxisStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          yAxisStart,
                                          yAxisCount);
}

void AnimatedGraph::BuildBackgroundLines(game_vertex *vertices, uint32_t& vCount)
{

    const uint32_t yAxisStart   = vCount;

    mUniforms.materialId = MAT_GRID;

    drawRect(vertices,
               &vCount,
                500,
                500,
               graphBlue,
               -250.f,
               -250.f);


    const uint32_t yAxisCount = vCount - yAxisStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          yAxisStart,
                                          yAxisCount);
}
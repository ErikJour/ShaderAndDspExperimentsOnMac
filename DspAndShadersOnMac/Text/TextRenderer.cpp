//
// Created by Erik Jourgensen on 12/29/26.
//

#include "TextRenderer.h"
#include "FontConfig.h"

void TextRenderer::init(const Uniforms& uniforms)
{
    mUniforms = uniforms;

    try {
        FontParser font{PluginConfig::fontPath};
        mTitle      = GlyphGeometry::buildString(font, "+1");
        mTitleTwo   = GlyphGeometry::buildString(font, "-1");
        mTitleThree = GlyphGeometry::buildString(font, "Time (1s)");
    } catch (const std::exception& e) {
        std::cout << "Failed to build text: " << e.what() << "\n";
    }
}

void TextRenderer::BuildText(animated_vertex *vertices, uint32_t& vCount)
{
    //==============================================
    //+1
    //==============================================
    const uint32_t titleStart = vCount;
    constexpr float fontSize  = 12.f;

    mUniforms.materialId = MAT_TEXT;

    drawText(vertices,
               &vCount,
               mTitle,
               fontSize,
               textWhite,
               -270.f,
               245.f);

    const uint32_t titleCount = vCount - titleStart;
    if (titleCount == 0) return;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          titleStart,
                                          titleCount);

    //==============================================
    //-1
    //==============================================
    const uint32_t titleTwoStart = vCount;

    mUniforms.materialId = MAT_TEXT;

    drawText(vertices,
               &vCount,
               mTitleTwo,
               fontSize,
               textWhite,
               -270.f,
               -252.f);

    const uint32_t titleTwoCount = vCount - titleTwoStart;
    if (titleTwoCount == 0) return;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          titleTwoStart,
                                          titleTwoCount);

    //==============================================
    //Time
    //==============================================
    const uint32_t titleThreeStart = vCount;

    mUniforms.materialId = MAT_TEXT;

    drawText(vertices,
               &vCount,
               mTitleThree,
               fontSize,
               textWhite,
               260.f,
               -3.0f);

    const uint32_t titleThreeCount = vCount - titleThreeStart;
    if (titleThreeCount == 0) return;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          titleThreeStart,
                                          titleThreeCount);
}

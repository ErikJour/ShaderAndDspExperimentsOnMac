//
// Created by Erik Jourgensen on 12/29/26.
//

#ifndef DSPANDSHADERS_TEXTRENDERER_H
#define DSPANDSHADERS_TEXTRENDERER_H
#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/glyphGeometry.h"

inline constexpr vector_float4 textWhite = {   1.0f,
                                               1.0f,
                                               1.0f,
                                               1.0f };

class TextRenderer {
public:
    TextRenderer()  = default;
    ~TextRenderer() = default;
    void init(const Uniforms& uniforms);
    void BuildText(animated_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms  mUniforms{};
    GlyphMesh mTitle{};
    GlyphMesh mTitleTwo{};
    GlyphMesh mTitleThree{};
};


#endif //DSPANDSHADERS_TEXTRENDERER_H

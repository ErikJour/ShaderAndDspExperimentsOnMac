//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_ANIMATEDBORDER_H
#define DSPANDSHADERS_ANIMATEDBORDER_H
#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/RectangleGeo.h"

inline constexpr vector_float4 borderBlue = {   0.0f,
                                                0.0f,
                                                1.0f,
                                                1.0f };


class AnimatedBorder {
public:
    AnimatedBorder()  = default;
    ~AnimatedBorder() = default;
    void init(const Uniforms& uniforms);
    void BuildBorder(animated_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms mUniforms{};


};


#endif //DSPANDSHADERS_ANIMATEDBORDER_H
//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_ANIMATEDBUTTON_H
#define DSPANDSHADERS_ANIMATEDBUTTON_H


#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/CircleGeo.h"

inline constexpr vector_float4 circleBlue = {   0.0f,
                                                0.0f,
                                                1.0f,
                                                1.0f };


class AnimatedButton {
public:
    AnimatedButton()  = default;
    ~AnimatedButton() = default;
    void init(const Uniforms& uniforms);
    void BuildButton(animated_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms mUniforms{};


};


#endif //DSPANDSHADERS_ANIMATEDBUTTON_H
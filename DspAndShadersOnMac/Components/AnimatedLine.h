//
// Created by Erik Jourgensen on 12/30/26.
//

#ifndef DSPANDSHADERS_ANIMATEDLINE_H
#define DSPANDSHADERS_ANIMATEDLINE_H


#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/LineGeo.h"

inline constexpr vector_float4 sineBlue = {   0.0f,
                                                0.0f,
                                                1.0f,
                                                1.0f };


class AnimatedLine {
public:
    AnimatedLine()  = default;
    ~AnimatedLine() = default;
    void init(const Uniforms& uniforms);
    void SetMaterial() ;
    void BuildLine(animated_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms mUniforms{};


};


#endif //DSPANDSHADERS_ANIMATEDLINE_H
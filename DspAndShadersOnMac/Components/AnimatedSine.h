//
// Created by Erik Jourgensen on 12/29/26.
//

#ifndef DSPANDSHADERS_ANIMATEDSINE_H
#define DSPANDSHADERS_ANIMATEDSINE_H

#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/SineGeo.h"

inline constexpr vector_float4 sineBlue = {   0.0f,
                                                0.0f,
                                                1.0f,
                                                1.0f };


class AnimatedSine {
public:
    AnimatedSine()  = default;
    ~AnimatedSine() = default;
    void init(const Uniforms& uniforms);
    void BuildSine(game_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms mUniforms{};


};


#endif //DSPANDSHADERS_ANIMATEDSINE_H
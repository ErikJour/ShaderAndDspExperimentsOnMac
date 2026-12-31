//
// Created by Erik Jourgensen on 12/28/26.
//

#ifndef DSPANDSHADERS_ANIMATEDGRAPH_H
#define DSPANDSHADERS_ANIMATEDGRAPH_H
#include <cstdint>
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "../Geometries/RectangleGeo.h"

inline constexpr vector_float4 graphBlue = {   0.0f,
                                                0.0f,
                                                1.0f,
                                                1.0f };

constexpr float axisLength = 500.f;
constexpr float axisWidth  = 4.0f;
constexpr float centered   = axisWidth * 0.5f;

class AnimatedGraph {
public:
    AnimatedGraph()  = default;
    ~AnimatedGraph() = default;
    void init(const Uniforms& uniforms);
    void BuildXYAxes(animated_vertex *vertices, uint32_t& vCount);
    void BuildBackgroundLines(animated_vertex *vertices, uint32_t& vCount);

    MTL::RenderCommandEncoder* mRenderCommandEncoder = nullptr;

private:
    Uniforms mUniforms{};

};


#endif //DSPANDSHADERS_ANIMATEDGRAPH_H
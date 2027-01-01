//
//  AnimatedRenderer.hpp
//  DspAndShadersOnMacApp
//
//  Created by Erik Jourgensen on 11/19/26.
//

#ifndef AnimatedRenderer_hpp
#define AnimatedRenderer_hpp
#include <Metal/Metal.hpp>
#include <MetalKit/MetalKit.hpp>
#include "Common.h"
#include "../Audio/AudioRenderer.h"
#include "../Components/AnimatedBorder.h"
#include "../Components/AnimatedButton.h"
#include "../Components/AnimatedGraph.h"
#include "../Text/TextRenderer.h"
#include "../Components/AnimatedLine.h"

static constexpr size_t kMaxFramesInFlight = 3;
inline constexpr vector_float4 blue    = { 0.0f, 0.0f, 1.0f, 1.0f };
inline constexpr vector_float4 red     = { 1.0f, 0.0f, 0.0f, 1.0f };
inline constexpr vector_float4 green   = { 0.0f, 1.0f, 0.0f, 1.0f };
inline constexpr vector_float4 magenta = { 1.0f, 0.0f, 1.0f, 1.0f };

class AnimatedRenderer {
public:
    explicit AnimatedRenderer(MTL::Device* device, MyRenderer* audioRenderer);
    ~AnimatedRenderer();
    void InitObjects();
    void SetUniforms();
    void RenderMeshes(animated_vertex *vertices);
    void Draw(const MTK::View* view);
    void BuildShaders();
    void BuildBuffers();
    void MouseDown(float x, float y);
    void MouseUp(float x, float y);
    void setBottomLeftClicked(bool clicked);
    void UpdateWaveform();
   
private:
    MTL::Device*                                 mDevice;
    std::array<NS::SharedPtr<MTL::Buffer>,
                            kMaxFramesInFlight>  mVertexBuffers;
    MTL::CommandQueue*                           mCommandQueue;
    MTL::RenderCommandEncoder*                   mRenderCommandEncoder = nullptr;
    MTL::RenderPipelineState*                    mPipelineState{};
    AnimatedRenderCommands                       mGameRenderCommands{};
    Uniforms                                     mUniforms{};
    MyRenderer*                                  mAudioRenderer;
    dispatch_semaphore_t                         mFrameBoundarySemaphore;
    uint32_t                                     mCurrentFrameIndex;
    float                                        mAudioData{};
    AnimatedBorder                               mBorder{};
    AnimatedButton                               mButton{};
    AnimatedGraph                                mGraph{};
    TextRenderer                                 mText{};
    AnimatedLine                                 mLine{};
    std::array<float, 256> mWindow {};


};


#endif /* AnimatedRenderer_hpp */

//
//  AnimatedRenderer.cpp
//  DspAndShadersOnMacApp
//
//  Created by Erik Jourgensen on 11/19/26.
//
#include "AnimatedRenderer.hpp"

constexpr uint32_t materialCount = 2;

AnimatedRenderer::AnimatedRenderer(MTL::Device* device, MyRenderer* audioRenderer) : mDevice{device->retain()},                         mAudioRenderer{audioRenderer}{
    
    mCommandQueue           = mDevice->newCommandQueue();
    mFrameBoundarySemaphore = dispatch_semaphore_create(kMaxFramesInFlight);
    mCurrentFrameIndex      = 0;
    BuildShaders();
    BuildBuffers();
}

AnimatedRenderer::~AnimatedRenderer() {
    mCommandQueue->release();
    mDevice->release();
}

void AnimatedRenderer::SetUniforms()
{
    for (uint32_t m = 0; m < materialCount; m++) {
        mUniforms.materialId = m;
        //Uniforms are set at index 11
        mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                             sizeof(Uniforms),
                                             11);
    }
}

void AnimatedRenderer::BuildShaders()
{
    using NS::StringEncoding::UTF8StringEncoding;

    NS::Error*  error   = nullptr;
    NS::String* libPath = NS::Bundle::mainBundle()->resourcePath()
                              ->stringByAppendingString(MTLSTR("/default.metallib"));
    MTL::Library* lib   = mDevice->newLibrary(NS::URL::fileURLWithPath(libPath), &error);
    if (!lib) {
        std::cout << "Failed to load metallib at path " << libPath->utf8String();
        if (error) std::cout << ": " << error->localizedDescription()->utf8String();
        std::cout << "\n";
        assert(false);
    }


    MTL::Function* vertexFunction   = lib->newFunction( NS::String::string("vertexMain", UTF8StringEncoding));

    MTL::Function* fragmentFunction = lib->newFunction( NS::String::string("fragmentMain", UTF8StringEncoding));

    MTL::RenderPipelineDescriptor* renderPipelineDescriptor = MTL::RenderPipelineDescriptor::alloc()->init();

    renderPipelineDescriptor->setVertexFunction( vertexFunction );

    renderPipelineDescriptor->setFragmentFunction( fragmentFunction );

    renderPipelineDescriptor->colorAttachments()->object(0)->setPixelFormat( MTL::PixelFormat::PixelFormatBGRA8Unorm_sRGB );

    MTL::RenderPipelineColorAttachmentDescriptor* colorAttachment = renderPipelineDescriptor->colorAttachments()->object(0);
    colorAttachment->setPixelFormat(MTL::PixelFormat::PixelFormatBGRA8Unorm_sRGB);
    colorAttachment->setBlendingEnabled(true);
    colorAttachment->setRgbBlendOperation(MTL::BlendOperationAdd);
    colorAttachment->setAlphaBlendOperation(MTL::BlendOperationAdd);
    colorAttachment->setSourceRGBBlendFactor(MTL::BlendFactorSourceAlpha);
    colorAttachment->setSourceAlphaBlendFactor(MTL::BlendFactorSourceAlpha);
    colorAttachment->setDestinationRGBBlendFactor(MTL::BlendFactorOneMinusSourceAlpha);
    colorAttachment->setDestinationAlphaBlendFactor(MTL::BlendFactorOneMinusSourceAlpha);


    mPipelineState = mDevice->newRenderPipelineState( renderPipelineDescriptor, &error );
    if ( !mPipelineState ){
        std::cout << error->localizedDescription()->utf8String()<< "\n";
        assert( false );
       }

    vertexFunction->release();
    fragmentFunction->release();
    renderPipelineDescriptor->release();
    lib->release();
}

void AnimatedRenderer::BuildBuffers()
{
 
    auto page = static_cast<unsigned long>(getpagesize());
    auto raw  = static_cast<NS::UInteger>(GLOBAL_WIDTH * GLOBAL_HEIGHT * sizeof(game_vertex));
    NS::UInteger vertexBufferSize = (raw + page - 1) & ~(page - 1);

 
    for (size_t i = 0; i < kMaxFramesInFlight; i++) {
        
        //We allocate a pointer to hold a buffer
        auto *buf     = static_cast<VertexBuffer*>(malloc(sizeof(VertexBuffer)));
        
        //The buffer's position and color can be stored in here
        buf->vertices = static_cast<game_vertex*>(mmap(nullptr, vertexBufferSize,
                                            PROT_READ | PROT_WRITE,
                                            MAP_PRIVATE | MAP_ANON, -1, 0));
        
        //Put this into a game render command
        mGameRenderCommands.vertexBuffer[i] = buf;

        //We create a metal buffer that takes in position and color, is the size in bytes of pages (I think) multipled by aspect ratio
        MTL::Buffer* metalBuffer = mDevice->newBuffer(buf->vertices,
                                                      vertexBufferSize,
                                                      MTL::ResourceStorageModeShared,
                                                      ^(void* p, NS::UInteger len) { munmap(p, len); });
        
        //Add the metal buffer to the vertex buffer array
        mVertexBuffers[i] = NS::TransferPtr(metalBuffer);
    }

}

void AnimatedRenderer::RenderMeshes(game_vertex *vertices) {
    uint32_t vertexCount         = 0;
    BuildBorder(vertices, vertexCount);
    BuildButton(vertices, vertexCount);
    BuildGraph(vertices, vertexCount);
}


void AnimatedRenderer::Draw(const MTK::View *view) {
    
    //Read about this in the Metal book
    dispatch_semaphore_wait(mFrameBoundarySemaphore, DISPATCH_TIME_FOREVER);
    //Current frame in the triple buffering I am guessing
    uint32_t frameIndex   = mCurrentFrameIndex;

    game_vertex *vertices = mGameRenderCommands.vertexBuffer[frameIndex]->vertices;

    NS::AutoreleasePool* pool = NS::AutoreleasePool::alloc()->init();

    //get the current command buffer object to encode commands for execution in the GPU
    auto* commandBuffer = mCommandQueue->commandBuffer();
    
    //get the current render pass descriptor that will be populated with different render targets and their information
    auto* renderPassDescriptor = view->currentRenderPassDescriptor();

    MTL::RenderPassColorAttachmentDescriptor* color0 =
        renderPassDescriptor->colorAttachments()->object(0);

    color0->setLoadAction(MTL::LoadActionClear);
    color0->setClearColor(MTL::ClearColor::Make(0.0, 0.0, 0.0, 1.0));

    mRenderCommandEncoder = commandBuffer->renderCommandEncoder(renderPassDescriptor);

    CGSize drawableSize = view->drawableSize();
    
    MTL::Viewport viewPort = { 0.0, 0.0,
                            drawableSize.width,
                            drawableSize.height,
                            0.0,
                            1.0 };

    mRenderCommandEncoder->setViewport(viewPort);
    mRenderCommandEncoder->setRenderPipelineState(mPipelineState);
    mRenderCommandEncoder->setVertexBuffer(mVertexBuffers[mCurrentFrameIndex].get(), 0, 0);
    
    // PASS UNIFORMS TO FRAGMENT SHADER AT INDEX 11
    mAudioData           = mAudioRenderer->data.outputData;
    mUniforms.audioData += mAudioData * 0.05f;
        
    mUniforms.viewportSize = vector_float2 { GLOBAL_WIDTH,
                                             GLOBAL_HEIGHT };

    SetUniforms();

    RenderMeshes(vertices);

    mRenderCommandEncoder->endEncoding();
    mRenderCommandEncoder = nullptr;
    commandBuffer->presentDrawable(view->currentDrawable());
        
    uint32_t nextIndex = mCurrentFrameIndex + 1;
    if (nextIndex > 2) {
        nextIndex = 0;
    }

    mCurrentFrameIndex = nextIndex;

    dispatch_semaphore_t semaphore = mFrameBoundarySemaphore;
    
    commandBuffer->addCompletedHandler([semaphore](MTL::CommandBuffer*) {
        dispatch_semaphore_signal(semaphore);
    });
    
    commandBuffer->commit();

    pool->release();

}

void AnimatedRenderer::MouseDown(float /*x*/, float /*y*/)
{
    setBottomLeftClicked(true);
}

void AnimatedRenderer::MouseUp(float /*x*/, float /*y*/)
{
    setBottomLeftClicked(false);
    mAudioRenderer->onOff = false;
}

void AnimatedRenderer::setBottomLeftClicked(bool clicked)
{
    //Check bottom left square for click
    mUniforms.clickedSquare.bottomLeft  = clicked;
    //Turn on the audio
    mAudioRenderer->onOff               = true;
    mAudioRenderer->osc.setFrequency(349.23);
}

void AnimatedRenderer::BuildBorder(game_vertex *vertices, uint32_t& vCount)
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
               blue,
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
               blue,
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
               blue,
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
               blue,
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

void AnimatedRenderer::BuildButton(game_vertex *vertices, uint32_t& vCount)
{
    //==============================================
    //Button Circle
    //==============================================
    const uint32_t circleStart = vCount;//6

    mUniforms.materialId = BUTTON;
    float buttonSize      = 133.f;
    drawCircle(vertices,
               &vCount,
               buttonSize,
               blue,
               -GLOBAL_WIDTH * 0.5f + buttonSize * 0.33f,
               -GLOBAL_HEIGHT * 0.5f + buttonSize * 0.33f);

    uint32_t circleCount = vCount - circleStart;

    mRenderCommandEncoder->setVertexBytes(&mUniforms,
                                          sizeof(Uniforms),
                                          11);

    mRenderCommandEncoder->setFragmentBytes(&mUniforms,
                                            sizeof(Uniforms),
                                            11);

    mRenderCommandEncoder->drawPrimitives(MTL::PrimitiveType::PrimitiveTypeTriangle,
                                          circleStart,
                                          circleCount);
}

void AnimatedRenderer::BuildGraph(game_vertex *vertices, uint32_t& vCount)
{
    //==================================
    //X Axis
    //==================================
    const uint32_t xAxisStart   = vCount;
    constexpr float xAxisHeight = 2.0f;
    constexpr float xAxisWidth  = 333.f;
    constexpr float widthDiff  = GLOBAL_WIDTH - xAxisWidth;

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                xAxisWidth,
                xAxisHeight,
               blue,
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
    constexpr float yAxisHeight = 333.0f;
    constexpr float heightDiff  = GLOBAL_HEIGHT - yAxisHeight;
    constexpr float yAxisWidth  = 2.f;

    mUniforms.materialId = MAT_BOTTOM_LEFT;

    drawRect(vertices,
               &vCount,
                yAxisWidth,
                yAxisHeight,
               blue,
               0.f,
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


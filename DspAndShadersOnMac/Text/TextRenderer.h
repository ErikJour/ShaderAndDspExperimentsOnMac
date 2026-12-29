//
// Created by Erik Jourgensen on 12/29/26.
//

#ifndef DSPANDSHADERS_TEXTRENDERER_H
#define DSPANDSHADERS_TEXTRENDERER_H


class TextRenderer {

    void Scene::initializeText(FontParser& font, const std::string text)
    {
        mFont = font;
        int parsed = 0, emptyOrCompound = 0;
        for (uint16_t g = 0; g < font.glyphCount(); g++)
            (font.getGlyphByIndex(g).isEmpty() ? emptyOrCompound : parsed)++;
        std::vector<GlyphVertex> vertices;
        std::vector<GlyphIndex>  indices;

        GlyphGeometry::buildString(vertices, indices, font, text);
        uploadGlyphMesh(vertices, indices);
    }

    void Scene::uploadGlyphMesh(const std::vector<GlyphVertex>& vertices,
                            const std::vector<GlyphIndex>&  indices)
    {
        if (mPresetVertexBuffer) { wgpuBufferRelease(mPresetVertexBuffer); mPresetVertexBuffer = nullptr; }
        if (mPresetIndexBuffer)  { wgpuBufferRelease(mPresetIndexBuffer);  mPresetIndexBuffer  = nullptr; }

        mPresetIndexCount = static_cast<uint32_t>(indices.size());
        if (vertices.empty() || indices.empty()) return;

        WGPUBufferDescriptor bd{};
        bd.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Vertex;
        bd.size  = vertices.size() * sizeof(GlyphVertex);
        mPresetVertexBuffer = wgpuDeviceCreateBuffer(mDevice, &bd);
        wgpuQueueWriteBuffer(mQueue, mPresetVertexBuffer, 0, vertices.data(), bd.size);

        std::vector<GlyphIndex> padded = indices;
        if (padded.size() % 2 != 0) padded.push_back(0);

        bd.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Index;
        bd.size  = padded.size() * sizeof(GlyphIndex);
        mPresetIndexBuffer = wgpuDeviceCreateBuffer(mDevice, &bd);
        wgpuQueueWriteBuffer(mQueue, mPresetIndexBuffer, 0, padded.data(), bd.size);
    }

};


#endif //DSPANDSHADERS_TEXTRENDERER_H
#include "f4_common.h"

// src: PC_PDB_2019 0x141d0d8c0
// BSGraphics::Renderer::CreateIndexBuffer - queues an index buffer creation request.

extern "C" unsigned int _tls_index;
extern "C" __declspec(thread) unsigned char DAT_146a8d534;

class BSD3DResourceCreator;

namespace BSGraphics
{
    class Buffer
    {
    };

    class IndexBuffer : public Buffer
    {
    };

    struct BufferCreationRequest
    {
        unsigned char reserved0[8];
        unsigned int eBufferType;
        unsigned int uiByteWidth;
        unsigned char bUseSystemMemory;
        unsigned char reserved1[7];
    };

    struct RendererData
    {
        unsigned char reserved0[8];
        ::BSD3DResourceCreator* pResourceCreator;
    };

    class Renderer
    {
        bool bSkipNextPresent;
        unsigned char reserved0[7];
        void* ResetRenderTargets;
        RendererData Data;
    public:
        IndexBuffer* CreateIndexBuffer(unsigned int auiIndexCount, unsigned short const* apIndices);
    };
}

extern "C" BSGraphics::Buffer* FUN_141d49010(BSD3DResourceCreator* pCreator,
                                              const BSGraphics::BufferCreationRequest& request,
                                              const void* pData);

BSGraphics::IndexBuffer* BSGraphics::Renderer::CreateIndexBuffer(unsigned int auiIndexCount, unsigned short const* apIndices)
{
    BufferCreationRequest bufferCreationRequest;
    bufferCreationRequest.uiByteWidth = auiIndexCount * 2;
    bufferCreationRequest.eBufferType = 1;
    bufferCreationRequest.bUseSystemMemory = DAT_146a8d534;
    return static_cast<IndexBuffer*>(FUN_141d49010(Data.pResourceCreator, bufferCreationRequest, apIndices));
}

// src/f4staging/f4blk_141d00000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x141d0c160
namespace f4m_141d0c160 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d0c160
void BSGraphics::Renderer::DrawTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles, IndexBuffer* apAlternateIndexBuffer)
{
    ShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->GetShadowState() : DAT_1461ddc68->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);

    IndexBuffer* indices = apAlternateIndexBuffer ? apAlternateIndexBuffer : apTriShape->pIB;
    WaitBufferUntilReady(indices, DAT_146a8cb18);
    DAT_146a8cb18->IASetIndexBuffer(indices->buffer, DXGI_FORMAT_R16_UINT, indices->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, DAT_146a8cb18);
    DAT_146a8cb18->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    DAT_146a8cb18->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace f4m_141d0c160

// @f4 0x141d0c2a0
namespace f4m_141d0c2a0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawTriShapeLargeIndices(TriShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d0c2a0
void BSGraphics::Renderer::DrawTriShapeLargeIndices(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTriangles)
{
    ShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->GetShadowState() : DAT_1461ddc68->GetShadowState();
    const unsigned __int64 vertexDesc = apTriShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST &&
        state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, DAT_146a8cb18);
    DAT_146a8cb18->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R32_UINT, apTriShape->pIB->GetByteOffset());

    unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apTriShape->pVB->GetByteOffset();
    WaitBufferUntilReady(apTriShape->pVB, DAT_146a8cb18);
    DAT_146a8cb18->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    DAT_146a8cb18->DrawIndexed(auiNumTriangles * 3, auiStartIndex, 0);
}
}   // namespace f4m_141d0c2a0

// @f4 0x141d0c3d0
namespace f4m_141d0c3d0 {
namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* buffer;

        unsigned int GetByteOffset() const
        {
            return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
        }
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class ShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    class Context
    {
    public:
        ShadowState& GetShadowState()
        {
            return *reinterpret_cast<ShadowState*>(reinterpret_cast<char*>(this) + 0x1B70);
        }
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawInstancedTriShape(TriShape*, unsigned int, unsigned int, unsigned int, unsigned __int64, VertexBuffer*);
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d0c3d0
void BSGraphics::Renderer::DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex,
                                        unsigned int auiNumTrianglesPerInstance, unsigned int auiNumInstances,
                                               unsigned __int64 uiVertexDesc, VertexBuffer* apInstanceVB)
{
    ShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->GetShadowState() : DAT_1461ddc68->GetShadowState();

    if (state.VertexDesc() != uiVertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = uiVertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apTriShape->pIB, DAT_146a8cb18);
    DAT_146a8cb18->IASetIndexBuffer(apTriShape->pIB->buffer, DXGI_FORMAT_R16_UINT, apTriShape->pIB->GetByteOffset());

    if (apInstanceVB) {
        unsigned int uistride[2] = {
            static_cast<unsigned int>((uiVertexDesc << 2) & 0x3C),
            static_cast<unsigned int>((uiVertexDesc >> 2) & 0x3C)
        };
        unsigned int uioffset[2] = {apTriShape->pVB->GetByteOffset(), apInstanceVB->GetByteOffset()};
        WaitBufferUntilReady(apTriShape->pVB, DAT_146a8cb18);
        WaitBufferUntilReady(apInstanceVB, DAT_146a8cb18);
        ID3D11Buffer* pbuffers[2] = {apTriShape->pVB->buffer, apInstanceVB->buffer};
        DAT_146a8cb18->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    } else {
        unsigned int uistride = static_cast<unsigned int>((apTriShape->uiVertexDesc << 2) & 0x3C);
        unsigned int uioffset = apTriShape->pVB->GetByteOffset();
        WaitBufferUntilReady(apTriShape->pVB, DAT_146a8cb18);
        DAT_146a8cb18->IASetVertexBuffers(0, 1, &apTriShape->pVB->buffer, &uistride, &uioffset);
    }
    DAT_146a8cb18->DrawIndexedInstanced(auiNumTrianglesPerInstance * 3, auiNumInstances, auiStartIndex, 0, 0);
}
}   // namespace f4m_141d0c3d0

// @f4 0x141d0c5c0
namespace f4m_141d0c5c0 {
// Object whose reference count is bumped; only the count field is known.
struct RefCountTarget_141d0c5c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    volatile long refCount; // 0x18
};

// src: reasoned name -- atomically increments the second argument's reference count
void FUN_141d0c5c0(void* context, RefCountTarget_141d0c5c0* target)
{
    _InterlockedIncrement(&target->refCount);
}
}   // namespace f4m_141d0c5c0

// @f4 0x141d0c5d0
namespace f4m_141d0c5d0 {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 DAT_1461e2f40;
void FUN_141d499a0(unsigned __int64, void*);
void FUN_141d1ef60(unsigned __int64, Arg1*);

void FUN_141d0c5d0(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	FUN_141d499a0(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	FUN_141d499a0(apThis->u18, v1);
	}
	FUN_141d1ef60(DAT_1461e2f40, apArg1);
	}
}
}   // namespace f4m_141d0c5d0

// @f4 0x141d0c640
namespace f4m_141d0c640 {
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
    template <int Size, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;
    class Buffer;
    class IndexBuffer;
    class VertexBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        void* unk00;
        unsigned int bufferType;
        unsigned int byteSize;
        unsigned char creationFlags;
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest&, const void*);
};

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* DAT_1461e2f90;
extern __declspec(thread) unsigned char DAT_146a8d534;

namespace BSGraphics
{
    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        unsigned int uiDynamicBufferSize;
    };

    struct RendererData
    {
        void* unk00;
        BSD3DResourceCreator* resourceCreator;
    };

    class Renderer
    {
    public:
        VertexBuffer* CreateVertexBuffer(unsigned int&, void*, unsigned int, unsigned __int64);
        DynamicTriShape* CreateDynamicTriShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0c640
BSGraphics::DynamicTriShape* BSGraphics::Renderer::CreateDynamicTriShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicTriShape* shape = new (DAT_1461e2f90->Allocate()) DynamicTriShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = DAT_146a8d534;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace f4m_141d0c640

// @f4 0x141d0c740
namespace f4m_141d0c740 {
inline void* operator new(size_t, void* where) { return where; }

struct Pool {
    uint8_t unk00[0x10];
    void* allocator;
};

struct Allocator;
extern Allocator* DAT_1461e2f90;
void* FUN_141d1e670(Allocator* allocator);

struct CacheNode {
    CacheNode() : key(0), value(0), owner(0), refs(0), cost(0) {}

    void* key;
    void* value;
    void* owner;
    uint32_t refs;
    uint32_t unk1c;
    uint32_t cost;
};

struct Cache {
    CacheNode* FUN_141d0c740(void* key, uint32_t scale);
    Pool* FUN_141d0c7f0();
    void* FUN_141d0d530(uint32_t* status, void* a, void* b, void* key);
};

// Creates a cache node for key.
CacheNode* Cache::FUN_141d0c740(void* key, uint32_t scale) {
    Pool* pool = FUN_141d0c7f0();
    CacheNode* node = new (FUN_141d1e670(DAT_1461e2f90)) CacheNode();
    uint32_t status = 0;
    node->value = FUN_141d0d530(&status, 0, 0, key);
    node->owner = pool->allocator;
    node->key = key;
    node->refs = 1;
    node->cost = ((reinterpret_cast<uintptr_t>(key) >> 2) & 0x3c) * scale;
    return node;
}
}   // namespace f4m_141d0c740

// @f4 0x141d0c7f0
namespace f4m_141d0c7f0 {
// src: PC_PDB_2019 0x141d0c7f0

namespace BSGraphics {

// A dynamic vertex or index buffer: the resource data the renderer owns plus the description it was created from.
class Buffer
{
public:
    void SetData(void* pData)
    {
        uiOffset = 0xFFFFFFFF;
        this->pData = pData;
    }

    void*    pData;          // +0x00  the copy in system memory
    void*    pUnknown08;     // +0x08
    void*    pUnknown10;     // +0x10
    void*    pUnknown18;     // +0x18
    void*    pUnknown20;     // +0x20
    void*    pUnknown28;     // +0x28
    unsigned int uiFlags;    // +0x30  0xFFFFFFFF while the buffer has no resource
    unsigned int uiSize;     // +0x34
    unsigned int uiOffset;   // +0x38  0xFFFFFFFF while the buffer is unbound
    unsigned int uiUnknown3c;// +0x3c
    unsigned int uiCount;    // +0x40
    unsigned int uiUnknown44;// +0x44
    unsigned int uiUnknown48;// +0x48
    unsigned short usUnknown4c; // +0x4c
    unsigned char  ucUnknown4e; // +0x4e
};

// A triangle list kept in the renderer's dynamic buffers.
class DynamicTriShape
{
public:
    unsigned long long uiVertexDesc;        // +0x00  the vertex description the shape needs
    Buffer*            pVertexBuffer;       // +0x08
    Buffer*            pIndexBuffer;        // +0x10
    unsigned int       uiBufferIndex;       // +0x18  0xFFFFFFFF while the shape has no buffer
    unsigned int       uiUnknown1c;         // +0x1c
    unsigned int       uiDynamicBufferSize; // +0x20
    unsigned int       uiUnknown24;         // +0x24
};

class Renderer
{
public:
    DynamicTriShape* GetParticlesDynamicTriShape();
};

}  // namespace BSGraphics

// The renderer's thread-local state: the particle geometry the renderer keeps bound.
struct RENDERER_STATE
{
    unsigned char aucUnknown[0x2e38];   // +0x0000
    void*         pParticleIndexBuffer; // +0x2e38
    void*         pParticleVertexBuffer;// +0x2e40
};

// The particle geometry. The getter fills them in on first use; the mask records which of them are ready.
extern __declspec(align(16)) BSGraphics::Buffer DAT_146505710;   // vb
extern __declspec(align(16)) BSGraphics::Buffer DAT_146505770;   // ib
extern BSGraphics::DynamicTriShape  DAT_1465057c0;   // trishape
extern unsigned int                 DAT_146505760;   // initialised mask (bit 0 vb, bit 1 ib, bit 2 trishape)
extern __declspec(thread) RENDERER_STATE* DAT_146a8cb20;

BSGraphics::DynamicTriShape* BSGraphics::Renderer::GetParticlesDynamicTriShape()
{
    unsigned int uiMask = DAT_146505760;

    if (!(uiMask & 1))
    {
        DAT_146505710.uiFlags = 0xFFFFFFFF;
        DAT_146505710.pData = 0;
        DAT_146505710.pUnknown08 = 0;
        DAT_146505710.pUnknown10 = 0;
        DAT_146505710.pUnknown18 = 0;
        DAT_146505710.pUnknown20 = 0;
        DAT_146505710.pUnknown28 = 0;
        DAT_146505710.uiSize = 0;
        DAT_146505710.uiOffset = 0;
        DAT_146505710.uiUnknown3c = 0;
        DAT_146505710.uiCount = 0;
        uiMask |= 1;
        DAT_146505760 = uiMask;
        DAT_146505710.uiUnknown44 = 0;
        DAT_146505710.uiUnknown48 = 0;
        DAT_146505710.usUnknown4c = 0;
        DAT_146505710.ucUnknown4e = 0;
    }

    if (!(uiMask & 2))
    {
        DAT_146505770.uiFlags = 0xFFFFFFFF;
        DAT_146505770.pData = 0;
        DAT_146505770.pUnknown08 = 0;
        DAT_146505770.pUnknown10 = 0;
        DAT_146505770.pUnknown18 = 0;
        DAT_146505770.pUnknown20 = 0;
        DAT_146505770.pUnknown28 = 0;
        DAT_146505770.uiSize = 0;
        DAT_146505770.uiOffset = 0;
        DAT_146505770.uiUnknown3c = 0;
        DAT_146505770.uiCount = 0;
        uiMask |= 2;
        DAT_146505760 = uiMask;
        DAT_146505770.uiUnknown44 = 0;
        DAT_146505770.uiUnknown48 = 0;
        DAT_146505770.usUnknown4c = 0;
        DAT_146505770.ucUnknown4e = 0;
    }

    RENDERER_STATE* pState = DAT_146a8cb20;

    DAT_146505710.SetData(pState->pParticleVertexBuffer);
    DAT_146505770.SetData(pState->pParticleIndexBuffer);

    if (!(uiMask & 4))
    {
        DAT_1465057c0.uiBufferIndex = 0xFFFFFFFF;
        DAT_1465057c0.uiVertexDesc = 0x4840203002000041ULL;
        uiMask |= 4;
        DAT_146505760 = uiMask;
        DAT_1465057c0.pVertexBuffer = &DAT_146505710;
        DAT_1465057c0.uiDynamicBufferSize = 1;
        DAT_1465057c0.pIndexBuffer = &DAT_146505770;
    }

    return &DAT_1465057c0;
}
}   // namespace f4m_141d0c7f0

// @f4 0x141d0c960
namespace f4m_141d0c960 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern uint32_t DAT_14609bfa4;

struct ID3D11DeviceContext {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual uint32_t Map(void* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, void* mapped) = 0;
};

class BufferWrapper {
public:
    void* buffer;           // 0x00
    char pad0[0x1c];
    void** waitHandle;      // 0x28
    char pad1[0x14];
    uint32_t waitCount;     // 0x44
};

class BSDynamicTriShape {
public:
    char pad0[0x190];
    BufferWrapper* dynamicData;   // 0x190
    uint32_t uiOffset;            // 0x198
};

namespace BSGraphics {

class DynamicTriShapeDrawData {
public:
    void* pBuffer;          // 0x00
    uint32_t Offset;        // 0x08
};

class DynamicTriShape {
public:
    char pad0[0x20];
    uint32_t uiDynamicBufferSize;   // 0x20
};

class RendererData {
public:
    char pad0[0x2d90];
    void* buffers[8];       // 0x2d90
};

void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* context, uint32_t size, uint32_t& offset, uint32_t& bufferIndex);

class Renderer {
public:
    // src: PC_PDB_2019 0x141d0c960
    void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize);
};

} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern __declspec(thread) BSGraphics::RendererData* DAT_146a8cb20;

struct MappedSubresource {
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

// src: PC_PDB_2019 0x141d0c960
void* BSGraphics::Renderer::MapDynamicTriShapeDynamicData(BSDynamicTriShape* apDynTriShape, DynamicTriShape* apTriShape, DynamicTriShapeDrawData& arDrawData, uint32_t auiSize)
{
    if (apDynTriShape) {
        if (apDynTriShape->dynamicData && apDynTriShape->dynamicData->waitCount > 0)
            WaitForSingleObjectEx(*apDynTriShape->dynamicData->waitHandle, 0xFFFFFFFFu, 0);

        arDrawData.pBuffer = apDynTriShape->dynamicData->buffer;
        arDrawData.Offset = apDynTriShape->uiOffset * DAT_14609bfa4;

        MappedSubresource mapped;
        DAT_146a8cb18->Map(arDrawData.pBuffer, 0, 5, 0, &mapped);
        return (char*)mapped.pData + arDrawData.Offset;
    }

    uint32_t size = auiSize;
    if (size == 0 && apTriShape)
        size = apTriShape->uiDynamicBufferSize;

    uint32_t bufferIndex = 0;
    void* mapped = AllocateAndMapDynamicVertexBuffer(DAT_146a8cb18, size, arDrawData.Offset, bufferIndex);
    arDrawData.pBuffer = DAT_146a8cb20->buffers[bufferIndex];
    return mapped;
}
}   // namespace f4m_141d0c960

// @f4 0x141d0ca80
namespace f4m_141d0ca80 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern __declspec(thread) uint32_t DAT_146a8cb18;

void FUN_141d0ca80(uint64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &DAT_146a8cb18;
                     ((Callback3V)(*(uint64_t *)(*value1 + 0x78)))((uint64_t)(value1), (uint64_t)(*argument3), (uint64_t)(0));
  return;
}
}   // namespace f4m_141d0ca80

// @f4 0x141d0cac0
namespace f4m_141d0cac0 {
struct D3DBuffer;
struct Context;
struct ContextMethods {
  void *deviceMethods[12];
  void (*DrawIndexed)(Context *, unsigned, unsigned, int);
  void *more1[5];
  void (*IASetVertexBuffers)(Context *, unsigned, unsigned, D3DBuffer **,
                             unsigned *, unsigned *);
  void (*IASetIndexBuffer)(Context *, D3DBuffer *, unsigned, unsigned);
};
struct Context {
  ContextMethods *methods;
};
struct GPUBuffer {
  D3DBuffer *buffer;
  char data[0x40];
  unsigned offset;
};
struct DrawState {
  unsigned dirtyFlags;
  char pad0[0x67c];
  unsigned long long vertexDesc;
  char pad1[0x20];
  unsigned topology;
};
struct RenderState {
  char deviceData[0x1b70];
  DrawState draw;
};
struct DynamicTriShape {
  unsigned long long vertexDesc;
  GPUBuffer *vertexBuffer;
  GPUBuffer *indexBuffer;
};
struct DynamicTriShapeDrawData {
  D3DBuffer *buffer;
  unsigned offset;
};
extern __declspec(thread) Context *DAT_146a8cb18;
extern __declspec(thread) RenderState *DAT_146a8cb20;
extern RenderState *DAT_1461ddc68;
extern void FUN_141d16c00(bool abFlush, bool abIsComputeShader);

namespace BSGraphics {
struct Renderer {
  void DrawDynamicTriShape(DynamicTriShape *apTriShape,
                           DynamicTriShapeDrawData &arDrawData,
                           unsigned auiStartIndex, unsigned auiNumTriangles,
                           GPUBuffer *apAlternateIndexBuffer);
};
// src: PC_PDB_2019 0x141d0cac0
void Renderer::DrawDynamicTriShape(DynamicTriShape *apTriShape,
                                   DynamicTriShapeDrawData &arDrawData,
                                   unsigned auiStartIndex,
                                   unsigned auiNumTriangles,
                                   GPUBuffer *apAlternateIndexBuffer) {
  DrawState &state =
      DAT_146a8cb20 ? DAT_146a8cb20->draw : DAT_1461ddc68->draw;
  unsigned long long desc = apTriShape->vertexDesc;
  if (state.vertexDesc != desc) {
    state.dirtyFlags |= 0x20;
    state.vertexDesc = desc;
  }
  if (state.topology != 4) {
    state.dirtyFlags |= 0x40;
    state.topology = 4;
  }
  FUN_141d16c00(false, false);
  GPUBuffer *ib = apAlternateIndexBuffer ? apAlternateIndexBuffer
                                         : apTriShape->indexBuffer;
  DAT_146a8cb18->methods->IASetIndexBuffer(DAT_146a8cb18, ib->buffer, 0x39,
                                           ib->offset);
  unsigned uioffset[2];
  unsigned uistride[2];
  D3DBuffer *pbuffers[2];
  uistride[0] = (unsigned)(apTriShape->vertexDesc << 2) & 0x3c;
  uistride[1] = (unsigned)(apTriShape->vertexDesc >> 2) & 0x3c;
  uioffset[0] = apTriShape->vertexBuffer->offset;
  uioffset[1] = arDrawData.offset;
  pbuffers[0] = apTriShape->vertexBuffer->buffer;
  pbuffers[1] = arDrawData.buffer;
  DAT_146a8cb18->methods->IASetVertexBuffers(DAT_146a8cb18, 0, 2, pbuffers,
                                             uistride, uioffset);
  DAT_146a8cb18->methods->DrawIndexed(DAT_146a8cb18, auiNumTriangles * 3,
                                      auiStartIndex, 0);
}
}
}   // namespace f4m_141d0cac0

// @f4 0x141d0cc10
namespace f4m_141d0cc10 {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
  DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
  DXGI_FORMAT_R32G32B32_FLOAT = 6,
  DXGI_FORMAT_R8G8B8A8_UINT = 30,
  DXGI_FORMAT_R8G8B8A8_SINT = 32,
  DXGI_FORMAT_R16_UINT = 57,
  DXGI_FORMAT_R8G8B8A8_UNORM = 28,
  DXGI_FORMAT_R16G16_FLOAT = 34,
  DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
  D3D11_INPUT_PER_VERTEX_DATA,
  D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
  const char *SemanticName;
  unsigned int SemanticIndex;
  DXGI_FORMAT Format;
  unsigned int InputSlot;
  unsigned int AlignedByteOffset;
  D3D11_INPUT_CLASSIFICATION InputSlotClass;
  unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
  void *earlierMethods[11];
  long (*CreateInputLayout)(ID3D11Device *, const D3D11_INPUT_ELEMENT_DESC *,
                            unsigned int, const void *, unsigned __int64,
                            ID3D11InputLayout **);
};

struct ID3D11Device {
  const DeviceMethods *methods;
};

struct VertexShaderRecord {
  unsigned char header[0x10];
  unsigned int bytecodeLength;
  unsigned char shaderData[0x74];
  unsigned char bytecode[1];
};

struct PipelineState {
  unsigned dirty;
  unsigned char state[0x684];
  VertexShaderRecord *vertexShader;
  char shaderState[0x18];
  unsigned topology;
};

struct RenderContext {
  unsigned char contextData[0x1b70];
  PipelineState pipeline;
  char renderTargets[0x2d90 - 0x1b70 - sizeof(PipelineState)];
  struct ID3D11Buffer *dynamicBuffers[8];
  struct ID3D11Query *completionQueries[8];
  unsigned queryResults[8];
  unsigned currentBuffer, writeOffset;
  ID3D11Buffer *quadIndexBuffer;
  char shaderResources[0x2fe0 - 0x2e40];
  ID3D11InputLayout *quadLayout;
};

extern __declspec(thread) RenderContext *DAT_146a8cb20;
extern RenderContext *DAT_1461ddc68;
extern ID3D11Device *DAT_14609bf88;

struct ID3D11DeviceContext;
struct ContextMethods {
  void *deviceMethods[12];
  void (*drawIndexed)(ID3D11DeviceContext *, unsigned, unsigned, int);
  void *misc[2];
  void (*unmap)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(ID3D11DeviceContext *, ID3D11InputLayout *);
  void (*setVertexBuffers)(ID3D11DeviceContext *, unsigned, unsigned,
                           ID3D11Buffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(ID3D11DeviceContext *, ID3D11Buffer *, DXGI_FORMAT,
                         unsigned);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};
extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern void *FUN_141d16400(ID3D11DeviceContext *, unsigned, unsigned &,
                           unsigned &);
extern void FUN_141d16c00(unsigned, unsigned);
struct QuadVertex {
  float position[4], normal[4], texcoord[3];
  unsigned color;
};
void FUN_141d0cc10(void *, const QuadVertex *vertices, unsigned count) {
  PipelineState *pipeline =
      DAT_146a8cb20 ? &DAT_146a8cb20->pipeline : &DAT_1461ddc68->pipeline;
  unsigned stride = sizeof(QuadVertex), offset = 0, buffer = 0;
  unsigned bytes = count * stride;
  void *target = FUN_141d16400(DAT_146a8cb18, bytes, offset, buffer);
  memcpy_s(target, bytes, vertices, bytes);
  const size_t vertexBuffer = buffer;
  DAT_146a8cb18->methods->unmap(DAT_146a8cb18,
                                DAT_146a8cb20->dynamicBuffers[vertexBuffer], 0);
  if (pipeline->topology != 4) {
    pipeline->dirty |= 0x40;
    pipeline->topology = 4;
  }
  pipeline->dirty &= ~0x20u;
  FUN_141d16c00(0, 0);
  ID3D11InputLayout *layout = DAT_146a8cb20->quadLayout;
  if (!layout) {
    D3D11_INPUT_ELEMENT_DESC elements[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 32,
         D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 1, DXGI_FORMAT_R8G8B8A8_SINT, 0, 44,
         D3D11_INPUT_PER_VERTEX_DATA, 0}};
    VertexShaderRecord *shader = pipeline->vertexShader;
    DAT_14609bf88->methods->CreateInputLayout(DAT_14609bf88, elements, 4,
                                              shader->bytecode,
                                              shader->bytecodeLength, &layout);
  }
  DAT_146a8cb18->methods->setLayout(DAT_146a8cb18, layout);
  pipeline->dirty |= 0x20;
  DAT_146a8cb18->methods->setIndexBuffer(
      DAT_146a8cb18, DAT_146a8cb20->quadIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
  DAT_146a8cb18->methods->setVertexBuffers(
      DAT_146a8cb18, 0, 1, &DAT_146a8cb20->dynamicBuffers[vertexBuffer],
      &stride, &offset);
  DAT_146a8cb18->methods->drawIndexed(DAT_146a8cb18, (count / 4) * 6, 0, 0);
}
}   // namespace f4m_141d0cc10

// @f4 0x141d0ce60
namespace f4m_141d0ce60 {
struct CounterContext
{
    long* Count()
    {
        return reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(this) + 0x18);
    }
};

void FUN_141d0ce60(void*, CounterContext* context)
{
    _InterlockedIncrement(context->Count());
}
}   // namespace f4m_141d0ce60

// @f4 0x141d0ce70
namespace f4m_141d0ce70 {
struct Arg1;
struct Object;
struct Type2_10;
struct Type3_8;

struct Arg1
{
	char pad00[0x8];
	Type3_8* p8;
	Type2_10* p10;
	volatile long u18;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Type2_10
{
	char pad00[0x38];
	volatile long u38;
};

struct Type3_8
{
	char pad00[0x38];
	volatile long u38;
};

extern unsigned __int64 DAT_1461e2f90;
void FUN_141d499a0(unsigned __int64, void*);
void FUN_141d1f020(unsigned __int64, Arg1*);

void FUN_141d0ce70(Object* apThis, Arg1* apArg1)
{
	if (!_InterlockedDecrement(&apArg1->u18))
	{
	Type2_10* v0 = (Type2_10*)apArg1->p10;
	if (!_InterlockedDecrement(&apArg1->p10->u38))
	{
	FUN_141d499a0(apThis->u18, v0);
	}
	Type3_8* v1 = (Type3_8*)apArg1->p8;
	if (!_InterlockedDecrement(&apArg1->p8->u38))
	{
	FUN_141d499a0(apThis->u18, v1);
	}
	FUN_141d1f020(DAT_1461e2f90, apArg1);
	}
}
}   // namespace f4m_141d0ce70

// @f4 0x141d0cee0
namespace f4m_141d0cee0 {
struct JobManager;
struct JobQueue;
struct JobPool;
struct JobInput;
struct JobPayload;
struct JobTicket;
struct JobCompletion;

struct JobEntry
{
    uintptr_t identifier;
    JobPayload* payload;
    JobTicket* ticket;
    uint32_t state;

    JobEntry() : identifier(0), payload(0), ticket(0), state(0) {}
};

struct JobSubmitOptions
{
    void* context;
    uint32_t mode;
    uint32_t batchSize;
    uint8_t threadFlags;
};

struct JobManager
{
    void* dispatch;
    JobPool* entries;
    JobCompletion* completion;
    JobQueue* queue;
};

extern JobPool* DAT_1461e2fe0;
extern __declspec(thread) uint8_t DAT_146a8d534;

void* FUN_141d1e5c0(JobPool* pool);
JobPayload* FUN_141d0d530(JobManager* manager, uint32_t* requestKey,
                          JobInput* input, uint32_t slotOffset, uintptr_t identifier);
JobTicket* FUN_141d49010(JobQueue* queue, const JobSubmitOptions& options, JobCompletion* completion);

JobEntry* FUN_141d0cee0(JobManager* manager, JobInput* input, uint32_t requestKey,
                     uintptr_t identifier, void*, JobCompletion* completion, uint32_t count)
{
    const size_t slotOffset = (identifier * 4) & 0x3c;
    void* memory = FUN_141d1e5c0(DAT_1461e2fe0);
    JobEntry* entry = memory ? new (memory) JobEntry : 0;
    entry->payload = FUN_141d0d530(manager, &requestKey, input, static_cast<uint32_t>(slotOffset), identifier);
    JobSubmitOptions options;
    options.mode = 1;
    options.batchSize = count * 2;
    options.threadFlags = DAT_146a8d534;
    JobTicket* ticket = FUN_141d49010(manager->queue, options, completion);
    entry->identifier = identifier;
    entry->ticket = ticket;
    entry->state = 1;
    return entry;
}
}   // namespace f4m_141d0cee0

// @f4 0x141d0cfd0
namespace f4m_141d0cfd0 {
class BSEventFlag;

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    class TriShape
    {
    public:
        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class LineShape : public TriShape {};

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        unsigned int dirtyFlags;

        unsigned __int64& VertexDesc()
        {
            return *reinterpret_cast<unsigned __int64*>(reinterpret_cast<char*>(this) + 0x680);
        }
        D3D11_PRIMITIVE_TOPOLOGY& Topology()
        {
            return *reinterpret_cast<D3D11_PRIMITIVE_TOPOLOGY*>(reinterpret_cast<char*>(this) + 0x6A8);
        }
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawLineShape(LineShape*, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d0cfd0
void BSGraphics::Renderer::DrawLineShape(LineShape* apLineShape, unsigned int auiNumLines)
{
    RendererShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
    const unsigned __int64 vertexDesc = apLineShape->uiVertexDesc;
    if (state.VertexDesc() != vertexDesc) {
        state.dirtyFlags |= 0x20;
        state.VertexDesc() = vertexDesc;
    }
    if (state.Topology() != D3D11_PRIMITIVE_TOPOLOGY_LINELIST) {
        state.dirtyFlags |= 0x40;
        state.Topology() = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    SetDirtyStates(false, false);


    WaitBufferUntilReady(apLineShape->pIB, DAT_146a8cb18);
    DAT_146a8cb18->IASetIndexBuffer(apLineShape->pIB->pBuffer, DXGI_FORMAT_R16_UINT, apLineShape->pIB->DataOffset);

    unsigned int uistride = static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C);
    unsigned int uioffset = apLineShape->pVB->DataOffset;
    WaitBufferUntilReady(apLineShape->pVB, DAT_146a8cb18);
    DAT_146a8cb18->IASetVertexBuffers(0, 1, &apLineShape->pVB->pBuffer, &uistride, &uioffset);
    DAT_146a8cb18->DrawIndexed(auiNumLines * 2, 0, 0);
}
}   // namespace f4m_141d0cfd0

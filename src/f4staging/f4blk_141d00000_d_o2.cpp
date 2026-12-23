// src/f4staging/f4blk_141d00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <d3d11.h>

// @f4 0x141d0d0f0
namespace f4m_141d0d0f0 {
// Object whose word at offset 0x18 is bumped atomically by FUN_141d0d0f0.
struct UnkObject18
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
};

// 32-bit atomic increment intrinsic.
extern "C" long _InterlockedIncrement(int volatile*);

void FUN_141d0d0f0(void* context, UnkObject18* object)
{
    _InterlockedIncrement(&object->unk18);
}
}   // namespace f4m_141d0d0f0

// @f4 0x141d0d100
namespace f4m_141d0d100 {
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

extern unsigned __int64 DAT_1461e2fe0;
void FUN_141d499a0(unsigned __int64, void*);
void FUN_141d1ef60(unsigned __int64, Arg1*);

void FUN_141d0d100(Object* apThis, Arg1* apArg1)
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
	FUN_141d1ef60(DAT_1461e2fe0, apArg1);
	}
}
}   // namespace f4m_141d0d100

// @f4 0x141d0d170
namespace f4m_141d0d170 {
// Returns a null pointer.
void *FUN_141d0d170()
{
    return 0;
}
}   // namespace f4m_141d0d170

// @f4 0x141d0d180
namespace f4m_141d0d180 {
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

extern BSSmallBlockAllocatorUtil::TLockingUserPool<48, BSGraphics::ResourceCacheAllocator,
                                                   BSNonReentrantSpinLock>* DAT_1461e3030;
extern __declspec(thread) unsigned char DAT_146a8d534;

namespace BSGraphics
{
    class LineShape
    {
    public:
        LineShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}

        unsigned __int64 uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        unsigned int uiRefCount;
    };

    class DynamicLineShape : public LineShape
    {
    public:
        DynamicLineShape() : uiDynamicBufferOffset(0), uiDynamicBufferSize(0), DynamicBufferIndex(~0u) {}
        unsigned int uiDynamicBufferOffset;
        unsigned int uiDynamicBufferSize;
        unsigned int DynamicBufferIndex;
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
        DynamicLineShape* CreateDynamicLineShape(void*, unsigned int, unsigned __int64, unsigned int, unsigned short*, unsigned int);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d0d180
BSGraphics::DynamicLineShape* BSGraphics::Renderer::CreateDynamicLineShape(void* apStaticData, unsigned int auiStaticDataSize,
                                                          unsigned __int64 auiVertexDesc,
                                                          unsigned int auiVertexCount, unsigned short* apIndices, unsigned int auiIndexCount)
{
    const unsigned int stride = static_cast<unsigned int>((auiVertexDesc << 2) & 0x3C);
    DynamicLineShape* shape = new (DAT_1461e3030->Allocate()) DynamicLineShape;
    shape->pVB = CreateVertexBuffer(auiStaticDataSize, apStaticData, stride, auiVertexDesc);

    BSD3DResourceCreator::BufferCreationRequest request;
    request.bufferType = 1;
    request.byteSize = auiIndexCount * sizeof(*apIndices);
    request.creationFlags = DAT_146a8d534;
    shape->pIB = reinterpret_cast<IndexBuffer*>(Data.resourceCreator->AddBufferToCreate(request, apIndices));
    shape->uiVertexDesc = auiVertexDesc;
    shape->uiRefCount = 1;
    shape->uiDynamicBufferOffset = ~0u;
    shape->uiDynamicBufferSize = static_cast<unsigned int>((auiVertexDesc >> 2) & 0x3C) * auiVertexCount;
    return shape;
}
}   // namespace f4m_141d0d180

// @f4 0x141d0d290
namespace f4m_141d0d290 {
struct Context_141d0d290;
struct Params_141d0d290
{
	char pad[0x20];
	uint32_t a;     // 0x20
	uint32_t count; // 0x24
	uint32_t b;     // 0x28
};

extern __declspec(thread) Context_141d0d290* DAT_146a8cb18;

void FUN_141d16400(Context_141d0d290* ctx, uint32_t count, uint32_t* a, uint32_t* b);

void FUN_141d0d290(void* unused, Params_141d0d290* params, uint32_t count)
{
	if (!count)
		count = params->count;
	FUN_141d16400(DAT_146a8cb18, count, &params->a, &params->b);
}
}   // namespace f4m_141d0d290

// @f4 0x141d0d2d0
namespace f4m_141d0d2d0 {
// Caller-supplied record whose dispatch index lives at +0x28.
struct DispatchArgs {
    uint8_t reserved00[0x28];
    uint32_t index;
};

struct Dispatcher;

// Vtable of the per-thread dispatcher; the handler slot is at +0x78.
struct DispatcherVtbl {
    uint8_t reserved00[0x78];
    void (*handler)(Dispatcher* self, void* element, int zero);
};

// The dispatcher object exposes its vtable as the first field.
struct Dispatcher {
    DispatcherVtbl* vtable;
};

// Table whose pointer array begins at +0x2d90.
struct HandlerTable {
    uint8_t reserved00[0x2d90];
    void* items[1];
};

// Per-thread slots at TLS offsets 0xb18 and 0xb20.
extern "C" __declspec(thread) Dispatcher* g_146a8cb18;
extern "C" __declspec(thread) HandlerTable* g_146a8cb20;

// Routes one element from the per-thread table through the per-thread dispatcher.
void FUN_141d0d2d0(void* unused, DispatchArgs* args)
{
    uint32_t index = args->index;
    Dispatcher* dispatcher = g_146a8cb18;
    HandlerTable* table = g_146a8cb20;
    void* element = table->items[index];
    dispatcher->vtable->handler(dispatcher, element, 0);
}
}   // namespace f4m_141d0d2d0

// @f4 0x141d0d320
namespace f4m_141d0d320 {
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

    class DynamicLineShape : public LineShape
    {
    public:
        unsigned int uiDynamicBufferOffset, uiDynamicBufferSize, DynamicBufferIndex;
    };

    struct __declspec(align(16)) RendererShadowState
    {
    public:
        union {
            unsigned int dirtyFlags;
            unsigned char storage[0x910];
        };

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
        RendererShadowState shadowState, lastDrawCallShadowState;
        ID3D11Buffer* dynamicVertexBuffer[8];
    };

    void SetDirtyStates(bool, bool);
    void WaitBufferUntilReady(const Buffer*, ID3D11DeviceContext*);

    class Renderer
    {
    public:
        void DrawDynamicLineShape(DynamicLineShape*, unsigned int, unsigned int);
    };
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d0d320
void BSGraphics::Renderer::DrawDynamicLineShape(DynamicLineShape* apLineShape, unsigned int auiStartIndex,
                                                unsigned int auiNumLines)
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

    unsigned int uistride[2] = {
        static_cast<unsigned int>((apLineShape->uiVertexDesc << 2) & 0x3C),
        static_cast<unsigned int>((apLineShape->uiVertexDesc >> 2) & 0x3C)
    };
    unsigned int uioffset[2] = {apLineShape->pVB->DataOffset, apLineShape->uiDynamicBufferOffset};
    WaitBufferUntilReady(apLineShape->pVB, DAT_146a8cb18);
    ID3D11Buffer* pbuffers[2] = {
        apLineShape->pVB->pBuffer,
        DAT_146a8cb20->dynamicVertexBuffer[apLineShape->DynamicBufferIndex]
    };
    DAT_146a8cb18->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffset);
    DAT_146a8cb18->DrawIndexed(auiNumLines * 2, auiStartIndex, 0);
    apLineShape->uiDynamicBufferOffset = ~0u;
}
}   // namespace f4m_141d0d320

// @f4 0x141d0d4b0
namespace f4m_141d0d4b0 {
struct ReferencePolicy;

struct SharedState
{
    uintptr_t ownerState;
    uintptr_t resourceState;
    uintptr_t cleanupState;
    volatile long referenceCount;
};

void FUN_141d0d4b0(ReferencePolicy*, SharedState* state)
{
    _InterlockedIncrement(&state->referenceCount);
}
}   // namespace f4m_141d0d4b0

// @f4 0x141d0d4c0
namespace f4m_141d0d4c0 {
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

extern unsigned __int64 DAT_1461e3030;
void FUN_141d499a0(unsigned __int64, void*);
void FUN_141d1f0e0(unsigned __int64, Arg1*);

void FUN_141d0d4c0(Object* apThis, Arg1* apArg1)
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
	FUN_141d1f0e0(DAT_1461e3030, apArg1);
	}
}
}   // namespace f4m_141d0d4c0

// @f4 0x141d0d890
namespace f4m_141d0d890 {
// Object whose shared counter lives at offset 0x38.
struct RefCountedObject_141d0d890 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

// Atomically raises the object's reference count.
void FUN_141d0d890(void* unused, RefCountedObject_141d0d890* obj)
{
    _InterlockedIncrement(&obj->refCount);
}
}   // namespace f4m_141d0d890

// @f4 0x141d0d8a0
namespace f4m_141d0d8a0 {
void FUN_141d499a0(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void FUN_141d0d8a0(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        FUN_141d499a0(owner->target);
}
}   // namespace f4m_141d0d8a0

// @f4 0x141d0d910
namespace f4m_141d0d910 {
// A reference-counted object: its reference count is the 32-bit field at offset
// 0x38. The fields before it are not identified yet.
struct RefCountedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    volatile long refCount;
};
static_assert(offsetof(RefCountedObject, refCount) == 0x38, "");

// A handle that owns a reference to a RefCountedObject (its pointer sits at
// offset 0x18). Sibling functions in this block add and drop the reference
// count; when the count reaches zero the object is handed to its manager for
// deletion.
class RefCountedObjectHandle {
public:
    void FUN_141d0d910(RefCountedObject* object);
};

// Takes an additional reference on the object.
void RefCountedObjectHandle::FUN_141d0d910(RefCountedObject* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141d0d910

// @f4 0x141d0d920
namespace f4m_141d0d920 {
void FUN_141d499a0(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void FUN_141d0d920(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        FUN_141d499a0(owner->target);
}
}   // namespace f4m_141d0d920

// @f4 0x141d0d940
namespace f4m_141d0d940 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18c40(int, void*);

void FUN_141d0d940(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18c40(apArg2, apArg3);
}
}   // namespace f4m_141d0d940

// @f4 0x141d0d980
namespace f4m_141d0d980 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18ce0(int, void*);

void FUN_141d0d980(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18ce0(apArg2, apArg3);
}
}   // namespace f4m_141d0d980

// @f4 0x141d0d9c0
namespace f4m_141d0d9c0 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18d70(int, void*);

void FUN_141d0d9c0(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18d70(apArg2, apArg3);
}
}   // namespace f4m_141d0d9c0

// @f4 0x141d0da00
namespace f4m_141d0da00 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18d70(int, void*);

void FUN_141d0da00(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18d70(apArg2, apArg3);
}
}   // namespace f4m_141d0da00

// @f4 0x141d0da40
namespace f4m_141d0da40 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18d70(int, void*);

void FUN_141d0da40(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18d70(apArg2, apArg3);
}
}   // namespace f4m_141d0da40

// @f4 0x141d0da80
namespace f4m_141d0da80 {
class BSD3DResourceCreator;
namespace BSGraphics {
class Buffer;
class ByteBuffer;
class Renderer;
}
namespace BSGraphics {
class Renderer {
public:
    BSGraphics::ByteBuffer * CreateByteBuffer(unsigned int aDataSize, void const * apData);
};
}
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest;
public:
    BSGraphics::Buffer * AddBufferToCreate(BSD3DResourceCreator::BufferCreationRequest const &, void const *);
};

extern int64_t DAT_14609bf80;
extern __declspec(thread) uint8_t DAT_146a8d534;

void FUN_141d496a0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141d0da80
BSGraphics::ByteBuffer * BSGraphics::Renderer::CreateByteBuffer(unsigned int aDataSize, void const * apData)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a2 = (uint8_t *)apData;
    uint8_t *v1;
    struct { uint8_t f0[8]; uint32_t f1; uint32_t f2; uint8_t f3; } m_s28;

    m_s28.f1 = 2;
    m_s28.f2 = aDataSize;
    m_s28.f3 = DAT_146a8d534;
    v1 = ((uint8_t *)(((BSD3DResourceCreator *)(*(uint8_t **)(self + 0x18)))->AddBufferToCreate(*(BSD3DResourceCreator::BufferCreationRequest const *)(m_s28.f0), (void const *)(a2))));
    FUN_141d496a0(*(uint8_t **)(DAT_14609bf80 + 8),v1);
    return (BSGraphics::ByteBuffer *)((uint8_t *)v1);
}
}   // namespace f4m_141d0da80

// @f4 0x141d0daf0
namespace f4m_141d0daf0 {
// Object handed over in the second argument register; only its counter field is known here.
struct RefCountedTarget {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    long refCount;
};

static_assert(offsetof(RefCountedTarget, refCount) == 0x38, "counter sits at 0x38");

// Atomically bumps the target's reference counter.
void FUN_141d0daf0(void* self, RefCountedTarget* target) {
    _InterlockedIncrement(&target->refCount);
}
}   // namespace f4m_141d0daf0

// @f4 0x141d0db00
namespace f4m_141d0db00 {
void FUN_141d499a0(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void FUN_141d0db00(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        FUN_141d499a0(owner->target);
}
}   // namespace f4m_141d0db00

// @f4 0x141d0db20
namespace f4m_141d0db20 {
extern "C" {
    extern void* DAT_14609bf80;
}

extern "C" void FUN_141d496a0(void* rcx);

void FUN_141d0db20() {
    void* base = DAT_14609bf80;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    FUN_141d496a0(target);
}
}   // namespace f4m_141d0db20

// @f4 0x141d0db40
namespace f4m_141d0db40 {
void FUN_141d49c90(void* manager);
void FUN_141d49d00(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* DAT_14609bf80;
}

void FUN_141d0db40(void* source, Context* context)
{
    if (context->firstCount > 0u)
        FUN_141d49c90(DAT_14609bf80->unknown008);
    if (context->secondCount > 0u)
        FUN_141d49d00(DAT_14609bf80->unknown008, context);
}
}   // namespace f4m_141d0db40

// @f4 0x141d0db90
namespace f4m_141d0db90 {
extern "C" {
    extern void* DAT_14609bf80;
}

extern "C" void FUN_141d496a0(void* rcx);

void FUN_141d0db90() {
    void* base = DAT_14609bf80;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    FUN_141d496a0(target);
}
}   // namespace f4m_141d0db90

// @f4 0x141d0dbb0
namespace f4m_141d0dbb0 {
extern "C" {
    extern void* DAT_14609bf80;
}

extern "C" void FUN_141d49760(void* rcx);

void FUN_141d0dbb0() {
    void* base = DAT_14609bf80;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    FUN_141d49760(target);
}
}   // namespace f4m_141d0dbb0

// @f4 0x141d0dbd0
namespace f4m_141d0dbd0 {
void FUN_141d49c90(void* manager);
void FUN_141d49d00(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* DAT_14609bf80;
}

void FUN_141d0dbd0(void* source, Context* context)
{
    if (context->firstCount > 0u)
        FUN_141d49c90(DAT_14609bf80->unknown008);
    if (context->secondCount > 0u)
        FUN_141d49d00(DAT_14609bf80->unknown008, context);
}
}   // namespace f4m_141d0dbd0

// @f4 0x141d0dc20
namespace f4m_141d0dc20 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18c40(int, void*);

void FUN_141d0dc20(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18c40(apArg2, apArg3);
}
}   // namespace f4m_141d0dc20

// @f4 0x141d0dc60
namespace f4m_141d0dc60 {
extern void* DAT_1461ddc60;
void FUN_141d09810(void*, void*, void*);
void FUN_141d18ce0(int, void*);

void FUN_141d0dc60(void* apArg1, int apArg2, void* apArg3)
{
    FUN_141d09810(apArg3, DAT_1461ddc60, apArg3);
    FUN_141d18ce0(apArg2, apArg3);
}
}   // namespace f4m_141d0dc60

// @f4 0x141d0dca0
namespace f4m_141d0dca0 {
// FUN_141d0dca0: 16 bytes.
// src: disasm analysis - global pointer chain tail call
extern "C" void* DAT_14609bf80;
extern "C" void FUN_141d496a0(void*);

void FUN_141d0dca0(void)
{
    void* rcx = *reinterpret_cast<void**>(&DAT_14609bf80);
    rcx = *reinterpret_cast<void**>(reinterpret_cast<char*>(rcx) + 8);
    FUN_141d496a0(rcx);
}
}   // namespace f4m_141d0dca0

// @f4 0x141d0dcc0
namespace f4m_141d0dcc0 {
extern "C" {
    extern void* DAT_14609bf80;
}

extern "C" void FUN_141d49760(void* rcx);

void FUN_141d0dcc0() {
    void* base = DAT_14609bf80;
    void* target = *(void**)((uint8_t*)base + 0x8);
    
    FUN_141d49760(target);
}
}   // namespace f4m_141d0dcc0

// @f4 0x141d0dce0
namespace f4m_141d0dce0 {
void FUN_141d49c90(void* manager);
void FUN_141d49d00(void* manager, void* object);

struct Context
{
    uint8_t unknown000[0x3c];
    uint32_t firstCount;
    uint32_t secondCount;
};

struct ManagerHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern "C" {
    extern ManagerHolder* DAT_14609bf80;
}

void FUN_141d0dce0(void* source, Context* context)
{
    if (context->firstCount > 0u)
        FUN_141d49c90(DAT_14609bf80->unknown008);
    if (context->secondCount > 0u)
        FUN_141d49d00(DAT_14609bf80->unknown008, context);
}
}   // namespace f4m_141d0dce0

// @f4 0x141d0dd30
namespace f4m_141d0dd30 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void FUN_141d1b3f0(unsigned __int64, unsigned __int64);

void FUN_141d0dd30(void*, Arg1* apArg1)
{
	FUN_141d1b3f0(apArg1->u8, apArg1->u10);
}
}   // namespace f4m_141d0dd30

// @f4 0x141d0dd50
namespace f4m_141d0dd50 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void FUN_141d1b3f0(unsigned __int64, unsigned __int64);

void FUN_141d0dd50(void*, Arg1* apArg1)
{
	FUN_141d1b3f0(apArg1->u8, apArg1->u10);
}
}   // namespace f4m_141d0dd50

// @f4 0x141d0dd70
namespace f4m_141d0dd70 {
void FUN_141d1b3f0(int);

void FUN_141d0dd70()
{
    FUN_141d1b3f0(0);
}
}   // namespace f4m_141d0dd70

// @f4 0x141d0dd80
namespace f4m_141d0dd80 {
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
        bool invalidCpuData, heapAllocated;
        volatile bool pendingCopy;
    };


    class TriShapeDataAccess
    {
    public:
        ID3D11Query* pQuery;
        ID3D11Buffer* pBuffer;
        Buffer* pVB;
        Buffer* pIB;
        unsigned int uiVBSize;
        void* pData;
        unsigned short* pIndices;
    };

    struct RendererData
    {
        char unk0000[0x2580];
        CRITICAL_SECTION rendererLock;
    };

    class Renderer
    {
    public:
        bool GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11DeviceContext* DAT_1461ddc60;

// src: PC_PDB_2019 0x141d0dd80
bool BSGraphics::Renderer::GetTriShapeDataIsReady(TriShapeDataAccess* apTSDA)
{
    if (!apTSDA->pQuery || apTSDA->pData)
        return true;

    EnterCriticalSection(&Data.rendererLock);
    BOOL bdata;
    bool ready = DAT_1461ddc60->GetData(apTSDA->pQuery, &bdata, sizeof(bdata), 0) == S_OK && bdata == TRUE;
    if (ready) {
        D3D11_MAPPED_SUBRESOURCE msr;
        DAT_1461ddc60->Map(apTSDA->pBuffer, 0, D3D11_MAP_READ, 0, &msr);
        apTSDA->pData = msr.pData;
        if (apTSDA->pVB && apTSDA->pVB->invalidCpuData && apTSDA->pVB->pData) {
            memcpy_s(apTSDA->pVB->pData, apTSDA->pVB->uiDataSize, msr.pData, apTSDA->pVB->uiDataSize);
            apTSDA->pVB->invalidCpuData = false;
        }
        if (apTSDA->pIB && apTSDA->pIB->invalidCpuData && apTSDA->pIB->pData) {
            memcpy_s(apTSDA->pIB->pData, apTSDA->pIB->uiDataSize,
                     static_cast<unsigned char*>(msr.pData) + apTSDA->uiVBSize, apTSDA->pIB->uiDataSize);
            apTSDA->pIB->invalidCpuData = false;
        }
    }
    LeaveCriticalSection(&Data.rendererLock);
    return ready;
}
}   // namespace f4m_141d0dd80

// @f4 0x141d0dec0
namespace f4m_141d0dec0 {
struct Arg1;
struct Object;
class Type2_0;
class Type_1461ddc60;
class Type4_8;

struct Arg1
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Member2590_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2590];
	Member2590_Object k2590;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_1461ddc60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15(Type4_8*, unsigned int);
};

class Type4_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_1461ddc60* DAT_1461ddc60;
extern unsigned __int64 DAT_1461e3080;
extern char DAT_1461dff00[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned char FUN_141d21070(void*, Type2_0*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void FUN_141d1f1a0(unsigned __int64, Arg1*);

void FUN_141d0dec0(Object* apThis, Arg1* apArg1)
{
	if (apArg1->p0)
	{
	EnterCriticalSection(&apThis->k2590);
	Type2_0* v0 = apArg1->p0;
	unsigned char r1 = FUN_141d21070(DAT_1461dff00, apArg1->p0);
	if (!(unsigned char)r1)
	{
	v0->V2();
	}
	DAT_1461ddc60->V15(apArg1->p8, 0);
	apArg1->p8->V2();
	LeaveCriticalSection(&apThis->k2590);
	}
	FUN_141d1f1a0(DAT_1461e3080, apArg1);
}
}   // namespace f4m_141d0dec0

// @f4 0x141d0df60
namespace f4m_141d0df60 {
// Object whose flag byte at 0x4c is set; the rest of the layout is not known yet.
struct FlagWriteTarget {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

static_assert(offsetof(FlagWriteTarget, unk4C) == 0x4c, "flag byte offset");

void FUN_141d0df60(void* unused, FlagWriteTarget* target) {
    target->unk4C = 1;
}
}   // namespace f4m_141d0df60

// @f4 0x141d0df70
namespace f4m_141d0df70 {
class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int N, class A, class L>
    class TLockingUserPool
    {
    public:
        void* Allocate() throw();
    };
}

extern BSSmallBlockAllocatorUtil::TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* DAT_1461e2f90;

namespace BSGraphics
{
    struct ResourceCacheAllocator {};

    struct VertexBuffer { char pad[0x38]; long uiRefCount; };
    struct IndexBuffer { char pad[0x38]; long uiRefCount; };

    class TriShape
    {
    public:
        TriShape() : uiVertexDesc(0), pVB(0), pIB(0), uiRefCount(0) {}
        uint64_t uiVertexDesc;
        VertexBuffer* pVB;
        IndexBuffer* pIB;
        uint32_t uiRefCount;
    };

    class DynamicTriShape : public TriShape
    {
    public:
        DynamicTriShape() : uiDynamicBufferSize(0) {}
        static void* operator new(size_t) { return DAT_1461e2f90->Allocate(); }
        uint32_t uiDynamicBufferSize;
    };

    class Renderer
    {
    public:
        DynamicTriShape* ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount);
    };

    // src: PC_PDB_2019 0x141d0df70
    DynamicTriShape* Renderer::ConvertTriShapeToDynamicTriShape(TriShape* apTriShape, unsigned int auiVertexCount)
    {
        DynamicTriShape* pDynamic = new DynamicTriShape();
        pDynamic->pIB = apTriShape->pIB;
        pDynamic->pVB = apTriShape->pVB;
        pDynamic->uiRefCount = 1;
        pDynamic->uiVertexDesc = apTriShape->uiVertexDesc;
        pDynamic->uiDynamicBufferSize = (uint32_t)((apTriShape->uiVertexDesc >> 2) & 0x3c) * auiVertexCount;
        _InterlockedIncrement(&apTriShape->pIB->uiRefCount);
        _InterlockedIncrement(&apTriShape->pVB->uiRefCount);
        return pDynamic;
    }
}
}   // namespace f4m_141d0df70

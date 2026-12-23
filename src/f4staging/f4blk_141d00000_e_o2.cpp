// src/f4staging/f4blk_141d00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x141d0e000
namespace f4m_141d0e000 {
struct InstanceBatch;
struct RenderGeometry
{
    uint8_t geometryState[0x160];
    uint32_t triangleCount;
    uint16_t vertexCount;
};

uint32_t FUN_141d0e000(const InstanceBatch*, const RenderGeometry* geometry)
{
    const uint32_t maxIndexCount = UINT16_MAX;
    const uint32_t indexLimit = maxIndexCount / (geometry->triangleCount * 3);
    const uint32_t vertexLimit = maxIndexCount / geometry->vertexCount;
    return vertexLimit < indexLimit ? vertexLimit : indexLimit;
}
}   // namespace f4m_141d0e000

// @f4 0x141d0e040
namespace f4m_141d0e040 {
uint64_t FUN_141d49310(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141d0e040(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint32_t value3;
        uint32_t value4;
        uint8_t value5;
        uint8_t value6;
        uint8_t value7;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    localState1.value4 = static_cast<uint32_t>(arg3);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    localState1.value3 = static_cast<uint32_t>(arg2);
    localState1.value6 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5)));
    localState1.value5 = static_cast<uint8_t>(arg4);
    localState1.value7 = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg8)));
    const uint64_t callResult1 = FUN_141d49310(value1, reinterpret_cast<uintptr_t>(&localState1), arg6);
    return callResult1;
}
}   // namespace f4m_141d0e040

// @f4 0x141d0e0a0
namespace f4m_141d0e0a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

struct ID3D11UnorderedAccessView;

struct DeviceContext_141d0e0a0
{
    struct Methods
    {
        void* before[68];
        void (*CSSetUnorderedAccessViews)(DeviceContext_141d0e0a0* self, unsigned start, unsigned num, ID3D11UnorderedAccessView* const* views, const unsigned* counts);
    };
    Methods* methods;
};

struct EventFlag_141d0e0a0
{
    void* handle;
};

struct RenderState_141d0e0a0
{
    char pad[0x24];
    unsigned dirtyMask;
};

struct Context_141d0e0a0
{
    char pad[0x1b70];
    RenderState_141d0e0a0 state;
};

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;
    void* pShaderResource;
    ID3D11UnorderedAccessView* pUnorderedAccess;
    void* pReadBackBuffer;
    void* pQuery;
    EventFlag_141d0e0a0* pRequestEventToWait;
    unsigned PendingRequests;
    unsigned uiElements;
    unsigned uiRefCount;
};

class Renderer
{
public:
    void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

}

extern __declspec(thread) DeviceContext_141d0e0a0* DAT_146a8cb18;
extern __declspec(thread) Context_141d0e0a0* DAT_146a8cb20;
extern Context_141d0e0a0* DAT_1461ddc68;
extern ID3D11UnorderedAccessView* DAT_146505860;

// src: PC_PDB_2019 0x141d0e0a0
void BSGraphics::Renderer::CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11UnorderedAccessView** view;
    if (apBuffer) {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xffffffff, 0);
        view = &apBuffer->pUnorderedAccess;
    } else {
        view = &DAT_146505860;
    }
    DeviceContext_141d0e0a0* ctx = DAT_146a8cb18;
    ctx->methods->CSSetUnorderedAccessViews(ctx, auiSlot, 1, view, 0);
    RenderState_141d0e0a0& state = DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
    state.dirtyMask &= ~(1u << auiSlot);
}
}   // namespace f4m_141d0e0a0

// @f4 0x141d0e160
namespace f4m_141d0e160 {
// src: PC_PDB_2019 0x141d0e160

namespace BSGraphics {

class StructuredBuffer
{
public:
    void* pBuffer;                       // +0x00
    void* pShaderResource;               // +0x08
    void* pUnorderedAccess;              // +0x10
    void* pReadBackBuffer;               // +0x18
    void* pQuery;                        // +0x20
    void* pRequestEventToWait;           // +0x28
    unsigned int PendingRequests;        // +0x30
};

class Renderer
{
public:
    void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

} // namespace BSGraphics

extern "C" __declspec(thread) void* DAT_146a8cb18;
extern "C" __declspec(thread) void* DAT_146a8cb20;
extern "C" unsigned char DAT_146505868;
extern "C" void* DAT_1461ddc68;
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long wait, unsigned long alertable);

void BSGraphics::Renderer::CSSetStructuredBufferSR(unsigned int auiSlot, BSGraphics::StructuredBuffer* apBuffer)
{
    void* pView;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(*(void**)apBuffer->pRequestEventToWait, 0xffffffff, 0);
        pView = &apBuffer->pShaderResource;
    }
    else
    {
        pView = &DAT_146505868;
    }

    void* d3dDevice = DAT_146a8cb18;
    unsigned int one = 1;
    ((void (__fastcall **)(void*, unsigned int, unsigned int, void*))*(void**)((char*)d3dDevice))[0x218 / 8](
        d3dDevice, auiSlot, one, pView);

    void* pFinal;
    if (DAT_146a8cb20)
        pFinal = (void*)((char*)DAT_146a8cb20 + 0x1b70);
    else
        pFinal = (void*)((char*)DAT_1461ddc68 + 0x1b70);
    unsigned int mask = ~(one << auiSlot);
    *(unsigned int*)((char*)pFinal + 0x1c) &= mask;
}
}   // namespace f4m_141d0e160

// @f4 0x141d0e210
namespace f4m_141d0e210 {
// src: PC_PDB_2019 0x141d0e210

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the first member)
class BSEventFlag
{
public:
    HANDLE hEvent;
};

namespace BSGraphics
{
// src: PDB 1.10.155 (members)
class StructuredBuffer
{
public:
    uint8_t unknown000[8];
    ID3D11ShaderResourceView* pShaderResource;
    uint8_t unknown010[0x18];
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    uint8_t unknown034[0xC];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[4];
    int uiVSTextureDirty;
    uint8_t unknown008[0x908];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;  // this thread's device context
extern ID3D11ShaderResourceView* DAT_146505870;                // the null shader resource view

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = DAT_146a8cb20;
    return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
}

// src: PDB 1.10.155 (VSSetStructuredBufferSR and its parameters)
class Renderer
{
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
};

void Renderer::VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView** ppResource;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
        ppResource = &apBuffer->pShaderResource;
    }
    else
    {
        ppResource = &DAT_146505870;
    }
    DAT_146a8cb18->VSSetShaderResources(auiSlot, 1, ppResource);
    GetRendererShadowState().uiVSTextureDirty &= ~(1 << auiSlot);
}
}
}   // namespace f4m_141d0e210

// @f4 0x141d0e2c0
namespace f4m_141d0e2c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(
    void* event, unsigned long milliseconds, int alertable);

struct GUID;
struct IUnknown;
struct ID3D11Device;

struct ID3D11Buffer;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;
struct ID3D11ShaderResourceView;

struct PixelShaderDeviceContext
{
    virtual long QueryInterface(const GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual void GetDevice(ID3D11Device** device) = 0;
    virtual long GetPrivateData(const GUID& guid, unsigned int* size, void* data) = 0;
    virtual long SetPrivateData(const GUID& guid, unsigned int size, const void* data) = 0;
    virtual long SetPrivateDataInterface(const GUID& guid, const IUnknown* object) = 0;
    virtual void VSSetConstantBuffers(unsigned int startSlot, unsigned int count, ID3D11Buffer* const* buffers) = 0;
    virtual void PSSetShaderResources(unsigned int startSlot, unsigned int count, ID3D11ShaderResourceView* const* resources) = 0;
};

class BSEventFlag
{
public:
    void* event;

    void Wait() const
    {
        WaitForSingleObjectEx(event, 0xffffffffUL, 0);
    }
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        unsigned int PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void FUN_141d0e2c0(unsigned int auiSlot, StructuredBuffer* apBuffer);
    };
}

struct ShaderResourceBindings
{
    unsigned int dirtyState;
    unsigned int dirtyVertexResources;
    unsigned int dirtyPixelResources;
    unsigned int dirtyVertexSamplers;
    unsigned int dirtyPixelSamplers;
    unsigned int pendingPixelResources;
};

struct RenderContext
{
    ShaderResourceBindings& Bindings()
    {
        const size_t bindingsOffset = 0x1b70;
        return *reinterpret_cast<ShaderResourceBindings*>(reinterpret_cast<char*>(this) + bindingsOffset);
    }
};

extern __declspec(thread) PixelShaderDeviceContext* DAT_146a8cb18;
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern ID3D11ShaderResourceView* DAT_146505878;

void BSGraphics::Renderer::FUN_141d0e2c0(unsigned int auiSlot, StructuredBuffer* apBuffer)
{
    ID3D11ShaderResourceView* const* resources;
    if (apBuffer)
    {
        if (apBuffer->PendingRequests > 0)
            apBuffer->pRequestEventToWait->Wait();
        resources = &apBuffer->pShaderResource;
    }
    else
    {
        resources = &DAT_146505878;
    }

    const unsigned int count = 1;
    DAT_146a8cb18->PSSetShaderResources(auiSlot, count, resources);

    RenderContext* context = DAT_146a8cb20;
    ShaderResourceBindings& bindings = context ? context->Bindings() : DAT_1461ddc68->Bindings();
    bindings.pendingPixelResources &= ~(count << auiSlot);
}
}   // namespace f4m_141d0e2c0

// @f4 0x141d0e370
namespace f4m_141d0e370 {
class BSEventFlag
{
public:
    HANDLE event;
};

template <class T>
class BSTAtomicValue
{
public:
    T value;
};

namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
    };
}

struct BSTObjectArenaHeapAlloc;
template <class T, class Allocator, int Count>
class BSTObjectArena
{
public:
    void Add(T value)
    {
        void* entry = Reserve();
        if (entry)
            new (entry) T(value);
    }

private:
    void* Reserve();
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    class Renderer
    {
    public:
        void MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer);
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> DAT_1461dff00;
extern ID3D11Device* DAT_14609bf88;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern ID3D11DeviceContext* DAT_1461ddc60;
extern BSTObjectArena<BSGraphics::StructuredBuffer*, BSTObjectArenaHeapAlloc, 128>* DAT_14609bfa8;

// src: PC_PDB_2019 0x141d0e370
void BSGraphics::Renderer::MarkStructuredBufferForReadBack(StructuredBuffer* apBuffer)
{
    if (apBuffer) {
        ID3D11Query* query = DAT_1461dff00.Next();
        if (!query) {
            D3D11_QUERY_DESC desc = { D3D11_QUERY_EVENT, 0 };
            DAT_14609bf88->CreateQuery(&desc, &query);
        }
        apBuffer->pQuery = query;
        if (apBuffer->PendingRequests.value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->event, INFINITE, FALSE);

        ID3D11Resource* presource;
        apBuffer->pShaderResource->GetResource(&presource);
        DAT_146a8cb18->CopyResource(apBuffer->pReadBackBuffer, presource);
        DAT_1461ddc60->End(apBuffer->pQuery);
        presource->Release();

        if (DAT_14609bfa8)
            DAT_14609bfa8->Add(apBuffer);
    }
}
}   // namespace f4m_141d0e370

// @f4 0x141d0e460
namespace f4m_141d0e460 {
// src: PC_PDB_2019 0x141d0e460

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

struct ID3D11Buffer;
struct ID3D11Resource;

// The mapped view of a resource.
struct MappedSubresource141d0e460 {
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

// The immediate device context: Map and Unmap by vtable position.
class DeviceContext141d0e460 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual long Map(ID3D11Resource* pResource, unsigned int Subresource, int MapType, unsigned int MapFlags,
                     MappedSubresource141d0e460* pMappedResource);
    virtual void Unmap(ID3D11Resource* pResource, unsigned int Subresource);
};

extern DeviceContext141d0e460* DAT_1461ddc60;

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { };
    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
};

struct ResourceOwner141d0e460 {
    uint8_t unk00[0x08];
    BSD3DResourceCreator* pCreator;
};

extern ResourceOwner141d0e460* DAT_14609bf80;

// An event handle the loader signals when a request finishes.
struct BSEventFlag {
    void* hEvent;
};

namespace BSGraphics {

class StructuredBuffer {
public:
    ID3D11Buffer* pBuffer;
    void* pShaderResource;
    void* pUnorderedAccess;
    ID3D11Buffer* pReadBackBuffer;
    void* pQuery;
    BSEventFlag* pRequestEventToWait;
    unsigned int PendingRequests;
    unsigned int uiElements;
    unsigned int uiRefCount;
};

class Renderer {
public:
    void UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                unsigned int auiElementCount);
};

// Waits for any pending load of the buffer, then copies the elements into it.
void Renderer::UpdateStructuredBuffer(StructuredBuffer* apBuffer, const void* apSrc, unsigned int auiElementSize,
                                      unsigned int auiElementCount)
{
    if (apBuffer->PendingRequests > 0)
        DAT_14609bf80->pCreator->EscalatePriorityForResource(apBuffer, (BSD3DResourceCreator::EscalationResourceId)1);
    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xffffffff, 0);
    unsigned int uiCount = auiElementCount;
    if (!uiCount)
        uiCount = apBuffer->uiElements;
    MappedSubresource141d0e460 kmappedResource;
    DAT_1461ddc60->Map((ID3D11Resource*)apBuffer->pBuffer, 0, 4, 0, &kmappedResource);
    unsigned int uiBytes = uiCount * auiElementSize;
    memcpy_s(kmappedResource.pData, uiBytes, apSrc, uiBytes);
    DAT_1461ddc60->Unmap((ID3D11Resource*)apBuffer->pBuffer, 0);
}

}
}   // namespace f4m_141d0e460

// @f4 0x141d0e530
namespace f4m_141d0e530 {
struct Arg1;
class Type_1461ddc60;
struct Localm18;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x14];
	unsigned int u34;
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
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern Type_1461ddc60* DAT_1461ddc60;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141d0e530(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	unsigned int v0;
	v0 = (unsigned int)auiArg4;
	if (!(unsigned int)auiArg4)
	{
	v0 = apArg1->u34;
	}
	DAT_1461ddc60->V14(apArg1->u18, 0, 1, 0, &kLocalm18);
	memcpy_s((void*)auiArg2, v0 * (unsigned int)auiArg3, (const void*)kLocalm18.u0, v0 * (unsigned int)auiArg3);
	DAT_1461ddc60->V15(apArg1->u18, 0);
}
}   // namespace f4m_141d0e530

// @f4 0x141d0e5d0
namespace f4m_141d0e5d0 {
struct Arg1;
struct Type1_28;
struct Localm18;
class Type_1461ddc60;
class Type4_8;
struct Local10;
class Type_146a8cb18;
class Type7_0;

struct Arg1
{
	char pad00[0x8];
	Type4_8* p8;
	char pad10[0x8];
	unsigned __int64 u18;
	char pad20[0x8];
	Type1_28* p28;
	unsigned int u30;
	unsigned int u34;
};

struct Type1_28
{
	unsigned __int64 u0;
};

struct Localm18
{
	unsigned __int64 u0;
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
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

class Type4_8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(void*);
};

struct Local10
{
	Type7_0* p0;
};

class Type_146a8cb18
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
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47(Type7_0*, unsigned __int64);
};

class Type7_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern Type_1461ddc60* DAT_1461ddc60;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141d0e5d0(void*, Arg1* apArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	Local10 kLocal10;
	if (apArg1)
	{
	if (apArg1->u30 > 0)
	{
	WaitForSingleObjectEx((void*)apArg1->p28->u0, (unsigned int)apArg1 | 0xffffffff, 0);
	}
	}
	unsigned int v0;
	v0 = (unsigned int)auiArg4;
	if (!(unsigned int)auiArg4)
	{
	v0 = apArg1->u34;
	}
	DAT_1461ddc60->V14(apArg1->u18, 0, 2, 0, &kLocalm18);
	memcpy_s((void*)kLocalm18.u0, v0 * (unsigned int)auiArg3, (const void*)auiArg2, v0 * (unsigned int)auiArg3);
	DAT_1461ddc60->V15(apArg1->u18, 0);
	apArg1->p8->V7(&kLocal10);
	DAT_146a8cb18->V47(kLocal10.p0, apArg1->u18);
	kLocal10.p0->V2();
}
}   // namespace f4m_141d0e5d0

// @f4 0x141d0e6d0
namespace f4m_141d0e6d0 {
struct EventQuery;
struct QueryMethods {
  void *unknown, *addRef;
  unsigned (*release)(EventQuery *);
};
struct EventQuery {
  QueryMethods *methods;
};
struct RenderJob {
  char renderState[0x20];
  EventQuery *query;
};
struct DeviceContext;
struct ContextMethods {
  void (*deviceMethods[29])();
  long (*getData)(DeviceContext *, EventQuery *, int *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern DeviceContext *DAT_1461ddc60;
struct QueryPool {
  bool FUN_141d21070(EventQuery *);
};
extern QueryPool DAT_1461dff00;

struct JobPage {
  RenderJob *items[128];
  JobPage *next;
  RenderJob **end() { return items + 128; }
};
struct JobIterator {
  RenderJob **item;
  JobPage *page;
  JobIterator(RenderJob **value, JobPage *p) : item(value), page(p) {}
  JobIterator(const JobIterator &it) : item(it.item), page(it.page) {}
  void advance() {
    if (++item >= page->end()) {
      page = page->next;
      if (page)
        item = page->items;
    }
  }
};
struct JobQueue {
  JobPage *head, **tailLink, *tail, *spare;
  RenderJob **back, **front;
  unsigned size;
  JobIterator end() const {
    RenderJob **value = back;
    if (tail && value >= tail->end() && tail->next)
      value = tail->next->items;
    return JobIterator(value, 0);
  }
  JobIterator begin() const {
    return front == back ? end() : JobIterator(head ? front : 0, head);
  }
  RenderJob **FUN_141d20ac0();
  void recycle(JobPage *page) {
    JobPage *next = head->next;
    if (page == tail) {
      back = 0;
      front = 0;
      tailLink = &head;
      tail = 0;
    } else {
      front = next->items;
    }
    head->next = spare;
    spare = head;
    head = next;
  }
};
extern JobQueue *DAT_14609bfa8, *DAT_14609c838;
struct Renderer {
  void FUN_141d0e6d0();
};
void Renderer::FUN_141d0e6d0() {
  if (DAT_14609bfa8 && DAT_14609c838) {
    for (JobIterator it = DAT_14609bfa8->begin(), stop = DAT_14609bfa8->end();
         it.item != stop.item; it.advance()) {
      RenderJob *job = *it.item;
      if (job->query) {
        int completed;
        if (DAT_1461ddc60->methods->getData(DAT_1461ddc60, job->query,
                                            &completed, sizeof(completed),
                                            1) >= 0 &&
            completed) {
          EventQuery *query = job->query;
          if (!DAT_1461dff00.FUN_141d21070(query))
            query->methods->release(query);
          job->query = 0;
        } else {
          RenderJob **slot = DAT_14609c838->FUN_141d20ac0();
          if (slot)
            *slot = job;
        }
      }
    }
    JobQueue *queue = DAT_14609bfa8;
    while (queue->size) {
      ++queue->front;
      if (queue->front >= queue->head->end())
        queue->recycle(queue->head);
      --queue->size;
    }
    while (queue->head)
      queue->recycle(queue->head);
    queue->tail = 0;
    queue->back = 0;
    queue->front = 0;
    queue->tailLink = &queue->head;
    JobQueue *old = DAT_14609bfa8;
    DAT_14609bfa8 = DAT_14609c838;
    DAT_14609c838 = old;
  }
}
}   // namespace f4m_141d0e6d0

// @f4 0x141d0e930
namespace f4m_141d0e930 {
// Object whose reference count is kept at offset 0x38. The fields ahead of the
// count are not known yet, so they are named by their offsets.
struct RefCountedAt38 {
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
    long refCount;
};

// Atomically raises the reference count of the object passed in the second
// argument; the first argument is not used.
void FUN_141d0e930(void* unused, RefCountedAt38* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141d0e930

// @f4 0x141d0e940
namespace f4m_141d0e940 {
void FUN_141d49b00(void* object);

struct Object
{
    uint8_t unknown000[0x18];
    void* target;
    uint8_t unknown020[0x18];
    long refCount;
};

void FUN_141d0e940(Object* owner, Object* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        FUN_141d49b00(owner->target);
}
}   // namespace f4m_141d0e940

// @f4 0x141d0e960
namespace f4m_141d0e960 {
struct ID3D11Resource;

struct D3D11_BOX
{
    uint32_t left;
    uint32_t top;
    uint32_t front;
    uint32_t right;
    uint32_t bottom;
    uint32_t back;
};

struct ID3D11DeviceContext
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void CopySubresourceRegion(
        ID3D11Resource* pDstResource,
        uint32_t DstSubresource,
        uint32_t DstX,
        uint32_t DstY,
        uint32_t DstZ,
        ID3D11Resource* pSrcResource,
        uint32_t SrcSubresource,
        const D3D11_BOX* pSrcBox) = 0;
};

extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

namespace BSGraphics
{
    enum ComputeContextId
    {
        kDefaultComputeContext = 0
    };

    class Buffer
    {
    public:
        ID3D11Resource* pResource;
    };

    class VertexBuffer : public Buffer
    {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext);

    inline void CopyBufferRegion(
        ID3D11DeviceContext* apContext,
        Buffer* apDstBuffer,
        unsigned int aDstOffsetBytes,
        const Buffer* apSrcBuffer,
        unsigned int aSrcOffsetBytes,
        unsigned int aSizeInBytes)
    {
        D3D11_BOX srcBox;
        srcBox.left = aSrcOffsetBytes;
        srcBox.right = aSrcOffsetBytes + aSizeInBytes;
        srcBox.top = 0;
        srcBox.bottom = 1;
        srcBox.front = 0;
        srcBox.back = 1;

        apContext->CopySubresourceRegion(
            apDstBuffer->pResource,
            0,
            aDstOffsetBytes,
            0,
            0,
            apSrcBuffer->pResource,
            0,
            &srcBox);
    }

    class Renderer
    {
    public:
        void CopyBuffer(
            VertexBuffer* apDstBuffer,
            unsigned int aDstOffsetBytes,
            const VertexBuffer* apSrcBuffer,
            unsigned int aSrcOffsetBytes,
            unsigned int aSizeInBytes,
            bool aFlush,
            ComputeContextId aContextId);
    };
}

// src: PC_PDB_2019 0x141d0e960
void BSGraphics::Renderer::CopyBuffer(
    BSGraphics::VertexBuffer* apDstBuffer,
    unsigned int aDstOffsetBytes,
    const BSGraphics::VertexBuffer* apSrcBuffer,
    unsigned int aSrcOffsetBytes,
    unsigned int aSizeInBytes,
    bool,
    BSGraphics::ComputeContextId)
{
    WaitBufferUntilReady(apDstBuffer, DAT_146a8cb18);
    WaitBufferUntilReady(apSrcBuffer, DAT_146a8cb18);
    CopyBufferRegion(DAT_146a8cb18, apDstBuffer, aDstOffsetBytes, apSrcBuffer, aSrcOffsetBytes, aSizeInBytes);
}
}   // namespace f4m_141d0e960

// @f4 0x141d0ea30
namespace f4m_141d0ea30 {
namespace BSGraphics {
    enum ComputeContextId {
        COMPUTE_CONTEXT_DEFAULT = 0,
    };

    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
    };

    class IndexBuffer : public Buffer {
    };

    void WaitBufferUntilReady(const Buffer* apBuffer, ID3D11DeviceContext* apContext) throw();
    // The renderer's per-thread state; only the device context at +0 is used here.
    struct ThreadContext {
        ID3D11DeviceContext* pContext;
    };

    class Renderer {
    public:
        void CopyBuffer(IndexBuffer* apDstBuffer, unsigned int aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                        unsigned int aSrcOffsetBytes, unsigned int aSizeInBytes, bool, ComputeContextId);

        int8_t bSkipNextPresent;
    };
}

extern __declspec(thread) BSGraphics::ThreadContext DAT_146a8cb18;   // .tls + 0xb18

// src: PC_PDB_2019 0x141d0ea30
void BSGraphics::Renderer::CopyBuffer(IndexBuffer* apDstBuffer, uint32_t aDstOffsetBytes, const IndexBuffer* apSrcBuffer,
                                      uint32_t aSrcOffsetBytes, uint32_t aSizeInBytes, bool, ComputeContextId)
{
    __declspec(align(8)) D3D11_BOX srcBox;
    WaitBufferUntilReady(apDstBuffer, DAT_146a8cb18.pContext);
    auto t1 = DAT_146a8cb18.pContext;
    WaitBufferUntilReady(apSrcBuffer, t1);

    ID3D11DeviceContext* __restrict pContext = (&DAT_146a8cb18.pContext)[0];
    
    srcBox.left = aSrcOffsetBytes;
    (&srcBox.right)[0] = aSrcOffsetBytes + aSizeInBytes;
    srcBox.top = 0;
    srcBox.front = 0;
    (&srcBox.bottom)[0] = 1;
    auto t3 = apSrcBuffer->pBuffer;
    (&srcBox.back)[0] = 1;
    pContext->CopySubresourceRegion((apDstBuffer->pBuffer), 0, aDstOffsetBytes, 0, 0, t3, 0, &srcBox);
}
}   // namespace f4m_141d0ea30

// @f4 0x141d0eb00
namespace f4m_141d0eb00 {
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

class BSEventFlag;
extern unsigned int DAT_146541f88;
namespace BSGraphics { struct ResourceCacheAllocator; }
class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};
namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(DAT_146541f88),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
        Texture* CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* DAT_14609bf88;

namespace BSGraphics { void RegisterD3DTexture(ID3D11Texture2D*); }

// src: PC_PDB_2019 0x141d0eb00
BSGraphics::Texture* BSGraphics::Renderer::CreateEmptyTexture(unsigned int auiWidth, unsigned int auiHeight)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA initial;
    initial.pSysMem = 0;
    initial.SysMemPitch = auiWidth * 4;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = auiWidth;
    desc.Height = auiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    ID3D11Texture2D* resource;
    if (SUCCEEDED(DAT_14609bf88->CreateTexture2D(&desc, initial.pSysMem ? &initial : 0, &resource)) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        const DXGI_FORMAT format = desc.Format;
        texture->Header.width = static_cast<unsigned short>(auiWidth);
        texture->Header.height = static_cast<unsigned short>(auiHeight);
        texture->Header.format = static_cast<unsigned char>(format);
        texture->Header.mipCount = 1;
        texture->Header.flags = 0;
        texture->Header.tileMode = 0;
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;
        D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
        view.Format = desc.Format;
        view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        view.Texture2D.MipLevels = desc.MipLevels;
        DAT_14609bf88->CreateShaderResourceView(resource, &view, &texture->pSRView);
        texture->pUAView = 0;
    }
    return texture;
}
}   // namespace f4m_141d0eb00

// @f4 0x141d0ec70
namespace f4m_141d0ec70 {
void FUN_141d377a0(void* target, bool a, bool b);

// Reasoned: an interface method that forwards to a free function; the owner and the third argument are not used.
struct FUN_141d0ec70_Handler
{
    void FUN_141d0ec70(void* target, void*, bool a, bool b);
};

void FUN_141d0ec70_Handler::FUN_141d0ec70(void* target, void*, bool a, bool b)
{
    FUN_141d377a0(target, a, b);
}
}   // namespace f4m_141d0ec70

// @f4 0x141d0ec90
namespace f4m_141d0ec90 {
struct Node_141d0ec90
{
    uint8_t pad0[0x18];
    void* link;
    uint8_t pad1[0x3f - 0x20];
    uint8_t flags;
};

struct Src_141d0ec90
{
    uint8_t pad[0xc];
    uint8_t b;
    uint8_t c;
};

struct Made_141d0ec90
{
    uint8_t pad[6];
    uint16_t word;
};

struct Owner_141d0ec90
{
    Node_141d0ec90* FUN_141d0ec90(Src_141d0ec90* src, void* unused, uint8_t d, void** p, uint8_t e);
};

bool FUN_141d37b50(Src_141d0ec90* src, Node_141d0ec90** out, uint8_t d, void** p, uint8_t e);
void* FUN_141caec60(Src_141d0ec90* src);
Made_141d0ec90* FUN_141d358c0(Owner_141d0ec90* self, void* a, void* b, uint32_t c, uint32_t d);

Node_141d0ec90* Owner_141d0ec90::FUN_141d0ec90(Src_141d0ec90* src, void* unused, uint8_t d, void** p, uint8_t e)
{
    Node_141d0ec90* node = 0;
    if (FUN_141d37b50(src, &node, d, p, e))
    {
        if (node->flags & 1)
        {
            uint32_t b = src->b;
            uint32_t c = src->c;
            Made_141d0ec90* made = FUN_141d358c0(this, FUN_141caec60(src), *p, c, b);
            node->link = made;
            made->word = ((uint8_t*)node)[0x3c];
        }
        else
        {
            node->link = 0;
        }
    }
    return node;
}
}   // namespace f4m_141d0ec90

// @f4 0x141d0ed50
namespace f4m_141d0ed50 {
// Does nothing (an empty override or callback).
void FUN_141d0ed50()
{
}
}   // namespace f4m_141d0ed50

// @f4 0x141d0ed60
namespace f4m_141d0ed60 {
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

class BSEventFlag;
extern unsigned int DAT_146541f88;
namespace BSGraphics { struct ResourceCacheAllocator; }
class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};
namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(DAT_146541f88),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromRenderTarget(unsigned int aiRenderTarget);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* DAT_14609bf88;

// src: PC_PDB_2019 0x141d0ed60
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromRenderTarget(unsigned int aiRenderTarget)
{
    Texture* texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
    RenderTarget& target = Data.renderTargets[aiRenderTarget];
    DAT_14609bf88->CreateShaderResourceView(target.texture, 0, &texture->pSRView);
    if (target.uaView)
        DAT_14609bf88->CreateUnorderedAccessView(target.texture, 0, &texture->pUAView);
    texture->uiRefCount = 1;
    return texture;
}
}   // namespace f4m_141d0ed60

// @f4 0x141d0ee30
namespace f4m_141d0ee30 {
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

class BSEventFlag;
extern unsigned int DAT_146541f88;

namespace DirectX
{
    DXGI_FORMAT MakeSRGB(DXGI_FORMAT format);
}

namespace BSGraphics
{
    enum Usage
    {
        USAGE_DEFAULT = 0,
        USAGE_IMMUTABLE = 1,
        USAGE_DYNAMIC = 2,
        USAGE_STAGING = 3
    };

    enum Format {};

    unsigned int GetFormatBPP(Format aeFormat);
    void RegisterD3DTexture(ID3D11Texture2D*);
    struct ResourceCacheAllocator;
}

class BSD3DResourceCreator
{
public:
    unsigned char unk00[0x90];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* texturePool;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : height(0), width(0), mipCount(0), format(0), flags(0), tileMode(0) {}
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    struct RendererShadowState;
    class Texture
    {
    public:
        Texture() : pSRView(0), pTexture2D(0), pUAView(0), pStreamData(0), pRequestEventToWait(0),
                    Header(), PendingRequests(0), uiRefCount(0), uiCreationFrame(DAT_146541f88),
                    uiMinLOD(0), uiDegradeLevel(0), usDesiredDegradeLevel(0), usFlags(0) {}

        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
    };

    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(
            unsigned int auiWidth,
            unsigned int auiHeight,
            char* apBuffer,
            bool abSRGB,
            bool abUAV,
            Usage aeUsage,
            Format aeFormat,
            bool abMipMaps);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

extern ID3D11Device* DAT_14609bf88;

static inline void InitTexHeader(BSGraphics::TextureHeader& h, unsigned int w, unsigned int ht, DXGI_FORMAT f)
{
    h.width = static_cast<unsigned short>(w);
    h.height = static_cast<unsigned short>(ht);
    h.mipCount = 1;
    h.flags = 0;
    h.tileMode = 0;
    h.format = static_cast<unsigned char>(f);
}

// src: PC_PDB_2019 0x141d0ee30
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromBuffer(
    unsigned int auiWidth,
    unsigned int auiHeight,
    char* apBuffer,
    bool abSRGB,
    bool abUAV,
    Usage aeUsage,
    Format aeFormat,
    bool abMipMaps)
{
    Texture* texture = 0;
    D3D11_SUBRESOURCE_DATA initial;
    initial.pSysMem = apBuffer;
    initial.SysMemPitch = (GetFormatBPP(aeFormat) >> 3) * auiWidth;

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = auiWidth;
    desc.Height = auiHeight;
    desc.MipLevels = abMipMaps ? 0 : 1;
    desc.ArraySize = 1;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = static_cast<D3D11_USAGE>(aeUsage);
    desc.Format = static_cast<DXGI_FORMAT>(aeFormat);
    desc.BindFlags = (aeUsage == USAGE_STAGING) ? 0 : D3D11_BIND_SHADER_RESOURCE;

    if (abSRGB) {
        desc.Format = DirectX::MakeSRGB(static_cast<DXGI_FORMAT>(aeFormat));
    }
    if (abUAV) {
        desc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    }

    switch (aeUsage) {
    case USAGE_DEFAULT:
        desc.CPUAccessFlags = 0;
        break;
    case USAGE_DYNAMIC:
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        break;
    case USAGE_STAGING:
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
        break;
    }
    desc.MiscFlags = 0;

    ID3D11Texture2D* resource;
    HRESULT hr;
    if (apBuffer) {
        hr = DAT_14609bf88->CreateTexture2D(&desc, &initial, &resource);
    } else {
        hr = DAT_14609bf88->CreateTexture2D(&desc, 0, &resource);
    }
    if (SUCCEEDED(hr) && resource) {
        RegisterD3DTexture(resource);
        texture = new (Data.resourceCreator->texturePool->Allocate()) Texture;
        InitTexHeader(texture->Header, auiWidth, auiHeight, desc.Format);
        texture->uiRefCount = 1;
        texture->pTexture2D = resource;
        texture->uiMinLOD = 0;

        if (aeUsage == USAGE_STAGING) {
            texture->pSRView = 0;
        } else {
            D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
            view.Format = desc.Format;
            view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            view.Texture2D.MipLevels = abMipMaps ? -1 : desc.MipLevels;
            DAT_14609bf88->CreateShaderResourceView(resource, &view, &texture->pSRView);

            if (abUAV) {
                DAT_14609bf88->CreateUnorderedAccessView(resource, 0, &texture->pUAView);
            } else {
                texture->pUAView = 0;
            }
        }
    }
    return texture;
}
}   // namespace f4m_141d0ee30

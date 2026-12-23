// src/f4staging/f4blk_141d10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <d3d11.h>
#include "Setting.h"

// @f4 0x141d14410
namespace f4m_141d14410 {
namespace BSGraphics
{
enum TextureAddressMode
{
    TAM_CLAMP = 0
};

enum TextureFilterMode
{
    TFM_POINT = 0
};

struct SamplerState_141d14410
{
    unsigned char data[0x80];
};

class Texture
{
public:
    Texture();

    void* pRendererData;
    void* pTexture;
    __m128i qField10;
    void* pField20;
    void* pField28;
    void* pField30;
    unsigned int uiField38;
    unsigned int uiField3c;
};

struct CommandBufferTexture
{
    unsigned int uiSlot;
    Texture** ppTexture;
    SamplerState_141d14410* pSampler;
};

class Renderer_d14410
{
public:
    void BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer);
};
}

extern unsigned int DAT_146541ed0;
extern unsigned int DAT_146541f88;
extern BSGraphics::Texture DAT_146541e90;
extern BSGraphics::Texture* DAT_14384f8c8;
extern BSGraphics::SamplerState_141d14410 DAT_14609d1d0[][5];

// src: PC_PDB_2019 0x141d14410
void BSGraphics::Renderer_d14410::BuildTextureCommandBuffer(unsigned int auiSlot, Texture** apTexture, TextureAddressMode aeAddressMode, TextureFilterMode aeFilterMode, CommandBufferTexture* apBuffer)
{
    unsigned int guard = DAT_146541ed0;
    if (!(guard & 1))
    {
        DAT_146541e90.pTexture = nullptr;
        DAT_146541ed0 = guard | 1;
        unsigned int value = DAT_146541f88;
        DAT_146541e90.pField20 = nullptr;
        DAT_146541e90.qField10 = _mm_setzero_si128();
        DAT_146541e90.pField28 = nullptr;
        DAT_146541e90.pField30 = nullptr;
        DAT_146541e90.uiField3c = 0;
        DAT_146541e90.uiField38 = value;
    }
    DAT_146541e90.pRendererData = nullptr;
    apBuffer->uiSlot = auiSlot;
    if (!apTexture || !*apTexture)
        apTexture = &DAT_14384f8c8;
    apBuffer->ppTexture = apTexture;
    apBuffer->pSampler = &DAT_14609d1d0[aeAddressMode][aeFilterMode];
}
}   // namespace f4m_141d14410

// @f4 0x141d144b0
namespace f4m_141d144b0 {
struct Result_141d144b0 {
    void* value;          // 00
    unsigned char kind;   // 08
    unsigned char flagA;  // 09
    unsigned char flagB;  // 0a
};

// src: reasoned; fills the result with the kind and value, both flags clear. Name unknown.
void FUN_141d144b0(void* unused, unsigned char kind, void* value, Result_141d144b0* result)
{
    result->kind = kind;
    result->flagA = 0;
    result->flagB = 0;
    result->value = value;
}
}   // namespace f4m_141d144b0

// @f4 0x141d144d0
namespace f4m_141d144d0 {
struct Result_141d144d0 {
    void* value;          // 00
    unsigned char kind;   // 08
    unsigned char flagA;  // 09
    unsigned char flagB;  // 0a
};

// src: reasoned; fills the result with the kind and value, the second flag set. Name unknown.
void FUN_141d144d0(void* unused, unsigned char kind, void* value, Result_141d144d0* result)
{
    result->kind = kind;
    result->flagA = 0;
    result->flagB = 1;
    result->value = value;
}
}   // namespace f4m_141d144d0

// @f4 0x141d144f0
namespace f4m_141d144f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Waitable_141d144f0
{
    char pad00[0x28];
    void** event;               // 0x28
    char pad30[0x44 - 0x30];
    uint32_t pending;           // 0x44
};

struct WaitResult_141d144f0
{
    Waitable_141d144f0* source; // 0x00
    uint8_t mode;               // 0x08
    uint8_t flag9;              // 0x09
    uint8_t ready;              // 0x0A
};

// Waits for the source's event while it has pending work, then fills the result.
void FUN_141d144f0(void* self, uint32_t mode, Waitable_141d144f0* source, WaitResult_141d144f0* result)
{
    if (source && source->pending > 0)
        WaitForSingleObjectEx(*source->event, 0xffffffff, 0);
    result->mode = (uint8_t)mode;
    result->flag9 = 0;
    result->ready = 1;
    result->source = source;
}
}   // namespace f4m_141d144f0

// @f4 0x141d14550
namespace f4m_141d14550 {
typedef uint32_t (__stdcall *FUN_WaitForSingleObjectEx_t)(void* handle, uint32_t milliseconds, int alertable);
extern "C" FUN_WaitForSingleObjectEx_t DAT_142c172a0;

struct FUN_141d14550_Handle {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void** unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct FUN_141d14550_Result {
    FUN_141d14550_Handle* handle;
    uint8_t unk08;
    uint8_t unk0a;
    uint8_t unk09;
};

extern "C" void FUN_141d14550(uint32_t flags, uint32_t value, FUN_141d14550_Handle* obj, FUN_141d14550_Result* out)
{
    if (obj != nullptr && obj->unk44 > 0) {
        void* h = *obj->unk28;
        DAT_142c172a0(h, 0xFFFFFFFF, 0);
    }
    out->unk08 = (uint8_t)value;
    out->unk09 = 1;
    out->unk0a = 0;
    out->handle = obj;
}
}   // namespace f4m_141d14550

// @f4 0x141d145f0
namespace f4m_141d145f0 {
struct Thread
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct Result
{
    void* thread;
    uint8_t flag;
    uint8_t unknown009;
    uint8_t unknown00a;
};

void FUN_141d145f0(uint32_t value, uint32_t flag, Thread* thread, Result* result)
{
    if (thread != NULL && thread->count > 0)
    {
        HANDLE handle = *thread->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    result->flag = flag;
    result->unknown009 = 1;
    result->unknown00a = 1;
    result->thread = thread;
}
}   // namespace f4m_141d145f0

// @f4 0x141d14650
namespace f4m_141d14650 {
struct Thread
{
    uint8_t unknown000[0x28];
    void** handle;
    uint8_t unknown030[0x14];
    uint32_t count;
};

struct Result
{
    void* thread;
    uint8_t flag;
    uint8_t unknown009;
    uint8_t unknown00a;
};

void FUN_141d14650(uint32_t value, uint32_t flag, Thread* thread, Result* result)
{
    if (thread != NULL && thread->count > 0)
    {
        HANDLE handle = *thread->handle;
        WaitForSingleObjectEx(handle, INFINITE, FALSE);
    }
    result->flag = flag;
    result->unknown009 = 1;
    result->unknown00a = 1;
    result->thread = thread;
}
}   // namespace f4m_141d14650

// @f4 0x141d146b0
namespace f4m_141d146b0 {
// src: PC_PDB_2019 0x141d146b0

// Private stand-ins until include/ has the types. Layouts are from the
// 1.10.155 PDB records quoted in the row pack where given; the scatter
// table, context and request layouts below cover only the members this
// function touches and are unproven.

struct ID3D11BlendState;
struct ID3D11InputLayout;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType>
struct BSTScatterTableEntry
{
    TScatterKeyType key;
    TScatterValueType value;
    BSTScatterTableEntry* pNext;
};

template <typename TScatterKeyType>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TScatterKeyType& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <typename TScatterEntryType>
struct BSTScatterTableHeapAllocator
{
};

template <typename TScatterKeyType, typename TScatterValueType, typename TScatterStorageType, typename TScatterHashPolicyType, typename TScatterHeapAllocatorType, int TScatterTableParam>
struct BSTScatterTableTraits
{
    typedef TScatterKeyType KeyType;
    typedef TScatterValueType ValueType;
    typedef BSTScatterTableEntry<TScatterKeyType, TScatterValueType, TScatterStorageType> EntryType;
};

template <typename TScatterTraitsType>
class BSTScatterTableBase
{
public:
    typedef typename TScatterTraitsType::EntryType EntryType;
    typedef typename TScatterTraitsType::KeyType KeyType;
    typedef typename TScatterTraitsType::ValueType ValueType;

public:
    void Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue);

private:
    void Rehash();

protected:
    uint32_t unknown000;
    uint32_t uiBucketCount;
    uint32_t unknown008;
    uint32_t unknown00c;
    EntryType* pSentinelEntry;
    uint8_t unknown018[8];
    EntryType* pEntries;
};

template <typename TScatterTraitsType>
class BSTScatterTableKernel : public BSTScatterTableBase<TScatterTraitsType>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    template <typename TScatterFunctorType>
    bool SetAt(EntryType* apEntries, unsigned int aHash, const KeyType& aKey, const ValueType& aValue, TScatterFunctorType& aFunctor);

    bool GetAt(KeyType aKey, ValueType& aValue)
    {
        const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aKey);
        EntryType* pEntry = 0;
        if (this->pEntries)
        {
            EntryType* pBucket = &this->pEntries[(this->uiBucketCount - 1) & uiHash];
            if (pBucket && pBucket->pNext)
            {
                do
                {
                    if (pBucket->key == aKey)
                    {
                        pEntry = pBucket;
                        break;
                    }
                    pBucket = pBucket->pNext;
                } while (pBucket && pBucket != this->pSentinelEntry);
            }
        }
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

};

template <typename TScatterTraitsType>
inline void BSTScatterTableBase<TScatterTraitsType>::Insert(KeyType aHashKey, const KeyType& aKey, const ValueType& aValue)
{
    typedef BSTScatterTableKernel<TScatterTraitsType> KernelType;
    KernelType* pKernel = static_cast<KernelType*>(this);
    const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<KeyType>::Hash(aHashKey);
    typename KernelType::NoOpPreviousValueFunctor functor;
    bool bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    while (!bInserted)
    {
        Rehash();
        bInserted = pKernel->SetAt<typename KernelType::NoOpPreviousValueFunctor>(pEntries, uiHash, aKey, aValue, functor);
    }
}

namespace BSGraphics
{
struct ImmutableConstantBuffer;
}

class BSD3DResourceCreator
{
public:
    struct BufferCreationRequest
    {
        uint8_t unknown000[8];
        uint32_t unknown008;
        uint32_t unknown00c;
        uint8_t unknown010[8];
    };

    BSGraphics::ImmutableConstantBuffer* AddImmutableConstantBufferToCreate(const BufferCreationRequest& aRequest, const void* apData);
};

namespace BSGraphics
{
struct ImmutableConstantBuffer;

class VertexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

class IndexBuffer
{
public:
    uint8_t unknown000[0x38];
    long unknown038;
};

// src: PDB 1.10.155 (member offsets)
class TriShape
{
public:
    unsigned __int64 uiVertexDesc;
    VertexBuffer* pVB;
    IndexBuffer* pIB;
    uint8_t unknown018[8];
};

// src: PDB 1.10.155 (member offset)
class VertexShader
{
public:
    uint8_t unknown000[0x60];
    unsigned __int64 uiShaderDesc;
    uint8_t unknown068[0x20];
};

enum AlphaBlendMode
{
};

enum AlphaBlendWriteMode
{
};

// src: PDB 1.10.155 (member offsets)
struct CommandBufferPlatform
{
    ID3D11InputLayout* pIl;
    VertexBuffer* pVb;
    IndexBuffer* pIb;
    ImmutableConstantBuffer* pPSPerGeometryConstants;
    ID3D11BlendState* pBlend;
    unsigned int uiStride;
    uint32_t unknown02c;
};

struct RendererShadowState
{
    uint8_t unknown000[0x688];
    VertexShader* pVertexShader;
};

typedef BSTScatterTableTraits<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ID3D11InputLayout*, BSTScatterTableDefaultKVStorage> >, 8> InputLayoutScatterTraits;
typedef BSTScatterTableKernel<InputLayoutScatterTraits> InputLayoutScatterTable;

// src: PDB 1.10.155 (the shadow state member at this offset)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2200[0xDB8];
    InputLayoutScatterTable InputLayoutCache;
};

struct RendererData
{
    uint8_t unknown000[8];
    BSD3DResourceCreator* D3DResourceCreator;
    uint8_t unknown010[0x25b0];
};

// src: PDB 1.10.155 (members and size)
class Renderer
{
public:
    void BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize);

    bool bSkipNextPresent;
    uint8_t unknown001[0x7];
    void (*ResetRenderTargets)(void);
    RendererData Data;
};

ID3D11InputLayout* CreateInputLayout(unsigned __int64 aVertexDesc);

}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20; // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* DAT_1461ddc68;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern CRITICAL_SECTION DAT_1461e2ed0;
extern ID3D11BlendState* DAT_14609cc20[];

namespace BSGraphics
{

// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = DAT_146a8cb20;
    return pcontext ? pcontext->ShadowState : DAT_1461ddc68->ShadowState;
}
}

namespace BSGraphics
{

// src: PC_PDB_2019 0x141d146b0
void Renderer::BuildDrawCommandBuffer(TriShape* apTrishape, CommandBufferPlatform* apBuffer, VertexShader* apVShader, AlphaBlendMode aeAlphaBlendMode, AlphaBlendWriteMode aeWriteMode, const char* apVertexConstantBuffer, unsigned int aVertexConstantBufferSize, const char* apPixelConstantBuffer, unsigned int aPixelConstantBufferSize, unsigned int aBoneSize)
{
    Context* pContext = DAT_146a8cb20;
    ID3D11InputLayout* pinputlayout;
    // Q14: register copy of the masked vertex descriptor used across the lock, while uivertexdesc backs SetAt's const-ref key
    unsigned __int64 uiKey = apTrishape->uiVertexDesc & apVShader->uiShaderDesc;
    unsigned __int64 uivertexdesc = uiKey;
    BSD3DResourceCreator::BufferCreationRequest request;
    ID3D11InputLayout* pLayout;

    EnterCriticalSection(&DAT_1461e2ed0);

    InputLayoutScatterTable& inputLayoutCache = pContext->InputLayoutCache;

    if (inputLayoutCache.GetAt(uiKey, pinputlayout))
    {
        pLayout = pinputlayout;
    }
    else
    {
        RendererShadowState& shadowState = GetRendererShadowState();
        VertexShader* pPreviousVertexShader = shadowState.pVertexShader; // Q14: the shadow state's previous vertex shader, restored after the insertion (the PDB lists no such local)
        shadowState.pVertexShader = apVShader;
        pLayout = CreateInputLayout(uiKey);
        pinputlayout = pLayout;
        inputLayoutCache.Insert(uiKey, uivertexdesc, pinputlayout);
        shadowState.pVertexShader = pPreviousVertexShader;
    }

    LeaveCriticalSection(&DAT_1461e2ed0);

    ID3D11BlendState* pBlend = DAT_14609cc20[aeAlphaBlendMode * 26 + aeWriteMode];
    apBuffer->pIl = pLayout;
    apBuffer->pBlend = pBlend;
    apBuffer->pVb = apTrishape->pVB;
    apBuffer->pIb = apTrishape->pIB;
    InterlockedIncrement(&apTrishape->pIB->unknown038);
    InterlockedIncrement(&apTrishape->pVB->unknown038);
    apBuffer->uiStride = (unsigned int)((uivertexdesc << 2) & 0x3Cui64);

    if (apPixelConstantBuffer && aPixelConstantBufferSize)
    {
        request.unknown00c = aPixelConstantBufferSize;
        request.unknown008 = 3;
        apBuffer->pPSPerGeometryConstants = Data.D3DResourceCreator->AddImmutableConstantBufferToCreate(request, apPixelConstantBuffer);
    }
    else
    {
        apBuffer->pPSPerGeometryConstants = 0;
    }
}
}
}   // namespace f4m_141d146b0

// @f4 0x141d14910
namespace f4m_141d14910 {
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
        unsigned int uiMaxDataSize, uiDataSize;
        LONG uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
    };

    class VertexBuffer : public Buffer {};
    class IndexBuffer : public Buffer {};

    struct ImmutableConstantBuffer
    {
        char unk00[0x1c];
        LONG uiRefCount;
    };

    struct CommandBufferPlatform
    {
        void* inputLayout;
        VertexBuffer* vertexBuffer;
        IndexBuffer* indexBuffer;
        ImmutableConstantBuffer* constantBuffer;
    };

    struct CommandHeader
    {
        unsigned int dataSize;
        unsigned char unk04, textureCount, shaderResourceCount, unk07;
        unsigned int dataOffset;
        char unk0C[0x88 - 0xc];
    };

    struct CommandBufferTexture { char data[24]; };
    struct CommandBufferShaderResource { char data[16]; };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict);
    void AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer* __restrict);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void CleanupCommandBuffer(char* apBuffer);
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        struct {
            void* shadowState;
            BSD3DResourceCreator* resourceCreator;
        } Data;
    };
}

// src: PC_PDB_2019 0x141d14910
void BSGraphics::Renderer::CleanupCommandBuffer(char* apBuffer)
{
    CommandHeader* header = reinterpret_cast<CommandHeader*>(apBuffer);
    const size_t resourcesSize = sizeof(CommandBufferTexture) * header->textureCount +
                                 sizeof(CommandBufferShaderResource) * header->shaderResourceCount;
    CommandBufferPlatform* platform = reinterpret_cast<CommandBufferPlatform*>(
        apBuffer + header->dataOffset + resourcesSize + header->dataSize + sizeof(CommandHeader));
    Buffer* vertices = platform->vertexBuffer;
    if (vertices && !InterlockedDecrement(&vertices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(vertices);
    Buffer* indices = platform->indexBuffer;
    if (indices && !InterlockedDecrement(&indices->uiRefCount))
        Data.resourceCreator->AddBufferToRelease(indices);
    if (platform->constantBuffer && !InterlockedDecrement(&platform->constantBuffer->uiRefCount))
        Data.resourceCreator->AddImmutableConstantBufferToRelease(platform->constantBuffer);
}
}   // namespace f4m_141d14910

// @f4 0x141d149c0
namespace f4m_141d149c0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern __declspec(thread) unsigned char DAT_146a8d534;

// Sets the thread's memory context and puts the old one back.
class MemoryContextScope
{
public:
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

struct BufferCreationRequest
{
    unsigned char pad[8];
    unsigned int field1;
    unsigned int field2;
    unsigned char field3;
};

void* FUN_141d49010(void* creator, const BufferCreationRequest& request, void* data);

namespace BSGraphics
{
    struct DynamicTriShapeData { void* pVB; unsigned int DataStride; };
    class Renderer {};
}

// src: PC_PDB_2019 0x141d149c0
void FUN_141d149c0(BSGraphics::Renderer* self, BSGraphics::DynamicTriShapeData& arDynTriShapeData, unsigned int aDynamicDataSize)
{
    MemoryContextScope context(0x28);

    unsigned int stride = (aDynamicDataSize + 15) & ~15u;
    arDynTriShapeData.DataStride = stride;

    unsigned int scaled = stride * 5;
    BufferCreationRequest request;
    request.field1 = 4;
    request.field2 = scaled;
    request.field3 = DAT_146a8d534;

    arDynTriShapeData.pVB = FUN_141d49010(*(void**)((char*)self + 0x18), request, nullptr);

}
}   // namespace f4m_141d149c0

// @f4 0x141d14a60
namespace f4m_141d14a60 {
// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSGraphics
{
    class Buffer
    {
    public:
        char unk00[0x38];
        volatile long uiRefCount;  // 38
    };

    struct DynamicTriShapeData
    {
        Buffer* pVertexBuffer;
    };

    class Renderer
    {
    public:
        void CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData);
    };
}

class BSD3DResourceCreator
{
public:
    void AddBufferToRelease(BSGraphics::Buffer* __restrict apBuffer);
};

extern BSD3DResourceCreator* DAT_1461e0918;

// src: function signature from the pack
void BSGraphics::Renderer::CleanupDynamicTriShapeData(DynamicTriShapeData& arDynTriShapeData)
{
    MemoryContextScope context(0x28);
    Buffer* pBuffer = arDynTriShapeData.pVertexBuffer;
    if (pBuffer)
    {
        if (_InterlockedDecrement(&pBuffer->uiRefCount) == 0)
            DAT_1461e0918->AddBufferToRelease(pBuffer);
        arDynTriShapeData.pVertexBuffer = 0;
    }
}
}   // namespace f4m_141d14a60

// @f4 0x141d14ae0
namespace f4m_141d14ae0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
}

struct ID3D11DeviceContext;

struct ID3D11Device {
    virtual void vfn00() = 0;
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual void vfn07() = 0;
    virtual void vfn08() = 0;
    virtual void vfn09() = 0;
    virtual void vfn10() = 0;
    virtual void vfn11() = 0;
    virtual void vfn12() = 0;
    virtual void vfn13() = 0;
    virtual void vfn14() = 0;
    virtual void vfn15() = 0;
    virtual void vfn16() = 0;
    virtual void vfn17() = 0;
    virtual void vfn18() = 0;
    virtual void vfn19() = 0;
    virtual void vfn20() = 0;
    virtual void vfn21() = 0;
    virtual void vfn22() = 0;
    virtual void vfn23() = 0;
    virtual void vfn24() = 0;
    virtual void vfn25() = 0;
    virtual void vfn26() = 0;
    virtual int32_t CreateDeferredContext(uint32_t aContextFlags, ID3D11DeviceContext** ppDeferredContext) = 0;
};

extern ID3D11Device* DAT_14609bf88;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, uint32_t aAlignment, bool aAligned);
};

struct ScopedContextGuard {
    uint32_t uiPrevContext;

    ScopedContextGuard(uint32_t aNewContext) {
        uiPrevContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = aNewContext;
    }

    ~ScopedContextGuard() {
        DAT_146a8c9c0 = uiPrevContext;
    }
};

namespace BSGraphics {
    class Context {
    public:
        Context() throw();

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton()->Allocate(aSize, 0, false);
        }

        ID3D11DeviceContext* pDeferredContext;
        uint8_t pad08[12272 - 8];
    };

    void CreateDynamicGeometryBuffer(Context* apContext);
    void CreateConstantBuffers(Context* apContext);

    class Renderer {
    public:
        Context* CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics);
    };
}

// src: PC_PDB_2019 0x141d14ae0
BSGraphics::Context* BSGraphics::Renderer::CreateContext(bool aCreateDeferredContext, bool aCreateComputeContext, bool aCreateAsyncComputeDeviceContext, unsigned __int64 aDynamicBufferHeapSize, bool aUseFastSemantics) {
    (void)aCreateComputeContext;
    (void)aCreateAsyncComputeDeviceContext;
    (void)aDynamicBufferHeapSize;
    (void)aUseFastSemantics;

    ScopedContextGuard tempMemContext26(0x18);

    BSGraphics::Context* pContext = new BSGraphics::Context();

    if (aCreateDeferredContext) {
        DAT_14609bf88->CreateDeferredContext(0, &pContext->pDeferredContext);
    }

    BSGraphics::CreateDynamicGeometryBuffer(pContext);
    BSGraphics::CreateConstantBuffers(pContext);
    return pContext;
}
}   // namespace f4m_141d14ae0

// @f4 0x141d14bc0
namespace f4m_141d14bc0 {
// src: PC_PDB_2019 0x141d14bc0
namespace BSGraphics
{
    // Reference-counted device object: the interface method at vtable slot 2 drops one reference.
    struct IRefCounted
    {
        virtual void QueryInterface() = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
    };

    struct ID3D11DeviceContext : IRefCounted
    {
    };

    struct ID3D11Buffer : IRefCounted
    {
    };

    struct ID3D11Query : IRefCounted
    {
    };

    struct ConstantGroup
    {
        ID3D11Buffer* pBuffers[4];
    };

    struct RendererShadowState
    {
        ID3D11Buffer* pUnk00[290];
    };

    // One bucket of the input-layout scatter table.
    struct InputLayoutEntry
    {
        unsigned int uiCRC;
        unsigned int uiUnk04;
        IRefCounted* pLayout;
        void* pInUse;
    };

    struct InputLayoutMap
    {
        unsigned int uiUnk00;
        unsigned int uiUnk04;
        unsigned int uiUnk08;
        unsigned int uiSize;
        unsigned int uiUnk10;
        unsigned int uiUnk14;
        unsigned int uiUnk18;
        unsigned int uiUnk1C;
        unsigned int uiUnk20;
        unsigned int uiUnk24;
        InputLayoutEntry* pEntries;
    };

    class Context
    {
    public:
        ID3D11DeviceContext* pDeferredContext;
        ID3D11Buffer* ShaderConstantBuffer[541];
        ID3D11Buffer* VertexShaderConstantBufferTechnique[20];
        ID3D11Buffer* VertexShaderConstantBufferMaterial[10];
        ID3D11Buffer* VertexShaderConstantBufferGeometry[28];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];
        ID3D11Buffer* PixelShaderConstantBufferTechnique[36];
        ID3D11Buffer* PixelShaderConstantBufferMaterial[20];
        ID3D11Buffer* PixelShaderConstantBufferGeometry[40];
        ID3D11Buffer* ComputeShaderConstantBufferTechnique[20];
        ID3D11Buffer* ComputeShaderConstantBufferMaterial[20];
        ID3D11Buffer* ComputeShaderConstantBufferGeometry[34];
        ID3D11Buffer* AlphaTestConstantBuffer;
        ID3D11Buffer* PerFrameConstantBuffer;
        ID3D11Buffer* ComputeConstantBuffer;
        ID3D11Buffer* InstanceTransformConstantBuffer;
        ConstantGroup MiscConstantGroup;
        RendererShadowState ShadowState;
        RendererShadowState LastDrawCallShadowState;
        ID3D11Buffer* pDynamicVertexBuffer[8];
        ID3D11Query* pDynamicVertexBufferAvailQuery[8];
        int bDynamicVertexBufferAvail[8];
        unsigned int uiCurrentDynamicVertexBuffer;
        unsigned int uiCurrentDynamicVertexBufferOffset;
        ID3D11Buffer* pSharedParticleIndexBuffer;
        ID3D11Buffer* pSharedParticleStaticBuffer;
        ID3D11Buffer* VertexConstantBuffersA[9];
        ID3D11Buffer* PixelConstantBuffersA[9];
        ID3D11Buffer* DomainConstantBuffersA[9];
        ID3D11Buffer* HullConstantBuffersA[9];
        ID3D11Buffer* ComputeConstantBuffersA[9];
        InputLayoutMap InputLayoutMap;
        ID3D11Buffer* pParticleShaderInputLayout;
    };

    extern "C" void FUN_141d18740(Context* apContext);

    class Renderer
    {
    public:
        void DestroyContext(Context* apContext);
    };
}

void BSGraphics::Renderer::DestroyContext(BSGraphics::Context* apContext)
{
    if (apContext->pDeferredContext)
    {
        apContext->pDeferredContext->Release();
        apContext->pDeferredContext = 0;
    }

    FUN_141d18740(apContext);

    for (unsigned int i = 0; i < 8; i++)
        apContext->pDynamicVertexBuffer[i]->Release();

    apContext->pSharedParticleIndexBuffer->Release();
    apContext->pSharedParticleStaticBuffer->Release();

    BSGraphics::InputLayoutMap* pMap = &apContext->InputLayoutMap;
    BSGraphics::InputLayoutEntry* pEntries = pMap->pEntries;

    if (pEntries)
    {
        unsigned int uiCount = pMap->uiSize;

        while (uiCount--)
        {
            if (pEntries->pInUse)
            {
                pEntries->pLayout->Release();
                pEntries->pInUse = 0;
            }

            pEntries++;
        }
    }
    else
    {
        pMap->uiSize = 0;
    }

    pMap->uiUnk10 = pMap->uiSize;
    pMap->uiUnk14 = pMap->uiSize;

    if (apContext->pParticleShaderInputLayout)
        apContext->pParticleShaderInputLayout->Release();
}
}   // namespace f4m_141d14bc0

// @f4 0x141d14cb0
namespace f4m_141d14cb0 {
struct ID3D11DeviceContext;

namespace BSGraphics {
	class Context {
	public:
		ID3D11DeviceContext* pDeferredContext;   // 0x00
	};

	class Renderer {
	public:
		void SetContext(Context* apContext);
	};
}

extern BSGraphics::Context* DAT_1461ddc68;           // default context
extern ID3D11DeviceContext* DAT_14609bf98;           // immediate device context
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d14cb0
void BSGraphics::Renderer::SetContext(Context* apContext)
{
	Context* ctx = apContext ? apContext : DAT_1461ddc68;
	DAT_146a8cb20 = ctx;
	DAT_146a8cb18 = ctx->pDeferredContext ? ctx->pDeferredContext : DAT_14609bf98;
}
}   // namespace f4m_141d14cb0

// @f4 0x141d14d00
namespace f4m_141d14d00 {
extern "C" {
    unsigned int FUN_141d36860(unsigned int fmt);
}

struct FormatDesc_141d14d00 {
    char unk00[5];
    unsigned char fmt;
};

// src: PC_PDB_2019 0x141d14d00
void fn_141d14d00(FormatDesc_141d14d00* desc, bool srgb) {
    int f = desc->fmt;
    if (srgb) {
        f = (int)FUN_141d36860((unsigned int)f);
    } else {
        switch (f) {
        case 0x1d: f = 0x1c; break;
        case 0x48: f = 0x47; break;
        case 0x4b: f = 0x4a; break;
        case 0x4e: f = 0x4d; break;
        case 0x5b: f = 0x57; break;
        case 0x5d: f = 0x58; break;
        case 0x63: f = 0x62; break;
        default: break;
        }
    }
    desc->fmt = (unsigned char)f;
}
}   // namespace f4m_141d14d00

// @f4 0x141d14e40
namespace f4m_141d14e40 {
// An object with a pointer at +0x20.
struct Holder_141d14e40
{
	void* unk00;      // 00
	void* unk08;      // 08
	void* unk10;      // 10
	void* unk18;      // 18
	void* m_pointer;  // 20
};

// True when the object holds a pointer at +0x20. The first argument is not read.
bool FUN_141d14e40(void* a_unused, const Holder_141d14e40* a_holder)
{
	return a_holder->m_pointer != 0;
}
}   // namespace f4m_141d14e40

// @f4 0x141d14e50
namespace f4m_141d14e50 {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSTLocklessQueue
{
    template <class T, unsigned int SIZE, unsigned int FLAGS>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();
    private:
        char cData[0xa00];
    };
}

extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> DAT_1461ddf00;   // the render target indices given back
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> DAT_1461de900;   // the emptied index holders
extern long DAT_14384f880;                           // the next new render target index
extern ID3D11Device* DAT_14609bf88;                  // the device

namespace BSGraphics
{
    // src: PC_PDB_2019 (RenderTargetProperties: size, format, the copy/unordered-access/mip flags, the mip level and
    // the render target whose texture a mip view uses)
    struct RenderTargetProperties
    {
        unsigned int uiWidth;              // 0x00
        unsigned int uiHeight;             // 0x04
        DXGI_FORMAT eFormat;               // 0x08
        unsigned int uiClearColor;         // 0x0c
        bool bCopyable;                    // 0x10
        bool bSupportUnorderedAccess;      // 0x11
        bool bAllowMipGeneration;          // 0x12
        int iMipLevel;                     // 0x14
        unsigned int uiTextureTarget;      // 0x18
    };

    // src: PC_PDB_2019 (RenderTarget, 0x30 bytes: its texture and copy, and their views)
    struct RenderTarget
    {
        ID3D11Texture2D* pTexture;                 // 0x00
        ID3D11Texture2D* pCopyTexture;             // 0x08
        ID3D11RenderTargetView* pRTView;           // 0x10
        ID3D11ShaderResourceView* pSRView;         // 0x18
        ID3D11ShaderResourceView* pCopySRView;     // 0x20
        ID3D11UnorderedAccessView* pUAView;        // 0x28
    };

    class Renderer
    {
    protected:
        unsigned int CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties);

    public:
        char cData[0xa68];
        RenderTarget pRenderTargets[1];   // 0xa68
    };
}

// Creates a render target: a new texture with its views, or views on one mip level of another target's texture.
// Returns the index the target was given.
// src: PC_PDB_2019 0x141d14e50
unsigned int BSGraphics::Renderer::CreateRenderTarget(int aId, const wchar_t* apName, const RenderTargetProperties& aProperties)
{
    ScopedMemoryContext tempMemContext23(0x25);
    unsigned int uiIndex;
    unsigned int* pFreeIndex = DAT_1461ddf00.Next();
    if (pFreeIndex)
    {
        uiIndex = *pFreeIndex;
        DAT_1461de900.Add(pFreeIndex);
    }
    else
    {
        uiIndex = _InterlockedIncrement(&DAT_14384f880) - 1;
    }

    if (aProperties.iMipLevel == -1)
    {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = aProperties.uiWidth;
        desc.Height = aProperties.uiHeight;
        desc.MipLevels = !aProperties.bAllowMipGeneration;
        desc.ArraySize = 1;
        desc.Format = aProperties.eFormat;
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = aProperties.bSupportUnorderedAccess
            ? D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET | D3D11_BIND_UNORDERED_ACCESS
            : D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        if (aProperties.bAllowMipGeneration)
            desc.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        DAT_14609bf88->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pTexture);
        DAT_14609bf88->CreateRenderTargetView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pRTView);
        DAT_14609bf88->CreateShaderResourceView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pSRView);
        if (aProperties.bSupportUnorderedAccess)
            DAT_14609bf88->CreateUnorderedAccessView(pRenderTargets[uiIndex].pTexture, 0, &pRenderTargets[uiIndex].pUAView);
        if (aProperties.bCopyable)
        {
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            DAT_14609bf88->CreateTexture2D(&desc, 0, &pRenderTargets[uiIndex].pCopyTexture);
            DAT_14609bf88->CreateShaderResourceView(pRenderTargets[uiIndex].pCopyTexture, 0, &pRenderTargets[uiIndex].pCopySRView);
        }
    }
    else
    {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
        rtvDesc.Format = aProperties.eFormat;
        rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        rtvDesc.Texture2D.MipSlice = aProperties.iMipLevel;
        DAT_14609bf88->CreateRenderTargetView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &rtvDesc, &pRenderTargets[uiIndex].pRTView);

        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        srvDesc.Format = aProperties.eFormat;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;
        srvDesc.Texture2D.MostDetailedMip = aProperties.iMipLevel;
        DAT_14609bf88->CreateShaderResourceView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &srvDesc, &pRenderTargets[uiIndex].pSRView);

        if (aProperties.bSupportUnorderedAccess)
        {
            D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
            uavDesc.Format = aProperties.eFormat;
            uavDesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
            uavDesc.Texture2D.MipSlice = aProperties.iMipLevel;
            DAT_14609bf88->CreateUnorderedAccessView(pRenderTargets[aProperties.uiTextureTarget].pTexture, &uavDesc, &pRenderTargets[uiIndex].pUAView);
        }
    }
    return uiIndex;
}
}   // namespace f4m_141d14e50

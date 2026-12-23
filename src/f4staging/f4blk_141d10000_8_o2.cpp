// src/f4staging/f4blk_141d10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <windows.h>
#include <d3d11.h>

// @f4 0x141d18040
namespace f4m_141d18040 {
// Creates the renderer's pools of dynamic constant buffers: for each pool, one buffer for every multiple of 16 bytes
// up to the pool's limit (slot 0 stays unused), then three single buffers of fixed sizes.

typedef unsigned int UINT;

enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3,
};

enum D3D11_BIND_FLAG
{
    D3D11_BIND_CONSTANT_BUFFER = 0x4,
};

enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000,
};

// The Direct3D 11 buffer description.  src: Windows SDK (d3d11.h)
struct D3D11_BUFFER_DESC
{
    UINT ByteWidth;           // 00
    D3D11_USAGE Usage;        // 04
    UINT BindFlags;           // 08
    UINT CPUAccessFlags;      // 0C
    UINT MiscFlags;           // 10
    UINT StructureByteStride; // 14
};

struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Buffer;

// The start of the Direct3D 11 device interface.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const D3D11_BUFFER_DESC* desc, const D3D11_SUBRESOURCE_DATA* initialData,
                                        ID3D11Buffer** buffer) = 0;
};

extern ID3D11Device* DAT_14609bf88;

struct ConstantBufferCache
{
    uint64_t unk00; // 00
    ID3D11Buffer* buffers8[541]; // 8: one buffer per 16-byte size below 0x21D0
    ID3D11Buffer* buffers10F0[20]; // 10F0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1190[10]; // 1190: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers11E0[28]; // 11E0: one buffer per 16-byte size below 0x1C0
    ID3D11Buffer* buffers12C0[20]; // 12C0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1360[10]; // 1360: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers13B0[20]; // 13B0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1450[20]; // 1450: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers14F0[10]; // 14F0: one buffer per 16-byte size below 0xA0
    ID3D11Buffer* buffers1540[20]; // 1540: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers15E0[36]; // 15E0: one buffer per 16-byte size below 0x240
    ID3D11Buffer* buffers1700[20]; // 1700: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers17A0[40]; // 17A0: one buffer per 16-byte size below 0x280
    ID3D11Buffer* buffers18E0[20]; // 18E0: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1980[20]; // 1980: one buffer per 16-byte size below 0x140
    ID3D11Buffer* buffers1A20[34]; // 1A20: one buffer per 16-byte size below 0x220
    ID3D11Buffer* unk1B30;   // 1B30
    ID3D11Buffer* unk1B38;   // 1B38
    ID3D11Buffer* unk1B40;   // 1B40
    ID3D11Buffer* unk1B48;   // 1B48
};

void FUN_141d18040(ConstantBufferCache* cache)
{
    D3D11_BUFFER_DESC desc;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    for (uint32_t index = 1; index < 541; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers8[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers10F0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1190[index]);
    }
    for (uint32_t index = 1; index < 28; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers11E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers12C0[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1360[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers13B0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1450[index]);
    }
    for (uint32_t index = 1; index < 10; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers14F0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1540[index]);
    }
    for (uint32_t index = 1; index < 36; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers15E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1700[index]);
    }
    for (uint32_t index = 1; index < 40; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers17A0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers18E0[index]);
    }
    for (uint32_t index = 1; index < 20; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1980[index]);
    }
    for (uint32_t index = 1; index < 34; ++index) {
        desc.ByteWidth = index * 16;
        DAT_14609bf88->CreateBuffer(&desc, 0, &cache->buffers1A20[index]);
    }

    desc.ByteWidth = 0x2F0;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B38);
    desc.ByteWidth = 0x240;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B40);
    desc.ByteWidth = 0xFFF0;
    DAT_14609bf88->CreateBuffer(&desc, 0, &cache->unk1B48);
}
}   // namespace f4m_141d18040

// @f4 0x141d18450
namespace f4m_141d18450 {
struct ID3D11Buffer;
struct ID3D11Query;
struct ID3D11Device;
enum D3D11_USAGE { D3D11_USAGE_DEFAULT, D3D11_USAGE_IMMUTABLE, D3D11_USAGE_DYNAMIC };
enum {
  D3D11_BIND_VERTEX_BUFFER = 1,
  D3D11_BIND_INDEX_BUFFER = 2,
  D3D11_CPU_ACCESS_WRITE = 0x10000,
  D3D11_QUERY_EVENT = 0
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags, StructureByteStride;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
struct DeviceMethods {
  void *unknownMethods[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const D3D11_SUBRESOURCE_DATA *,
                       ID3D11Buffer **);
  void *resourceAndStateMethods[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
namespace DirectX {
namespace PackedVector {
inline unsigned short XMConvertFloatToHalf(float value) {
  unsigned bits = *reinterpret_cast<const unsigned *>(&value);
  unsigned sign = (bits >> 16) & 0x8000;
  bits &= 0x7fffffff;
  unsigned mantissa;
  if (bits > 0x47ffefff) {
    mantissa = 0x7fff;
  } else {
    if (bits < 0x38800000) {
      unsigned shift = 113 - (bits >> 23);
      bits = ((bits & 0x7fffff) | 0x800000) >> shift;
    } else {
      bits += 0xc8000000;
    }
    mantissa = ((bits + 0xfff + ((bits >> 13) & 1)) >> 13) & 0x7fff;
  }
  return static_cast<unsigned short>(sign | mantissa);
}
} // namespace PackedVector
} // namespace DirectX

class MemoryManager {
public:
  struct AutoScrapBuffer {
    void *pPtr;
    AutoScrapBuffer(size_t size, size_t alignment);
    ~AutoScrapBuffer();
  };
};
extern ID3D11Device *DAT_14609bf88;
namespace BSGraphics {
class Context {
public:
  char rendererState[11664];
  ID3D11Buffer *pDynamicVertexBuffer[8];
  ID3D11Query *pDynamicVertexBufferAvailQuery[8];
  int bDynamicVertexBufferAvail[8];
  unsigned uiCurrentDynamicVertexBuffer, uiCurrentDynamicVertexBufferOffset;
  ID3D11Buffer *pSharedParticleIndexBuffer, *pSharedParticleStaticBuffer;
};

// src: PC_PDB_2019 0x141d18450
void CreateDynamicGeometryBuffer(Context *apContext) {
  D3D11_BUFFER_DESC vbdesc;
  vbdesc.ByteWidth = 1024 * 1024;
  vbdesc.Usage = D3D11_USAGE_DYNAMIC;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  for (unsigned i = 0; i < 8; ++i) {
    DAT_14609bf88->methods->CreateBuffer(DAT_14609bf88, &vbdesc, 0,
                                         &apContext->pDynamicVertexBuffer[i]);
    D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
    DAT_14609bf88->methods->CreateQuery(DAT_14609bf88, &queryDesc,
                                        &apContext->pDynamicVertexBufferAvailQuery[i]);
    apContext->bDynamicVertexBufferAvail[i] = 1;
  }
  MemoryManager::AutoScrapBuffer indices(1024 * 6 * sizeof(unsigned short), 8);
  unsigned short *pindicesA = static_cast<unsigned short *>(indices.pPtr);
  unsigned short vertex = 0;
  for (unsigned i = 0; i < 1024; ++i) {
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex;
    vertex -= 2;
    *pindicesA++ = vertex;
    vertex += 2;
    *pindicesA++ = vertex++;
    *pindicesA++ = vertex++;
  }
  D3D11_BUFFER_DESC ibdesc = {1024 * 12, D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER, 0, 0, 0};
  D3D11_SUBRESOURCE_DATA ibdata;
  ibdata.pSysMem = indices.pPtr;
  DAT_14609bf88->methods->CreateBuffer(DAT_14609bf88, &ibdesc, &ibdata,
                                       &apContext->pSharedParticleIndexBuffer);
  MemoryManager::AutoScrapBuffer texcoords(1024 * 8 * sizeof(unsigned short), 8);
  unsigned short *ptexcoordsA = static_cast<unsigned short *>(texcoords.pPtr);
  const unsigned short zero = DirectX::PackedVector::XMConvertFloatToHalf(0.0f);
  const unsigned short one = DirectX::PackedVector::XMConvertFloatToHalf(1.0f);
  for (unsigned i = 0; i < 1024; ++i) {
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = one;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
    *ptexcoordsA++ = zero;
  }
  vbdesc.ByteWidth = 1024 * 16;
  vbdesc.Usage = D3D11_USAGE_DEFAULT;
  vbdesc.CPUAccessFlags = 0;
  vbdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
  vbdesc.MiscFlags = 0;
  vbdesc.StructureByteStride = 0;
  D3D11_SUBRESOURCE_DATA vbdata;
  vbdata.pSysMem = texcoords.pPtr;
  DAT_14609bf88->methods->CreateBuffer(DAT_14609bf88, &vbdesc, &vbdata,
                                       &apContext->pSharedParticleStaticBuffer);
}
} // namespace BSGraphics
}   // namespace f4m_141d18450

// @f4 0x141d18740
namespace f4m_141d18740 {
struct _GUID;
struct IUnknown {
    virtual long QueryInterface(const _GUID& iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};

struct ID3D11DeviceContext;

namespace BSGraphics {
struct Context {
    ID3D11DeviceContext* deferredContext;
    ID3D11Buffer* shaderConstantBuffer[541];
    ID3D11Buffer* vertexShaderConstantBufferTechnique[20];
    ID3D11Buffer* vertexShaderConstantBufferMaterial[10];
    ID3D11Buffer* vertexShaderConstantBufferGeometry[28];
    ID3D11Buffer* hullShaderConstantBufferTechnique[20];
    ID3D11Buffer* hullShaderConstantBufferMaterial[10];
    ID3D11Buffer* hullShaderConstantBufferGeometry[20];
    ID3D11Buffer* domainShaderConstantBufferTechnique[20];
    ID3D11Buffer* domainShaderConstantBufferMaterial[10];
    ID3D11Buffer* domainShaderConstantBufferGeometry[20];
    ID3D11Buffer* pixelShaderConstantBufferTechnique[36];
    ID3D11Buffer* pixelShaderConstantBufferMaterial[20];
    ID3D11Buffer* pixelShaderConstantBufferGeometry[40];
    ID3D11Buffer* computeShaderConstantBufferTechnique[20];
    ID3D11Buffer* computeShaderConstantBufferMaterial[20];
    ID3D11Buffer* computeShaderConstantBufferGeometry[34];
    ID3D11Buffer* alphaTestConstantBuffer;
    ID3D11Buffer* perFrameConstantBuffer;
    ID3D11Buffer* computeConstantBuffer;
    ID3D11Buffer* instanceTransformConstantBuffer;
};

// src: REASONED from the constant buffer pools and the renderer context layout
void ReleaseConstantBuffers(Context* context) {
    for (size_t slot = 1; slot < _countof(context->shaderConstantBuffer); ++slot)
        context->shaderConstantBuffer[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferTechnique); ++slot)
        context->vertexShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferMaterial); ++slot)
        context->vertexShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->vertexShaderConstantBufferGeometry); ++slot)
        context->vertexShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferTechnique); ++slot)
        context->hullShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferMaterial); ++slot)
        context->hullShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->hullShaderConstantBufferGeometry); ++slot)
        context->hullShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferTechnique); ++slot)
        context->domainShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferMaterial); ++slot)
        context->domainShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->domainShaderConstantBufferGeometry); ++slot)
        context->domainShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferTechnique); ++slot)
        context->pixelShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferMaterial); ++slot)
        context->pixelShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->pixelShaderConstantBufferGeometry); ++slot)
        context->pixelShaderConstantBufferGeometry[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferTechnique); ++slot)
        context->computeShaderConstantBufferTechnique[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferMaterial); ++slot)
        context->computeShaderConstantBufferMaterial[slot]->Release();
    for (size_t slot = 1; slot < _countof(context->computeShaderConstantBufferGeometry); ++slot)
        context->computeShaderConstantBufferGeometry[slot]->Release();
    context->perFrameConstantBuffer->Release();
    context->computeConstantBuffer->Release();
    context->instanceTransformConstantBuffer->Release();
}
}
}   // namespace f4m_141d18740

// @f4 0x141d189b0
namespace f4m_141d189b0 {
extern "C" void* memset(void*, int, uint64_t);

struct Context;

struct Renderer
{
    uint8_t pad0[0x88];
    void* mBackBuffer;
    void* mDepthBuffer;
    uint8_t pad98[0x8];
    void* mMSAABuffer;
    uint8_t pada8[0x9c0];
    void* mSwapChainTarget;
    void* mSwapChainTarget2;
    uint8_t pada78[0x8];
    void* mSwapChainTarget3;
};

struct RendererInitOSData
{
    uint8_t pad0[0x2c];
    uint32_t mCreateSwapChain;
};

extern Renderer* DAT_14609bf80;
extern unsigned char DAT_14384fd30[];
extern void (*DAT_143850ce8)();
extern Context* DAT_1461ddc68;
extern __declspec(thread) int DAT_146a8c9c0;
extern __declspec(thread) Context* DAT_146a8cb20;

void FUN_141d17460();
void FUN_141d17be0(unsigned int);
void FUN_141d32d80(void*);
void FUN_141d4fe40();
void FUN_141d50340();
void FUN_141d50eb0();
void FUN_141d510d0();
Context* FUN_141d09960(Context*);
void FUN_141d18450(Context*);
void FUN_141d18040(Context*);

static inline void* Allocate(uint64_t size, uint32_t alignment, bool aligned)
{
    return MemoryManager::Instance().Allocate(size, alignment, aligned);
}

enum MEM_CONTEXT
{
    kRenderer = 0x18
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    int previousContext;
};

void FUN_141d189b0(const RendererInitOSData& aOSData)
{
    memset((uint8_t*)DAT_14609bf80 + 0x1d48, 0, 0x7b8);
    FUN_141d17460();

    if (aOSData.mCreateSwapChain != 0)
    {
        FUN_141d17be0(0);
        DAT_14609bf80->mSwapChainTarget = DAT_14609bf80->mBackBuffer;
        DAT_14609bf80->mSwapChainTarget2 = DAT_14609bf80->mDepthBuffer;
        DAT_14609bf80->mSwapChainTarget3 = DAT_14609bf80->mMSAABuffer;
    }

    FUN_141d32d80(DAT_14384fd30);

    if (DAT_143850ce8)
        DAT_143850ce8();

    FUN_141d4fe40();
    FUN_141d50340();
    FUN_141d50eb0();
    FUN_141d510d0();

    Context* context = 0;
    {
        AutoMemContext memContext(kRenderer);
        void* memory = Allocate(0x2ff0, 0, false);
        if (memory)
            context = FUN_141d09960((Context*)memory);
        else
            context = 0;
        FUN_141d18450(context);
        FUN_141d18040(context);
    }

    DAT_1461ddc68 = context;
    DAT_146a8cb20 = context;
}
}   // namespace f4m_141d189b0

// @f4 0x141d18b20
namespace f4m_141d18b20 {
// src: PC_PDB_2019 0x141d18b20

namespace BSGraphics
{
    typedef struct
    {
        ID3D11Query* pQuery;
        volatile long state;
        unsigned int pad;
    } OcclusionQuery;

    void InitOcclusionQueries();
}

namespace BSTLocklessQueue
{
    typedef struct
    {
        BSGraphics::OcclusionQuery* m_slots[512];
        char pad0[0x80];
        volatile long m_tail;
        char pad1[0x7c];
        volatile long m_outHead;
        char pad2[0x7c];
        volatile long m_head;
        char pad3[0x80];

        void Add(BSGraphics::OcclusionQuery* apElement)
        {
            long head = m_head;
            for (;;)
            {
                long next = head + 1;
                if (((m_tail ^ next) & 0x1ff) == 0)
                {
                    Sleep(0);
                    head = m_head;
                    continue;
                }
                if (_InterlockedCompareExchange((long*)&m_head, next, head) == head)
                    break;
                head = m_head;
            }
            m_slots[head & 0x1ff] = apElement;
            long outHead = m_outHead;
            while (m_slots[outHead & 0x1ff] != 0)
            {
                if (m_outHead == m_head)
                    break;
                if (_InterlockedCompareExchange((long*)&m_outHead, outHead + 1, outHead) != outHead)
                    break;
                outHead = m_outHead;
            }
        }
    } PtrMultiProdConsOcclusionQueue;
}

extern BSGraphics::OcclusionQuery DAT_1461e3090[256];
extern BSTLocklessQueue::PtrMultiProdConsOcclusionQueue DAT_1461e4100;
extern ID3D11Device* DAT_14609bf88;

void BSGraphics::InitOcclusionQueries()
{
    for (unsigned int i = 0; i < 256; ++i)
    {
        if (!DAT_1461e3090[i].pQuery)
        {
            D3D11_QUERY_DESC queryDesc;
            queryDesc.Query = D3D11_QUERY_OCCLUSION;
            queryDesc.MiscFlags = 0;
            DAT_14609bf88->CreateQuery(&queryDesc, &DAT_1461e3090[i].pQuery);
            _InterlockedExchange(&DAT_1461e3090[i].state, 0);
            DAT_1461e4100.Add(&DAT_1461e3090[i]);
        }
    }
}
}   // namespace f4m_141d18b20

// @f4 0x141d18c40
namespace f4m_141d18c40 {
// The per-thread object that receives the flag update.  src: reasoned name
class TlsObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Update(uint32_t bit, int one, void* argument, void* zero);  // slot 0x220

    uint8_t m_pad08[8];
};

// The default argument when no object is supplied.  src: reasoned name
extern "C" uint8_t DAT_146505848[];
// The default target object.  src: reasoned name
extern "C" void* DAT_1461ddc68;

// Thread-local state at .tls offsets 0xb18 and 0xb20.  src: reasoned name
extern "C" __declspec(thread) TlsObject* DAT_146a8cb18;
extern "C" __declspec(thread) void* DAT_146a8cb20;

// The object carrying the flag word at +0x24.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x24];
    uint32_t m_flags24;  // +0x24
};

// The thread's settings block, or the process-wide fallback.  src: reasoned name
__forceinline FlagObject* GetFlagObject()
{
    void* base = DAT_146a8cb20;
    if (base != NULL)
        return (FlagObject*)((char*)base + 0x1b70);
    return (FlagObject*)((char*)DAT_1461ddc68 + 0x1b70);
}

// Clears the given bit in the thread's flag object.  src: reasoned name
void ClearFlag(uint32_t bit, void* object)
{
    void* argument = object != NULL ? (char*)object + 0x20 : (char*)DAT_146505848;

    DAT_146a8cb18->Update(bit, 1, argument, NULL);

    GetFlagObject()->m_flags24 &= ~(1u << bit);
}
}   // namespace f4m_141d18c40

// @f4 0x141d18ce0
namespace f4m_141d18ce0 {
class BSEventFlag;
template<class T> struct BSTAtomicValue { volatile T value; };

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
        BSTAtomicValue<unsigned int> SRAcquire, UAVAcquire, PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
    struct __declspec(align(16)) RendererShadowState
    {
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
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
    void CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer);
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern ID3D11ShaderResourceView* DAT_146505850;

// src: PC_PDB_2019 0x141d18ce0
void BSGraphics::CSSetBufferSR(unsigned int aSlot, Buffer* apBuffer)
{
    DAT_146a8cb18->CSSetShaderResources(aSlot, 1, apBuffer ? &apBuffer->pShaderResource : &DAT_146505850);
    RendererShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
    state.uiCSTextureDirty &= ~(1U << aSlot);
}
}   // namespace f4m_141d18ce0

// @f4 0x141d18d70
namespace f4m_141d18d70 {
// Binds a vertex-shader shader resource view and clears the matching dirty bit.
// BSGraphics::VSSetBufferSR  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                  // thread-local storage index  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb18;  // device context bound to this thread  // src: PDB 1.10.155
extern __declspec(thread) void* DAT_146a8cb20;  // renderer context bound to this thread  // src: PDB 1.10.155
extern void* DAT_1461ddc68;                     // BSGraphics::pDefaultContext  // src: CommonLibF4
extern void* DAT_146505858;                     // null shader-resource view  // src: PDB 1.10.155

struct D3D11DeviceContextVtbl
{
    char pad_0000[0xC8];
    void (__fastcall *VSSetShaderResources)(void* aContext, unsigned int aStartSlot, unsigned int aNumViews, void** aResources);
};

struct D3D11DeviceContext
{
    D3D11DeviceContextVtbl* vtable;
};

struct BSGraphicsBuffer
{
    char pad_0000[0x18];
    void* pShaderResource;  // 0018
};

struct BSGraphicsRendererShadowState
{
    int uiDirty;                    // 0000
    unsigned int uiVSTextureDirty;  // 0004
};

struct BSGraphicsRenderer
{
    char pad_0000[0x1B70];
    BSGraphicsRendererShadowState shadowState;  // 1B70
};

void FUN_141d18d70(unsigned int aSlot, BSGraphicsBuffer* apBuffer)
{
    unsigned int numViews = 1;
    void** resources;
    if (apBuffer != nullptr)
        resources = &apBuffer->pShaderResource;
    else
        resources = &DAT_146505858;

    D3D11DeviceContext* device = (D3D11DeviceContext*)DAT_146a8cb18;
    device->vtable->VSSetShaderResources(device, aSlot, numViews, resources);

    BSGraphicsRendererShadowState* state;
    if (DAT_146a8cb20 != nullptr)
        state = &((BSGraphicsRenderer*)DAT_146a8cb20)->shadowState;
    else
        state = &((BSGraphicsRenderer*)DAT_1461ddc68)->shadowState;
    state->uiVSTextureDirty &= ~(numViews << aSlot);
}
}   // namespace f4m_141d18d70

// @f4 0x141d18e40
namespace f4m_141d18e40 {
extern "C" void FUN_141d49c90(void* self, void* obj);
extern "C" void FUN_141d49d00(void* self, void* obj);
extern "C" void* DAT_14609bf80;

struct FUN_141d18e40_Struct {
    uint8_t unk00[0x3c];
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void FUN_141d18e40(FUN_141d18e40_Struct* self)
{
    if (self->unk3c > 0) {
        void* mgr = DAT_14609bf80;
        FUN_141d49c90(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), self);
    }
    if (self->unk40 > 0) {
        void* mgr = DAT_14609bf80;
        FUN_141d49d00(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 8), self);
    }
}
}   // namespace f4m_141d18e40

// @f4 0x141d18e90
namespace f4m_141d18e90 {
struct Arg1;
struct Localm28;
struct Arg3;
class Object;

struct Arg1
{
	unsigned __int64 u0;
};

#pragma pack(push, 1)
struct Localm28
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};
#pragma pack(pop)

struct Arg3
{
	unsigned __int64 u0;
};

class Object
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
	virtual void V46(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int, void*);
};



void FUN_141d18e90(Object* apThis, Arg1* apArg1, unsigned int auiArg2, Arg3* apArg3, unsigned int auiArg4, unsigned int auiArg5)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apArg1->u0;
	kLocalm28.u0 = (unsigned int)auiArg4;
	kLocalm28.uc = (unsigned int)auiArg4 + (unsigned int)auiArg5;
	kLocalm28.u4 = 0;
	kLocalm28.u10 = 1;
	kLocalm28.u14 = 1;
	apThis->V46(v0, 0, (unsigned int)auiArg2, 0, 0, apArg3->u0, 0, &kLocalm28);
}
}   // namespace f4m_141d18e90

// @f4 0x141d18f10
namespace f4m_141d18f10 {
extern "C" void* DAT_14609bf88;
extern "C" void FUN_141d36fd0(void* texture);
extern "C" void* FUN_141d36f10(const void* header, bool flag);

struct D3D11_TEXTURE2D_DESC { char data[0x40]; };
struct TextureHeader { char data[0x40]; };
struct Texture { char data[0x40]; };

struct Desc20 {
    uint32_t a;
    uint32_t b;
    uint32_t pad0;
    uint32_t c;
    uint32_t pad1;
    uint32_t d;
};

namespace BSGraphics {
// src: PC_PDB_2019 0x141d18f10
Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& desc, const TextureHeader& header) {
    void* texture2D = 0;
    int hr = ((int (*)(void*, void*, void*, void**))(*(void***)DAT_14609bf88)[0x28 / 8])(DAT_14609bf88, &desc, 0, &texture2D);
    if (hr < 0 || !texture2D) return 0;

    FUN_141d36fd0(texture2D);
    Texture* tex = (Texture*)FUN_141d36f10(&header, false);
    *(void**)((char*)tex + 8) = texture2D;
    *(char*)((char*)tex + 0x3c) = 0;
    *(void**)((char*)tex + 0x10) = 0;

    uint32_t flags = *(uint32_t*)((char*)&desc + 0x28);
    Desc20 s = {};
    s.a = *(uint32_t*)((char*)&desc + 0x10);
    uint32_t b;
    if ((flags & 4) > 0) b = 0xa; else b = 5;
    s.c = *(uint32_t*)((char*)&desc + 8);
    s.b = b;
    if (flags & 4) {
        s.d = *(uint32_t*)((char*)&desc + 0xc) / 6;
    } else {
        s.d = *(uint32_t*)((char*)&desc + 0xc);
    }

    ((void (*)(void*, void*, void*, void*))(*(void***)DAT_14609bf88)[0x38 / 8])(DAT_14609bf88, texture2D, &s, tex);
    return tex;
}
}
}   // namespace f4m_141d18f10

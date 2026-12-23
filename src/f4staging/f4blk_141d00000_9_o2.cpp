// src/f4staging/f4blk_141d00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141d094b0
namespace f4m_141d094b0 {
extern long DAT_145c08e70;

struct NiRefObject
{
    virtual void unknown000();
    uint32_t unknown008;

    NiRefObject() : unknown008(0)
    {
        InterlockedIncrement(&DAT_145c08e70);
    }
};

struct BSTableCurve : NiRefObject
{
    void* unknown010;
    uint32_t unknown018;

    BSTableCurve() : unknown010(nullptr), unknown018(0)
    {
    }
};

BSTableCurve* FUN_141d094b0(BSTableCurve* object)
{
    __assume(object != nullptr);
    new (object) BSTableCurve();
    return object;
}
}   // namespace f4m_141d094b0

// @f4 0x141d094f0
namespace f4m_141d094f0 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142e35050[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_145c08e70;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_141d094f0(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[2];
  *argument1 = (uint64_t)DAT_142e35050;
  if (value1 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = (uint64_t)DAT_142c4cc38;
  _InterlockedDecrement((long *)(&DAT_145c08e70));
  return;
}
}   // namespace f4m_141d094f0

// @f4 0x141d09600
namespace f4m_141d09600 {
class StreamReader_141d09600
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream_141d09600
{
public:
    uint64_t unk000[115];
    StreamReader_141d09600* reader;   // 398
};

struct Table_141d09600
{
    uint8_t field00[0x10];
    uint32_t* values;   // 10
    uint32_t count;     // 18
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void*, int*);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem_141d09600
{
    uint32_t value;
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

static inline void ReadBytes_141d09600(Stream_141d09600* stream, void* buffer, uint64_t size)
{
    StreamReader_141d09600* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void FUN_141d09600(Table_141d09600* self, Stream_141d09600* stream)
{
    ReadBytes_141d09600(stream, &self->count, 4);
    self->values = (uint32_t*)new ArrayItem_141d09600[self->count];
    ReadBytes_141d09600(stream, self->values, (uint64_t)self->count * 4);
}
}   // namespace f4m_141d09600

// @f4 0x141d096d0
namespace f4m_141d096d0 {
class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual unsigned __int64 Write(const void* pSrc, unsigned __int64 uiSize) = 0;

    unsigned __int64 m_pos;
};

class NiStream
{
public:
    char pad00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

template <typename T>
inline void NiStreamSaveBinary(NiStream& stream, const T* pData, unsigned int uiCount)
{
    NiBinaryStream* pWriter = stream.m_pkOstr;
    pWriter->m_pos += pWriter->Write(pData, static_cast<unsigned int>(uiCount * sizeof(T)));
}

class BSTableCurve : public NiRefObject
{
public:
    float* pfTableA;
    unsigned int uiTableSize;

    void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 0x141d096d0
void BSTableCurve::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary<unsigned int>(stream, &uiTableSize, 1);
    NiStreamSaveBinary<float>(stream, pfTableA, uiTableSize);
}
}   // namespace f4m_141d096d0

// @f4 0x141d09750
namespace f4m_141d09750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d094f0(void*, int);

void* FUN_141d09750(void* apArg1, int apArg2)
{
    FUN_141d094f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d09750

// @f4 0x141d097b0
namespace f4m_141d097b0 {
extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern "C" unsigned __int64 DAT_14609bf80;

void FUN_141d48fb0(void* creator, void* buffer, int priority);

struct RequestEvent
{
    void* hEvent;
};

struct GraphicsBuffer
{
    char pad0[0x28];
    RequestEvent* pRequestEventToWait;
    char pad30[0x14];
    unsigned int PendingRequests;
};

struct RendererData
{
    char pad0[8];
    void* D3DResourceCreator;
};

// BSGraphics::WaitBufferUntilReady  // src: PDB 1.10.155
void FUN_141d097b0(GraphicsBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests > 0)
        FUN_141d48fb0(((RendererData*)DAT_14609bf80)->D3DResourceCreator, apBuffer, 0);

    if (apBuffer != nullptr && apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, 0xFFFFFFFF, 0);
}
}   // namespace f4m_141d097b0

// @f4 0x141d09810
namespace f4m_141d09810 {
struct ID3D11DeviceContext;

struct BSEventFlag
{
    HANDLE handle;
};

namespace BSGraphics
{
struct Buffer
{
    void* pBuffer;
    void* pData;
    Buffer* pNext;
    void* pShaderResource;
    void* pUnorderedAccess;
    BSEventFlag* pRequestEventToWait;
    uint32_t uiMaxDataSize;
    uint32_t uiDataSize;
    uint32_t uiRefCount;
    uint32_t SRAcquire;
    uint32_t UAVAcquire;
    uint32_t PendingRequests;
    uint32_t DataOffset;
    bool InvalidCpuData;
    bool HeapAllocated;
    volatile bool PendingCopy;
};
}

struct BSD3DResourceCreator_141d09810
{
    uint8_t unk00[8];
};

struct GlobalService_141d09810
{
    void* unk00;
    BSD3DResourceCreator_141d09810* creator;
};

extern GlobalService_141d09810* DAT_14609bf80;

void FUN_141d48fb0(BSD3DResourceCreator_141d09810* creator, const BSGraphics::Buffer* buffer, uint32_t id);
void FUN_141d49f40(BSD3DResourceCreator_141d09810* creator, ID3D11DeviceContext* context);

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d09810
void WaitBufferUntilReady(Buffer const* apBuffer, ID3D11DeviceContext* apContext)
{
    if (!apBuffer)
        return;

    if (apBuffer->PendingRequests > 0)
        FUN_141d48fb0(DAT_14609bf80->creator, apBuffer, 0);

    while (apBuffer->PendingCopy)
        FUN_141d49f40(DAT_14609bf80->creator, apContext);

    if (apBuffer->PendingRequests > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->handle, 0xFFFFFFFF, FALSE);
}
}
}   // namespace f4m_141d09810

// @f4 0x141d098d0
namespace f4m_141d098d0 {
// The manager pointer and its per-object list operation.  src: reasoned name
extern "C" uint8_t* DAT_14609bf80;
extern "C" void FUN_141d48fb0(void* pManager, void* pObject, uint32_t uiKind);

extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* hHandle, uint32_t uiMilliseconds, int bAlertable);

// A waitable handle holder.  src: reasoned name
struct WaitTarget
{
    void* m_hHandle;  // 0x00
};

// The object tracked by the manager.  src: reasoned name
struct TrackedObject
{
    uint8_t m_auUnk000[0x28];
    WaitTarget* m_pWaitTarget;  // 0x28
    uint32_t m_uiCount;         // 0x30
};

// Registers the object and waits for its handle.  src: reasoned name
void FUN_141d098d0(TrackedObject* pObject, bool bRegister)
{
    if (bRegister && pObject->m_uiCount > 0)
        FUN_141d48fb0(*(void**)(DAT_14609bf80 + 8), pObject, 1);
    if (pObject != NULL && pObject->m_uiCount > 0)
        WaitForSingleObjectEx(pObject->m_pWaitTarget->m_hHandle, 0xFFFFFFFF, 0);
}
}   // namespace f4m_141d098d0

// @f4 0x141d09930
namespace f4m_141d09930 {
void FUN_141d09930(uint64_t arg1, uint64_t arg2)
{
    if (arg1 == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    static_cast<uint32_t>(WaitForSingleObjectEx(reinterpret_cast<void*>(value3), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu)), static_cast<BOOL>(0)));
    return;
}
}   // namespace f4m_141d09930

// @f4 0x141d099e0
namespace f4m_141d099e0 {
// Thread-local vertex-shader constant data block at .tls + 0xB30.
extern __declspec(thread) float DAT_146a8cb30;

struct ID3D11Buffer;

namespace BSGraphics
{
    enum ConstantGroupLevel : int
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3,
    };  // src: PDB 1.10.155

    struct __declspec(align(8)) ConstantGroup  // src: PDB 1.10.155
    {
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct VertexShader  // src: PDB 1.10.155
    {
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };

    struct __declspec(align(16)) Context  // src: PDB 1.10.155
    {
        void* pDeferredContext;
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
        unsigned char pad_1b68[0x2e48 - 0x1b68];
        ConstantGroup VertexConstantBuffersA[3];
    };
}

// BSGraphics::Context::GetConstantBuffer  // src: PDB 1.10.155
BSGraphics::ConstantGroup* FUN_141d099e0(BSGraphics::Context* apContext,
    BSGraphics::VertexShader* apShader, BSGraphics::ConstantGroupLevel aeLevel)
{
    float* pScratchData = &DAT_146a8cb30;
    BSGraphics::ConstantGroup* pGroup = &apContext->VertexConstantBuffersA[aeLevel];
    unsigned int uiBuffer = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;

    if (uiBuffer != 0)
    {
        switch (aeLevel)
        {
        case BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferTechnique[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_MATERIAL:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferMaterial[uiBuffer];
            break;
        case BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY:
            pGroup->pBuffer = apContext->VertexShaderConstantBufferGeometry[uiBuffer];
            break;
        default:
            break;
        }
    }
    else
    {
        pGroup->pBuffer = nullptr;
        pGroup->pData = pScratchData;
    }

    return pGroup;
}
}   // namespace f4m_141d099e0

// @f4 0x141d09a70
namespace f4m_141d09a70 {
struct ThreadScratch
{
    unsigned char state;
};

struct BufferSlot
{
    void* buffer;
    ThreadScratch* scratch;
    uint32_t bufferIndex;
    uint32_t flags;
};

extern __declspec(thread) ThreadScratch DAT_146a8cd30;

BufferSlot* FUN_141d09a70(unsigned char* cache, const BufferSlot* requests, int32_t bank)
{
    const size_t firstBankOffset = 0x15e0;
    const size_t secondBankOffset = 0x1700;
    const size_t thirdBankOffset = 0x17a0;
    const size_t resultsOffset = 0x2e90;

    ThreadScratch* scratch = &DAT_146a8cd30;
    BufferSlot* result = reinterpret_cast<BufferSlot*>(cache + resultsOffset) + bank;
    const uint32_t index = requests[bank].bufferIndex;
    if (index != 0)
    {
        switch (bank)
        {
        case 0:
            result->buffer = reinterpret_cast<void**>(cache + firstBankOffset)[index];
            break;
        case 1:
            result->buffer = reinterpret_cast<void**>(cache + secondBankOffset)[index];
            break;
        case 2:
            result->buffer = reinterpret_cast<void**>(cache + thirdBankOffset)[index];
            break;
        }
    }
    else
    {
        result->buffer = 0;
        result->scratch = scratch;
    }
    return result;
}
}   // namespace f4m_141d09a70

// @f4 0x141d09b00
namespace f4m_141d09b00 {
// src: PC_PDB_2019 0x141d09b00
// BSGraphics::ConstantGroup& BSGraphics::Context::GetConstantBuffer(BSGraphics::DomainShader*, BSGraphics::ConstantGroupLevel)
// (BSGraphics/Win32/BSGraphicsRenderer.cpp)

struct ID3D11Buffer;
struct ID3D11DomainShader;

// The thread's CPU-side work buffer for constants that have no D3D buffer of their own.
extern __declspec(thread) float DAT_146a8cf30[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
        CONSTANT_GROUP_LEVEL_COUNT = 3
    };

    // src: PC_PDB_2019
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;              // 00
        float* pData;                       // 08
        bool DataIsCpuWorkBuffer;           // 10
    };

    // src: PC_PDB_2019 (reduced)
    class DomainShader
    {
    public:
        unsigned int uiID;                  // 00
        ID3D11DomainShader* pShader;        // 08
        unsigned int uiByteCodeSize;        // 10
        ConstantGroup ConstantBuffers[CONSTANT_GROUP_LEVEL_COUNT];  // 18: pBuffer holds the buffer size index on load
    };

    // src: PC_PDB_2019 (reduced: only the fields this function reads)
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[0x1450];
        ID3D11Buffer* DomainShaderConstantBufferTechnique[20];    // 1450
        ID3D11Buffer* DomainShaderConstantBufferMaterial[10];     // 14f0
        ID3D11Buffer* DomainShaderConstantBufferGeometry[20];     // 1540
        char pad15e0[0x2ed8 - 0x15e0];
        ConstantGroup DomainConstantBuffersA[CONSTANT_GROUP_LEVEL_COUNT];   // 2ed8
    };

    ConstantGroup& Context::GetConstantBuffer(DomainShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = DAT_146a8cf30;
        ConstantGroup& group = DomainConstantBuffersA[aeLevel];
        unsigned int uiSize = (unsigned int)(uintptr_t)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiSize) {
            switch (aeLevel) {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = DomainShaderConstantBufferTechnique[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = DomainShaderConstantBufferMaterial[uiSize];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = DomainShaderConstantBufferGeometry[uiSize];
                break;
            }
        } else {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace f4m_141d09b00

// @f4 0x141d09b90
namespace f4m_141d09b90 {
struct ID3D11Buffer;

// Per-thread CPU work buffer the constant groups point at when no GPU buffer is used.
extern __declspec(thread) float DAT_146a8d130[];

namespace BSGraphics
{
    enum ConstantGroupLevel
    {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
        CONSTANT_GROUP_LEVEL_MATERIAL = 1,
        CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    };

    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;          // 0x00
        float* pData;                   // 0x08
        bool DataIsCpuWorkBuffer;       // 0x10
    };

    class HullShader
    {
    public:
        unsigned int uiID;              // 0x00
        void* pShader;                  // 0x08 ID3D11HullShader*
        unsigned int uiByteCodeSize;    // 0x10
        ConstantGroup ConstantBuffers[3];   // 0x18
        unsigned __int64 uiShaderDesc;  // 0x60
        unsigned char ConstantTable[32];    // 0x68
    };

    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel);

        char pad0000[4800];
        ID3D11Buffer* HullShaderConstantBufferTechnique[20];   // 4800
        ID3D11Buffer* HullShaderConstantBufferMaterial[10];    // 4960
        ID3D11Buffer* HullShaderConstantBufferGeometry[20];    // 5040
        char pad1450[12064 - 5200];
        ConstantGroup HullConstantBuffersA[3];                 // 12064
    };

    // src: PC_PDB_2019 0x141d09b90
    ConstantGroup& Context::GetConstantBuffer(HullShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* pWorkBuffer = DAT_146a8d130;
        ConstantGroup& group = HullConstantBuffersA[aeLevel];
        unsigned int uiIndex = (unsigned int)(unsigned __int64)apShader->ConstantBuffers[aeLevel].pBuffer;
        if (uiIndex != 0)
        {
            switch (aeLevel)
            {
            case CONSTANT_GROUP_LEVEL_TECHNIQUE:
                group.pBuffer = HullShaderConstantBufferTechnique[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_MATERIAL:
                group.pBuffer = HullShaderConstantBufferMaterial[uiIndex];
                break;
            case CONSTANT_GROUP_LEVEL_GEOMETRY:
                group.pBuffer = HullShaderConstantBufferGeometry[uiIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = pWorkBuffer;
        }
        return group;
    }
}
}   // namespace f4m_141d09b90

// @f4 0x141d09c20
namespace f4m_141d09c20 {
extern __declspec(thread) float DAT_146a8d330;

namespace BSGraphics
{
    enum ConstantGroupLevel { Technique, Material, Geometry };
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
    class ComputeShader
    {
    public:
        unsigned int uiID;
        void* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
    };
    class Context
    {
    public:
        ConstantGroup& GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel);
    };

    // src: PC_PDB_2019 0x141d09c20
    ConstantGroup& Context::GetConstantBuffer(ComputeShader* apShader, ConstantGroupLevel aeLevel)
    {
        float* workBuffer = &DAT_146a8d330;
        unsigned char* data = reinterpret_cast<unsigned char*>(this);
        ConstantGroup& group = reinterpret_cast<ConstantGroup*>(data + 0x2f68)[aeLevel];
        const unsigned int bufferIndex = *reinterpret_cast<const unsigned int*>(
            &apShader->ConstantBuffers[aeLevel].pBuffer);
        if (bufferIndex)
        {
            switch (aeLevel)
            {
            case Technique:
                group.pBuffer = reinterpret_cast<void**>(data + 0x18e0)[bufferIndex];
                break;
            case Material:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1980)[bufferIndex];
                break;
            case Geometry:
                group.pBuffer = reinterpret_cast<void**>(data + 0x1a20)[bufferIndex];
                break;
            }
        }
        else
        {
            group.pBuffer = 0;
            group.pData = workBuffer;
        }
        return group;
    }
}
}   // namespace f4m_141d09c20

// @f4 0x141d09cb0
namespace f4m_141d09cb0 {
uint64_t FUN_141d1d5f0(uint64_t);

extern uint64_t DAT_14609bf80;
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint64_t FUN_141d09cb0(uint64_t arg1)
{
    *reinterpret_cast<uint8_t*>(arg1) = 0;
    FUN_141d1d5f0(arg1 + 0x10);
    DAT_14609bf80 = arg1 + 0x10;
    const uint64_t value591 = DAT_146a8cb20;
    if (value591 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (value591 + 0x1b70);
    } else {
        const uint64_t value681 = DAT_1461ddc68;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (value681 + 0x1b70);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1da0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dc0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d68) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1da8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dc8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d70) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1db0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1db8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1dd8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1de0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1de8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1d58) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_141d09cb0

// src/f4staging/f4blk_141d40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d4a270
namespace f4m_141d4a270 {
uint64_t FUN_141d4f0c0(uint64_t);

uint64_t FUN_141d4a270(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99148);
    static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value1), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu))));
    return FUN_141d4f0c0(arg1 + 0x48300);
}
}   // namespace f4m_141d4a270

// @f4 0x141d4a2a0
namespace f4m_141d4a2a0 {
// src: PC_PDB_2019 0x141d4a2a0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* handle);

extern "C" volatile int DAT_14609bfa0;

namespace BSGraphics
{
    class Buffer;
    class Texture;
    struct ImmutableConstantBuffer;
    class StructuredBuffer;
    struct DeferredTextureCopyInfo;
}

namespace BSTLocklessQueue
{
    template <class T, unsigned N, unsigned M>
    struct PtrMultiProdCons
    {
        T* Next();
        void Add(T* item);
    };
}

struct DeferredRequestQueue;

struct BSD3DResourceCreator
{
    struct RefCounted
    {
        virtual void first() = 0;
        virtual void second() = 0;
        virtual void Release() = 0;
    };

    struct ViewPair
    {
        RefCounted* srv;
        unsigned char reserved0[8];
        RefCounted* uav;
    };

    struct EventFlag
    {
        void* handle;
    };

    struct BufferCreationRequest
    {
        unsigned char reserved[0x18];
    };

    struct Request
    {
        unsigned int type;
        unsigned char reserved0[4];
        EventFlag* eventFlag;
        Request* next;
        union
        {
            void* resource;
            ViewPair* views;
            BufferCreationRequest creation;
        } data;
    };

private:
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& request);
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer* __restrict pBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict pBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture* __restrict pTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* __restrict pCopy);
    static void ReleaseSRVRequested(BSGraphics::Buffer* __restrict pBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue);

public:
    char reserved0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestQueue;
    char reserved1[0x48300 - 0x38100 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestPool;
    char reserved2[0x99148 - 0x48300 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    void* requestAvailable;
    char reserved3[0x400];
};

struct DeferredRequestQueue
{
    BSD3DResourceCreator::Request* pdeferredRequestHead;
    BSD3DResourceCreator::Request** ppdeferredRequestTail;
};

static_assert(offsetof(BSD3DResourceCreator, requestQueue) == 0x38100, "request queue offset");
static_assert(offsetof(BSD3DResourceCreator, requestPool) == 0x48300, "request pool offset");
static_assert(offsetof(BSD3DResourceCreator, requestAvailable) == 0x99148, "semaphore offset");
static_assert(offsetof(BSD3DResourceCreator::Request, eventFlag) == 8, "event flag offset");
static_assert(offsetof(BSD3DResourceCreator::Request, next) == 0x10, "next offset");
static_assert(offsetof(BSD3DResourceCreator::Request, data) == 0x18, "data offset");

void BSD3DResourceCreator::ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue)
{
    while (Request* request = requestQueue.Next())
    {
        switch (request->type)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            *apDeferredRequestQueue.ppdeferredRequestTail = request;
            apDeferredRequestQueue.ppdeferredRequestTail = &request->next;
            request->next = 0;
            continue;
        case 1:
            CreateImmutableConstantBufferRequested(request->data.creation);
            break;
        case 9:
            ReleaseBufferRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 10:
            ReleaseImmutableConstantBufferRequested(static_cast<BSGraphics::ImmutableConstantBuffer*>(request->data.resource));
            break;
        case 11:
            ReleaseStructuredBufferRequested(static_cast<BSGraphics::StructuredBuffer*>(request->data.resource));
            break;
        case 12:
            ReleaseTextureRequested(static_cast<BSGraphics::Texture*>(request->data.resource));
            break;
        case 13:
            ReleaseDeferredTextureCopy(static_cast<BSGraphics::DeferredTextureCopyInfo*>(request->data.resource));
            break;
        case 14:
            ReleaseSRVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 15:
            ReleaseUAVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 16:
        {
            ViewPair* views = request->data.views;
            while (DAT_14609bfa0)
                Sleep(1);
            views->srv->Release();
            views->srv = 0;
            break;
        }
        case 17:
        {
            ViewPair* views = request->data.views;
            while (DAT_14609bfa0)
                Sleep(1);
            views->uav->Release();
            views->uav = 0;
            break;
        }
        default:
            break;
        }

        if (request->eventFlag)
            SetEvent(request->eventFlag->handle);
        requestPool.Add(request);
        ReleaseSemaphore(requestAvailable, 1, 0);
    }
}
}   // namespace f4m_141d4a2a0

// @f4 0x141d4a4c0
namespace f4m_141d4a4c0 {
uint64_t FUN_141d4d780(uint64_t);

uint32_t FUN_141d4a4c0(uint64_t arg1)
{
    FUN_141d4d780((arg1 + 0x38100));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99150);
    return static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value2)));
}
}   // namespace f4m_141d4a4c0

// @f4 0x141d4a4f0
namespace f4m_141d4a4f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141d4a4f0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

struct _GUID;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

// src: PDB 1.10.155 (enumeration D3D11_USAGE)
enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

// src: PDB 1.10.155 (enumeration D3D11_BIND_FLAG: the enumerators the code passes)
enum D3D11_BIND_FLAG
{
    D3D11_BIND_VERTEX_BUFFER = 1,
    D3D11_BIND_INDEX_BUFFER = 2,
    D3D11_BIND_SHADER_RESOURCE = 8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

// src: PDB 1.10.155 (enumerations D3D11_CPU_ACCESS_FLAG and D3D11_RESOURCE_MISC_FLAG: the enumerators the
// code passes)
enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000
};
enum D3D11_RESOURCE_MISC_FLAG
{
    D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20
};

// src: PDB 1.10.155 (struct D3D11_SUBRESOURCE_DATA, the size, 0x10)
struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;
    unsigned int SysMemPitch;
    unsigned int SysMemSlicePitch;
};

// src: PDB 1.10.155 (struct D3D11_BUFFER_DESC, the size, 0x18)
struct D3D11_BUFFER_DESC
{
    unsigned int ByteWidth;
    D3D11_USAGE Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
    unsigned int StructureByteStride;
};

// src: PDB 1.10.155 (struct ID3D11Device: virtual slots 0 to 3, the size, 0x8)
struct ID3D11Device
{
    virtual long QueryInterface(const _GUID& arGuid, void** apObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* apDesc, const D3D11_SUBRESOURCE_DATA* apInitialData,
                              ID3D11Buffer** appBufferCreated);
};

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// Decrement and its parameter names; the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    unsigned int Decrement();

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, Sleep and its member at its offset, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word (flag-only header)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (base, the size, 0x50; virtual slots 0 and 1)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

namespace BSGraphics
{
    struct ImmutableConstantBuffer;

    // src: PDB 1.10.155 (members, the size, 0x50)
    class Buffer
    {
    public:
        Buffer();

        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire;
        BSTAtomicValue<unsigned int> UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
        unsigned char unknown04f;
    };

    // src: PDB 1.10.155 (base class BSGraphics::Buffer; the copies are for DecRef's call site)
    class VertexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class IndexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class ByteBuffer : public Buffer
    {
    };

    // src: PDB 1.10.155 (members used, DecRef with its parameters, the size, 0x25d0)
    class Renderer
    {
    public:
        void DecRef(VertexBuffer* apVB);
        void DecRef(IndexBuffer* apIB);
        void DecRef(ByteBuffer* apBuffer);

        unsigned char unknown000[0x25d0];
    };
}

extern volatile unsigned int DAT_14609bfa0;  // BSGraphics::PresentBarrier (src: PDB 1.10.155)

// src: PDB 1.10.155 (the anonymous-namespace class DeviceProxy, operator-> and member pDevice, size 0x8; the
// global is read through its placeholder because the shared map does not name it)
namespace
{
    // src: PDB 1.10.155 (class DeviceProxy)
    class DeviceProxy
    {
    public:
        ID3D11Device* operator->() const
        {
            while (DAT_14609bfa0 != 0)
            {
                Sleep(1);
            }
            return pDevice;
        }

        ID3D11Device* pDevice;
    };
}
extern DeviceProxy DAT_146542b90;  // pDeviceProxy (src: PDB 1.10.155)
extern BSGraphics::Renderer DAT_1461e0900;    // BSGraphics::gRenderer (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, the nested BufferAllocator with AllocateFor and its parameter, the nested
// BufferCreationRequest and the enumeration ResourceType, virtual slots 0 and 1, the members used at
// their offsets, the size, 0x99180; untouched ranges are gaps named by their offset)
class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
        VertexBuffer = 0,
        IndexBuffer = 1,
        ByteBuffer = 2,
        ImmutableConstantBuffer = 3,
        DynamicVertexBuffer = 4
    };

    struct BufferCreationRequest
    {
        // src: PDB 1.10.155 (the overlay of pBufferToProcess and pImmutableConstantBufferToProcess, size 8: the member this function uses and a gap at the overlay's size)
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            unsigned char unknown000[0x8];
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
        unsigned char unknown011[0x7];
    };

    class BufferAllocator
    {
    public:
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);

        unsigned char unknown000[0x9c8];
    };

    BSD3DResourceCreator();

    virtual ~BSD3DResourceCreator();

    void CreateBufferRequested(BufferCreationRequest& arRequestData);

    unsigned char unknown050[0x990d0];
    BufferAllocator* pBufferAllocator;     // 99120
    BSEventFlag* pEventFlagsA;             // 99128
    BSGraphics::Buffer* pIssueCopyHead;    // 99130
    BSGraphics::Buffer** ppIssueCopyTail;  // 99138
    unsigned char unknown99140[0x20];
    BSNonReentrantSpinLock IssueCopyLock;  // 99160
    unsigned char unknown99164[0x1c];
};

// src: PC_PDB_2019 0x141d4a4f0
void BSD3DResourceCreator::CreateBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::Buffer* pBuffer = arRequestData.pBufferToProcess;  // Q14: the buffer pointer, kept for the bytes (the PDB lists no such local; reading the member at each use the target DIFFERS, 475 B against 479)

    if (pBuffer->uiRefCount > 1)
    {
        if (arRequestData.TypeToCreate == DynamicVertexBuffer || arRequestData.bBypassHeap ||
            !pBufferAllocator->AllocateFor(pBuffer))
        {
            D3D11_BUFFER_DESC bufferdesc = {};
            bufferdesc.ByteWidth = pBuffer->uiMaxDataSize;
            switch (arRequestData.TypeToCreate)
            {
            case VertexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case IndexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case ByteBuffer:
                bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case DynamicVertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DYNAMIC;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
                bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                break;
            }

            DAT_146542b90->CreateBuffer(&bufferdesc, 0, &pBuffer->pBuffer);
        }

        if (pBuffer->pData)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&pBuffer->uiRefCount));
            {
                BSAutoLock<BSNonReentrantSpinLock> autoLock(IssueCopyLock);
                *ppIssueCopyTail = pBuffer;
                ppIssueCopyTail = &pBuffer->pNext;
                pBuffer->pNext = 0;
            }
        }
    }

    pBuffer->PendingRequests.Decrement();
    switch (arRequestData.TypeToCreate)
    {
    case VertexBuffer:
    case DynamicVertexBuffer:
        return DAT_1461e0900.DecRef(static_cast<BSGraphics::VertexBuffer*>(pBuffer));
    case IndexBuffer:
        return DAT_1461e0900.DecRef(static_cast<BSGraphics::IndexBuffer*>(pBuffer));
    case ByteBuffer:
        return DAT_1461e0900.DecRef(static_cast<BSGraphics::ByteBuffer*>(pBuffer));
    }
}
}   // namespace f4m_141d4a4f0

// @f4 0x141d4a6e0
namespace f4m_141d4a6e0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence
extern ID3D11Device* DAT_146542b90;   // pDeviceProxy (anonymous namespace)
extern volatile int DAT_14609bfa0;             // meaning unknown: device calls wait while it is set


class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSThread
{
public:
    virtual ~BSThread();

protected:
    virtual unsigned int ThreadProc() = 0;

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};

class BSSemaphore
{
public:
    HANDLE hSemaphore;   // name is a guess
};

class BSEventFlag
{
public:
    HANDLE hEvent;
};

template <class T> struct BSTAtomicValue;

template <> struct BSTAtomicValue<unsigned int>
{
    BSTAtomicValue() : value(0) {}

    unsigned int value;   // name is a guess
};

template <> struct BSTAtomicValue<unsigned __int64>
{
    BSTAtomicValue() : value(0) {}

    unsigned __int64 value;   // name is a guess
};

class BSNonReentrantSpinLock
{
public:
    unsigned int uiLockCount;   // name is a guess
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    struct DeferredTextureCopyInfo;
    struct ResourceCacheAllocator;

    class StructuredBuffer;

    struct ImmutableConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        void* pSrcData;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int RefCount;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class Allocator, class Lock> class TLockingUserPool
    {
    public:
        void Deallocate(void* pMemory);
    };
}

namespace BSGraphics
{
    template <class T> class ResourceCache
    {
    public:
        // Storage for the pool object that Init builds in place.
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        void* pPool;            // name is a guess: the pool built in the storage above
    };
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUnknownA;   // meaning unknown: queue of filled entries
        Ptr kUnknownB;   // meaning unknown: queue of free entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };

    template <class T, unsigned int N> class PtrSingleProdCons
    {
    public:
        T* apTable[N];
        __declspec(align(128)) volatile unsigned int uiHead;   // name is a guess
        __declspec(align(128)) volatile unsigned int uiTail;   // name is a guess
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
    };

    struct BufferCreationRequest
    {
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            BSGraphics::ImmutableConstantBuffer* pImmutableConstantBufferToProcess;
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
    };

    struct StructuredBufferCreationRequest
    {
        BSGraphics::StructuredBuffer* pBufferToProcess;
        void* pSrcData;
        unsigned int ElementSize;
        unsigned int ElementCount;
        bool CreateUAV;
        bool CPUReadback;
        bool Dynamic;
    };

    struct Request
    {
        unsigned int uiRequestKind;             // name is a guess: 1 constant buffer, 2 structured buffer
        BSEventFlag* pEventToSignal;            // name is a guess
        uint64_t uiUnknown10;                   // meaning unknown
        union
        {
            BufferCreationRequest kBufferRequest;                       // name is a guess
            StructuredBufferCreationRequest kStructuredBufferRequest;   // name is a guess
        };
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator;


private:
    virtual unsigned int ThreadProc();
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData);

public:
    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;
    BSTLocklessQueue::ObjMultiProdCons<Request, 4096, 1> ResourceRequestQueue;
    BSTLocklessQueue::ObjMultiProdCons<ResourceToEscalatePriority, 32, 1> EscalatedResourceQueue;
    BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768> DeferredTextureCopyQueue;
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;
    BufferAllocator* pBufferAllocator;
    BSEventFlag* pEventFlagsA;
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    ID3D11Buffer* pCopyBuffer;
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    BSTAtomicValue<unsigned __int64> CurrentEventFlagIndex;
    BSNonReentrantSpinLock IssueCopyLock;
    unsigned int CopyBufferPos;
    volatile bool bRunThread;
    volatile bool bActive;
};

// src: PC_PDB_2019 0x141d4a6e0
void BSD3DResourceCreator::CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::ImmutableConstantBuffer* pBuffer = arRequestData.pImmutableConstantBufferToProcess;
    if (pBuffer->RefCount > 1)
    {
        D3D11_BUFFER_DESC desc;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        desc.ByteWidth = arRequestData.DataSize;

        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = pBuffer->pSrcData;
        srd.SysMemPitch = arRequestData.DataSize;

        while (DAT_14609bfa0)
            Sleep(1);
        DAT_146542b90->CreateBuffer(&desc, &srd, &pBuffer->pBuffer);
    }

    MemoryManager::GetSingleton().Deallocate(pBuffer->pSrcData, false);
    _InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->PendingRequests.value));
    if (_InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->RefCount)) == 0)
    {
        pBuffer->pSrcData = NULL;
        ID3D11Buffer* pD3DBuffer = pBuffer->pBuffer;
        if (pD3DBuffer)
        {
            while (DAT_14609bfa0)
                Sleep(1);
            pD3DBuffer->Release();
            pBuffer->pBuffer = NULL;
        }
        typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(BSGraphics::ImmutableConstantBuffer), BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
        static_cast<Pool*>(ImmutableConstantBufferCache.pPool)->Deallocate(pBuffer);
    }
    else
    {
        pBuffer->pSrcData = NULL;
    }
}

static_assert(offsetof(BSD3DResourceCreator, ImmutableConstantBufferCache) == 626760, "ImmutableConstantBufferCache offset");
static_assert(sizeof(BSGraphics::ImmutableConstantBuffer) == 32, "ImmutableConstantBuffer size");
}   // namespace f4m_141d4a6e0

// @f4 0x141d4a800
namespace f4m_141d4a800 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

enum D3D11_USAGE {
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

enum D3D11_BIND_FLAG {
    D3D11_BIND_SHADER_RESOURCE = 0x8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

enum D3D11_CPU_ACCESS_FLAG {
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_CPU_ACCESS_READ = 0x20000
};

enum D3D11_RESOURCE_MISC_FLAG {
    D3D11_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40
};

struct D3D11_BUFFER_DESC {
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

struct ID3D11Device {
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Buffer** ppBuffer) = 0;
    virtual void CreateTexture1D() = 0;
    virtual void CreateTexture2D() = 0;
    virtual void CreateTexture3D() = 0;
    virtual long CreateShaderResourceView(ID3D11Buffer* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppSRView) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Buffer* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC* pDesc, ID3D11UnorderedAccessView** ppUAView) = 0;
};

struct ComputeBuffer {
    ID3D11Buffer* d3dBuffer;
    ID3D11ShaderResourceView* srv;
    ID3D11UnorderedAccessView* uav;
    ID3D11Buffer* stagingBuffer;
    uint8_t pad20[0x10];
    long pendingCount;
    uint32_t pad34;
    uint32_t refCount;
};

struct CreateComputeBufferData {
    ComputeBuffer* buffer;
    void* initialData;
    uint32_t elementSize;
    uint32_t elementCount;
    bool createUAV;
    bool createStaging;
    bool isDynamic;
};

extern volatile uint32_t DAT_14609bfa0;
extern ID3D11Device* DAT_146542b90;
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_1461e0900;

extern void FUN_141b0f450(MemoryManager* mgr, uint32_t* state);
extern void FUN_141d0e940(void* mgr, ComputeBuffer* buffer);

static ID3D11Device* GetD3DDevice() {
    while (DAT_14609bfa0 != 0) {
        Sleep(1);
    }
    return DAT_146542b90;
}

static MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

namespace BSGraphics {

// Creates a D3D11 structured buffer, optional UAV, SRV, and optional staging buffer, then frees initial data and
// releases the creation reference.  // src: reasoned name
void CreateStructuredBuffer(void*, CreateComputeBufferData* request) {
    ComputeBuffer* buffer = request->buffer;
    if (buffer->refCount > 1) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = request->elementCount * request->elementSize;
        desc.Usage = request->isDynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        desc.BindFlags = (request->createUAV ? D3D11_BIND_UNORDERED_ACCESS : 0u) | D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = request->isDynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
        desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        desc.StructureByteStride = request->elementSize;

        D3D11_SUBRESOURCE_DATA initData;
        initData.pSysMem = request->initialData;

        GetD3DDevice()->CreateBuffer(&desc, request->initialData ? &initData : 0, &buffer->d3dBuffer);

        if (request->createUAV) {
            GetD3DDevice()->CreateUnorderedAccessView(buffer->d3dBuffer, 0, &buffer->uav);
        }

        GetD3DDevice()->CreateShaderResourceView(buffer->d3dBuffer, 0, &buffer->srv);

        if (request->createStaging) {
            D3D11_BUFFER_DESC stagingDesc;
            stagingDesc.ByteWidth = request->elementCount * request->elementSize;
            stagingDesc.Usage = D3D11_USAGE_STAGING;
            stagingDesc.BindFlags = 0u;
            stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
            stagingDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
            stagingDesc.StructureByteStride = request->elementSize;
            GetD3DDevice()->CreateBuffer(&stagingDesc, 0, &buffer->stagingBuffer);
        }
    }

    void* initialData = request->initialData;
    GetMemoryManager()->Deallocate(initialData, false);
    _InterlockedDecrement(&buffer->pendingCount);
    FUN_141d0e940(&DAT_1461e0900, buffer);
}

}
}   // namespace f4m_141d4a800

// @f4 0x141d4aa10
namespace f4m_141d4aa10 {
extern "C" void* DAT_142c175b8;
extern "C" volatile int DAT_14609bfa0;
extern "C" void* DAT_146542b90;
extern "C" char DAT_1461e0900;
extern "C" void FUN_141d36fd0(void* ptr);
extern "C" void FUN_141d0f4b0(void* a, void* b);

struct Cls_141d4aa10 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    volatile long refCount30;
    uint32_t unk34;
};

struct Cls_141d4aa10_b {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_141d4aa10(Cls_141d4aa10_b* self, Cls_141d4aa10_b* arg)
{
    Cls_141d4aa10* rdi = static_cast<Cls_141d4aa10*>(arg->unk00);
    if (rdi->unk34 > 1) {
        int eax = DAT_14609bfa0;
        if (eax != 0) {
            do {
                reinterpret_cast<void(__stdcall*)(unsigned long)>(DAT_142c175b8)(1);
                eax = DAT_14609bfa0;
            } while (eax != 0);
        }
        void** vtbl = *reinterpret_cast<void***>(DAT_146542b90);
        reinterpret_cast<void(*)(void*, void*, void*, void*)>(vtbl[5])(DAT_146542b90, arg->unk10, arg->unk08, &rdi->unk08);
        FUN_141d36fd0(rdi->unk08);
    }
    _InterlockedDecrement(&rdi->refCount30);
    FUN_141d0f4b0(&DAT_1461e0900, rdi);
}
}   // namespace f4m_141d4aa10

// @f4 0x141d4aaa0
namespace f4m_141d4aaa0 {
// src: PC_PDB_2019 0x141d4aaa0 BSD3DResourceCreator::CreateDeferredTextureCopyRequested
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
struct DXGI_SAMPLE_DESC { unsigned int Count; unsigned int Quality; };
struct D3D11_TEXTURE2D_DESC {
  unsigned int Width, Height, MipLevels, ArraySize, Format;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned int Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV { unsigned int MostDetailedMip; unsigned int MipLevels; };
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  unsigned int Format;
  unsigned int ViewDimension;
  union { D3D11_TEX2D_SRV Texture2D; unsigned int pad[4]; };
};
struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Texture2D;
struct ID3D11ShaderResourceView;
struct ID3D11Device {
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3(); virtual void VSlot4();
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pData, ID3D11Texture2D** ppTex);
  virtual void VSlot6();
  virtual long CreateShaderResourceView(ID3D11Texture2D* pRes, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppView);
};
extern ID3D11Device* DAT_146542b90;  // src: reasoned (D3D device)
extern volatile int DAT_14609bfa0;   // src: reasoned (device lock flag)
namespace BSGraphics {
struct Texture {
  char pad0[0x28];
  unsigned short uiHeight;
  unsigned short uiWidth;
  unsigned char ucMipCount;
  unsigned char ucFormat;
  char pad2e[2];
  volatile long iRefCount;
  unsigned int uiState;
};
struct DeferredTextureCopyInfo {
  Texture* pOriginalTexture;
  ID3D11Texture2D* pNewTexture2D;
  ID3D11ShaderResourceView* pNewSRView;
  D3D11_SUBRESOURCE_DATA* pSubResourceData;
  unsigned int DegradeLevel;
};
}
void FUN_141d36fd0(ID3D11Texture2D* t);
void FUN_141d4d910(void* queue, BSGraphics::DeferredTextureCopyInfo* p);
class BSD3DResourceCreator {
public:
  void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo);
  void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* p);
  char pad0[0x58f00];
  char DeferredTextureCopyQueue[0x100];
};
void FUN_141d4b2b0(BSD3DResourceCreator* self, BSGraphics::DeferredTextureCopyInfo* p);

static inline void WaitForDevice() { while (DAT_14609bfa0) Sleep(1); }

void BSD3DResourceCreator::CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo)
{
  if (apDeferredTextureCopyInfo->pOriginalTexture->uiState > 1) {
    BSGraphics::Texture* pTex = apDeferredTextureCopyInfo->pOriginalTexture;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = pTex->uiWidth >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.Height = pTex->uiHeight >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.MipLevels = pTex->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    desc.ArraySize = 1;
    desc.Format = pTex->ucFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    WaitForDevice();
    DAT_146542b90->CreateTexture2D(&desc, apDeferredTextureCopyInfo->pSubResourceData, &apDeferredTextureCopyInfo->pNewTexture2D);
    apDeferredTextureCopyInfo->pSubResourceData = 0;
    FUN_141d36fd0(apDeferredTextureCopyInfo->pNewTexture2D);
    D3D11_SHADER_RESOURCE_VIEW_DESC srv;
    memset(&srv, 0, sizeof(srv));
    srv.Format = apDeferredTextureCopyInfo->pOriginalTexture->ucFormat;
    srv.ViewDimension = 4;
    srv.Texture2D.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    WaitForDevice();
    DAT_146542b90->CreateShaderResourceView(apDeferredTextureCopyInfo->pNewTexture2D, &srv, &apDeferredTextureCopyInfo->pNewSRView);
    FUN_141d4d910(DeferredTextureCopyQueue, apDeferredTextureCopyInfo);
    _InterlockedDecrement(&apDeferredTextureCopyInfo->pOriginalTexture->iRefCount);
  } else {
    FUN_141d4b2b0(this, apDeferredTextureCopyInfo);
  }
}
}   // namespace f4m_141d4aaa0

// @f4 0x141d4ac20
namespace f4m_141d4ac20 {
// The argument object is a reference-counted task descriptor.
struct ArgDesc {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    void* completion;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count30;
    uint32_t unk34;
    uint32_t unk38;
    volatile long refs3c;
    uint32_t unk40;
    volatile long refs44;
    uint32_t count48;
};

// The 24-byte submission record handed to the sink.
struct SubmitRecord {
    uint32_t type;
    uint32_t subType;
    uint32_t countA;
    uint32_t countB;
    uint32_t flags;
    uint32_t reserved;
};

// A sink with a virtual submission entry point at vtable slot 7.  src: RTTI
struct TaskSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void submit(void* source, SubmitRecord* record, void* completion) = 0;
};

extern "C" volatile uint32_t DAT_14609bfa0;
extern "C" TaskSink* DAT_146542b90;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

void FUN_141d4ac20(void* unused, ArgDesc* arg)
{
    (void)unused;
    _InterlockedIncrement(&arg->refs3c);
    if (!arg->completion) {
        SubmitRecord record = {};
        record.subType = 0xb;
        record.type = 0x27;
        record.countA = arg->count48 >> 2;
        record.countB = arg->count30 >> 2;
        record.flags = 1;

        while (DAT_14609bfa0)
            Sleep(1);

        DAT_146542b90->submit(arg->ptr00, &record, &arg->completion);
    }
    _InterlockedDecrement(&arg->refs44);
}
}   // namespace f4m_141d4ac20

// @f4 0x141d4ace0
namespace f4m_141d4ace0 {
// src: PC_PDB_2019 0x141d4ace0

// Cross-thread spin flag (reloaded each iteration).
extern volatile int DAT_14609bfa0;
extern void** DAT_146542b90;

namespace BSGraphics {

class Buffer {
public:
    void* pBuffer;             // +0x00  ID3D11Buffer*
    void* pData;               // +0x08
    void* pNext;               // +0x10
    void* pShaderResource;     // +0x18
    void* pUnorderedAccess;    // +0x20
    void* pRequestEventToWait; // +0x28
    unsigned int uiMaxDataSize;    // +0x30
    unsigned int uiDataSize;       // +0x34
    unsigned int uiRefCount;       // +0x38
    volatile long SRAcquire;       // +0x3c
    volatile long UAVAcquire;      // +0x40
    volatile long PendingRequests; // +0x44
    unsigned int DataOffset;       // +0x48
};

}

struct D3D11_BUFFER_UAV_DESC_LOCAL {
    unsigned int FirstElement;
    unsigned int NumElements;
    unsigned int Flags;
};

struct D3D11_UAV_DESC_LOCAL {
    unsigned int Format;
    unsigned int ViewDimension;
    D3D11_BUFFER_UAV_DESC_LOCAL Buffer;
};

class BSD3DResourceCreator {
private:
    void CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer);
};

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer) {
    InterlockedIncrement(&apBuffer->UAVAcquire);
    if (!apBuffer->pUnorderedAccess) {
        D3D11_UAV_DESC_LOCAL desc = {};
        desc.ViewDimension = 1;
        desc.Format = 0x27;
        desc.Buffer.Flags = 1;
        desc.Buffer.FirstElement = apBuffer->DataOffset >> 2;
        desc.Buffer.NumElements = apBuffer->uiMaxDataSize >> 2;

        int flag = DAT_14609bfa0;
        while (flag) {
            Sleep(1);
            flag = DAT_14609bfa0;
        }

        void** proxy = DAT_146542b90;
        void** vtbl = (void**)proxy[0];
        ((void (*)(void*, void*, void*, void*))vtbl[8])(
            proxy, apBuffer->pBuffer, &desc, &apBuffer->pUnorderedAccess);
    }
    InterlockedDecrement(&apBuffer->PendingRequests);
}
}   // namespace f4m_141d4ace0

// @f4 0x141d4ada0
namespace f4m_141d4ada0 {
namespace BSGraphics
{
class Texture;
class Renderer
{
public:
    void DecRef(Texture* texture);
};
}

struct Request_141d4ada0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    long refCount;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
};

struct SRVDesc_141d4ada0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Dispatcher_141d4ada0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void process(void* arg, SRVDesc_141d4ada0* desc, Request_141d4ada0* request);
};

extern volatile int DAT_14609bfa0;
extern Dispatcher_141d4ada0* DAT_146542b90;
extern uint8_t DAT_1461e0900;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

void FUN_141d0f4b0(void* context, BSGraphics::Texture* texture);

class BSD3DResourceCreator
{
public:
    // src: PC_PDB_2019 0x141d4ada0
    void CreateSRVRequested(BSGraphics::Texture* apTexture);
};

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Texture* apTexture)
{
    Request_141d4ada0* request = (Request_141d4ada0*)apTexture;
    if (request->unk00 == 0 && request->unk34 > 1)
    {
        SRVDesc_141d4ada0 SRVDesc = {};
        SRVDesc.unk00 = request->unk2d;
        SRVDesc.unk04 = (request->unk2e & 1) ? 9 : 4;
        SRVDesc.unk0c = (uint32_t)((int)request->unk2c - (int)request->unk3d);

        int spin = DAT_14609bfa0;
        while (spin != 0)
        {
            Sleep(1);
            spin = DAT_14609bfa0;
        }

        DAT_146542b90->process(request->unk08, &SRVDesc, request);
    }
    _InterlockedDecrement(&request->refCount);
    FUN_141d0f4b0(&DAT_1461e0900, apTexture);
}
}   // namespace f4m_141d4ada0

// @f4 0x141d4ae50
namespace f4m_141d4ae50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x18];
    int m30;
    uint32_t m34;
};

struct Object2
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf3();
    virtual void vf1();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, unsigned int, void*);
};

extern Object2* DAT_146542b90;
extern volatile int DAT_14609bfa0;
extern unsigned char DAT_1461e0900[];
void FUN_141d0f4b0(void*, Object*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void FUN_141d4ae50(void* apArg1, Object* apArg2)
{
    if (apArg2->m10 == 0 && apArg2->m34 > 1)
    {
        int spin = DAT_14609bfa0;
        while (spin != 0)
        {
            Sleep(1);
            spin = DAT_14609bfa0;
        }
        DAT_146542b90->vf8(apArg2->m8, 0, &apArg2->m10);
    }
    _InterlockedDecrement((long*)&apArg2->m30);
    FUN_141d0f4b0(DAT_1461e0900, apArg2);
}
}   // namespace f4m_141d4ae50

// @f4 0x141d4aed0
namespace f4m_141d4aed0 {
extern volatile int DAT_14609bfa0;   // nonzero while D3D objects must not be released

// Waits until releasing D3D objects is allowed, then releases and clears the pointer.
template <class T>
inline void SafeRelease(T*& object)
{
    if (object) {
        while (DAT_14609bfa0) {
            Sleep(1);
        }
        object->Release();
        object = nullptr;
    }
}

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

class BSEventFlag;

namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
    };

    struct ResourceCacheAllocator;
}

class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil {
    // src: PC_PDB_2019 (class name)
    template <unsigned int Size, class Allocator, class Lock>
    class TLockingUserPool {
    public:
        void Deallocate(void* block);
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        void DeallocateFor(BSGraphics::Buffer* __restrict buffer);
    };

private:
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer);

    uint8_t unk00000[0x99040];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99120 - 0x99048];
    BufferAllocator* pBufferAllocator;
};

// src: PC_PDB_2019 0x141d4aed0
void BSD3DResourceCreator::ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer)
{
    SafeRelease(apBuffer->pShaderResource);
    SafeRelease(apBuffer->pUnorderedAccess);
    if (void* data = apBuffer->pData) {
        MemoryManager::GetSingleton().Deallocate(data, false);
        apBuffer->pData = nullptr;
    }
    if (apBuffer->HeapAllocated) {
        pBufferAllocator->DeallocateFor(apBuffer);
    } else {
        SafeRelease(apBuffer->pBuffer);
    }
    pBufferPool->Deallocate(apBuffer);
}
}   // namespace f4m_141d4aed0

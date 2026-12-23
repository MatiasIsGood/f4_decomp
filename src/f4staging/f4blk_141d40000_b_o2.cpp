// src/f4staging/f4blk_141d40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4b010
namespace f4m_141d4b010 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t DAT_14609bfa0; // non-zero while the resource is busy

struct Resource_141d4b010
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Queue_141d4b010;

void FUN_141d1ef60(Queue_141d4b010* queue, Resource_141d4b010** resource); // queues the slot

struct Owner_141d4b010
{
    void FUN_141d4b010(Resource_141d4b010** resource);

    uint8_t          unk00000[0x99088];
    Queue_141d4b010* queue; // 0x99088
};

// Releases the resource once it is no longer busy, then hands the empty slot to the queue.
void Owner_141d4b010::FUN_141d4b010(Resource_141d4b010** resource)
{
    if (*resource)
    {
        while (DAT_14609bfa0)
        {
            Sleep(1);
        }
        (*resource)->Release();
        *resource = NULL;
    }
    FUN_141d1ef60(queue, resource);
}
}   // namespace f4m_141d4b010

// @f4 0x141d4b080
namespace f4m_141d4b080 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t DAT_14609bfa0;

struct IUnknown
{
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};
struct ID3D11Query : IUnknown {};
struct BSEventFlag;

class BSNonReentrantSpinLock
{
    volatile uint32_t lock;
};

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int BlockSize, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void Deallocate(void* ptr);
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;

    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;                       // 0x00
        ID3D11ShaderResourceView* pShaderResource;   // 0x08
        ID3D11UnorderedAccessView* pUnorderedAccess; // 0x10
        ID3D11Buffer* pReadBackBuffer;               // 0x18
        ID3D11Query* pQuery;                         // 0x20
        BSEventFlag* pRequestEventToWait;            // 0x28
        uint32_t PendingRequests;                    // 0x30
        uint32_t uiElements;                         // 0x34
        uint32_t uiRefCount;                         // 0x38
    };

    template <class T>
    struct ResourceCache
    {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
        uint64_t field28;
        uint64_t field30;
        uint64_t field38;
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool; // 0x40
    };

    struct TextureCacheStorage
    {
        uint64_t slots[22];
    };
}

struct BSThreadBase
{
    uint64_t fields[10];
};

struct ResourceRequestItem
{
    uint64_t words[11];
};

struct ResourceRequestQueueStorage
{
    ResourceRequestItem items[4096];
    uint64_t metadata[128];
};

struct EscalatedResourceItem
{
    uint64_t words[10];
};

struct EscalatedResourceQueueStorage
{
    EscalatedResourceItem items[32];
};

struct DeferredTextureCopyQueueStorage
{
    void* items[32768];
    uint64_t metadata[32];
};

class BSD3DResourceCreator : public BSThreadBase
{
    BSGraphics::TextureCacheStorage TextureCache;                       // 0x00050
    ResourceRequestQueueStorage ResourceRequestQueue;                   // 0x00100
    EscalatedResourceQueueStorage EscalatedResourceQueue;               // 0x58500
    DeferredTextureCopyQueueStorage DeferredTextureCopyQueue;           // 0x58f00
    BSGraphics::ResourceCache<void> BufferCache;                        // 0x99000
    BSGraphics::ResourceCache<void> ImmutableConstantBufferCache;       // 0x99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache; // 0x99090

    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer);
};

// src: PC_PDB_2019 0x141d4b080
void BSD3DResourceCreator::ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer)
{
    if (apBuffer->pShaderResource)
    {
        while (DAT_14609bfa0 != 0)
        {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
    if (apBuffer->pUnorderedAccess)
    {
        while (DAT_14609bfa0 != 0)
        {
            Sleep(1);
        }
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = 0;
    }
    if (apBuffer->pReadBackBuffer)
    {
        while (DAT_14609bfa0 != 0)
        {
            Sleep(1);
        }
        apBuffer->pReadBackBuffer->Release();
        apBuffer->pReadBackBuffer = 0;
    }
    if (apBuffer->pBuffer)
    {
        while (DAT_14609bfa0 != 0)
        {
            Sleep(1);
        }
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = 0;
    }
    StructuredBufferCache.pPool->Deallocate(apBuffer);
}
}   // namespace f4m_141d4b080

// @f4 0x141d4b1a0
namespace f4m_141d4b1a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int DAT_14609bfa0;
extern char DAT_1461e0900[];

class BSNonReentrantSpinLock;

// Minimal stand-in for the D3D11 device-child vtable: Release is the third entry.
struct D3D11DeviceChild {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct ID3D11Texture2D : D3D11DeviceChild {};

namespace BSGraphics {

struct TextureStreamData;
struct ResourceCacheAllocator;

// Minimal stand-in for the texture header; only the leading field is used here.
struct TextureHeader {
    uint16_t usFormat;
};

class Texture {
public:
    D3D11DeviceChild* pSRView;       // +0x00
    ID3D11Texture2D* pTexture2D;     // +0x08
    D3D11DeviceChild* pUAView;       // +0x10
    TextureStreamData* pStreamData;  // +0x18
    uint8_t _pad0[0x08];             // +0x20
    TextureHeader Header;            // +0x28
};

void UnregisterD3DTexture(ID3D11Texture2D* pTexture);

class Renderer {
public:
    void DecRef(TextureStreamData* pStreamData);
};

} // namespace BSGraphics

namespace BSSmallBlockAllocatorUtil {

template <size_t Capacity, class Allocator, class Lock>
struct TLockingUserPool {
    void Deallocate(void* p);
};

} // namespace BSSmallBlockAllocatorUtil

class BSD3DResourceCreator {
    uint8_t _pad0[0x50];
    struct ResourceCacheTexture {
        uint8_t _pad1[0x40];
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool;
    } TextureCache;

    void ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture);
};

// src: PC_PDB_2019 0x141d4b1a0
void BSD3DResourceCreator::ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture)
{
    if (apTexture->Header.usFormat != 0 && apTexture->pTexture2D != nullptr)
        BSGraphics::UnregisterD3DTexture(apTexture->pTexture2D);

    if (apTexture->pSRView != nullptr) {
        while (DAT_14609bfa0 != 0)
            Sleep(1);
        apTexture->pSRView->Release();
        apTexture->pSRView = nullptr;
    }

    if (apTexture->pUAView != nullptr) {
        while (DAT_14609bfa0 != 0)
            Sleep(1);
        apTexture->pUAView->Release();
        apTexture->pUAView = nullptr;
    }

    if (apTexture->pTexture2D != nullptr) {
        while (DAT_14609bfa0 != 0)
            Sleep(1);
        apTexture->pTexture2D->Release();
        apTexture->pTexture2D = nullptr;
    }

    if (apTexture->pStreamData != nullptr)
        reinterpret_cast<BSGraphics::Renderer*>(&DAT_1461e0900)->DecRef(apTexture->pStreamData);

    TextureCache.pPool->Deallocate(apTexture);
}
}   // namespace f4m_141d4b1a0

// @f4 0x141d4b2b0
namespace f4m_141d4b2b0 {
extern "C" void FUN_141d370b0(void* self);
extern "C" void FUN_141d0f4b0(void* self, void* arg);
extern "C" void FUN_141d1f020(void* self, void* arg);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile uint32_t DAT_14609bfa0;
extern "C" uint8_t DAT_1461e0900;

struct Cls_141d4b2b0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Cls_141d4b2b0_owner {
    uint8_t unk00[0x99118];
    void* unk_99118;
};

extern "C" void FUN_141d4b2b0(Cls_141d4b2b0_owner* self, Cls_141d4b2b0* obj)
{
    if (obj->unk10 != nullptr) {
        while (DAT_14609bfa0 != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk10);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk10);
        obj->unk10 = nullptr;
    }
    if (obj->unk08 != nullptr) {
        FUN_141d370b0(obj->unk08);
        while (DAT_14609bfa0 != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk08);
        obj->unk08 = nullptr;
    }
    FUN_141d0f4b0(&DAT_1461e0900, obj->unk00);
    FUN_141d1f020(self->unk_99118, obj);
}
}   // namespace f4m_141d4b2b0

// @f4 0x141d4b370
namespace f4m_141d4b370 {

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
}

namespace BSTLocklessQueue
{
    template<class T, int Capacity, int Flags> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
        unsigned char queueStorage[0x10200];
    };
}

class BSD3DResourceCreator
{
    struct Request
    {
        unsigned int type;
        BSEventFlag* event;
        void* auxiliary;
        BSGraphics::Buffer* buffer;
    };
    unsigned char threadState[0x40];
    DWORD threadId;
    unsigned char resources[0x38100 - 0x44];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> queuedRequests, freeRequests;
    unsigned char caches[0x99140 - 0x58500];
    ID3D11Buffer* pCopyBuffer;
    HANDLE RequestAvailable, RequestAdded;
    unsigned __int64 CurrentEventFlagIndex;
    LONG IssueCopyLock;
    unsigned int CopyBufferPos;

    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict);
    void FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext);
};

// src: PC_PDB_2019 0x141d4b370
void BSD3DResourceCreator::FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext)
{
    if (!apHead)
        return;

    BSGraphics::Buffer* __restrict copy = apHead;
    D3D11_BOX box;
    box.top = 0;
    box.front = 0;
    box.bottom = 1;
    box.back = 1;

    while (copy) {
        unsigned int end = CopyBufferPos + apHead->uiDataSize;
        if (end >= 0x400000) {
            end = apHead->uiDataSize;
            CopyBufferPos = 0;
        }
        unsigned int start = CopyBufferPos;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        apContext->Map(pCopyBuffer, 0, start ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        do {
            memcpy_s(static_cast<char*>(mappedData.pData) + CopyBufferPos, apHead->uiDataSize, apHead->pData, apHead->uiDataSize);
            CopyBufferPos = end;
            apHead = apHead->pNext;
        } while (apHead && (end += apHead->uiDataSize) < 0x400000);
        apContext->Unmap(pCopyBuffer, 0);
        while (copy != apHead) {
            BSGraphics::Buffer* next = copy->pNext;

            box.left = start;
            start += copy->uiDataSize;
            copy->pNext = 0;
            box.right = start;
            apContext->CopySubresourceRegion(copy->pBuffer, 0, copy->DataOffset, 0, 0, pCopyBuffer, 0, &box);
            copy->PendingCopy = false;
            if (InterlockedDecrement(reinterpret_cast<LONG*>(&copy->uiRefCount)) == 0) {
                if (GetCurrentThreadId() != threadId) {
                    WaitForSingleObject(RequestAvailable, INFINITE);
                    Request* request = freeRequests.Next();
                    request->type = 9;
                    request->event = 0;
                    request->buffer = copy;
                    queuedRequests.Add(request);
                    SetEvent(RequestAdded);
                } else {
                    ReleaseBufferRequested(copy);
                }
            }
            copy = next;
        }
    }
}




}   // namespace f4m_141d4b370

// @f4 0x141d4b580
namespace f4m_141d4b580 {
struct D3DResource;
struct Context;
struct ContextMethods {
  void *beforeCopy[46];
  void (*copySubresourceRegion)(Context *, D3DResource *, unsigned, unsigned,
                                unsigned, unsigned, D3DResource *, unsigned,
                                const void *);
};
struct Context {
  ContextMethods *methods;
};
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tileMode;
};
struct Texture {
  void *view;
  D3DResource *resource;
  void *state[3];
  TextureHeader header;
  unsigned streamingState, references;
  unsigned char unknown[4], currentMipLevel, targetMipLevel, status, flags;
};
struct CopyJob {
  Texture *texture;
  D3DResource *resource;
  void *view;
  void *context;
  unsigned firstMip;
};
struct Request {
  unsigned kind, flags;
  void *owner, *state;
  CopyJob *job;
};
struct JobQueue;
struct Pool;
Request *FUN_141d4f0c0(Pool *);
void FUN_141d4d780(JobQueue *, Request *);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern unsigned DAT_143851a50;
struct Creator {
  char initialization[0x38100];
  char queue[0x10200];
  char requestPool[0x10c00];
  struct Ring {
    CopyJob *copies[32768];
    volatile unsigned readIndex;
    char readerState[124];
    volatile unsigned writeIndex;
    CopyJob *pop() {
      if (readIndex == writeIndex)
        return 0;
      CopyJob *job = copies[readIndex];
      readIndex = (readIndex + 1) & 32767;
      _mm_mfence();
      return job;
    }
  } copyQueue;
  char producerState[0x1c0];
  void *available, *signal;
};
// src: REASONED, copy queued mip ranges before replacing a streamed texture.
void FUN_141d4b580(Creator *creator, Context *context) {
  CopyJob *job = creator->copyQueue.pop();
  if (!job)
    return;
  unsigned done = 0;
  do {
    Texture *texture = job->texture;
    if (texture->references > 1) {
      unsigned first = texture->targetMipLevel;
      unsigned count = texture->header.mipCount - first;
      unsigned requested = job->firstMip;
      if (first > requested) {
        first -= requested;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i + first, 0, 0, 0, source, i, 0);
          } while (++i < count);
        }
      } else {
        unsigned offset = requested - first;
        count -= offset;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i, 0, 0, 0, source, i + offset, 0);
          } while (++i < count);
        }
      }

      D3DResource *previous = texture->resource;
      D3DResource *incoming = job->resource;
      texture->flags |= 0xfd;
      texture->resource = incoming;
      job->resource = previous;
      void *view = texture->view;
      texture->view = job->view;
      texture->targetMipLevel = static_cast<unsigned char>(job->firstMip);
      job->view = view;
    }
    WaitForSingleObject(creator->available, ~0ul);
    Request *request =
        FUN_141d4f0c0(reinterpret_cast<Pool *>(creator->requestPool));
    request->kind = 13;
    request->owner = 0;
    request->job = job;
    FUN_141d4d780(reinterpret_cast<JobQueue *>(creator->queue), request);
    SetEvent(creator->signal);
  } while (++done < DAT_143851a50 && (job = creator->copyQueue.pop()) != 0);
}
}   // namespace f4m_141d4b580

// @f4 0x141d4b7e0
namespace f4m_141d4b7e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);

struct StandInSRV { virtual void V0(); virtual void V1(); virtual uint32_t Release(); };   // vtable +0x10
struct StandInBuffer {
    char pad[0x18];
    StandInSRV* pShaderResource;
    char pad2[0x3c - 0x20];
    volatile long SRAcquire;
};

extern volatile int32_t DAT_14609bfa0;

// src: PC_PDB_2019 0x141d4b7e0
void FUN_141d4b7e0(StandInBuffer* apBuffer) {
    if (_InterlockedDecrement(&apBuffer->SRAcquire) == 0) {
        while (DAT_14609bfa0) {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
}
}   // namespace f4m_141d4b7e0

// @f4 0x141d4b840
namespace f4m_141d4b840 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern volatile int DAT_14609bfa0;   // set while another thread is still using the object

class Object_141d4b840
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

struct Holder_141d4b840
{
    char pad00[0x20];
    Object_141d4b840* object;   // 0x20
    char pad28[0x18];
    long refCount;              // 0x40

    void FUN_141d4b840();
};

void Holder_141d4b840::FUN_141d4b840()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        while (DAT_14609bfa0 != 0)
            Sleep(1);
        object->Release();
        object = 0;
    }
}
}   // namespace f4m_141d4b840

// @f4 0x141d4b8a0
namespace f4m_141d4b8a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
extern "C" volatile int DAT_14609bfa0;

struct Cls_141d4b8a0 {
    void* ptr;
};

extern "C" void FUN_141d4b8a0(Cls_141d4b8a0* self)
{
    int val = DAT_14609bfa0;
    if (val != 0) {
        do {
            Sleep(1);
            val = DAT_14609bfa0;
        } while (val != 0);
    }
    void* p = self->ptr;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    self->ptr = nullptr;
}
}   // namespace f4m_141d4b8a0

// @f4 0x141d4b8f0
namespace f4m_141d4b8f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int32_t DAT_14609bfa0; // busy flag

struct Job_141d4b8f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Object_141d4b8f0
{
    void FUN_141d4b8f0();

    uint8_t        unk00[0x10];
    Job_141d4b8f0* job; // 0x10
};

// Waits until the system is idle, then releases the job.
void Object_141d4b8f0::FUN_141d4b8f0()
{
    while (DAT_14609bfa0)
    {
        Sleep(1);
    }
    job->Release();
    job = NULL;
}
}   // namespace f4m_141d4b8f0

// @f4 0x141d4b940
namespace f4m_141d4b940 {
extern "C" volatile uint32_t DAT_14609bfa0;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

// src: reasoned name — waits for the global flag to clear.
void FUN_141d4b940()
{
    while (DAT_14609bfa0)
        Sleep(1);
}
}   // namespace f4m_141d4b940

// @f4 0x141d4b970
namespace f4m_141d4b970 {
// src: PC_PDB_2019 0x141d4b970

struct ReqDesc_141d4b970 {
    int32_t type;
    uint32_t unk04;
    uint64_t key;
};

struct ReqNode_141d4b970 {
    int32_t type;
    uint32_t unk04;
    uint64_t unk08;
    ReqNode_141d4b970* next;
    uint64_t key;
};

struct ReqQueue_141d4b970 {
    ReqNode_141d4b970* head;
    ReqNode_141d4b970** tailNext;
};

void target_141d4b970(const ReqDesc_141d4b970* desc, ReqQueue_141d4b970* queue) {
    ReqNode_141d4b970* cur = queue->head;
    ReqNode_141d4b970* head = cur;
    ReqNode_141d4b970* prev = nullptr;
    ReqNode_141d4b970* escHead = nullptr;
    ReqNode_141d4b970* escTail = nullptr;
    while (cur) {
        switch (desc->type) {
        case 0:
            if (cur->type != 0 && cur->type != 5 && cur->type != 6) {
                goto next_node;
            }
            break;
        case 1:
            if (cur->type != 2) {
                goto next_node;
            }
            break;
        default:
            goto next_node;
        }
        if (cur->key == desc->key) {
            if (cur == head) {
                head = cur->next;
            }
            if (prev) {
                prev->next = cur->next;
            }
            if (escTail) {
                escTail->next = cur;
            } else {
                escHead = cur;
            }
            escTail = cur;
            cur = cur->next;
            continue;
        }
    next_node:
        prev = cur;
        cur = cur->next;
    }
    if (escHead) {
        escTail->next = head;
        queue->head = escHead;
        if (prev) {
            while (prev->next) {
                prev = prev->next;
            }
            queue->tailNext = &prev->next;
        } else {
            while (escTail->next) {
                escTail = escTail->next;
            }
            queue->tailNext = &escTail->next;
        }
    }
}
}   // namespace f4m_141d4b970

// @f4 0x141d4ba90
namespace f4m_141d4ba90 {
typedef void* EventHandle;
extern "C" __declspec(dllimport) int __stdcall ResetEvent(EventHandle event);

struct EventPool
{
    unsigned char poolStorage[0x99128];
    EventHandle* events;
    uintptr_t queueState[5];
    __int64 reservation;
};

struct EventRequest
{
    void* requestOwner;
    void* completionContext;
    EventHandle* event;
    long pendingCount;
};

void FUN_141d4ba90(EventPool* pool, EventRequest* request)
{
    const __int64 reservation = _InterlockedIncrement64(&pool->reservation);
    EventHandle* event = pool->events + (static_cast<uint32_t>(reservation) & 0xfff);
    ResetEvent(*event);
    request->event = event;
    _InterlockedIncrement(&request->pendingCount);
}
}   // namespace f4m_141d4ba90

// @f4 0x141d4bae0
namespace f4m_141d4bae0 {
struct EventSource
{
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t ticket;
};

struct EventSlot
{
    uint8_t unknown000[0x28];
    HANDLE* eventSlot;
    uint8_t unknown030[0x14];
    long count;
};

void FUN_141d4bae0(EventSource* object, EventSlot* output)
{
    uint64_t index = _InterlockedIncrement64(&object->ticket);
    index &= 0xfff;
    HANDLE* slot = &object->events[index];
    ResetEvent(*slot);
    output->eventSlot = slot;
    _InterlockedIncrement(&output->count);
}
}   // namespace f4m_141d4bae0

// @f4 0x141d4bb30
namespace f4m_141d4bb30 {
extern "C" void* DAT_142c17138;

struct Cls_141d4bb30 {
    uint8_t unk00[0x99128];
    void** array99128;
    uint8_t unk99130[0x28];
    volatile long long counter99158;
};

struct Obj_141d4bb30 {
    uint8_t unk00[0x28];
    void** ptr28;
    volatile long refCount30;
};

extern "C" void FUN_141d4bb30(Cls_141d4bb30* self, Obj_141d4bb30* obj)
{
    uint64_t idx = _InterlockedExchangeAdd64(&self->counter99158, 1);
    void** array = self->array99128;
    idx = (idx + 1) & 0xFFF;
    void** slot = array + idx;
    void* handle = *slot;
    reinterpret_cast<int(__stdcall*)(void*)>(DAT_142c17138)(handle);
    obj->ptr28 = slot;
    _InterlockedIncrement(&obj->refCount30);
}
}   // namespace f4m_141d4bb30

// @f4 0x141d4bb80
namespace f4m_141d4bb80 {
struct Engine {
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t counter;
};

struct Result {
    uint8_t unknown000[0x20];
    HANDLE* slot;
    uint8_t unknown028[0x8];
    long count;
};

void FUN_141d4bb80(Engine* engine, Result* result)
{
    int64_t index = InterlockedIncrement64(&engine->counter);
    HANDLE* slot = &engine->events[index & 0xfff];
    ResetEvent(*slot);
    result->slot = slot;
    InterlockedIncrement(&result->count);
}
}   // namespace f4m_141d4bb80

// @f4 0x141d4bc90
namespace f4m_141d4bc90 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38_141d4bc90(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[5]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[4]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[4]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[4] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141d4bc90

// @f4 0x141d4bd00
namespace f4m_141d4bd00 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindPreviousTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[0]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[1]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[1]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[1] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141d4bd00

// @f4 0x141d4bd70
namespace f4m_141d4bd70 {
struct TaggedRBNode_141d4bd70 {
    TaggedRBNode_141d4bd70* left;
    TaggedRBNode_141d4bd70* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4bd70* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4bd70*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4bd70* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141d4c920(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70* node);

static inline void RotateInline(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70* node) {
    TaggedRBNode_141d4bd70* y = node->right;
    TaggedRBNode_141d4bd70* p = node->GetParent();
    TaggedRBNode_141d4bd70* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141d4bd70(TaggedRBNode_141d4bd70*& root, TaggedRBNode_141d4bd70*& x, TaggedRBNode_141d4bd70*& xParent) {
    TaggedRBNode_141d4bd70* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141d4bd70* wl = w->left;
    TaggedRBNode_141d4bd70* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141d4c920(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4bd70

// @f4 0x141d4bf20
namespace f4m_141d4bf20 {
struct TaggedRBNode_141d4bf20 {
    TaggedRBNode_141d4bf20** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141d4bf20* left;
    TaggedRBNode_141d4bf20* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141d4bf20* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141d4bf20*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141d4bf20* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141d4c980(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node);
extern void FUN_141d4c8b0(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node);

static inline void RotateInline(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20* node) {
    TaggedRBNode_141d4bf20* y = node->right;
    TaggedRBNode_141d4bf20* p = node->GetParent();
    TaggedRBNode_141d4bf20* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141d4bf20(TaggedRBNode_141d4bf20*& root, TaggedRBNode_141d4bf20*& x, TaggedRBNode_141d4bf20*& xParent) {
    TaggedRBNode_141d4bf20* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141d4bf20* wl = w->left;
    TaggedRBNode_141d4bf20* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141d4c980(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        FUN_141d4c8b0(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141d4bf20

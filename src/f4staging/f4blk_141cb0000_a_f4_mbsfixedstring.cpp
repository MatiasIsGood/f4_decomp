// src/f4staging/f4blk_141cb0000_a_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141cba640
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cba640 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
// The thread's memory context (TLS 0x9c0), set for a scope.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
// src: PC_PDB_2019 AutoMemContext (bscore/memorycontexttracker.h; the member, the constructor's parameters)
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEXTURE_STREAMER = 42   // the value is the game's; the enumerator's name is not known
};
class AutoMemContext
{
public:
    // proven body, kept copy 0x1400078e0; the file and line parameters are unused in this build
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { Leave(); }
    // proven body, kept copy 0x140007bd0
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};
class BSEventFlag
{
public:
    void Wait(unsigned int auiTimeout) { WaitForSingleObjectEx(hEvent, auiTimeout, 0); }
    void Set() { SetEvent(hEvent); }
    void Reset() { ResetEvent(hEvent); }
    void* hEvent;
};
// src: PC_PDB_2019 BSAutoLockReadLockPolicy<BSReadWriteLock> (Unlock 0x140026a90)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
namespace BSGraphics
{
class Context;
class Texture;
}
class BSResourceNiBinaryStream;
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    // src: PC_PDB_2019 0x141b785d0 (DoPrefetchAt: private, two 64-bit arguments and a 32-bit one). PrefetchAt stands
    // for its public caller, which the game inlines everywhere (no kept copy; its name and test are inferred).
    virtual void DoPrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority);
    void PrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority)
    {
        if (!IsFailed())
            DoPrefetchAt(auiSize, auiOffset, auiPriority);
    }
    void IncRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiCurrent;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiExpected + 0x1000, uiExpected);
        } while (uiCurrent != uiExpected);
    }
    void DecRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiNew, uiExpected);
        } while (uiCurrent != uiExpected);
        if (!(uiNew & 0xfffff000))
            delete this;
    }
    bool IsFailed() const { return (uiFlags & 1) != 0; }
    unsigned int uiTotalSize;
    unsigned int uiFlags;
};
struct EntryBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
class IEntryDB
{
public:
    void FlushPostFlushNotify(unsigned int auiIndex);
};
class EntryDBBaseUtil
{
public:
    enum RequestAction
    {
        RA_NONE = 0,
        RA_CREATE = 1
    };
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
    static void PostDemandEntryAction(EntryBase* apEntry);
};
}
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (pPtr != arPtr.pPtr)
        {
            T* pOld = pPtr;
            pPtr = arPtr.pPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abWritable, bool abBuffered);
    virtual ~BSResourceNiBinaryStream();
    uint64_t uiAbsoluteCurrentPos;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    void* pBuffer;
    uint64_t uiBufferPos;
    uint32_t uiLastError;
};
class NiTexture : public NiRefObject
{
public:
    uint64_t unk10;
    uint32_t uiFlags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
};
struct TextureDBEntry : public BSResource::EntryBase
{
    NiPointer<NiTexture> spObject;
};
// The request's handle to its texture database entry.
class TextureEntryHandle
{
public:
    TextureEntryHandle& operator=(TextureDBEntry* apEntry);
    operator TextureDBEntry*() const { return pEntry; }
    TextureDBEntry* operator->() const { return pEntry; }
    TextureDBEntry* pEntry;
};
namespace BSGraphics
{
class Renderer
{
public:
    void SetContext(Context* apContext);
    void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
};
extern Renderer gRenderer;
}
namespace BSSystemFileStreamer
{
BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
void Signal();
}
// The texture manager interface the streamer reports finished textures to.
class TextureManagerInterface
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void OnTextureLoaded(NiTexture* apTexture);
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void OnTextureModified(NiTexture* apTexture);
};
extern TextureManagerInterface* DAT_145c08f08;
extern BSResource::IEntryDB* DAT_1458d0800;
namespace BSTextureStreamer
{
struct StreamChunk
{
    uint64_t uiOffset;
    uint32_t uiSize;
    uint32_t unk0c;
    uint64_t unk10;
};
struct TextureRequest
{
    enum RequestType
    {
        RT_MODIFY = 0,
        RT_LOAD_TO_ARRAY_SLICE = 1,
        RT_LOAD = 2,
        RT_UPGRADE_LOAD = 3
    };
    // src: PC_PDB_2019 0x141caec60 (TextureDescHeader::QChunkA); proven body, kept copy 0x141caec60
    StreamChunk* QChunkA() { return reinterpret_cast<StreamChunk*>(reinterpret_cast<char*>(this) + usChunkOffset); }
    uint64_t unk00;
    uint32_t unk08;
    uint8_t ucStreamIndex;
    uint8_t unk0d;
    uint16_t usChunkOffset;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    TextureRequest* pNext;
    uint64_t unkb8;
    TextureEntryHandle Handle;
    NiPointer<NiTexture> spTexture;
    BSFixedString Name;
    volatile uint32_t* puiUserTag;   // volatile in the PDB
    void* pInputBuffer;
    uint32_t unke8;
    uint32_t uiPriority;
    uint32_t unkf0;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;   // volatile in the PDB
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    RequestType eType;
    uint16_t unk108;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
    uint16_t unk10e;
    uint64_t unk110;
    uint64_t unk118;
};
struct TextureModifyBatch
{
    // proven body, kept copy 0x141caece0
    TextureModifyBatch() : pHead(0), ppTail(&pHead) {}
    virtual ~TextureModifyBatch() {}
    virtual TextureRequest* AllocRequest();
    virtual void Cleanup();
    void Append(TextureRequest* apReq)
    {
        *ppTail = apReq;
        ppTail = &apReq->pNext;
        *ppTail = 0;
    }
    void Clear()
    {
        ppTail = &pHead;
        pHead = 0;
    }
    TextureRequest* pHead;
    TextureRequest** ppTail;
};
class LocalHeap
{
public:
    LocalHeap();
    ~LocalHeap()
    {
        if (pBase)
            VirtualFree(pBase, 0, 0x8000);
    }
    void* Allocate(unsigned int auiSize);
    void Deallocate(void* apMemory);
    void* pBase;
    uint64_t uiUsed;
    uint64_t uiSize;
};
class Pager
{
public:
    uint64_t unk00;
};
template<class T> class StreamArray
{
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return pBuffer[auiIndex]; }
    T* pBuffer;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};
struct TextureIndex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    StreamArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > Streams;
    void* apPages[389];
    // src: PC_PDB_2019 0x141cb6880 (BSTextureIndex::Index<Pager,TextureHeader>::GetDataFileAt); proven body, kept copy 0x141cb6880
    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, unsigned int auiIndex)
    {
        bool bValid = auiIndex < Streams.size();
        if (bValid)
            arspStream = Streams[auiIndex];
        return bValid;
    }
};
struct LooseTextureSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class RequestPool
{
public:
    void Add(TextureRequest* apReq);
    TextureRequest* apSlots[4096];
    uint64_t auiCursors[64];
};
struct RequestQueue
{
    uint64_t auiHeader[64];
    TextureRequest aObjects[2048];
    RequestPool FreeRequests;
};
struct EscalateRequest
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
struct EscalateQueue
{
    EscalateRequest aObjects[32];
    uint32_t auiFree[32];
    uint32_t auiQueue[32];
    uint64_t auiHeader[128];
};
class BSThreadBase
{
public:
    virtual ~BSThreadBase();
    virtual unsigned int ThreadProc() = 0;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};
class Manager : public BSThreadBase
{
public:
    struct UpdateContext
    {
        LocalHeap Heap;
        TextureModifyBatch WaitQueue;
        TextureModifyBatch RescheduleQueue;
    };
    virtual unsigned int ThreadProc();
    void ScheduleList(TextureRequest** appList);
    void ConsumeToSchedule(UpdateContext& arCtx);
    void DecompressStreamedLoad(TextureRequest* apReq);
    void HandleLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void ReleaseRequest(TextureRequest*& apReq);
    void StartStreamingChunks(TextureRequest* apReq);
    // src: PC_PDB_2019 0x141cb7410 (parameters arWaitQueue, arHeap, apReq; local stream). Proven body: it compiles to
    // the game's kept copy at that address, which a body reading the stream through pTexture alone does not.
    void HandleUpgradeLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
    {
        NiTexture* pTexture = apReq->spTexture;
        if ((pTexture->spStream))
        {
            BSResourceNiBinaryStream stream(apReq->spTexture->spStream, true, false);
            BSGraphics::gRenderer.LoadUpgradeTextureDataFromStream(pTexture->pRendererTexture, &stream);
            Unschedule(apReq);
            pTexture->uiFlags &= ~0x10u;
            ReleaseRequest(apReq);
        }
        else
        {
            apReq->pInputBuffer = arHeap.Allocate(apReq->uiTotalLoadSize);
            if (apReq->pInputBuffer)
            {
                StartStreamingChunks(apReq);
                Unschedule(apReq);
                arWaitQueue.Append(apReq);
            }
        }
    }
    void Unschedule(TextureRequest* apReq);
    RequestQueue Requests;
    EscalateQueue Escalates;
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    bool bThreadActive;
};
}
BSTextureStreamer::TextureRequest* FUN_141cb0d60(BSTextureStreamer::TextureRequest* apNode);
void FUN_141cb9310(BSTextureStreamer::TextureRequest* apNode);
// src: PC_PDB_2019 0x141cbb4d0 (Unschedule); proven body, kept copy 0x141cbb4d0
inline void BSTextureStreamer::Manager::Unschedule(TextureRequest* apReq)
{
    if (apReq == pLowestRequest)
        pLowestRequest = FUN_141cb0d60(apReq);
    FUN_141cb9310(apReq);
}
// src: PC_PDB_2019 0x141cb9070 (ReleaseRequest; same unit, ahead of the thread procedure). Proven body: no differing
// row against the kept copy at that address. The tag is read once, then written (puiUserTag is volatile).
void BSTextureStreamer::Manager::ReleaseRequest(TextureRequest*& apReq)
{
    if (apReq->puiUserTag)
    {
        unsigned int uiTag = *apReq->puiUserTag;
        *apReq->puiUserTag = uiTag + apReq->bNeedTagSignal;
    }
    apReq->spTexture = 0;
    apReq->Handle = 0;
    apReq->pNext = 0;
    apReq->Name = BSFixedString();
    apReq->pInputBuffer = 0;
    apReq->puiUserTag = 0;
    apReq->bEscalated = false;
    apReq->bNeedTagSignal = true;
    apReq->bDegradeInProgress = false;
    if (apReq->bQueueAllocated)
        Requests.FreeRequests.Add(apReq);
    apReq = 0;
}
// src: PC_PDB_2019 0x141cba640
unsigned int BSTextureStreamer::Manager::ThreadProc()
{
    bThreadActive = true;
    AutoMemContext memContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
    BSSystemFileStreamer::SetThreadEventFlag(&HasWork);
    BSGraphics::gRenderer.SetContext(0);
    UpdateContext ctx;
    bool bAnyComplete = false;
    unsigned int uiTimeout = 0xffffffff;
    while (bRun)
    {
        HasWork.Wait(uiTimeout);
        unsigned int uiMaxPriority = 0;
        bool bLooped = false;
        bool bReleased = false;
        if (bAnyComplete)
        {
            AnyTextureComplete.Reset();
            bAnyComplete = false;
        }
        uiTimeout = 0xffffffff;
        ScheduleList(&ctx.RescheduleQueue.pHead);
        ctx.RescheduleQueue.Clear();
        ConsumeToSchedule(ctx);
        TextureRequest* pLowest = pLowestRequest;
        while (pLowest && !bLooped)
        {
            switch (pLowest->eType)
            {
            case TextureRequest::RT_MODIFY:
                HandleModifyRequest(ctx.WaitQueue, ctx.RescheduleQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                HandleLoadToArraySliceRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD:
                HandleLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_UPGRADE_LOAD:
                HandleUpgradeLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            }
            TextureRequest* pnext = pLowestRequest;
            bLooped = (pLowest == pnext);
            pLowest = pnext;
        }
        if (ctx.RescheduleQueue.pHead)
            uiTimeout = 32;
        TextureRequest* preq = ctx.WaitQueue.pHead;
        ctx.WaitQueue.Clear();
        while (preq)
        {
            TextureRequest* pnext = preq->pNext;
            if (preq->uiIoTag >= preq->uiIoTagValue)
            {
                DecompressStreamedLoad(preq);
                switch (preq->eType)
                {
                case TextureRequest::RT_MODIFY:
                case TextureRequest::RT_UPGRADE_LOAD:
                    {
                        AutoMemContext notifyContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                        DAT_145c08f08->OnTextureModified(preq->spTexture);
                    }
                    break;
                case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                    {
                        // Q14: memory-context scope matching the neighbouring cases; no runtime call remains in this build, preserving the case dispatch branch after dead-store elimination.
                        AutoMemContext sliceContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                    }
                    break;
                case TextureRequest::RT_LOAD:
                    if (preq->Handle && BSResource::EntryDBBaseUtil::DemandUserCreateAction(preq->Handle) == BSResource::EntryDBBaseUtil::RA_CREATE)
                    {
                        NiPointer<NiTexture> spTexture(0);
                        {
                            AutoMemContext loadContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                            DAT_145c08f08->OnTextureLoaded(preq->spTexture);
                            spTexture = preq->spTexture;
                        }
                        preq->Handle->spObject = spTexture;
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(preq->Handle);
                    }
                    if (preq->uiPriority > uiMaxPriority)
                        uiMaxPriority = preq->uiPriority;
                    bAnyComplete = true;
                    break;
                }
                ctx.Heap.Deallocate(preq->pInputBuffer);
                preq->spTexture->uiFlags &= ~0x10u;
                ReleaseRequest(preq);
                bReleased = true;
            }
            else
            {
                if (preq->bEscalated)
                {
                    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
                    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
                    unsigned int uiIndex = preq->ucStreamIndex;
                    if (Tr.GetDataFileAt(spStream, uiIndex))
                    {
                        unsigned short usFirst = preq->usFirstDesiredChunk;
                        unsigned short usLast = preq->usLastDesiredChunk;
                        for (unsigned int i = usFirst; i <= usLast; ++i)
                        {
                            StreamChunk& chunk = preq->QChunkA()[i];
                            spStream->PrefetchAt(chunk.uiSize, chunk.uiOffset, 0);
                        }
                    }
                    preq->bEscalated = false;
                }
                ctx.WaitQueue.Append(preq);
            }
            preq = pnext;
        }
        if (bAnyComplete)
        {
            for (unsigned int i = 0; i <= uiMaxPriority; ++i)
                DAT_1458d0800->FlushPostFlushNotify(i);
            AnyTextureComplete.Set();
        }
        else if (!pLowestRequest && !ctx.WaitQueue.pHead)
        {
            AnyTextureComplete.Set();
            bAnyComplete = true;
        }
        else if (ctx.WaitQueue.pHead)
        {
            BSSystemFileStreamer::Signal();
        }
        if (bLooped && bReleased)
            HasWork.Set();
    }
    bThreadActive = false;
    return 0;
}
}   // namespace f4m_141cba640
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

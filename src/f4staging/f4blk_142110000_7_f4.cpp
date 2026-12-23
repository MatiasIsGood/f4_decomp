// src/f4staging/f4blk_142110000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <new>

// @f4 0x142117910
namespace f4m_142117910 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_142117910 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_142117910 {
    uint8_t pad00[0x18];
    StreamRequest_142117910* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_142117910** ppSlot;
    Entry_142117910* pEntry;
};

struct LightLock_142117910 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_142117910 {
    LightLock_142117910* pLock;
    explicit AutoLightLock_142117910(LightLock_142117910& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_142117910() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_142117910* FUN_142118720(void* queue);
extern void FUN_142119f60(void* streamer, BSResource::StreamRequest_142117910* req);

namespace BSResource {

struct Streamer_142117910 {
    StreamRequest_142117910* aTable[0x4];
    uint8_t padTable[0xe0];
    uint8_t kQueue[0x580];
    LightLock_142117910 kLock;
    uint8_t padLock[0x94];
    StreamRequest_142117910* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_142117910** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x142117910
bool Streamer_142117910::ConsumeToSchedule(StreamRequest_142117910** appDeadHead) {
    AutoLightLock_142117910 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_142117910* pReq = FUN_142118720(kQueue); pReq != 0; pReq = FUN_142118720(kQueue)) {
        _mm_mfence();
        Entry_142117910* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                FUN_142119f60(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3);
                uint32_t slot = 0x4;
                uint32_t probes = 0x4;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_142117910* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3;
                    --probes;
                } while (slot == 0x4);
                bScheduled = true;
                StreamRequest_142117910** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_142117910

// @f4 0x142117b10
namespace f4m_142117b10 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);

    const char* pData;
};

extern char DAT_1438cc980[];        // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;  // its init fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    class Info;

    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual void UnknownVirtual18();   // slot not used here
        virtual ErrorCode DoGetInfo(Info& arInfo);

        ErrorCode Open()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld | 8, iOld) != iOld);
            return DoOpen();
        }

        void Close()
        {
            long iOld;
            do {
                iOld = iFlags;
            } while (_InterlockedCompareExchange(&iFlags, iOld & ~14L, iOld) != iOld);
            DoClose();
        }

        unsigned int uiTotalSize;   // reasoned name: stream size in bytes
        long iFlags;                // reasoned name: state flags
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const = 0;
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const = 0;

        // Reasoned form: a stream with flag bit 1 set is not read.
        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& aruiRead) const
        {
            if (iFlags & 1)
                return kErrorNone;
            return DoRead(apBuffer, auiBytes, aruiRead);
        }
    };
}

namespace ScaleformFile
{
    struct FileData
    {
        FileData(unsigned int auiFileSize, const BSFixedString& arTextName)
            : uiFileSize(auiFileSize), TextName(arTextName) {}

        void* GetBuffer() { return uiFileSize ? this + 1 : nullptr; }

        static FileData* QEmptyFileData();

        unsigned int uiFileSize;
        const BSFixedString TextName;
    };

    struct DBTraits
    {
        struct ArgsType
        {
            BSFixedString RealPath;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult);
    };

    // src: PC_PDB_2019 0x142117b10
    void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const*, const ArgsType& aArgs, FileData*& arspResult)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x43), false, 0, 0);
        FileData* pResult = FileData::QEmptyFileData();
        if (arspStream->Open() == BSResource::kErrorNone)
        {
            uint64_t ulread = 0;
            unsigned int uiSize = arspStream->uiTotalSize;
            void* pMemory = MemoryManager::GetSingleton().Allocate(uiSize + sizeof(FileData), 0, false);
            pResult = new (pMemory) FileData(uiSize, aArgs.RealPath);
            arspStream->Read(pResult->GetBuffer(), uiSize, ulread);
            arspStream->Close();
            pResult->uiFileSize = (unsigned int)ulread;
        }
        arspResult = pResult;
    }
}
}   // namespace f4m_142117b10

// @f4 0x142117fc0
namespace f4m_142117fc0 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BSFixedString name1;
        BSFixedString name2;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<ScaleformFile::FileData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<ScaleformFile::DBTraits>>, 2> streamer;
    uint8_t unk101[2176 - 0x101];
    EntryBucketQueue<EntryT, 2> loadQueue;

    void EmptyLoadQueue_142117fc0();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits>>>::EmptyLoadQueue_142117fc0() {
    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_142117fc0

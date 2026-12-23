// src/f4staging/f4blk_141c90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141c9d210
namespace f4m_141c9d210 {
// BSMaterialDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSMaterialDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSMaterialDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142e2e158[];
extern const void* const DAT_142e2e210[];
extern const void* const DAT_142e2e238[];
extern const void* const DAT_142e2e2f0[];
// base-class constructor
void FUN_141ca8880(BSMaterialDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSMaterialDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSMaterialDB_QueuedHandles* ConstructBSMaterialDB_QueuedHandles(BSMaterialDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, false);
    handles->vtable = DAT_142e2e158;
    handles->postFlushNotifyVtable = DAT_142e2e210;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142e2e238;
    handles->postFlushNotifyVtable = DAT_142e2e2f0;
    return handles;
}
}   // namespace f4m_141c9d210

// @f4 0x141c9d280
namespace f4m_141c9d280 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* DAT_142e2e238[];
extern void* DAT_142e2e2f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_141c9fe60(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_141c9fe60(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2e238;
        LockBase::vtable = DAT_142e2e2f0;
    }
    HandleArray handles;
};

void FUN_141c9d280(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c9d280

// @f4 0x141c9d2f0
namespace f4m_141c9d2f0 {
class BSShaderData;

namespace BSMaterialDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            bool bIsEffect;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        kError_None = 0,
        kError_NotExist = 1,
        kError_Busy = 6
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct EntryBase
    {
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase
    {
    };

    struct DAP
    {
    };

    template <class TTraits>
    class EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TCArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        template <class TFunctor>
        EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        EntryType* AcquireIfExist(const ID& arID);

        uint64_t unk00[0x20];
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            kAction_None = 0,
            kAction_Queue = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arAction, unsigned int auiPriority) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class TEntryDBTraits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry, unsigned int auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

        uint64_t unk00[0x10];
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        void* pFirst;
        void* pLast;
        void* pLock;
    };

    template <>
    class EntryDB<BSMaterialDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>> TraitsType;
        typedef Entry<BSShaderData*, TraitsType::CArgs> EntryType;
        typedef EntryCacheTraits<BSShaderData*, TraitsType::CArgs, DAP, 64> CacheTraitsType;

        uint64_t unk00[0x20];
        EntryDBBase<TraitsType> entryDB;
        REntryCache<CacheTraitsType> cache;
        uint64_t unk280[0x20090];
        // Inferred grouping (name ours): the 32 release queues and their cursor are used as one sub-object.
        struct ReleaseRing
        {
            EntryQueue<EntryType> queues[32];
            int32_t uiIndex;
        };
        ReleaseRing releaseRing;
    };

    namespace SDirectory2
    {
        class Cursor;
        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apCursor);
        };
        struct ReaderHandlePolicy
        {
        };
    }
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() {}
    T* pPointer;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, const ID& arID);
    }
}

class lambda_c4e56dbcbaade9a534b420c52bf14714
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
typedef MaterialEntryDB::EntryType MaterialEntry;

extern uint32_t DAT_145efe574;
extern void DAT_141ca0a70(const MaterialEntry& arEntry);
extern void (*DAT_1436d8c38)();
extern MaterialEntryDB* DAT_1458cf070;

BSFixedString* FUN_141b41ca0(BSFixedString* apSelf);
void FUN_141b41e40(BSFixedString* apDest, BSFixedString* apSrc);
void FUN_141b41e60(BSFixedString* apSelf);

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer()
    {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(aLocal) : pData;
    }

    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arValue);

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(Allocator::QBuffer())[auiIndex];
    }
};

template <class TDB, int N>
class BSQueuedResourceCollection
{
public:
    struct HandleEntry
    {
        MaterialEntry* pEntry;
        BSFixedString name;
        uint32_t uiNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t ucPriority;
    uint64_t unk10[0x0d];
    uint32_t uiPendingCount;
    uint32_t unk7c;
    uint64_t unk80;
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>> handles;
    uint32_t uiPendingHead;
    uint32_t uiPadcc;
};

namespace BSMaterialDB
{
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        void AddRequest(const BSResource::ID& arID, bool aAllowSearch);
    };

    // src: PC_PDB_2019 0x141c9d2f0
    void QueuedHandles::AddRequest(const BSResource::ID& arID, bool aAllowSearch)
    {
        MaterialEntryDB* pDB = DAT_1458cf070;
        uint32_t uiPriority = ucPriority;
        DBTraits::ArgsType args;
        args.bIsEffect = (arID.uiExt == DAT_145efe574);

        MaterialEntry* pEntry;
        if (aAllowSearch)
        {
            pEntry = pDB->cache.Acquire(arID, DAT_141ca0a70);
        }
        else
        {
            pEntry = pDB->cache.AcquireIfExist(arID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*reader.pPointer, arID))
                {
                    lambda_c4e56dbcbaade9a534b420c52bf14714 functor;
                    functor.pReader = &reader;
                    pEntry = pDB->cache.Acquire(arID, functor);
                }
                BSResource::SDirectory2::HandlePolicy::ReleaseReader(reader.pPointer);
            }
        }

        if (!pEntry)
            return;

        BSFixedString pendingName;
        BSFixedString readyName;
        HandleEntry pendingEntry;
        HandleEntry readyEntry;

        BSResource::EntryDBBaseUtil::RequestAction action = BSResource::EntryDBBaseUtil::kAction_None;
        BSResource::ErrorCode err = pDB->entryDB.RequestEntryAction(pEntry, action, uiPriority);
        if (action == BSResource::EntryDBBaseUtil::kAction_Queue)
            err = pDB->entryDB.QueueToStreamer(nullptr, pEntry, uiPriority, args);

        if (err == BSResource::kError_Busy)
            DAT_1436d8c38();

        bool bHandled = false;
        switch (err)
        {
        case BSResource::kError_Busy:
        {
            BSFixedString* pName = FUN_141b41ca0(&pendingName);
            pendingEntry.pEntry = pEntry;
            FUN_141b41e40(&pendingEntry.name, pName);
            pendingEntry.uiNext = 0xFFFFFFFFu;
            uint32_t uiIndex = handles.Add(static_cast<HandleEntry&&>(pendingEntry));
            FUN_141b41e60(&pendingEntry.name);
            MaterialEntry* pReleased = pendingEntry.pEntry;
            if (pReleased)
            {
                pDB = DAT_1458cf070;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    // Inferred: the ring is reached through one reference here (register assignment depends on it).
                    MaterialEntryDB::ReleaseRing& rRing = pDB->releaseRing;
                    uint32_t uiCurrent = static_cast<uint32_t>(rRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    rRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            ++uiPendingCount;
            handles[uiIndex].uiNext = uiPendingHead;
            uiPendingHead = uiIndex;
            FUN_141b41e60(&pendingName);
            bHandled = true;
            break;
        }
        case BSResource::kError_None:
        {
            BSFixedString* pName = FUN_141b41ca0(&readyName);
            readyEntry.pEntry = pEntry;
            FUN_141b41e40(&readyEntry.name, pName);
            readyEntry.uiNext = 0xFFFFFFFFu;
            handles.Add(static_cast<HandleEntry&&>(readyEntry));
            FUN_141b41e60(&readyEntry.name);
            MaterialEntry* pReleased = readyEntry.pEntry;
            if (pReleased)
            {
                pDB = DAT_1458cf070;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    uint32_t uiCurrent = static_cast<uint32_t>(pDB->releaseRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    pDB->releaseRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            FUN_141b41e60(&readyName);
            bHandled = true;
            break;
        }
        }
        if (!bHandled)
        {
            MaterialEntryDB* pOwner = DAT_1458cf070;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                uint32_t uiCurrent = static_cast<uint32_t>(pOwner->releaseRing.uiIndex);
                const uint32_t* pCurrent = &uiCurrent;
                const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: preserve add 0x1f before mask
                pOwner->releaseRing.queues[rSlot & 0x1Fu].Push(pEntry);
            }
        }
    }
}
}   // namespace f4m_141c9d2f0

// @f4 0x141c9d7c0
namespace f4m_141c9d7c0 {
// Does nothing (an empty override or callback).
void FUN_141c9d7c0()
{
}
}   // namespace f4m_141c9d7c0

// @f4 0x141c9d7d0
namespace f4m_141c9d7d0 {
struct Object_141c9d7d0 {
    uint8_t unk00[0x78]; 
    uint32_t flag;       
};

void FUN_141c9e3a0(Object_141c9d7d0* self, void* arg);

bool FUN_141c9d7d0(Object_141c9d7d0* self)
{
    void* local;
    FUN_141c9e3a0(self, &local);
    self->flag = 0;
    return true;
}
}   // namespace f4m_141c9d7d0

// @f4 0x141c9d800
namespace f4m_141c9d800 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_141c9d800(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "materials\\");
	return apThis;
}
}   // namespace f4m_141c9d800

// @f4 0x141c9d840
namespace f4m_141c9d840 {
// Does nothing (an empty override or callback).
void FUN_141c9d840()
{
}
}   // namespace f4m_141c9d840

// @f4 0x141c9d850
namespace f4m_141c9d850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141c9d850(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141c9d850

// @f4 0x141c9d860
namespace f4m_141c9d860 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141c9d860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c9d860

// @f4 0x141c9d8e0
namespace f4m_141c9d8e0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141c9d8e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c9d8e0

// @f4 0x141c9d950
namespace f4m_141c9d950 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141c9d950(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141c9d950

// @f4 0x141c9d970
namespace f4m_141c9d970 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141c9d970(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_141c9d970

// @f4 0x141c9d9c0
namespace f4m_141c9d9c0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141c9d9c0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c9d9c0

// @f4 0x141c9d9e0
namespace f4m_141c9d9e0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_141c9d9e0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141c9d9e0

// @f4 0x141c9da50
namespace f4m_141c9da50 {
// Shader entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x141c9da50

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct ShaderEntry;
struct ShaderEntryCache;

extern ShaderEntry DAT_1437892a8;
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* manager, uint32_t* initFence);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_141b7db90(uint32_t size);
void FUN_141b7dbe0(void* memory);
void FUN_141b6cfb0(ShaderEntry* entry, const ResourceID& id);
ShaderEntry** FUN_141ca1fd0(const ShaderEntryCache* cache, const ResourceID& id, const ShaderEntry* tombstone);
ShaderEntry* FUN_141ca0240(ShaderEntryCache* cache, const ResourceID& id);
void FUN_141ca1330(ShaderEntryCache* cache);

struct ShaderEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t shaderData;
    uint64_t loadState;
    uint32_t flags;

    ShaderEntry* Construct(const ResourceID& arID)
    {
        FUN_141b6cfb0(this, arID);
        shaderData = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(ShaderEntry** appTable, uint32_t auiSize, ShaderEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct ShaderEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    ShaderEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    ShaderEntry* FUN_141c9da50(const ResourceID& arID, void (&arFunctor)(const ShaderEntry&));
};

ShaderEntry* ShaderEntryCache::FUN_141c9da50(const ResourceID& arID, void (&arFunctor)(const ShaderEntry&))
{
    ShaderEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        ShaderEntry** ppEntry = FUN_141ca1fd0(this, arID, &DAT_1437892a8);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            ShaderEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &DAT_1437892a8;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = FUN_141ca0240(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        FUN_141ca1330(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            ShaderEntry** ppNewTable = static_cast<ShaderEntry**>(FUN_141b7db90(uiNewSize * sizeof(ShaderEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(ShaderEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                ShaderEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1437892a8)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(ShaderEntry));
            pEntry = pMemory ? static_cast<ShaderEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            FUN_141b7dbe0(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace f4m_141c9da50

// @f4 0x141c9dde0
namespace f4m_141c9dde0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class BSShaderData;
namespace BSMaterialDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<BSShaderData *,
                         EntryDBTraits<BSMaterialDB::DBTraits,
                                       EntryDB<BSMaterialDB::DBTraits>>::CArgs,
                         DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_c4e56dbcbaade9a534b420c52bf14714 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1437892a8;
ResourceEntry **FUN_141ca1fd0(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_141ca0240(Cache *, const ID &);
void FUN_141ca1330(Cache *);

// src: PC_PDB_2019 0x141c9dde0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_c4e56dbcbaade9a534b420c52bf14714>(
    const ID &arID, const lambda_c4e56dbcbaade9a534b420c52bf14714 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_141ca1fd0(this, arID, &DAT_1437892a8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1437892a8;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_141ca0240(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_141ca1330(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1437892a8)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_141c9dde0

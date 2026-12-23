// src/f4staging/f4blk_1427b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1427b60e0
namespace f4m_1427b60e0 {
struct HashMap_1427b60e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427b31e0(HashMap_1427b60e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427b5ba0(HashMap_1427b60e0* map);

void FUN_1427b60e0(HashMap_1427b60e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427b31e0(map, map->entries, keyHash, key, value, &result))
        FUN_1427b5ba0(map);
}
}   // namespace f4m_1427b60e0

// @f4 0x1427b61c0
namespace f4m_1427b61c0 {
namespace BSPrecomputedVisibility
{
    struct CellVisibilityDataRecord
    {
        CellVisibilityDataRecord() : first(0) {}

        uint64_t first;
        uint64_t second;
    };
}

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t aiNewSize);
private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* p = (T*)data + index;
        if (count) {
            size_t i = count;
            do {
                new (p) T;
                ++p;
            } while (--i);
        }
    }
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 0x1427b61c0
template <>
bool BSTArray<BSPrecomputedVisibility::CellVisibilityDataRecord, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, aiNewSize, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            else
                ok = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSPrecomputedVisibility::CellVisibilityDataRecord));
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        } else if (aiNewSize < size) {
            DestructItems(aiNewSize, size - aiNewSize);
        } else {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace f4m_1427b61c0

// @f4 0x1427b62c0
namespace f4m_1427b62c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct PackedStateBuffer
{
    void* data;
    int32_t capacity;

    void FUN_1427b62c0(int32_t count);
};

void PackedStateBuffer::FUN_1427b62c0(int32_t count)
{
    int32_t bytes = static_cast<int32_t>((static_cast<uint64_t>(count) + 3) >> 2);
    if (bytes > capacity || !data)
    {
        if (data)
            FUN_141b0f2e0(GetMemoryManager(), data, true);
        void* replacement = FUN_141b0efd0(GetMemoryManager(), bytes, 16, true);
        capacity = bytes;
        data = replacement;
    }
    if (data)
        memset(data, 0, capacity);
}
}   // namespace f4m_1427b62c0

// @f4 0x1427b64d0
namespace f4m_1427b64d0 {
int32_t FUN_1428b8ba0(void* a, void* b, void* c, void* d, void* e);

// True when FUN_1428b8ba0 with two null trailing arguments returns non-zero.
bool FUN_1427b64d0(void* a, void* b, void* c)
{
    return FUN_1428b8ba0(a, b, c, 0, 0) != 0;
}
}   // namespace f4m_1427b64d0

// @f4 0x1427b64f0
namespace f4m_1427b64f0 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_1427b64f0(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "vis\\");
	return apThis;
}
}   // namespace f4m_1427b64f0

// @f4 0x1427b6540
namespace f4m_1427b6540 {
// BSPrecomputedVisibility::BSVisDB::DBTraits::Create  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern "C" __declspec(thread) int DAT_146a8c9c0;

extern void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int align, bool aligned) throw(); // MemoryManager::Allocate
extern void FUN_141b0f2e0(void* cbuffer, void* p, bool freeMem) throw(); // MemoryManager::Deallocate
extern void FUN_141b0f450(void* cbuffer, unsigned int* fence) throw(); // MemoryManager::UpdateInitState
extern unsigned int FUN_141cc5a20(void* traits, void* buffer, unsigned int size) throw(); // BSIOStreamTraits::Read
extern void FUN_141cc5c70(void* instream, void* arspStream, bool a3) throw(); // BSIStream::BSIStream
extern void FUN_141cc5dc0(void* instream) throw(); // BSIStream::~BSIStream
extern void* FUN_1427acfa0(void* self) throw(); // BSPrecomputedVisibility::CellVisibilityData::CellVisibilityData
extern void FUN_1427ad0a0(void* self, void* tome) throw(); // BSPrecomputedVisibility::CellVisibilityData::SetUmbraTome
extern void FUN_1427b84d0(void* arpResult, void* cellVisData) throw(); // BSTSmartPointer::operator=

namespace BSResource {
    struct Stream {
        void* vtable;
        unsigned int uiTotalSize;
    };
}

struct BSIStream {
    void* vtable;
    BSResource::Stream* spStream;
    bool bValid;
};

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = aTag;
    }
};

void FUN_1427b6540(
    BSResource::Stream** arspStream,
    const char* formal,
    const void* a3,
    void** arpResult)
{
    AllocationTagScope scope(39);

    if ((*arspStream)->uiTotalSize != 0) {
        BSIStream instream;
        FUN_141cc5c70(&instream, arspStream, true);
        if (instream.bValid) {
            void* cellVisData = nullptr;
            unsigned int uiTotalSize = instream.spStream != nullptr ? instream.spStream->uiTotalSize : 0;

            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }

            void* tome = FUN_141b0efd0(DAT_1438cc980, uiTotalSize, 0x10, true);

            if (FUN_141cc5a20(&instream.spStream, tome, uiTotalSize) == uiTotalSize) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }

                void* mem = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                cellVisData = mem != nullptr ? FUN_1427acfa0(mem) : nullptr;
                FUN_1427b84d0(arpResult, cellVisData);
                FUN_1427ad0a0(*arpResult, tome);
            } else {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, tome, true);
            }
        }
        FUN_141cc5dc0(&instream);
    }

    DAT_146a8c9c0 = scope.saved;
}
}   // namespace f4m_1427b6540

// @f4 0x1427b66c0
namespace f4m_1427b66c0 {
extern "C" void FUN_1427acfe0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14066b650 {
    volatile long refCount;
};

extern "C" void FUN_1427b66c0(RefCounted_14066b650** self)
{
    RefCounted_14066b650* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    FUN_1427acfe0(obj);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_1427b66c0

// @f4 0x1427b6730
namespace f4m_1427b6730 {
// True when there is no object, or its first field is 1.
bool FUN_1427b6730(void* context, const uint32_t* const* holder)
{
    const uint32_t* object = *holder;
    if (!object || *object == 1) {
        return true;
    }
    return false;
}
}   // namespace f4m_1427b6730

// @f4 0x1427b67f0
namespace f4m_1427b67f0 {
struct TaskQueue;

struct TaskOwner {
    TaskQueue* GetQueue() { return reinterpret_cast<TaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x2600); }
};

// Hands each drained task back to its owner.
struct DrainFunctor {
    TaskOwner* owner;
};

struct TaskQueue {
    void FUN_1427b7380(DrainFunctor& functor);
};

class TaskManager {
public:
    virtual ~TaskManager();
    virtual void Slot01();

    TaskOwner* GetOwner() { return reinterpret_cast<TaskOwner*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern TaskManager* DAT_145975e20;
extern uint32_t DAT_14671ed74;

bool FUN_141b7d3d0(uint32_t key, void*& value);

// Shuts the task manager down: drains all 32 queues, unregisters it and destroys the singleton.
void FUN_1427b67f0()
{
    DAT_145975e20->Slot01();
    DrainFunctor functor = { DAT_145975e20->GetOwner() };
    TaskQueue* queue = functor.owner->GetQueue();
    for (int i = 0; i < 32; ++i) {
        queue->FUN_1427b7380(functor);
    }
    void* removed;
    FUN_141b7d3d0(DAT_14671ed74, removed);
    if (DAT_145975e20) {
        DAT_145975e20->~TaskManager();
        DAT_145975e20 = 0;
    }
}
}   // namespace f4m_1427b67f0

// @f4 0x1427b6880
namespace f4m_1427b6880 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern void* FUN_141b7db90(unsigned int aSize);
extern void FUN_141b7dbe0(void* apPtr);

template <class T>
struct BSTAtomicValue
{
    typedef volatile long AtomicLong;
    T value;

    unsigned int compareExchange(T aExpected, T aDesired)
    {
        return _InterlockedCompareExchange(reinterpret_cast<AtomicLong*>(&value), aDesired, aExpected);
    }

    void releaseWriter(T aDesired)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<AtomicLong*>(&value), aDesired);
    }

    void decrement()
    {
        _InterlockedDecrement(reinterpret_cast<AtomicLong*>(&value));
    }

    void increment()
    {
        _InterlockedIncrement(reinterpret_cast<AtomicLong*>(&value));
    }
};

struct BSSafeSleep
{
    unsigned int uiAttempts;

    BSSafeSleep()
        : uiAttempts(0)
    {
    }

    void wait()
    {
        if (uiAttempts < 10000)
        {
            ++uiAttempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer()
        : pPtr(0)
    {
    }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1,
        kBusy = 6
    };

    struct FileID;
}

extern void FUN_141b6efb0(BSResource::FileID* self, unsigned int aFile, unsigned int aExt);

namespace BSResource
{
    struct FileID
    {
        FileID()
        {
        }

        FileID(unsigned int aFile, unsigned int aExt)
        {
            FUN_141b6efb0(this, aFile, aExt);
        }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID()
        {
        }

        ID(unsigned int aFile, unsigned int aExt, unsigned int aDir)
            : FileID(aFile, aExt),
              uiDir(aDir)
        {
        }

        unsigned int uiDir;
    };

    class Stream;
}

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* pPtr;
};

namespace BSResource
{

    namespace SDirectory2
    {
        class Cursor;

        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apPtr) throw();
        };

        struct ReaderHandlePolicy : public HandlePolicy
        {
        };

        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
        bool Exists(Cursor& arCursor, const ID& arID) throw();
        bool FUN_141b71b00(Cursor& arCursor, BSTSmartPointer<Stream>& arStream);
    }

    struct EntryBase;
    void FUN_141b6cfb0(EntryBase* self, const ID& arID);

    struct EntryBase
    {
        explicit EntryBase(const ID& arID) throw()
        {
            FUN_141b6cfb0(this, arID);
        }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        BSTSmartPointer<Stream> spStream;
    };

    template <class Storage, class Args>
    class Entry : public EntryBase
    {
    public:
        Entry(const ID& arID) throw()
            : EntryBase(arID),
              pNext(0),
              Data(),
              uiUserFlags(0)
        {
        }

        static void* operator new(size_t aSize) throw()
        {
            return MemoryManager::Instance().Allocate(aSize, 0, false);
        }

        Entry* pNext;
        Storage Data;
        unsigned int uiUserFlags;
    };

    struct DAP
    {
    };

    template <class T>
    class EntryDB;

    template <class D, class T>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class S, class A, class Policy, int Count>
    struct EntryCacheTraits
    {
        typedef Entry<S, A> EntryType;
    };

    template <class Traits>
    class REntryCache
    {
    public:
        typedef typename Traits::EntryType EntryType;

        EntryType* AcquireIfExist(const ID& arID);

        void AcquireReadCtrl(BSSafeSleep& arSleeper)
        {
            unsigned int uiPrior = Ctrl.value;
            for (;;)
            {
                uiPrior &= 0x7fffffffu;
                const unsigned int uiExpected = uiPrior;
                const unsigned int uiDesired = uiPrior + 1;
                const unsigned int uiObserved = Ctrl.compareExchange(uiExpected, uiDesired);
                if (uiObserved == uiExpected)
                    break;
                if (uiObserved & 0x80000000u)
                {
                    arSleeper.wait();
                    uiPrior = Ctrl.value;
                    continue;
                }
                uiPrior = uiObserved;
            }
        }

        bool TryAcquireWriteOrResetCtrl(BSSafeSleep& arSleeper)
        {
            bool bAcquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
            if (!bAcquired)
            {
                Ctrl.decrement();
                arSleeper.wait();
            }
            else
            {
                _mm_mfence();
            }
            return bAcquired;
        }

        static void insert(EntryType** appSlots, unsigned int aCount, EntryType* apEntry)
        {
            unsigned int uiMask = aCount - 1;
            unsigned int uiIndex = uiMask & apEntry->NameID.uiFile;
            unsigned int uiLeft = uiMask;
            do
            {
                if (!appSlots[uiIndex])
                {
                    appSlots[uiIndex] = apEntry;
                    uiLeft = 1;
                }
                else
                {
                    uiIndex = (uiIndex * 5 + 1) & uiMask;
                }
            } while (--uiLeft);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        EntryType** ppTable;
        unsigned int uiTableSize;
        unsigned int uiTombstoneCount;
        unsigned int uiActive;
        unsigned int uiMaxActive;
        unsigned int uiMisses;
    };
}

template <>
class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>
{
public:
    ~BSTSmartPointer() throw()
    {
        BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr);
    }

    BSResource::SDirectory2::Cursor* pPtr;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits
        {
            struct ArgsType
            {
            };
        };
    }
}

namespace BSResource
{
    template <>
    struct EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >
    {
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits DBTraitsType;
        typedef BSPrecomputedVisibility::BSVisDB::DBTraits::ArgsType ArgsType;
        typedef BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
        struct CArgs;
    };
}

typedef BSResource::EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<
        BSPrecomputedVisibility::BSVisDB::DBTraits,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> VisCacheTraits;
typedef VisCacheTraits::EntryType VisEntry;
typedef BSResource::REntryCache<VisCacheTraits> VisCache;

struct VisAcquireFunc
{
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    explicit VisAcquireFunc(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    void operator()(VisEntry& arEntry) const
    {
        BSResource::SDirectory2::FUN_141b71b00(*spReader.pPtr, arEntry.spStream);
    }
};

extern VisEntry DAT_1436cb108;
extern VisEntry** FUN_1427bb3b0(VisCache* self, const BSResource::ID& arID, VisEntry* apTombstone);
extern VisEntry* FUN_1427b90e0(VisCache* self, const BSResource::ID& arID);
extern void FUN_1427ba730(VisCache* self);

// Same-TU REntryCache::Acquire<lambda> instantiation (0x1427b6f50): written as a file-scope free function with explicit
// self pointer because the game instantiates it on Request's local lambda closure (no stable decorated name), and the
// compiler needs its body in-unit to prove the closure at [rsp+0x70] does not escape so DBTraits::ArgsType shares [rsp+0x70].
// @f4-second-body 0x1427b6f50
VisEntry* FUN_1427b6f50(VisCache* self, const BSResource::ID& arID, const VisAcquireFunc& arFunctor) throw()
{
    VisEntry* pResult = 0;
    BSSafeSleep kSpins;
    do
    {
        self->AcquireReadCtrl(kSpins);
        VisEntry** ppSlot = FUN_1427bb3b0(self, arID, &DAT_1436cb108);
        VisEntry* pOld = 0;
        unsigned int uiReused = 0;
        if (ppSlot)
        {
            pOld = *ppSlot;
            uiReused = pOld == &DAT_1436cb108;
        }
        if (!uiReused && pOld)
        {
            pOld->Ctrl.increment();
            pResult = pOld;
            _mm_mfence();
            self->Ctrl.decrement();
        }
        else if (ppSlot && self->uiActive + 1 < self->uiMaxActive)
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            pResult = FUN_1427b90e0(self, arID);
            arFunctor(*pResult);
            if (self->uiTableSize > 32 && self->uiTombstoneCount > self->uiTableSize / 2)
            {
                FUN_1427ba730(self);
                VisCache::insert(self->ppTable, self->uiTableSize, pResult);
            }
            else
            {
                *ppSlot = pResult;
                self->uiTombstoneCount -= uiReused;
            }
            ++self->uiActive;
            ++self->uiMisses;
            self->Ctrl.releaseWriter(0);
        }
        else
        {
            if (!self->TryAcquireWriteOrResetCtrl(kSpins))
                continue;
            const unsigned int uiOldSize = self->uiTableSize;
            const unsigned int uiCount = uiOldSize << 1;
            VisEntry** ppSlots = static_cast<VisEntry**>(
                FUN_141b7db90(uiCount * static_cast<unsigned int>(sizeof(VisEntry*))));
            memset(ppSlots, 0, static_cast<size_t>(uiCount) * sizeof(*ppSlots));
            for (unsigned int i = 0; i < self->uiTableSize; ++i)
            {
                VisEntry* const& pCur = self->ppTable[i];
                if (pCur && pCur != &DAT_1436cb108)
                    VisCache::insert(ppSlots, uiCount, pCur);
            }
            pResult = new VisEntry(arID);
            arFunctor(*pResult);
            VisCache::insert(ppSlots, uiCount, pResult);
            FUN_141b7dbe0(self->ppTable);
            self->uiTableSize = uiCount;
            self->ppTable = ppSlots;
            self->uiTombstoneCount = 0;
            unsigned int uiLimit = uiCount * 2 / 3;
            self->uiMaxActive = uiLimit < 16 ? 16 : uiLimit;
            ++self->uiActive;
            ++self->uiMisses;
            self->Ctrl.releaseWriter(0);
        }
    } while (!pResult);
    return pResult;
}

extern void (*DAT_1436d8c38)();

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(E* apRhs);
        E* pEntry;
    };

    class EntryDBBaseUtil
    {
    public:
        enum RequestAction
        {
            kActionNone = 0,
            kActionLoad = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;
    };

    template <class Traits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<typename Traits::DBTraitsType> > HandleType;

        ErrorCode QueueToStreamer(const char* apNameText,
                                  EntryType* apEntry,
                                  unsigned int aPriority,
                                  const typename Traits::ArgsType& arUserArgs);

        ErrorCode RequestEntry(const char* apNameText,
                               EntryType* apEntry,
                               const typename Traits::ArgsType& arArgs,
                               HandleType& arResult,
                               unsigned int aPriority)
        {
            RequestAction eAction = kActionNone;
            ErrorCode eError = RequestEntryAction(apEntry, eAction, aPriority);
            arResult = apEntry;
            if (eAction == kActionLoad)
                eError = QueueToStreamer(apNameText, apEntry, aPriority, arArgs);
            return eError;
        }

        unsigned char baseData[0x80];
        REntryCache<EntryCacheTraits<
            typename Traits::DataType,
            typename Traits::CArgs,
            DAP,
            64> > ECache;
    };

    template <>
    class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<
            BSPrecomputedVisibility::BSVisDB::DBTraits,
            EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > TraitsType;
        typedef Entry<TraitsType::DataType, TraitsType::CArgs> EntryType;

        unsigned char dbHeader[0x100];
        EntryDBBase<TraitsType> kBase;
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisEntryDB;
typedef BSResource::RHandleType<VisEntry, VisEntryDB> VisHandle;

extern unsigned int DAT_14671ed74;
extern VisEntryDB* DAT_145975e20;

namespace BSPrecomputedVisibility
{
    namespace BSVisDB
    {
        // src: PC_PDB_2019 0x1427b6880
        BSResource::ErrorCode Request(const BSResource::ID& arNameID,
                                      VisHandle& arResult,
                                      unsigned int aPriority)
        {
            BSResource::ID lvID(arNameID.uiFile, DAT_14671ed74, arNameID.uiDir);
            BSResource::ErrorCode eResult = BSResource::kNotExist;
            VisEntryDB* pDB = DAT_145975e20;
            VisEntry* pEntry = pDB->kBase.ECache.AcquireIfExist(lvID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader =
                    BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*spReader.pPtr, lvID))
                    pEntry = FUN_1427b6f50(&pDB->kBase.ECache, lvID, VisAcquireFunc(spReader));
            }
            if (pEntry)
            {
                if (arResult.pEntry == pEntry)
                    arResult = 0;
                DBTraits::ArgsType kArgs;
                eResult = pDB->kBase.RequestEntry(0, pEntry, kArgs, arResult, aPriority);
                if (eResult == BSResource::kBusy)
                    DAT_1436d8c38();
            }
            return eResult;
        }
    }
}
}   // namespace f4m_1427b6880

// @f4 0x1427b69c0
namespace f4m_1427b69c0 {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

extern char DAT_142d023b0[];
unsigned __int64 FUN_141b7cd40(void*, unsigned int, unsigned __int64, void*);
void FUN_141b6f0e0(void*, unsigned __int64);
void FUN_1427b6880(void*, unsigned __int64, unsigned int);

void FUN_1427b69c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm128 kLocalm128;
	Localm118 kLocalm118;
	unsigned __int64 r0 = FUN_141b7cd40(&kLocalm118, 0x104, auiArg0, DAT_142d023b0);
	kLocalm118.u108 = r0;
	FUN_141b6f0e0(&kLocalm128, r0);
	FUN_1427b6880(&kLocalm128, auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_1427b69c0

// @f4 0x1427b6a30
namespace f4m_1427b6a30 {
struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
enum ErrorCode
{
    E_NONE = 0,
    E_NOT_EXIST = 1
};

struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;

    FileID(uint32_t auiFile, uint32_t auiExt) throw();
};

struct ID : public FileID
{
    uint32_t uiDir;

    ID(uint32_t auiDir, uint32_t auiFile, uint32_t auiExt)
        : FileID(auiFile, auiExt), uiDir(auiDir)
    {
    }
};

struct DAP;
class Stream;

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    typedef Traits DBTraitsType;
    struct CArgs;
};

template <typename Data, typename Args>
class Entry
{
public:
    uint64_t unk00;
    uint64_t unk08;
    void* pStream;
};

template <typename EntryType, typename DBType>
class RHandleType
{
public:
    EntryType* pEntry;

    RHandleType& operator=(EntryType* apEntry) throw();
};

namespace SDirectory2
{
class Cursor;
struct HandlePolicy
{
    static void ReleaseReader(Cursor* apCursor) throw();
};
struct ReaderHandlePolicy
{
    static void Release(Cursor* apCursor) throw() { HandlePolicy::ReleaseReader(apCursor); }
};
bool Exists(Cursor& arCursor, const ID& arID) throw();
} // namespace SDirectory2
} // namespace BSResource

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(pObject); }
    T& operator*() const { return *pObject; }
    T* pObject;
};

namespace BSResource
{
namespace SDirectory2
{
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream) throw();
} // namespace SDirectory2
} // namespace BSResource

namespace BSPrecomputedVisibility
{
class CellVisibilityData;

namespace BSVisDB
{
struct DBTraits
{
    typedef BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount> DataType;
    struct ArgsType
    {
        // Q14: empty user constructor prevents zero-initialization of the empty ArgsType temporary.
        ArgsType() {}
    };
};

typedef BSResource::Entry<
    BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
    BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>
    VisEntry;

typedef BSResource::RHandleType<VisEntry, BSResource::EntryDB<DBTraits> > VisHandle;

BSResource::ErrorCode Demand(const BSResource::ID& arNameID, VisHandle& arResult);
} // namespace BSVisDB
} // namespace BSPrecomputedVisibility

class lambda_fdd9da55a7f0aab0873dd2156f6b52fd
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& spReader;

    lambda_fdd9da55a7f0aab0873dd2156f6b52fd(
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader)
        : spReader(arReader)
    {
    }

    template <typename EntryType>
    void operator()(const EntryType& arEntry) const
    {
        BSResource::SDirectory2::Retrieve(
            *spReader,
            *reinterpret_cast<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>*>(
                const_cast<void**>(&arEntry.pStream)));
    }
};

namespace BSResource
{
template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
struct EntryCacheTraits;

template <typename CacheTraits>
class REntryCache;

template <typename Data, typename Args, typename AllocPolicy, unsigned int Size>
class REntryCache<EntryCacheTraits<Data, Args, AllocPolicy, Size> >
{
public:
    typedef Entry<Data, Args> EntryType;

    EntryType* AcquireIfExist(const ID& arID) throw();
    EntryType* Create(const ID& arID) throw();

    // Q14: header template definition visible in the TU (as in REntryCache.h) so interprocedural alias analysis
    // proves arFunctor does not escape and coalesces the closure with ArgsType in the rcx home slot.
    template <typename Functor>
    EntryType* Acquire(const ID& arID, const Functor& arFunctor) throw()
    {
        while ((uiCtrl & 0x80000000u) != 0)
        {
            EntryType** ppEarly = Search(arID, 0);
            if (ppEarly && *ppEarly)
            {
                return *ppEarly;
            }
        }
        EntryType** ppSlot = Search(arID, 0);
        if (ppSlot && *ppSlot)
        {
            return *ppSlot;
        }
        if (uiCount + 1 >= uiCapacity)
        {
            EntryType* pFallback = Create(arID);
            if (pFallback)
            {
                arFunctor(*pFallback);
                return pFallback;
            }
        }
        EntryType* pEntry = Create(arID);
        if (pEntry)
        {
            arFunctor(*pEntry);
            return pEntry;
        }
        ppSlot = Search(arID, 0);
        if (ppSlot && *ppSlot)
        {
            arFunctor(**ppSlot);
            return *ppSlot;
        }
        return 0;
    }

    uint32_t uiCtrl;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiCount;
    uint32_t uiCapacity;

private:
    EntryType** Search(const ID& arID, const EntryType* const apSentinel) const throw();
};

template <typename DBTraitsType>
class EntryDBBase
{
public:
    typedef typename DBTraitsType::DBTraitsType Traits;
    typedef typename Traits::DataType DataType;
    typedef typename Traits::ArgsType ArgsType;
    typedef Entry<DataType, typename DBTraitsType::CArgs> EntryType;
    typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;
    typedef REntryCache<EntryCacheTraits<DataType, typename DBTraitsType::CArgs, DAP, 64> > CacheType;

    uint64_t unk00;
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
    CacheType cache;

protected:
    friend ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(const ID& arNameID, BSPrecomputedVisibility::BSVisDB::VisHandle& arResult);

    ErrorCode DemandEntry(
        const char* apName,
        EntryType* apEntry,
        HandleType& arResult,
        const ArgsType& arArgs,
        bool abTryCreateOnFail) throw();
};

template <typename Traits>
class EntryDB
{
public:
    typedef EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > BaseType;

    uint64_t unk00;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    BaseType base;
};
} // namespace BSResource

extern "C" {
extern uint32_t DAT_14671ed74;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;
}

// src: PC_PDB_2019 0x1427b6a30
BSResource::ErrorCode BSPrecomputedVisibility::BSVisDB::Demand(
    const BSResource::ID& arNameID,
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<
                BSPrecomputedVisibility::BSVisDB::DBTraits,
                BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >& arResult)
{
    // Q14: initializing eError before AcquireIfExist keeps E_NOT_EXIST live into the early return so the register
    // allocator selects rcx rather than rax for &spReader before Acquire.
    BSResource::ErrorCode eError = BSResource::E_NOT_EXIST;
    BSResource::ID lvID(arNameID.uiDir, arNameID.uiFile, DAT_14671ed74);
    BSResource::EntryDB<DBTraits>* pDB = DAT_145975e20;
    VisEntry* pEntry = pDB->base.cache.AcquireIfExist(lvID);
    if (!pEntry)
    {
        BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> spReader(
            BSResource::SDirectory2::GetReader());
        if (BSResource::SDirectory2::Exists(*spReader, lvID))
        {
            pEntry = pDB->base.cache.Acquire(lvID, lambda_fdd9da55a7f0aab0873dd2156f6b52fd(spReader));
        }
    }
    if (pEntry)
    {
        if (arResult.pEntry == pEntry)
        {
            arResult = 0;
        }
        eError = pDB->base.DemandEntry(0, pEntry, arResult, DBTraits::ArgsType(), false);
    }
    return eError;
}
}   // namespace f4m_1427b6a30

// @f4 0x1427b6b20
namespace f4m_1427b6b20 {
struct Localm118;
struct Localm128;

struct Localm118
{
	char pad00[0x108];
	unsigned __int64 u108;
};

struct Localm128
{
	char pad00[0x10];
};

extern char DAT_142d023b0[];
unsigned __int64 FUN_141b7cd40(void*, unsigned int, unsigned __int64, void*);
void FUN_141b6f0e0(void*, unsigned __int64);
void FUN_1427b6a30(void*, unsigned __int64);

void FUN_1427b6b20(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Localm128 kLocalm128;
	Localm118 kLocalm118;
	unsigned __int64 r0 = FUN_141b7cd40(&kLocalm118, 0x104, auiArg0, DAT_142d023b0);
	kLocalm118.u108 = r0;
	FUN_141b6f0e0(&kLocalm128, r0);
	FUN_1427b6a30(&kLocalm128, auiArg1);
}
}   // namespace f4m_1427b6b20

// @f4 0x1427b6bc0
namespace f4m_1427b6bc0 {
namespace BSResource {

struct FileID_1427b6bc0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1427b6bc0 : public FileID_1427b6bc0 {
    uint32_t uiDir;
};

struct Entry_1427b6bc0 {
    ID_1427b6bc0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1427b6bc0 {
    volatile long v;
    explicit VolInt_1427b6bc0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb108;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1427b6bc0* FUN_1427b90e0(void* self, const BSResource::ID_1427b6bc0& arID);
extern void FUN_1427ba730(void* self);
extern BSResource::Entry_1427b6bc0** FUN_1427bb3b0(void* self, const BSResource::ID_1427b6bc0& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_1427b6bc0& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_1427b6bc0 {
    volatile long lock;
    uint32_t pad04;
    Entry_1427b6bc0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1427b6bc0 expected(cur);
        VolInt_1427b6bc0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_1427b6bc0 exp2(cur);
            VolInt_1427b6bc0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1427b6bc0 desired((long)0x80000000);
        VolInt_1427b6bc0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_1427b6bc0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1427b6bc0** table, uint32_t cap, Entry_1427b6bc0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_1427b6bc0* Acquire(const ID_1427b6bc0& arID, void (&arFunctor)(const Entry_1427b6bc0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1427b6bc0
Entry_1427b6bc0* REntryCache_1427b6bc0::Acquire(const ID_1427b6bc0& arID, void (&arFunctor)(const Entry_1427b6bc0&)) {
    Entry_1427b6bc0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1427b6bc0** ppSlot = FUN_1427bb3b0(this, arID, &DAT_1436cb108);
        if (ppSlot) {
            Entry_1427b6bc0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1427b6bc0*)&DAT_1436cb108);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_1427b90e0(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_1427ba730(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_1427b6bc0** newTable = (Entry_1427b6bc0**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1427b6bc0* e = pTable[i];
                if (e && e != (Entry_1427b6bc0*)&DAT_1436cb108) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1427b6bc0* e = (Entry_1427b6bc0*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_1427b6bc0), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_1427b6bc0

// @f4 0x1427b6f50
namespace f4m_1427b6f50 {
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
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
};
namespace BSPrecomputedVisibility {
class CellVisibilityData;
namespace BSVisDB {
struct DBTraits;
}
} // namespace BSPrecomputedVisibility
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>,
    EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
                  EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_fdd9da55a7f0aab0873dd2156f6b52fd {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436cb108;
ResourceEntry **FUN_1427bb3b0(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_1427b90e0(Cache *, const ID &);
void FUN_1427ba730(Cache *);

// src: PC_PDB_2019 0x1427b6f50
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_fdd9da55a7f0aab0873dd2156f6b52fd>(
    const ID &arID, const lambda_fdd9da55a7f0aab0873dd2156f6b52fd &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_1427bb3b0(this, arID, &DAT_1436cb108);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb108;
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
      result = FUN_1427b90e0(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_1427ba730(this);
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
        if (old && old != &DAT_1436cb108)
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
}   // namespace f4m_1427b6f50

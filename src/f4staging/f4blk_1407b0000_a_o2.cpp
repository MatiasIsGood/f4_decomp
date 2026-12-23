// src/f4staging/f4blk_1407b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1407ba2a0
namespace f4m_1407ba2a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ba2a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ba2a0

// @f4 0x1407ba320
namespace f4m_1407ba320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ba320(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ba320

// @f4 0x1407ba3b0
namespace f4m_1407ba3b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407ba3b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407ba3b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407ba3b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407ba3b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407ba3b0(void* context, Entry1407ba3b0** item)
{
    EntryManager1407ba3b0* manager = DAT_1438ccfd0;
    Entry1407ba3b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407ba3b0

// @f4 0x1407ba400
namespace f4m_1407ba400 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ba400(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ba400

// @f4 0x1407ba480
namespace f4m_1407ba480 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407ba480(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ba480

// @f4 0x1407ba4a0
namespace f4m_1407ba4a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407ba4a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ba4a0

// @f4 0x1407ba5c0
namespace f4m_1407ba5c0 {
void FUN_1407bcdb0(void* apA, void* apB);
void FUN_1407bd250(void* apA, void* apB, void* apC);

void FUN_1407ba5c0(void** apThis, void* apA, void* apB)
{
	FUN_1407bcdb0(apThis[1], apB);
	FUN_1407bd250(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407ba5c0

// @f4 0x1407ba620
namespace f4m_1407ba620 {
struct ObjectPair {
    void* field_0;
    void* field_8;
};

extern void FUN_1407bcdb0(void* object, void* value);
extern void* FUN_1407bd010(void* first, void* key, void* second);

void* FUN_1407ba620(ObjectPair* object, void* key, void* value) {
    FUN_1407bcdb0(object->field_8, value);
    return FUN_1407bd010(object->field_0, key, object->field_8);
}
}   // namespace f4m_1407ba620

// @f4 0x1407ba680
namespace f4m_1407ba680 {
void FUN_1407bcdb0(void* first, void* second);

uint32_t FUN_1407ba680(void* self, void* arg1, void* arg2)
{
    FUN_1407bcdb0(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_1407ba680

// @f4 0x1407ba6c0
namespace f4m_1407ba6c0 {
struct Database;
struct RecordSet;
struct RecordQuery;
struct RecordData;

// Pair of the database and the record set it fills.
struct RecordWriter
{
    Database* database;
    RecordSet* records;  // 0x08

    void FUN_1407ba6c0(RecordQuery* query, RecordData* data);
};

void FUN_1407bcdb0(RecordSet* records, RecordData* data);
void FUN_1407bd190(Database* database, RecordQuery* query, RecordSet* records);

// Adds the data to the record set, then stores the set in the database for the query.
void RecordWriter::FUN_1407ba6c0(RecordQuery* query, RecordData* data)
{
    FUN_1407bcdb0(records, data);
    FUN_1407bd190(database, query, records);
}
}   // namespace f4m_1407ba6c0

// @f4 0x1407ba720
namespace f4m_1407ba720 {
uint64_t FUN_1407bcdb0(uint64_t, uint64_t);

uint32_t FUN_1407ba720(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_1407bcdb0(value1, arg3);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    if (!(value6 == 0)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        if (!(value7 == 0)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value7);
            if (!(value9 != value8)) {
                *reinterpret_cast<uint32_t*>(value4 + 0x8) = (*reinterpret_cast<const uint32_t*>(value4 + 0x8) + 1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1407ba720

// @f4 0x1407ba780
namespace f4m_1407ba780 {
namespace BSResource {

struct FileID_1407ba780 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1407ba780 : public FileID_1407ba780 {
    uint32_t uiDir;
};

struct Entry_1407ba780 {
    ID_1407ba780 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1407ba780 {
    volatile long v;
    explicit VolInt_1407ba780(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4fc4;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1407ba780* FUN_1407bdea0(void* self, const BSResource::ID_1407ba780& arID);
extern void FUN_1407bfb40(void* self);
extern BSResource::Entry_1407ba780** FUN_1407c08d0(void* self, const BSResource::ID_1407ba780& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_1407ba780& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_1407ba780 {
    volatile long lock;
    uint32_t pad04;
    Entry_1407ba780** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1407ba780 expected(cur);
        VolInt_1407ba780 desired(cur + 1);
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
            VolInt_1407ba780 exp2(cur);
            VolInt_1407ba780 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1407ba780 desired((long)0x80000000);
        VolInt_1407ba780 expected(1);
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
        VolInt_1407ba780 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1407ba780** table, uint32_t cap, Entry_1407ba780* entry) {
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

    Entry_1407ba780* Acquire(const ID_1407ba780& arID, void (&arFunctor)(const Entry_1407ba780&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407ba780
Entry_1407ba780* REntryCache_1407ba780::Acquire(const ID_1407ba780& arID, void (&arFunctor)(const Entry_1407ba780&)) {
    Entry_1407ba780* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1407ba780** ppSlot = FUN_1407c08d0(this, arID, &DAT_1436d4fc4);
        if (ppSlot) {
            Entry_1407ba780* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1407ba780*)&DAT_1436d4fc4);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_1407bdea0(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_1407bfb40(this);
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
            Entry_1407ba780** newTable = (Entry_1407ba780**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1407ba780* e = pTable[i];
                if (e && e != (Entry_1407ba780*)&DAT_1436d4fc4) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1407ba780* e = (Entry_1407ba780*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_1407ba780), 0, false);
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
}   // namespace f4m_1407ba780

// @f4 0x1407bab10
namespace f4m_1407bab10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace anon_1407bab10 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* FUN_141b6cfb0(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void FUN_1407bfb40(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            FUN_141b6cfb0(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_1407bab10::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSTerrainChunk*,
    BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407bab10;

extern "C" CacheTraits_1407bab10::TEntry DAT_1436d4fc4;

namespace anon_1407bab10 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407bab10::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_1407bab10::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407bab10::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407bab10> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407bab10
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1436d4fc4);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4fc4);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        FUN_1407bfb40(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436d4fc4) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_1407bab10
}   // namespace f4m_1407bab10

// @f4 0x1407baed0
namespace f4m_1407baed0 {
struct Resource;
struct ResourceKey;
struct ResourceIndex;
struct ResourceDatabase
{
    ResourceIndex* Index()
    {
        return reinterpret_cast<ResourceIndex*>(reinterpret_cast<char*>(this) + 0x80);
    }
};

struct ReleaseQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct ReleaseBuckets
{
    ReleaseQueue buckets[128];
    volatile uint32_t step;
};

struct ResourceManager
{
    ReleaseBuckets& Releases()
    {
        return *reinterpret_cast<ReleaseBuckets*>(reinterpret_cast<char*>(this) + 0x13700);
    }
};

struct Lookup
{
    const ResourceKey* key;
    Resource** result;
};

extern ResourceManager* DAT_145a40070;
void FUN_1407bb200(ResourceIndex* index, const Lookup* lookup);
bool FUN_141b6e100(Resource* resource);
void FUN_14010b510(ReleaseQueue* queue, Resource* resource);

void FUN_1407baed0(ResourceDatabase* database, const ResourceKey* key)
{
    Resource* result = 0;
    Lookup lookup = { key, &result };
    FUN_1407bb200(database->Index(), &lookup);
    Resource* resource = result;
    if (resource)
    {
        ResourceManager* manager = DAT_145a40070;
        if (FUN_141b6e100(resource))
        {
            ReleaseBuckets& releases = manager->Releases();
            uint32_t previousBucket = releases.step + 127;
            previousBucket &= 127;
            FUN_14010b510(&releases.buckets[previousBucket], resource);
        }
    }
}
}   // namespace f4m_1407baed0

// @f4 0x1407baf50
namespace f4m_1407baf50 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void FUN_1407bb150(ResourceIndex* index, LookupRequest* request);
bool FUN_141b6e100(Resource* resource);
void FUN_14010b510(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void FUN_1407a94a0(const ResourceKey& key);
};

void ResourceCollection::FUN_1407a94a0(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    FUN_1407bb150(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (FUN_141b6e100(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            FUN_14010b510(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407baf50

// @f4 0x1407bafd0
namespace f4m_1407bafd0 {
// src: PC_PDB_2019 0x1407bb0d0

struct Resource;
struct ResourceKey;
struct ResourceIndex { uint32_t readerState; };
struct LookupRequest { const ResourceKey& key; Resource*& found; };
struct DeferredQueue { uint32_t lock; Resource* first; Resource** tail; };
struct ResourceManager {
    uint8_t managerData[0x13700];
    DeferredQueue deferred[128];
    volatile uint32_t currentQueue;
};
extern ResourceManager* DAT_145a40070;
void FUN_1407bb2b0(ResourceIndex* index, LookupRequest* request);
bool FUN_141b6e100(Resource* resource);
void FUN_14010b510(DeferredQueue* queue, Resource* resource);

struct ResourceCollection {
    uint8_t collectionData[0x80];
    ResourceIndex index;
    void FUN_1407a94a0(const ResourceKey& key);
};

void ResourceCollection::FUN_1407a94a0(const ResourceKey& key) {
    Resource* resource = 0;
    LookupRequest request = {key, resource};
    FUN_1407bb2b0(&index, &request);
    Resource* found = resource;
    if (found) {
        ResourceManager* manager = DAT_145a40070;
        if (FUN_141b6e100(found)) {
            uint32_t previousQueue = manager->currentQueue + 0x7f;
            previousQueue &= 0x7f;
            FUN_14010b510(&manager->deferred[previousQueue], found);
        }
    }
}
}   // namespace f4m_1407bafd0

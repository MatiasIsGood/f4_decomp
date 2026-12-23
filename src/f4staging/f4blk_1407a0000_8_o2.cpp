// src/f4staging/f4blk_1407a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1407a8060
namespace f4m_1407a8060 {
// addr: 0x1407a7fc0
// src: PC_PDB_2019 0x1407a7fc0

// src: reasoned name
extern bool FUN_141b6e100(void *entry);
extern void *DAT_145a077c8;

struct EntryQueue1407a7fc0
{
    void FUN_14010b3d0(void *entry);
    void *head;
    void *tail;
    void *lock;
};

// A ring of 128 release queues of 24 bytes each, followed by the current ring index.
struct DB1407a7fc0
{
    char pad[0x14700];
    EntryQueue1407a7fc0 queues[128];
    volatile uint32_t current;
};

struct FindEntry1407a7fc0
{
    char *key;
    void **result;
};

struct EntryLock1407a7fc0
{
    void FUN_1407a97e0(FindEntry1407a7fc0 *functor);
};

// BGSDistantObjectBlock::DisableBlockVisibility
void FUN_1407a8060()
{
    void *entry = 0;
    char key;
    FindEntry1407a7fc0 functor;
    functor.key = &key;
    functor.result = &entry;
    ((EntryLock1407a7fc0 *)((char *)DAT_145a077c8 + 0x180))->FUN_1407a97e0(&functor);
    void *found = entry;
    if (found) {
        void *owner = DAT_145a077c8;
        if (FUN_141b6e100(found)) {
            // The released entry goes to the previous slot of the ring.
            DB1407a7fc0 *db = (DB1407a7fc0 *)owner;
            uint32_t prev = db->current + 127;
            uint64_t idx = prev & 127;
            ((EntryQueue1407a7fc0 *)&((uint64_t *)owner)[(idx << 1) + idx + 0x28e0])->FUN_14010b3d0(found);
        }
    }
}
}   // namespace f4m_1407a8060

// @f4 0x1407a8100
namespace f4m_1407a8100 {
extern unsigned char DAT_145a077c8[];
void FUN_14010b3d0(__int64, __int64);
void FUN_1407a9730(__int64, __int64);
void FUN_1407a9d90(__int64, __int64);
unsigned char FUN_141b6e100(__int64);

struct EntryQueue_1407a8100
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct EntryQueueRing_1407a8100
{
    EntryQueue_1407a8100 maQueues[128];   // +0x000
    uint32_t uiHead;                      // +0xc00

    EntryQueue_1407a8100* GetPrevQueue()
    {
        // Q14: the slot is written as x ^ (x & ~0x7f) rather than x & 0x7f, which keeps the game's add 0x7f instead of a decrement
        unsigned int uiNext = uiHead + 0x7f;
        return &maQueues[uiNext ^ (uiNext & ~0x7fu)];
    }
};

struct DB_145a40070
{
    uint8_t pad0[0x14700];
    EntryQueueRing_1407a8100 kRing;       // +0x14700
};

class BGSDistantObjectBlock
{
public:
    static void SetMapMode(bool abSet);
};

// src: PC_PDB_2019 0x1407a8100
void BGSDistantObjectBlock::SetMapMode(bool abSet)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v_lh2;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1047;
    __int64 v1057;
    __int64 v1062;

    v1003 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    bool flag = abSet;
    v1004 = (__int64)128;
    v1005 = (__int64)(v1003 + (__int64)256);
    v_lh2 = (__int64)(v1005);
    v1006 = (__int64)(v1005 + (__int64)83456);
    do {
        v1007 = (__int64)((__int64)&v_lh2);
        v1008 = (__int64)(v1006);
        FUN_1407a9d90((__int64)(v1008), (__int64)(v1007));
        v1004 = (__int64)(v1004 - (__int64)1);
    } while (v1004 != (__int64)0);

    v1022 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
    v1023 = (__int64)((__int64)&flag);
    v1024 = (__int64)((__int64)&lframe);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1025 = (__int64)((__int64)&v_lh1);
    v1026 = (__int64)(v1022 + (__int64)384);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
    v_lh1 = (__int64)(v1004);
    FUN_1407a9730((__int64)(v1026), (__int64)(v1024));

    v1040 = (__int64)(v_lh1);
    if (v1040 != (__int64)0) {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_145a077c8));
        v1042 = (__int64)(v1040);
        v1047 = (unsigned char)FUN_141b6e100((__int64)(v1042));
        if (v1047 != (unsigned char)0) {
            DB_145a40070* pDB = (DB_145a40070*)v1041;
            v1057 = (__int64)(v1040);
            v1062 = (__int64)((__int64)pDB->kRing.GetPrevQueue());
            FUN_14010b3d0((__int64)(v1062), (__int64)(v1057));
        }
    }
    return;
}
}   // namespace f4m_1407a8100

// @f4 0x1407a81f0
namespace f4m_1407a81f0 {
struct Owner_1407a81f0
{
    char pad[0x40];
    uint32_t flags;             // 0x40
};

struct Manager_1407a81f0;

Manager_1407a81f0* FUN_1401e09a0();
void FUN_1428305c0(Manager_1407a81f0* manager, uint32_t id);
void FUN_142830640(Manager_1407a81f0* manager, uint32_t id);

struct Object_1407a81f0
{
    Owner_1407a81f0* owner;     // 0x00
    char pad08[8];
    uint32_t* ids;              // 0x10
    char pad18[8];
    uint32_t count;             // 0x20

    void FUN_1407a7d40(bool flag);
};

void FUN_1407a81f0(Object_1407a81f0* object, bool enable)
{
    if (object)
    {
        if (enable)
        {
            for (uint32_t i = 0; i < object->count; ++i)
            {
                uint32_t* ids = object->ids;
                FUN_1428305c0(FUN_1401e09a0(), ids[i]);
                object->FUN_1407a7d40((~(object->owner->flags >> 14)) & 1);
            }
        }
        else
        {
            for (uint32_t i = 0; i < object->count; ++i)
            {
                uint32_t* ids = object->ids;
                FUN_142830640(FUN_1401e09a0(), ids[i]);
            }
        }
    }
}
}   // namespace f4m_1407a81f0

// @f4 0x1407a82a0
namespace f4m_1407a82a0 {
void FUN_142830180(void* a, uint32_t b);
void* FUN_1401e09a0();
extern uint32_t DAT_145a077ac;

struct BlockIter {
    uint32_t* cur;
};

struct BlockArray {
    uint8_t pad0[16];
    uint32_t* data;
    uint8_t gap1[0x8];
    uint32_t count;
};

static __forceinline void Help_1(BlockIter it)
{
    FUN_142830180(FUN_1401e09a0(), *it.cur);
    ++DAT_145a077ac;
}

void FUN_1407a82a0(BlockArray* arr)
{
    BlockIter it;
    BlockIter last;
    it.cur = arr->count == 0 ? 0 : arr->data;
    
    last.cur = arr->count == 0 ? 0 : arr->data + arr->count;
    while (it.cur != last.cur) {
        Help_1(it);
        ++it.cur;
    }
    if (arr->data) {
        arr->count = 0;
    }
}
}   // namespace f4m_1407a82a0

// @f4 0x1407a8530
namespace f4m_1407a8530 {
// src: PC_PDB_2019 0x1407a8530

class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    void** vtbl;
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectCELL {
public:
    void** vtbl;
    char pad0[0x3c];
    unsigned char ucType;
    bool IsCombinedObjectRef(TESObjectREFR const& arRefr) const;
    bool HasAttachedCombinedObjects() const;
};

struct ExtraData {
    char pad0[0x10];
    unsigned int uiFlags;
};

struct AttachData {
    char pad0[0x108];
    unsigned char ucFlag;
};

class TESObjectREFR {
public:
    void** vtbl;
    char pad0[8];
    unsigned int uiFlags;
    char pad1[0xa4];
    TESObjectCELL* pCell;
    char pad2[0x20];
    ExtraData* pExtra;
};

struct TESDataHandler {
    char pad0[0xfd0];
    unsigned int uiCount;
};

extern "C" TESDataHandler* DAT_1458cf080;

typedef void* (*PFN_Object)(void*);

bool FUN_1407a8530(void* pClosure, unsigned int auiRefID)
{
    TESObjectREFR* pRefr = 0;
    for (unsigned int i = 0; i < DAT_1458cf080->uiCount; ++i) {
        if (pRefr)
            break;
        TESForm* pForm = TESForm::GetFormByNumericID((auiRefID & 0xffffff) | (i << 24));
        if (pForm) {
            pRefr = (TESObjectREFR*)((PFN_Object)pForm->vtbl[0x198 / 8])(pForm);
            if (pRefr) {
                ExtraData* pExtra = pRefr->pExtra;
                unsigned int uiHi = pExtra->uiFlags >> 0xf;
                bool bSet = (uiHi & 1) != 0;
                if (!pExtra || !bSet)
                    pRefr = 0;
            }
        } else {
            pRefr = 0;
        }
    }

    if (!pRefr)
        return true;

    TESObjectCELL* pCell = pRefr->pCell;
    if (pCell && pCell->IsCombinedObjectRef(*pRefr))
        return !pCell->HasAttachedCombinedObjects();

    if (((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr)) {
        AttachData* pAttach = (AttachData*)((PFN_Object)pRefr->vtbl[0x460 / 8])(pRefr);
        if ((pAttach->ucFlag & 1) == 0 && pRefr->pCell->ucType == 8)
            return false;
    }

    unsigned int uiFlags = pRefr->uiFlags;
    unsigned int uiA = uiFlags >> 0xb;
    bool bA = (uiA & 1) != 0;
    unsigned int uiB = uiFlags >> 5;
    bool bB = (uiB & 1) != 0;
    if (bA || bB)
        return false;
    return true;
}
}   // namespace f4m_1407a8530

// @f4 0x1407a8660
namespace f4m_1407a8660 {
void FUN_1407a8530(unsigned, unsigned);

void FUN_1407a8660(unsigned value)
{
    FUN_1407a8530(0, value);
}
}   // namespace f4m_1407a8660

// @f4 0x1407a8690
namespace f4m_1407a8690 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407a8690(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a8690

// @f4 0x1407a8710
namespace f4m_1407a8710 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407a8710(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407a8710

// @f4 0x1407a87a0
namespace f4m_1407a87a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407a87a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407a87a0

// @f4 0x1407a87c0
namespace f4m_1407a87c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407a87c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407a87c0

// @f4 0x1407a8850
namespace f4m_1407a8850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407a8850(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407a8850

// @f4 0x1407a88a0
namespace f4m_1407a88a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407a88a0(ManagedObject* const& object)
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
}   // namespace f4m_1407a88a0

// @f4 0x1407a89b0
namespace f4m_1407a89b0 {
void FUN_1407ab230(void* apA, void* apB);
void FUN_1407ab770(void* apA, void* apB, void* apC);

void FUN_1407a89b0(void** apThis, void* apA, void* apB)
{
	FUN_1407ab230(apThis[1], apB);
	FUN_1407ab770(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a89b0

// @f4 0x1407a8a10
namespace f4m_1407a8a10 {
void FUN_1407ab230(void* first, void* second);

uint32_t FUN_1407a8a10(void* self, void* arg1, void* arg2)
{
    FUN_1407ab230(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_1407a8a10

// @f4 0x1407a8a50
namespace f4m_1407a8a50 {
void FUN_1407ab230(void* apA, void* apB);
void FUN_1407ab530(void* apA, void* apB, void* apC);

void FUN_1407a8a50(void** apThis, void* apA, void* apB)
{
	FUN_1407ab230(apThis[1], apB);
	FUN_1407ab530(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8a50

// @f4 0x1407a8ab0
namespace f4m_1407a8ab0 {
void FUN_1407ab230(void* apA, void* apB);
void FUN_1407ab5f0(void* apA, void* apB, void* apC);

void FUN_1407a8ab0(void** apThis, void* apA, void* apB)
{
	FUN_1407ab230(apThis[1], apB);
	FUN_1407ab5f0(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8ab0

// @f4 0x1407a8b10
namespace f4m_1407a8b10 {
void FUN_1407ab230(void* apA, void* apB);
void FUN_1407ab6b0(void* apA, void* apB, void* apC);

void FUN_1407a8b10(void** apThis, void* apA, void* apB)
{
	FUN_1407ab230(apThis[1], apB);
	FUN_1407ab6b0(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_1407a8b10

// @f4 0x1407a8b50
namespace f4m_1407a8b50 {
namespace BSResource {

struct FileID_1407a8b50 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1407a8b50 : public FileID_1407a8b50 {
    uint32_t uiDir;
};

struct Entry_1407a8b50 {
    ID_1407a8b50 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1407a8b50 {
    volatile long v;
    explicit VolInt_1407a8b50(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4fc8;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1407a8b50* FUN_1407ac3b0(void* self, const BSResource::ID_1407a8b50& arID);
extern void FUN_1407ae2f0(void* self);
extern BSResource::Entry_1407a8b50** FUN_1407af040(void* self, const BSResource::ID_1407a8b50& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_1407a8b50& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_1407a8b50 {
    volatile long lock;
    uint32_t pad04;
    Entry_1407a8b50** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1407a8b50 expected(cur);
        VolInt_1407a8b50 desired(cur + 1);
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
            VolInt_1407a8b50 exp2(cur);
            VolInt_1407a8b50 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1407a8b50 desired((long)0x80000000);
        VolInt_1407a8b50 expected(1);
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
        VolInt_1407a8b50 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1407a8b50** table, uint32_t cap, Entry_1407a8b50* entry) {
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

    Entry_1407a8b50* Acquire(const ID_1407a8b50& arID, void (&arFunctor)(const Entry_1407a8b50&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407a8b50
Entry_1407a8b50* REntryCache_1407a8b50::Acquire(const ID_1407a8b50& arID, void (&arFunctor)(const Entry_1407a8b50&)) {
    Entry_1407a8b50* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1407a8b50** ppSlot = FUN_1407af040(this, arID, &DAT_1436d4fc8);
        if (ppSlot) {
            Entry_1407a8b50* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1407a8b50*)&DAT_1436d4fc8);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_1407ac3b0(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_1407ae2f0(this);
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
            Entry_1407a8b50** newTable = (Entry_1407a8b50**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1407a8b50* e = pTable[i];
                if (e && e != (Entry_1407a8b50*)&DAT_1436d4fc8) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1407a8b50* e = (Entry_1407a8b50*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_1407a8b50), 0, false);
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
}   // namespace f4m_1407a8b50

// @f4 0x1407a8ee0
namespace f4m_1407a8ee0 {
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

class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

namespace anon_1407a8ee0 {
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
extern "C" void FUN_1407ae2f0(void* apThis);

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
    friend class anon_1407a8ee0::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSDistantObjectBlock*,
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_1407a8ee0;

extern "C" CacheTraits_1407a8ee0::TEntry DAT_1436d4fc8;

namespace anon_1407a8ee0 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_1407a8ee0::TEntry* apEntry) const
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

static __forceinline void InsertFresh(CacheTraits_1407a8ee0::TEntry** appTable, uint32_t auiTableSize, CacheTraits_1407a8ee0::TEntry* apEntry)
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

class CacheWrapper : public BSResource::REntryCache<CacheTraits_1407a8ee0> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407a8ee0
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

        TEntry** ppSlot = Search(arID, &DAT_1436d4fc8);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436d4fc8);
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
                        FUN_1407ae2f0(this);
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
                if (pOld && pOld != &DAT_1436d4fc8) {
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

} // namespace anon_1407a8ee0
}   // namespace f4m_1407a8ee0

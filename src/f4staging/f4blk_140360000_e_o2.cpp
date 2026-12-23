// src/f4staging/f4blk_140360000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14036e290
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14036e290 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140370730(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14036e290(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_140370730(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14036e290
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e3a0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14036e3a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140370880(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14036e3a0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140370880(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14036e3a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e4d0
namespace f4m_14036e4d0 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<
//     BGSCombinedCellGeometryDB::DBTraits,
//     BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::Release
// src: PC_PDB_2019 0x14036e4d0
//
// Pushes an entry onto the tail of the release queue: the bucket is chosen by the current
// queue count, so the queue keeps filling in a ring. Each bucket is 24 bytes and the queue
// holds 128 of them, with the live count immediately after the array.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_1400f0440(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x880];
    EntryBucketQueue ReleaseQueue;      // +0x0880

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!FUN_141b6e100(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    FUN_1400f0440(bucket, apEntry);
}
}   // namespace f4m_14036e4d0

// @f4 0x14036e520
namespace f4m_14036e520 {
struct Entry_VisDB; // src: PDB 1.10.155

struct BucketEntry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct ReleaseQueue {
    BucketEntry Buckets[32]; // 32 buckets, 24 bytes each (0x300 total)
    volatile unsigned int uiStep; // src: PDB 1.10.155, offset 0x300 within ReleaseQueue
};

struct EntryDBBase_VisDB { // src: PDB 1.10.155
    char pad_0000[0x2600];
    ReleaseQueue ReleaseQueue;
};

extern "C" {
char FUN_141b6e100(Entry_VisDB* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
void FUN_140005320(void* pBucket, Entry_VisDB* apEntry); // src: PDB 1.10.155 (EntryQueue::Push)
}

void FUN_14036e520(EntryDBBase_VisDB* thisPtr, Entry_VisDB* apEntry) // src: PDB 1.10.155 (Release)
{
    if (FUN_141b6e100(apEntry)) {
        ReleaseQueue* pQueue = &thisPtr->ReleaseQueue;
        unsigned int uiIndex = pQueue->uiStep + 31;
        uiIndex &= 31;
        FUN_140005320(&pQueue->Buckets[uiIndex], apEntry);
    }
}
}   // namespace f4m_14036e520

// @f4 0x14036e5b0
namespace f4m_14036e5b0 {
// addr: 0x14036e5b0
// src: reasoned

struct Entry_14036e5b0 {
    uint8_t pad[0x30];
};

struct EntryQueue_14036e5b0 {
    uint8_t pad[0x18];
};

struct DB_14036e5b0 {
    uint8_t pad0[0x980];
    EntryQueue_14036e5b0 queues[128];
    uint32_t counter;
};

extern DB_14036e5b0* DAT_1458e3f80;
bool FUN_141b6e100(Entry_14036e5b0* pEntry);
void FUN_1400f0440(EntryQueue_14036e5b0* queue, Entry_14036e5b0* pEntry);

void FUN_14036e5b0(Entry_14036e5b0* pEntry)
{
    if (pEntry) {
        DB_14036e5b0* db = DAT_1458e3f80;
        if (FUN_141b6e100(pEntry)) {
            uint32_t idx = db->counter + 0x7f;
            idx = ((idx & 0x7f) ? idx : idx) & 0x7f;
            FUN_1400f0440(&db->queues[idx], pEntry);
        }
    }
}
}   // namespace f4m_14036e5b0

// @f4 0x14036e610
namespace f4m_14036e610 {
struct EntryNode_14036e610 {
    uint64_t fields[4];
};

extern "C" bool FUN_141b6e100(EntryNode_14036e610* apEntry);
extern "C" void FUN_140005320(void* apQueue, EntryNode_14036e610* apEntry);

struct QueueSlot_14036e610 {
    EntryNode_14036e610* pHead;
    EntryNode_14036e610** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14036e610* apEntry) {
        FUN_140005320(this, apEntry);
    }
};

struct BucketQueue_14036e610 {
    QueueSlot_14036e610 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14036e610* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14036e610 {
    uint64_t aHeader[1248];
    BucketQueue_14036e610 ReleaseQueue;
};

extern "C" EntryDBMgr_14036e610* DAT_145975e20;

// src: PC_PDB_2019 0x14036e610
void ReleaseHandle_14036e610(EntryNode_14036e610* apEntry) {
    if (apEntry) {
        EntryDBMgr_14036e610* db = DAT_145975e20;
        if (FUN_141b6e100(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_14036e610

// @f4 0x14036e840
namespace f4m_14036e840 {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard_14036e840
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard_14036e840(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard_14036e840() { if (cs) LeaveCriticalSection(cs); }
};

struct Pool_14036e840
{
    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hResetEvent;
    void* hEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    unsigned char flag;

};

void FUN_14036e840(Pool_14036e840* self)
{
    if (_InterlockedDecrement(&self->count) == 0)
    {
        CritSecGuard_14036e840 guard(&self->lock);
        ResetEvent(self->hResetEvent);
        self->flag = 0;
        SetEvent(self->hEvent);
        ReleaseSemaphore(self->hSemaphore, 1, 0);
    }
    else
    {
        WaitForSingleObjectEx(self->hEvent, 0xFFFFFFFF, 0);
    }
}
}   // namespace f4m_14036e840

// @f4 0x14036e8d0
namespace f4m_14036e8d0 {
struct TaggedRBNode_14036e8d0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_14036e8d0* left;
    TaggedRBNode_14036e8d0* right;
    TaggedRBNode_14036e8d0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_14036e8d0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_14036e8d0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_14036e8d0* p) {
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

extern bool FUN_140361420(TaggedRBNode_14036e8d0** rootPtr, TaggedRBNode_14036e8d0*& x, TaggedRBNode_14036e8d0*& xParent);
extern bool FUN_140361560(TaggedRBNode_14036e8d0** rootPtr, TaggedRBNode_14036e8d0*& x, TaggedRBNode_14036e8d0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_14036e8d0(TaggedRBNode_14036e8d0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_14036e8d0** rootPtr = node->rootPtr;
    TaggedRBNode_14036e8d0* x;
    TaggedRBNode_14036e8d0* xParent;
    TaggedRBNode_14036e8d0* y = node;
    TaggedRBNode_14036e8d0* cx;
    TaggedRBNode_14036e8d0* cp;

    TaggedRBNode_14036e8d0* left = node->left;
    TaggedRBNode_14036e8d0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_14036e8d0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_140361420(rootPtr, x, xParent);
            } else {
                done = FUN_140361560(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_14036e8d0

// @f4 0x14036ea70
namespace f4m_14036ea70 {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ID_14036ea70;
struct Entry_14036ea70;

extern Entry_14036ea70 DAT_1436d4354;

// BSSafeSleep
struct SafeSleep_14036ea70
{
    SafeSleep_14036ea70() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue_14036ea70
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class REntryCache_14036ea70
{
public:
    void FUN_14036ea70(Entry_14036ea70* apEntry);

private:
    void FUN_14036ef30();
    Entry_14036ea70** FUN_140370620(const ID_14036ea70& aId, const Entry_14036ea70* const apTombstone) const;

    AtomicValue_14036ea70<volatile uint32_t> Lock;     // 0x00
    Entry_14036ea70** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void REntryCache_14036ea70::FUN_14036ea70(Entry_14036ea70* apEntryArg)
{
    Entry_14036ea70* apEntry = apEntryArg;
    SafeSleep_14036ea70 sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry_14036ea70** ppSlot = FUN_140370620(*(const ID_14036ea70*)apEntry, &DAT_1436d4354);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &DAT_1436d4354;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            FUN_14036ef30();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace f4m_14036ea70

// @f4 0x14036eb40
namespace f4m_14036eb40 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_14036eb40(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036eb40

// @f4 0x14036ebc0
namespace f4m_14036ebc0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_14036ebc0(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036ebc0

// @f4 0x14036ec40
namespace f4m_14036ec40 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_14036ec40(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036ec40

// @f4 0x14036ecc0
namespace f4m_14036ecc0 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_140364a00(void* q);
extern "C" uint8_t DAT_1436d4358;

struct _14036ecc0_Entry {
    uint32_t hash;
};

struct _14036ecc0_Table {
    uint64_t f00;
    _14036ecc0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _14036ecc0_Page {
    _14036ecc0_Entry* items[128];
    _14036ecc0_Page* next;
};

struct _14036ecc0_Iter {
    _14036ecc0_Entry** cur;
    _14036ecc0_Page* page;

    _14036ecc0_Iter(_14036ecc0_Entry** c, _14036ecc0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _14036ecc0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _14036ecc0_Alloc {
    uint64_t unk00;
    _14036ecc0_Alloc() { FUN_141b13830(this); }
};

struct _14036ecc0_ChunkQueue {
    _14036ecc0_Alloc alloc;
    _14036ecc0_Page* head;
    _14036ecc0_Page** tailNext;
    _14036ecc0_Page* tail;
    _14036ecc0_Page* freeList;
    _14036ecc0_Entry** tailEnd;
    _14036ecc0_Entry** headPtr;
    uint32_t count;

    _14036ecc0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_14036ecc0_ChunkQueue() {
        FUN_140364a00(this);
    }

    _14036ecc0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _14036ecc0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_14036ecc0_Page*)FUN_141b138a0(this, sizeof(_14036ecc0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_14036ecc0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _14036ecc0_Entry** EndPtr() const {
        _14036ecc0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _14036ecc0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _14036ecc0_Iter(EndPtr(), NULL)
            : _14036ecc0_Iter(head ? headPtr : NULL, head);
    }

    _14036ecc0_Iter End() const {
        return _14036ecc0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void _14036ecc0_Table::RehashClearTombstones() {
    if (count != 0) {
        _14036ecc0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _14036ecc0_Entry* const* slot = &buckets[i];
            _14036ecc0_Entry* e = *slot;
            if (e && e != (_14036ecc0_Entry*)&DAT_1436d4358) {
                _14036ecc0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _14036ecc0_Iter it = queue.Begin();
        _14036ecc0_Iter end = queue.End();
        while (it != end) {
            _14036ecc0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _14036ecc0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_14036ecc0

// @f4 0x14036ef30
namespace f4m_14036ef30 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_140364b20(void* q);
extern "C" uint8_t DAT_1436d4354;

struct _14036ef30_Entry {
    uint32_t hash;
};

struct BSTScatterTable_14036ef30 {
    uint64_t f00;
    _14036ef30_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _14036ef30_Page {
    _14036ef30_Entry* items[128];
    _14036ef30_Page* next;
};

struct _14036ef30_Iter {
    _14036ef30_Entry** cur;
    _14036ef30_Page* page;

    _14036ef30_Iter(_14036ef30_Entry** c, _14036ef30_Page* p) : cur(c), page(p) {}
    bool operator!=(const _14036ef30_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _14036ef30_Alloc {
    uint64_t unk00;
    _14036ef30_Alloc() { FUN_141b13830(this); }
};

struct _14036ef30_ChunkQueue {
    _14036ef30_Alloc alloc;
    _14036ef30_Page* head;
    _14036ef30_Page** tailNext;
    _14036ef30_Page* tail;
    _14036ef30_Page* freeList;
    _14036ef30_Entry** tailEnd;
    _14036ef30_Entry** headPtr;
    uint32_t count;

    _14036ef30_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_14036ef30_ChunkQueue() {
        FUN_140364b20(this);
    }

    _14036ef30_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _14036ef30_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_14036ef30_Page*)FUN_141b138a0(this, sizeof(_14036ef30_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_14036ef30_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _14036ef30_Entry** EndPtr() const {
        _14036ef30_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _14036ef30_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _14036ef30_Iter(EndPtr(), NULL)
            : _14036ef30_Iter(head ? headPtr : NULL, head);
    }

    _14036ef30_Iter End() const {
        return _14036ef30_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_14036ef30::RehashClearTombstones() {
    if (count != 0) {
        _14036ef30_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _14036ef30_Entry* const* slot = &buckets[i];
            _14036ef30_Entry* e = *slot;
            if (e && e != (_14036ef30_Entry*)&DAT_1436d4354) {
                _14036ef30_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _14036ef30_Iter it = queue.Begin();
        _14036ef30_Iter end = queue.End();
        while (it != end) {
            _14036ef30_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _14036ef30_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_14036ef30

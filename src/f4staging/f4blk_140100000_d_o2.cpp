// src/f4staging/f4blk_140100000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x14010d0b0
namespace f4m_14010d0b0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010d0b0 {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending_14010d0b0(const Entry_14010d0b0* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest_14010d0b0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010d0b0* pNextDead;
    uint8_t pad20[0x18];
    Entry_14010d0b0* pEntry;
};

struct LightLock_14010d0b0 {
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

struct AutoLightLock_14010d0b0 {
    LightLock_14010d0b0* pLock;
    explicit AutoLightLock_14010d0b0(LightLock_14010d0b0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010d0b0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest_14010d0b0* __fastcall FUN_1400f3a60(void* streamer, const BSResource::Entry_14010d0b0* entry);
BSResource::StreamRequest_14010d0b0* __fastcall FUN_1400e7760(BSResource::StreamRequest_14010d0b0* node);
void __fastcall FUN_1400f2640(BSResource::StreamRequest_14010d0b0* node);
void __fastcall FUN_1400f31f0(void* streamer, BSResource::StreamRequest_14010d0b0* req);
BSResource::StreamRequest_14010d0b0* __fastcall FUN_1400efe40(void* queue);
void __fastcall FUN_1400f3bc0(void* streamer, BSResource::StreamRequest_14010d0b0* req);
void __fastcall FUN_1400f2120(void* streamer, BSResource::StreamRequest_14010d0b0*& deadHead);
}

namespace BSResource {

struct Streamer_14010d0b0 {
    uint8_t pad0[0x14000];
    uint8_t kQueue[0xe400];
    LightLock_14010d0b0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010d0b0* pCurrent;

    void RescheduleEntry(Entry_14010d0b0* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14010d0b0
void Streamer_14010d0b0::RescheduleEntry(Entry_14010d0b0* apEntry, uint32_t auiPriority) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest_14010d0b0* pDeadHead = 0;
    {
        AutoLightLock_14010d0b0 guard(kLock);
        StreamRequest_14010d0b0* pReq = FUN_1400f3a60(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > auiPriority) {
                if (pReq == pCurrent) {
                    pCurrent = FUN_1400e7760(pReq);
                }
                FUN_1400f2640(pReq);
                pReq->uiKey = (static_cast<uint64_t>(auiPriority) << 32) | static_cast<uint32_t>(pReq->uiKey);
                FUN_1400f31f0(this, pReq);
            }
        } else {
            for (StreamRequest_14010d0b0* pQReq = FUN_1400efe40(kQueue); pQReq != 0; pQReq = FUN_1400efe40(kQueue)) {
                _mm_mfence();
                if (IsPending_14010d0b0(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(auiPriority) << 32);
                    }
                    FUN_1400f31f0(this, pQReq);
                    FUN_1400f3bc0(this, pQReq);
                    continue;
                }
                StreamRequest_14010d0b0* pOld = pDeadHead;
                pDeadHead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    FUN_1400f2120(this, pDeadHead);
}

} // namespace BSResource
}   // namespace f4m_14010d0b0

// @f4 0x14010d2d0
namespace f4m_14010d2d0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d4e40;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_14010a400(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x100488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d4e40);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_14010d2d0(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_14010d2d0(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_14010a400(pRoot, apReq, pcurr);
}
}   // namespace f4m_14010d2d0

// @f4 0x14010d530
namespace f4m_14010d530 {
// The per-thread flags at .tls offset 0x8bc.  src: reasoned name
extern "C" __declspec(thread) unsigned int DAT_146a8c8bc;

// Sets or clears bit 3 and reports the previous state.
// src: reasoned name
bool FUN_14010d530(void* self, unsigned char a1)
{
    unsigned int flags = DAT_146a8c8bc;
    bool wasSet = ((flags >> 3) & 1) != 0;

    if (a1)
        DAT_146a8c8bc = flags | 8;
    else
        DAT_146a8c8bc = flags & 0xfffffff7;

    return wasSet;
}
}   // namespace f4m_14010d530

// @f4 0x14010d570
namespace f4m_14010d570 {
extern float DAT_143851eec;

void FUN_14010d570(float value)
{
    DAT_143851eec = value;
}
}   // namespace f4m_14010d570

// @f4 0x14010d580
namespace f4m_14010d580 {
extern float DAT_143851ef0;

void FUN_14010d580(float value)
{
    DAT_143851ef0 = value;
}
}   // namespace f4m_14010d580

// @f4 0x14010d590
namespace f4m_14010d590 {
extern float DAT_146543df0;

void FUN_14010d590(float value)
{
    DAT_146543df0 = value;
}
}   // namespace f4m_14010d590

// @f4 0x14010d5a0
namespace f4m_14010d5a0 {
extern float DAT_1438532a8;

void FUN_14010d5a0(float value)
{
    DAT_1438532a8 = value;
}
}   // namespace f4m_14010d5a0

// @f4 0x14010d5b0
namespace f4m_14010d5b0 {
extern float DAT_1438532bc;

void FUN_14010d5b0(float value)
{
    DAT_1438532bc = value;
}
}   // namespace f4m_14010d5b0

// @f4 0x14010d5c0
namespace f4m_14010d5c0 {
extern "C" char DAT_145adbfa4;

// src: reasoned - stores a byte into a global
void FUN_14010d5c0(char value)
{
    DAT_145adbfa4 = value;
}
}   // namespace f4m_14010d5c0

// @f4 0x14010d5d0
namespace f4m_14010d5d0 {
struct SetterTarget {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* value;   // 0x10
};

void FUN_14010d5d0(SetterTarget* self, void* value)
{
    self->value = value;
}
}   // namespace f4m_14010d5d0

// @f4 0x14010d5e0
namespace f4m_14010d5e0 {
// FUN_14010d5e0: 27 bytes. Sets or clears one bit of a global bit field.

extern "C" unsigned int DAT_1459d6be0;

void FUN_14010d5e0(unsigned int bit, bool value)
{
    unsigned int mask = 1u << bit;
    if (value)
        DAT_1459d6be0 |= mask;
    else
        DAT_1459d6be0 &= ~mask;
}
}   // namespace f4m_14010d5e0

// @f4 0x14010d600
namespace f4m_14010d600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_14010d600(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14010d600

// @f4 0x14010d610
namespace f4m_14010d610 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_14010d610(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_14010d610

// @f4 0x14010d620
namespace f4m_14010d620 {
// An object with a 64-bit word at +0x28 whose lowest bit is kept apart from the rest.
struct TaggedWord_14010d620
{
	void* unk00;              // 00
	void* unk08;              // 08
	void* unk10;              // 10
	void* unk18;              // 18
	void* unk20;              // 20
	unsigned __int64 m_word;  // 28

	void FUN_14010d620(unsigned __int64 a_value);
};

// Keeps bit 0 of the word and merges a_value into it.
void TaggedWord_14010d620::FUN_14010d620(unsigned __int64 a_value)
{
	m_word &= 1;
	m_word |= a_value;
}
}   // namespace f4m_14010d620

// @f4 0x14010d630
namespace f4m_14010d630 {
extern "C" void FUN_14010d630(uint64_t* rcx, uint32_t edx)
{
    uint64_t* target = rcx;
    uint32_t low = edx;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}
}   // namespace f4m_14010d630

// @f4 0x14010d650
namespace f4m_14010d650 {
extern "C" void FUN_14010d650(uint64_t* rcx, uint32_t edx)
{
    uint64_t* target = rcx;
    uint32_t low = edx;
    uint64_t high = static_cast<uint64_t>(low) << 32;

    *target = (*target & 0xFFFFFFFF) | high;
}
}   // namespace f4m_14010d650

// @f4 0x14010d670
namespace f4m_14010d670 {
extern void* DAT_143851e90[]; // a global table of pointers

// Reasoned: sets entry i of the global table.
void FUN_14010d670(int32_t index, void* value)
{
    DAT_143851e90[index] = value;
}
}   // namespace f4m_14010d670

// @f4 0x14010d680
namespace f4m_14010d680 {
extern "C" void FUN_14010d680(void* rcx, uint8_t r8)
{
    uint64_t* target = (uint64_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target &= 0xfffffffffffffffe;
    }
    else
    {
        *target |= 1;
    }
}
}   // namespace f4m_14010d680

// @f4 0x14010d690
namespace f4m_14010d690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_14010d690(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_14010d690

// @f4 0x14010d6a0
namespace f4m_14010d6a0 {
struct SlotTarget {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* value;   // 0x20
};

void FUN_14010d6a0(SlotTarget* self, void* value)
{
    self->value = value;
}
}   // namespace f4m_14010d6a0

// @f4 0x14010d6b0
namespace f4m_14010d6b0 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESActorBaseUshortArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14010d6b0

// @f4 0x14010d770
namespace f4m_14010d770 {
extern "C" __declspec(thread) uint32_t DAT_146a8c8bc;

bool FUN_14010d770(void* unused, bool enable)
{
    uint8_t v = (uint8_t)DAT_146a8c8bc;
    bool wasClear = (v & 1) == 0;
    if (!enable)
        DAT_146a8c8bc |= 1u;
    else
        DAT_146a8c8bc &= ~1u;
    return wasClear;
}
}   // namespace f4m_14010d770

// @f4 0x14010d7b0
namespace f4m_14010d7b0 {
extern void* DAT_146543d00;

void FUN_14010d7b0(void* rcx)
{
    DAT_146543d00 = rcx;
}
}   // namespace f4m_14010d7b0

// @f4 0x14010d7c0
namespace f4m_14010d7c0 {
// mov byte ptr [rip -> DAT_14384dccc], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_14384dccc; }

void FUN_14010d7c0(char v)
{
    DAT_14384dccc = v;
}
}   // namespace f4m_14010d7c0

// @f4 0x14010d7d0
namespace f4m_14010d7d0 {
extern void* DAT_146098c90;

void FUN_14010d7d0(void* rcx)
{
    DAT_146098c90 = rcx;
}
}   // namespace f4m_14010d7d0

// @f4 0x14010d7e0
namespace f4m_14010d7e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt108Mask40000000(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[33] |= 0x40000000;
    } else {
        fields[33] &= ~0x40000000;
    }
}
}   // namespace f4m_14010d7e0

// @f4 0x14010d800
namespace f4m_14010d800 {
struct Obj {
    char m_pad[0x140];
    int m_value;
};

void FUN_14010d800(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_14010d800

// @f4 0x14010d810
namespace f4m_14010d810 {
// Does nothing (an empty override or callback).
void FUN_14010d810()
{
}
}   // namespace f4m_14010d810

// @f4 0x14010d820
namespace f4m_14010d820 {
// Does nothing (an empty override or callback).
void FUN_14010d820()
{
}
}   // namespace f4m_14010d820

// @f4 0x14010d830
namespace f4m_14010d830 {
// Does nothing (an empty override or callback).
void FUN_14010d830()
{
}
}   // namespace f4m_14010d830

// @f4 0x14010d840
namespace f4m_14010d840 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x4000];

    HashEntry* FUN_14010d840(uint64_t key);
};

HashEntry* HashTable2048::FUN_14010d840(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x1004a0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x3fff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x4000; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x100498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3fff;
    }
    return result;
}
}   // namespace f4m_14010d840

// @f4 0x14010d8c0
namespace f4m_14010d8c0 {
struct Entry14010d8c0 {
    char pad00[0x30];
    Entry14010d8c0** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x4000 entries (probe: index * 5 + 1).
struct EntryTable14010d8c0 {
    Entry14010d8c0* slots[0x4000];   // 00000
    char pad20000[0xe0498];
    Entry14010d8c0* removed;        // 100498 (tombstone)
    uint32_t count;                 // 1004A0

    void FUN_14010d8c0(Entry14010d8c0* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable14010d8c0::FUN_14010d8c0(Entry14010d8c0* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x3fff);
    uint32_t found = 0x4000;
    uint32_t tries = 0x4000;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry14010d8c0* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x3fff;
        --tries;
    } while (found == 0x4000);
    Entry14010d8c0** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace f4m_14010d8c0

// @f4 0x14010d930
namespace f4m_14010d930 {
// FUN_14010d930: detaches a_item from its pool slot: points the slot at the pool's current free
// list, clears the item's slot link and lowers the pool's in-use count.

struct PoolSlot
{
    void* next;
};

struct PooledItem
{
    unsigned char pad00[0x30];
    PoolSlot* slot;
};

struct ItemPool
{
    void FUN_14010d930(PooledItem* a_item);

    unsigned char pad000000[0x100498];
    void* freeList;
    int inUse;
};

void ItemPool::FUN_14010d930(PooledItem* a_item)
{
    PoolSlot* slot = a_item->slot;
    slot->next = freeList;
    a_item->slot = 0;
    --inUse;
}
}   // namespace f4m_14010d930

// @f4 0x14010d950
namespace f4m_14010d950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14010d950(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14010d950

// @f4 0x14010d9d0
namespace f4m_14010d9d0 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_14010cc60(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_14010d9d0(BSTEventSink* sink);
};

void BSTEventSource::FUN_14010d9d0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_14010cc60(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14010d9d0

// @f4 0x14010db70
namespace f4m_14010db70 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_14010ccc0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_14010db70(BSTEventSink* sink);
};

void BSTEventSource::FUN_14010db70(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_14010ccc0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_14010db70

// @f4 0x14010dd10
namespace f4m_14010dd10 {
struct Object;

struct Object
{
	char pad00[0x100490];
	unsigned __int64 u100490;
};

unsigned __int64 FUN_1401046b0(unsigned __int64);
void FUN_14010c950(unsigned __int64);

void FUN_14010dd10(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u100490)
	{
	unsigned __int64 r0 = FUN_1401046b0(auiArg1);
	apThis->u100490 = r0;
	}
	FUN_14010c950(auiArg1);
}
}   // namespace f4m_14010dd10

// @f4 0x14010dfe0
namespace f4m_14010dfe0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14010dfe0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14010dfe0

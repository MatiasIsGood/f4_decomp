// src/f4staging/f4blk_140ed0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include <intrin.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x140ed3040
namespace f4m_140ed3040 {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSandmanKill_EventPtrArray& array, BSTEventSinkSandmanKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSandmanKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3040

// @f4 0x140ed30a0
namespace f4m_140ed30a0 {
// Private type for FUN_140ed30a0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140ed30a0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140ed30a0

// @f4 0x140ed3100
namespace f4m_140ed3100 {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpeechChallengeSucceeded_EventPtrArray& array, BSTEventSinkSpeechChallengeSucceeded_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpeechChallengeSucceeded_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3100

// @f4 0x140ed3160
namespace f4m_140ed3160 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalHacked::Event>*, BSTEventSink<TerminalHacked::Event>*>: tells whether two items are the same.
struct BSTEventSinkTerminalHacked_EventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalHacked_Event* a, const BSTEventSinkTerminalHacked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& array, BSTEventSinkTerminalHacked_Event*& key, BSTEventSinkTerminalHacked_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTerminalHacked_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3160

// @f4 0x140ed31c0
namespace f4m_140ed31c0 {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTerminalHacked_EventPtrArray& array, BSTEventSinkTerminalHacked_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalHacked_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed31c0

// @f4 0x140ed3220
namespace f4m_140ed3220 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TravelMarkerStateChange::Event>*, BSTEventSink<TravelMarkerStateChange::Event>*>: tells whether two items are the same.
struct BSTEventSinkTravelMarkerStateChange_EventEqualFunctor {
    bool operator()(const BSTEventSinkTravelMarkerStateChange_Event* a, const BSTEventSinkTravelMarkerStateChange_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& array, BSTEventSinkTravelMarkerStateChange_Event*& key, BSTEventSinkTravelMarkerStateChange_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3220

// @f4 0x140ed3280
namespace f4m_140ed3280 {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTravelMarkerStateChange_EventPtrArray& array, BSTEventSinkTravelMarkerStateChange_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTravelMarkerStateChange_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3280

// @f4 0x140ed32e0
namespace f4m_140ed32e0 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponAttack::Event>*, BSTEventSink<WeaponAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkWeaponAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponAttack_Event* a, const BSTEventSinkWeaponAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& array, BSTEventSinkWeaponAttack_Event*& key, BSTEventSinkWeaponAttack_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponAttack_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed32e0

// @f4 0x140ed3340
namespace f4m_140ed3340 {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkWeaponAttack_EventPtrArray& array, BSTEventSinkWeaponAttack_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponAttack_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3340

// @f4 0x140ed33a0
namespace f4m_140ed33a0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride8_140ed33a0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140ed33a0

// @f4 0x140ed3400
namespace f4m_140ed3400 {
bool FUN_140ed3400(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_140ed3400

// @f4 0x140ed3470
namespace f4m_140ed3470 {
bool FUN_140ed3470(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_140ed3470

// @f4 0x140ed34e0
namespace f4m_140ed34e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140ed34e0(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140ed34e0

// @f4 0x140ed35a0
namespace f4m_140ed35a0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140ed35a0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140ed35a0

// @f4 0x140ed3660
namespace f4m_140ed3660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140ed3660(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140ed3660

// @f4 0x140ed3720
namespace f4m_140ed3720 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140ed3720(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140ed3720

// @f4 0x140ed37e0
namespace f4m_140ed37e0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140ed37e0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140ed37e0

// @f4 0x140ed38a0
namespace f4m_140ed38a0 {
// src: PC_PDB_2019 0x140ed38a0
// BSTScatterTableBase<... BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
// BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> ...>::KillTable
//
// Empty every slot of the player's VATS effect-target table: hand each occupied
// key/value pair to the caller's functor, release the target stored in the slot
// and clear the slot's chain link; optionally give the slot array back to the
// memory manager. Either way the table ends up with no entries left.

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" {
void FUN_141b0f2e0(void* apManager, void* apBlock, bool abFree);
void FUN_141b0f450(void* apManager, unsigned int* apFence);
}

class TESObjectREFR;

// A reference handle: the 32-bit encoded form of a reference.
class BSPointerHandle
{
public:
    unsigned int uiHandle;   // 0x00
};

// src: PC_PDB_2019
class VatsEffectTarget
{
public:
    volatile long uiRefCount;   // 0x00
    ~VatsEffectTarget();
};

// src: PC_PDB_2019
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;   // 0x00
};

// The memory manager's release path, as the smart pointer and the table use it.
inline void ReleaseBlock(void* apBlock)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apBlock, false);
}

inline void ReleaseTarget(VatsEffectTarget* apTarget)
{
    if (_InterlockedDecrement(&apTarget->uiRefCount) == 0)
    {
        apTarget->~VatsEffectTarget();
        ReleaseBlock(apTarget);
    }
}

typedef void VatsEffectVisitor(BSPointerHandle const&, BSTSmartPointer<VatsEffectTarget> const&);

// One slot of the table: the key, the target it maps to and the link that
// chains the slot to the next one. A null link marks a free slot.
struct VatsEffectTableEntry
{
    BSPointerHandle key;                        // 0x00
    char pad04[4];                              // 0x04
    BSTSmartPointer<VatsEffectTarget> value;    // 0x08
    VatsEffectTableEntry* pNext;                // 0x10
};

// The table: its counters, the end-of-chain sentinel and the slot array.
struct VatsEffectTable
{
    char pad00[4];                     // 0x00
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0c
    VatsEffectTableEntry* pChainEnd;   // 0x10
    char pad18[8];                     // 0x18
    VatsEffectTableEntry* pTable;      // 0x20

    void KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory);
};

void VatsEffectTable::KillTable(VatsEffectVisitor& aFunctor, bool abFreeMemory)
{
    VatsEffectTableEntry* pEntry = this->pTable;
    if (pEntry != 0)
    {
        unsigned int uiSize = this->uiSize;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pEntry->pNext != 0)
                {
                    aFunctor(BSPointerHandle(pEntry->key), pEntry->value);
                    pEntry->pNext = 0;
                    VatsEffectTarget* pTarget = pEntry->value.pObject;
                    if (pTarget != 0)
                        ReleaseTarget(pTarget);
                }
                ++pEntry;
            } while (uiSize != 0);
        }
        if (abFreeMemory)
        {
            VatsEffectTableEntry* pBlock = this->pTable;
            ReleaseBlock(pBlock);
            this->uiSize = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    unsigned int uiRemaining = this->uiSize;
    this->uiFree = uiRemaining;
    this->uiLastFree = uiRemaining;
}
}   // namespace f4m_140ed38a0

// @f4 0x140ed39b0
namespace f4m_140ed39b0 {
// Forward declarations
struct VatsEffectTarget;
struct ScrapHeap;

// Scatter table entry: 0x18 bytes total
// Layout from disassembly: [0]=Key(dword), [8]=Value(qword), [0x10]=pNext(qword)
struct ScatterEntry_Vats {
    unsigned int key;       // +0
    char pad[4];
    VatsEffectTarget* value; // +8
    void* pNext;            // +0x10
};

// BSTScatterTableBase for this template instantiation (size 40)
// Kernel base (offset 0): pad[4], uiSize(+4), uiFree(+8), uiLastFree(+0xc)
// ScrapAllocator base (offset 24): pThreadScrapHeap at +0x18
// Fields: pTable at +0x20
struct ScatterTable_Vats {
    char pad[4];            // +0
    unsigned int uiSize;    // +4
    unsigned int uiFree;    // +8
    unsigned int uiLastFree; // +0xc
    char padc[4];           // +0x10
    ScrapHeap* pThreadScrapHeap; // +0x18
    ScatterEntry_Vats* pTable;   // +0x20
};

// Callee declarations
extern "C" {
    void FUN_1401e7e60(VatsEffectTarget* pPtr);
    void FUN_141b0f2e0(void* cbuffer, void* pPtr, bool arg);
    void FUN_141b0f450(char* cbuffer, unsigned* uiinitFence);
    void FUN_141b14580(ScrapHeap* heap, void* pTable);
}

// Globals — extern "C" for correct RIP-relative relocations
extern "C" {
    extern unsigned char DAT_1438cc980[];
    extern unsigned DAT_1438cce00;
}

typedef void (*KillFunctor_Vats)(unsigned* key, VatsEffectTarget** value);

void FUN_140ed39b0(
    ScatterTable_Vats* pTableBase,
    KillFunctor_Vats aFunctor,
    bool abFreeMemory)
{
    ScatterEntry_Vats* pEntry = pTableBase->pTable;
    if (pEntry != nullptr) {
        unsigned int i = pTableBase->uiSize;
        for (; i != 0;) {
            --i;
            if (pEntry->pNext != nullptr) {
                unsigned keyCopy = pEntry->key;
                aFunctor(&keyCopy, &pEntry->value);
                VatsEffectTarget* pPtr = pEntry->value;
                pEntry->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0) {
                    FUN_1401e7e60(pPtr);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0((void*)DAT_1438cc980, pPtr, false);
                }
            }
            pEntry += 1;
        }
        if (abFreeMemory) {
            FUN_141b14580(pTableBase->pThreadScrapHeap, pTableBase->pTable);
            pTableBase->uiSize = 0;
            pTableBase->pTable = nullptr;
        }
    } else {
        pTableBase->uiSize = 0;
    }
    unsigned int uiSize = pTableBase->uiSize;
    pTableBase->uiFree = uiSize;
    pTableBase->uiLastFree = uiSize;
}
}   // namespace f4m_140ed39b0

// @f4 0x140ed3aa0
namespace f4m_140ed3aa0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void FUN_140ed3aa0(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        FUN_141b10fc0(&holder->base);
                        FUN_141b11250(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140ed3aa0

// @f4 0x140ed3bc0
namespace f4m_140ed3bc0 {
// src: RTTI
class TESFaction : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESFaction; returns whether the read worked.
bool FUN_140ed3bc0(Reader* reader, TESFaction** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESFaction*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140ed3bc0

// @f4 0x140ed3c20
namespace f4m_140ed3c20 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a69a68;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a69a70;
Owner* FUN_140c3e6e0(Pool* pool, Part* part);
void FUN_140eebef0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ed3c20(Item* item)
{
    if (!DAT_145a69a68)
        DAT_145a69a68 = FUN_140c3e6e0(&DAT_145a69a70, &DAT_1458cec18->part);
    FUN_140eebef0(&DAT_145a69a68->part, item);
}
}   // namespace f4m_140ed3c20

// @f4 0x140ed3c70
namespace f4m_140ed3c70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64310;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64550;
Owner* FUN_140a56eb0(Pool* pool, Part* part);
void FUN_140eec4f0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ed3c70(Item* item)
{
    if (!DAT_145a64310)
        DAT_145a64310 = FUN_140a56eb0(&DAT_145a64550, &DAT_1458cec18->part);
    FUN_140eec4f0(&DAT_145a64310->part, item);
}
}   // namespace f4m_140ed3c70

// @f4 0x140ed3cc0
namespace f4m_140ed3cc0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64300;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64470;
Owner* FUN_140a56f60(Pool* pool, Part* part);
void FUN_140eec7f0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ed3cc0(Item* item)
{
    if (!DAT_145a64300)
        DAT_145a64300 = FUN_140a56f60(&DAT_145a64470, &DAT_1458cec18->part);
    FUN_140eec7f0(&DAT_145a64300->part, item);
}
}   // namespace f4m_140ed3cc0

// @f4 0x140ed3d10
namespace f4m_140ed3d10 {
struct Manager140ed3d10 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ed3d10 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ed3d10* DAT_145a64be8;
extern Source140ed3d10* DAT_1458cec18;
extern char DAT_145a64c50[];
Manager140ed3d10* FUN_140a6bbc0(void* storage, void* source);
void FUN_140eecaf0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ed3d10(void* item)
{
    Manager140ed3d10* manager = DAT_145a64be8;
    if (manager == NULL)
    {
        manager = FUN_140a6bbc0(DAT_145a64c50, DAT_1458cec18->data);
        DAT_145a64be8 = manager;
    }
    FUN_140eecaf0(manager->items, item);
}
}   // namespace f4m_140ed3d10

// @f4 0x140ed3d60
namespace f4m_140ed3d60 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64330;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64710;
Owner* FUN_140a576f0(Pool* pool, Part* part);
void FUN_140eecdf0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ed3d60(Item* item)
{
    if (!DAT_145a64330)
        DAT_145a64330 = FUN_140a576f0(&DAT_145a64710, &DAT_1458cec18->part);
    FUN_140eecdf0(&DAT_145a64330->part, item);
}
}   // namespace f4m_140ed3d60

// @f4 0x140ed3db0
namespace f4m_140ed3db0 {
// The object reinitialised here.  src: reasoned name
struct Object
{
    uint8_t pad000[8];
};

// The status block shared by the setup and teardown calls.  src: reasoned name
struct Status
{
    uint8_t first;
    uint8_t second;
};

extern "C" void FUN_140d54490(Object* self, Status* status, bool a, bool b);
extern "C" void FUN_1400f68f0(void* object, bool a, bool b);
extern "C" void FUN_140d541f0(Object* self);
extern "C" void FUN_140d54510(Object* self, Status* status);

// The global whose subsystem is reinitialised.  src: reasoned name
extern "C" void* DAT_145aa4288;

// Reinitialises the subsystem and its status block.  src: reasoned name
void FUN_140ed3db0(Object* self, void* unused)
{
    Status status;
    FUN_140d54490(self, &status, false, true);
    FUN_1400f68f0(DAT_145aa4288, false, true);
    FUN_140d541f0(self);
    FUN_140d54510(self, &status);
}
}   // namespace f4m_140ed3db0

// @f4 0x140ed3e70
namespace f4m_140ed3e70 {
struct Manager140ed3e70 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ed3e70 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ed3e70* DAT_145a66348;
extern Source140ed3e70* DAT_1458cec18;
extern char DAT_145a66420[];
Manager140ed3e70* FUN_140ac3220(void* storage, void* source);
void FUN_140ef1ec0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140ed3e70(void* item)
{
    Manager140ed3e70* manager = DAT_145a66348;
    if (manager == NULL)
    {
        manager = FUN_140ac3220(DAT_145a66420, DAT_1458cec18->data);
        DAT_145a66348 = manager;
    }
    FUN_140ef1ec0(manager->items, item);
}
}   // namespace f4m_140ed3e70

// @f4 0x140ed3ec0
namespace f4m_140ed3ec0 {
// src: reasoned name (BSTArray<T>::Remove shape): finds the first entry equal to the given {pointer, flag} pair and
// removes it (FUN_140ef28c0, one item); returns whether it was found.

struct KeyFlagPair140ed3ec0
{
    bool operator==(const KeyFlagPair140ed3ec0& rhs) const { return key == rhs.key && flag == rhs.flag; }

    void* key;      // 00
    uint8_t flag;   // 08
};

class KeyFlagPairArray140ed3ec0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetItemIndex(const KeyFlagPair140ed3ec0& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((KeyFlagPair140ed3ec0*)data)[i] == item)
                index = i;
        }
        return index;
    }

    void FUN_140ef28c0(uint32_t index, uint32_t count);   // RemoveAt
    bool Remove(const KeyFlagPair140ed3ec0& item);
};

bool KeyFlagPairArray140ed3ec0::Remove(const KeyFlagPair140ed3ec0& item)
{
    uint32_t index = GetItemIndex(item);
    if (index != (uint32_t)-1)
        FUN_140ef28c0(index, 1);
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed3ec0

// @f4 0x140ed3f40
namespace f4m_140ed3f40 {
extern "C" void FUN_140ef28c0(void* self, uint32_t index, int flag);

struct Cls_140ed3f40 {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" bool FUN_140ed3f40(Cls_140ed3f40* self, void* key)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        for (; i < count && idx == 0xFFFFFFFF; ++i, offset += 0x10) {
            uint8_t* base = static_cast<uint8_t*>(self->data);
            if (*reinterpret_cast<uint64_t*>(base + offset) == *reinterpret_cast<uint64_t*>(key)) {
                if (base[offset + 8] == *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(key) + 8)) {
                    idx = i;
                }
            }
        }
        if (idx != 0xFFFFFFFF) {
            FUN_140ef28c0(self, idx, 1);
        }
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_140ed3f40

// @f4 0x140ed3fc0
namespace f4m_140ed3fc0 {
struct Val8_140ed3fc0 { uint32_t lo; uint32_t hi; };

struct ScatterEntry_140ed3fc0 {
    uint32_t key;
    Val8_140ed3fc0 value;
    ScatterEntry_140ed3fc0* next;

    void Set(const uint32_t& newKey, const Val8_140ed3fc0& newValue, ScatterEntry_140ed3fc0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140ed3fc0;
extern ScatterEntry_140ed3fc0* FUN_140ee3310(ScatterTable_140ed3fc0* table, ScatterEntry_140ed3fc0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ed3fc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ed3fc0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140ed3fc0* entries, uint32_t hash, const uint32_t* key, const Val8_140ed3fc0* value);
};

bool ScatterTable_140ed3fc0::InsertEntry(ScatterEntry_140ed3fc0* entries, uint32_t hash, const uint32_t* key, const Val8_140ed3fc0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ed3fc0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ed3fc0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140ed3fc0* freeEntry = FUN_140ee3310(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140ed3fc0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ed3fc0), entry, sizeof(ScatterEntry_140ed3fc0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ed3fc0

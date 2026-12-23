// src/f4staging/f4blk_140ee0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ee3000
namespace f4m_140ee3000 {
// FUN_140ee3000: returns entry a_index of the pointer array whose data is at +0x10.
// src: reasoned (name unknown)
struct Object_140ee3000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void**   data;  // 10

    void* FUN_140ee3000(uint32_t a_index);
};

void* Object_140ee3000::FUN_140ee3000(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_140ee3000

// @f4 0x140ee3010
namespace f4m_140ee3010 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint16_t unk1A;
};

unsigned int FUN_140ee3010(UnkObject* self) {
    return self->unk1A;
}
}   // namespace f4m_140ee3010

// @f4 0x140ee3020
namespace f4m_140ee3020 {
struct NiPoint2
{
    float x;
    float y;
};

struct EaseOutInterpolator
{
    uint8_t pad0[1];
};

struct GetCurrentPositionFunctor
{
    uint8_t pad0[3];
};

struct BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor
{
    EaseOutInterpolator Interpolate;
    GetCurrentPositionFunctor GetCurr;
    NiPoint2 Start;
    NiPoint2 Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;

    void GetCurrent(NiPoint2& aCurrent);
};

extern "C" float FUN_140ee3160(BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor* obj);

// src: PC_PDB_2019 0x140ee3020
void BSTInterpolatorNiPoint2EaseOutInterpolatorGetCurrentPositionFunctor::GetCurrent(NiPoint2& aCurrent)
{
    float value = FUN_140ee3160(this);
    NiPoint2 start = Start;
    NiPoint2 finish = Finish;
    NiPoint2 result = finish;

    result.x = result.x - start.x;
    result.y = result.y - start.y;

    NiPoint2 scaled = result;
    scaled.x = scaled.x * value;
    scaled.y = scaled.y * value;

    result = scaled;
    result.x = result.x + start.x;
    result.y = result.y + start.y;

    aCurrent = result;
}
}   // namespace f4m_140ee3020

// @f4 0x140ee3160
namespace f4m_140ee3160 {
extern uint64_t DAT_145b5b6d8;

class NiPoint2 { public: float x, y; };
class GetCurrentPositionFunctor {};
class EaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return cosf((pi - fraction * pi) * 0.5f);
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140ee3160
template<>
float BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(DAT_145b5b6d8);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace f4m_140ee3160

// @f4 0x140ee3230
namespace f4m_140ee3230 {
// Hash map at 0x1437146c0: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char g_1437146c4[]; // unsigned int capacity (power of two)
extern unsigned char g_1437146d0[]; // Entry* end-of-chain sentinel
extern unsigned char g_1437146e0[]; // Entry* bucket array
extern unsigned char g_142c5b754[]; // float minimum value

struct Obj {
    char pad00[0xB0];
    void* owner;        // +0xB0
    unsigned int flags; // +0xB8
};
struct Entry {
    Obj* key;           // +0x00
    float value;        // +0x08
    int pad0C;
    Entry* next;        // +0x10
};
struct It { Entry* e; Entry* end; };

unsigned char FUN_1402c21f0(void* owner);
float FUN_14058d770(Obj* obj, __int64 arg);
void FUN_141b10830(int* outHash, Obj* key, int seed);

inline It Find(Obj* key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)g_1437146e0;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)g_1437146c4 - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)g_1437146d0;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

float FUN_140ee3230(Obj* objArg, __int64 argArg)
{
    Obj* obj = objArg;    // Q14: copying the parameters frees their home slots for the hash local
    __int64 arg = argArg;
    int hash;

    unsigned char useMap;
    if (obj->owner)
        useMap = FUN_1402c21f0(obj->owner);
    else
        useMap = (obj->flags >> 5) & 1;

    if (useMap) {
        FUN_141b10830(&hash, obj, 0);
        It it = Find(obj, hash);
        if (it.e && it.e->value >= *(float*)g_142c5b754)
            return it.e->value;
        return 0;
    }
    return FUN_14058d770(obj, arg);
}
}   // namespace f4m_140ee3230

// @f4 0x140ee3310
namespace f4m_140ee3310 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140ee3310(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140ee3310(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ee3310

// @f4 0x140ee3370
namespace f4m_140ee3370 {
// BSTScatterTableEntry<TESQuest*, QuestTargetArray*>: one slot of the hash table.
struct TESQuestQuestTargetArrayEntry {
    void* key;
    void* value;
    TESQuestQuestTargetArrayEntry* next;
};

// BSTScatterTableKernel for keys TESQuest* and values QuestTargetArray*: the counts of a hash table.
struct TESQuestQuestTargetArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESQuestQuestTargetArrayEntry* GetNewEntry(TESQuestQuestTargetArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESQuestQuestTargetArrayEntry* TESQuestQuestTargetArrayEntryKernel::GetNewEntry(TESQuestQuestTargetArrayEntry* entries)
{
    TESQuestQuestTargetArrayEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ee3370

// @f4 0x140ee33d0
namespace f4m_140ee33d0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_140ee33d0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140ee33d0

// @f4 0x140ee3420
namespace f4m_140ee3420 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140ee3420(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140ee3420(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ee3420

// @f4 0x140ee3480
namespace f4m_140ee3480 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140ee3480(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140ee3480(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ee3480

// @f4 0x140ee34e0
namespace f4m_140ee34e0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerVatsEffectTargetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140ee34e0

// @f4 0x140ee3540
namespace f4m_140ee3540 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_140ee3540(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140ee3540

// @f4 0x140ee3740
namespace f4m_140ee3740 {
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

// Hashes a pointer key for a scatter table.
struct PointerKeyHashPolicy {
    uint32_t Hash(const void* const& key) const;
};

// src: reasoned name (CRC of the pointer key with a zero seed)
uint32_t PointerKeyHashPolicy::Hash(const void* const& key) const
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}
}   // namespace f4m_140ee3740

// @f4 0x140ee3970
namespace f4m_140ee3970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb28;
extern SingletonSource DAT_145ac8bc0;
Singleton* FUN_141248a50(SingletonSource* source);

// Creates the global object on first use.
void FUN_140ee3970()
{
    if (!DAT_1458ceb28)
        DAT_1458ceb28 = FUN_141248a50(&DAT_145ac8bc0);
}
}   // namespace f4m_140ee3970

// @f4 0x140ee39a0
namespace f4m_140ee39a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2b30;
extern SingletonSource DAT_145ac8b40;
Singleton* FUN_1409de1f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140ee39a0()
{
    if (!DAT_1458e2b30)
        DAT_1458e2b30 = FUN_1409de1f0(&DAT_145ac8b40);
}
}   // namespace f4m_140ee39a0

// @f4 0x140ee39d0
namespace f4m_140ee39d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb28;
extern SingletonSource DAT_145ac8bc0;
Singleton* FUN_141248a50(SingletonSource* source);

// Creates the global object on first use.
void FUN_140ee39d0()
{
    if (!DAT_1458ceb28)
        DAT_1458ceb28 = FUN_141248a50(&DAT_145ac8bc0);
}
}   // namespace f4m_140ee39d0

// @f4 0x140ee3a00
namespace f4m_140ee3a00 {
struct EngineService;

extern EngineService DAT_145ac8b40;
extern EngineService* DAT_1458e2b30;

EngineService* FUN_1409de1f0(EngineService* storage);

void FUN_140ee3a00()
{
    if (!DAT_1458e2b30)
        DAT_1458e2b30 = FUN_1409de1f0(&DAT_145ac8b40);
}
}   // namespace f4m_140ee3a00

// @f4 0x140ee3a30
namespace f4m_140ee3a30 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140ee3a30 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140ee3a30(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140ee3a30::FUN_140ee3a30(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140ee3a30

// @f4 0x140ee3a70
namespace f4m_140ee3a70 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140ee3a70 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140ee3a70(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140ee3a70::FUN_140ee3a70(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140ee3a70

// @f4 0x140ee3ab0
namespace f4m_140ee3ab0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140ee3ab0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140ee3ab0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140ee3ab0::FUN_140ee3ab0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140ee3ab0

// @f4 0x140ee3bd0
namespace f4m_140ee3bd0 {
class PlayerCharacter;

// src: RTTI (slot 245 of PlayerCharacter's vtable); the function's name is not known. It returns false.
bool FUN_140ee3bd0(PlayerCharacter* object)
{
    return false;
}
}   // namespace f4m_140ee3bd0

// @f4 0x140ee3be0
namespace f4m_140ee3be0 {
// Does nothing (an empty override or callback).
void FUN_140ee3be0()
{
}
}   // namespace f4m_140ee3be0

// @f4 0x140ee3bf0
namespace f4m_140ee3bf0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_140ee3bf0(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = FUN_141b10e10(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_140ee3bf0

// @f4 0x140ee3c70
namespace f4m_140ee3c70 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ee3c70(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace f4m_140ee3c70

// @f4 0x140ee3cb0
namespace f4m_140ee3cb0 {
struct Flags
{
	char pad00[0xdfe];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_140ee3cb0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140ee3cb0

// @f4 0x140ee3cc0
namespace f4m_140ee3cc0 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" bool FUN_140ee3cc0(TargetStruct* self, uint32_t* val)
{
    if (self->unk04 != 0)
    {
        if (self->unk00 == *val)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ee3cc0

// @f4 0x140ee3ce0
namespace f4m_140ee3ce0 {
struct Flags
{
	char pad00[0xdff];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_140ee3ce0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140ee3ce0

// @f4 0x140ee3cf0
namespace f4m_140ee3cf0 {
class TESCameraState;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
struct BSTSmartPointer
{
    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T,N>: the top bit of the first dword marks the inline buffer in use)
template <class T, unsigned int N>
struct BSTSmallArray
{
    unsigned int GetItemIndex(TESCameraState* apItem) const
    {
        unsigned int iIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < Base.size; ++i)
        {
            if (iIndex != (unsigned int)-1)
                break;
            if (((uiCapacityAndLocal & 0x80000000) ? (const T*)cLocal : pHeap)[i].pObject == apItem)
                iIndex = i;
        }
        return iIndex;
    }

    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[N * sizeof(T)];
    };
    BSTArrayBase Base;
};

// src: PC_PDB_2019 (PlayerCamera, reduced)
class PlayerCamera
{
public:
    enum
    {
        VATS_STATE = 2
    };

    bool IsInVATSState() const;

private:
    bool QCameraEquals(unsigned int auiState) const;

public:
    TESCameraState* FUN_14124e7d0(unsigned int auiState) const;  // PlayerCamera::QCameraState

    char unk00[0x68];
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;  // 68
};

// src: PC_PDB_2019 0x140ee3cf0
bool PlayerCamera::IsInVATSState() const
{
    return QCameraEquals(VATS_STATE) || TempReturnStatesA.GetItemIndex(FUN_14124e7d0(VATS_STATE)) != (unsigned int)-1;
}
}   // namespace f4m_140ee3cf0

// @f4 0x140ee3d70
namespace f4m_140ee3d70 {
bool FUN_140ee3d70(const void* context, unsigned int left, unsigned int right)
{
    return left == right;
}
}   // namespace f4m_140ee3d70

// @f4 0x140ee3d80
namespace f4m_140ee3d80 {
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct FUN_140ee3d80_Table
{
    uint32_t FUN_140ee3d80(uint32_t key) const;

    uint64_t unk00;
    uint32_t bucketCount; // 0x08
};

uint32_t FUN_140ee3d80_Table::FUN_140ee3d80(uint32_t key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)bucketCount);
}
}   // namespace f4m_140ee3d80

// @f4 0x140ee3d90
namespace f4m_140ee3d90 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_1458ceb28;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140ee3d90() {
    if (DAT_1458ceb28) {
        DAT_1458ceb28->Destroy(false);
        DAT_1458ceb28 = nullptr;
    }
}
}   // namespace f4m_140ee3d90

// @f4 0x140ee3dc0
namespace f4m_140ee3dc0 {
extern void* DAT_1458e2b30;
void FUN_1409de300(void*);

void FUN_140ee3dc0()
{
    if (DAT_1458e2b30 != 0)
    {
        FUN_1409de300(DAT_1458e2b30);
        DAT_1458e2b30 = 0;
    }
}
}   // namespace f4m_140ee3dc0

// @f4 0x140ee3df0
namespace f4m_140ee3df0 {
// PlayerCamera: the singleton object (destroyed through its virtual destructor).
class PlayerCamera {
public:
    virtual ~PlayerCamera();
};

extern PlayerCamera* g_1458ceb28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>
struct PlayerCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerCameraSDMBase::KillSDM()
{
    if (g_1458ceb28) {
        g_1458ceb28->~PlayerCamera();
        g_1458ceb28 = nullptr;
    }
}
}   // namespace f4m_140ee3df0

// @f4 0x140ee3e20
namespace f4m_140ee3e20 {
extern void* DAT_1458e2b30;
void FUN_1409de300(void*);

void FUN_140ee3e20()
{
    if (DAT_1458e2b30 != 0)
    {
        FUN_1409de300(DAT_1458e2b30);
        DAT_1458e2b30 = 0;
    }
}
}   // namespace f4m_140ee3e20

// @f4 0x140ee3e50
namespace f4m_140ee3e50 {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBobbleheadCollected_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBobbleheadCollected_Event*));
}
}   // namespace f4m_140ee3e50

// @f4 0x140ee3e80
namespace f4m_140ee3e80 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBounty_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBounty_Event*));
}
}   // namespace f4m_140ee3e80

// @f4 0x140ee3eb0
namespace f4m_140ee3eb0 {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkChestLooted_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkChestLooted_Event*));
}
}   // namespace f4m_140ee3eb0

// @f4 0x140ee3ee0
namespace f4m_140ee3ee0 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCorpseEaten_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCorpseEaten_Event*));
}
}   // namespace f4m_140ee3ee0

// @f4 0x140ee3f10
namespace f4m_140ee3f10 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCriticalHitEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCriticalHitEvent_Event*));
}
}   // namespace f4m_140ee3f10

// @f4 0x140ee3f40
namespace f4m_140ee3f40 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
}
}   // namespace f4m_140ee3f40

// @f4 0x140ee3f70
namespace f4m_140ee3f70 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDaysJailed_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDaysJailed_Event*));
}
}   // namespace f4m_140ee3f70

// @f4 0x140ee3fa0
namespace f4m_140ee3fa0 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFatmanDeaths_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFatmanDeaths_Event*));
}
}   // namespace f4m_140ee3fa0

// @f4 0x140ee3fd0
namespace f4m_140ee3fd0 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFinePaid_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFinePaid_Event*));
}
}   // namespace f4m_140ee3fd0

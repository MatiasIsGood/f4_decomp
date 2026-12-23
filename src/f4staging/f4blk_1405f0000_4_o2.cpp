// src/f4staging/f4blk_1405f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1405f4000
namespace f4m_1405f4000 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1405f4000(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405f4000

// @f4 0x1405f4090
namespace f4m_1405f4090 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_CATEGORY_TYPE kTESQuestObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    static_cast<OBJECT_TYPE>(46), kTESQuestObjectCategory> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESQuestObjectFactory*)
{
    return kTESQuestObjectCategory;
}
}   // namespace f4m_1405f4090

// @f4 0x1405f40a0
namespace f4m_1405f40a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405f40a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405f40a0

// @f4 0x1405f40b0
namespace f4m_1405f40b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_TYPE kTESQuestObjectType = static_cast<OBJECT_TYPE>(46);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    kTESQuestObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESQuestObjectFactory*)
{
    return kTESQuestObjectType;
}
}   // namespace f4m_1405f40b0

// @f4 0x1405f40c0
namespace f4m_1405f40c0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1405f40c0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1405f40c0

// @f4 0x1405f40e0
namespace f4m_1405f40e0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1405f40e0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1405f40e0

// @f4 0x1405f4100
namespace f4m_1405f4100 {
struct Obj { char m_pad[1]; };
Obj* FUN_1405f4100(Obj* self) { return (Obj*)((char*)self + 0x7c8); }
}   // namespace f4m_1405f4100

// @f4 0x1405f4110
namespace f4m_1405f4110 {
struct BSFixedString
{
    const char* data;

    bool operator==(const BSFixedString& other) const
    {
        return data == other.data;
    }
};

extern BSFixedString DAT_1459da838;
extern BSFixedString DAT_1458e29a8;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Save();
    virtual void Load();
    virtual const BSFixedString& GetTypeString() const;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class TESQuest
{
public:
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
    BGSBaseAlias** pAliasesA;

    BGSRefAlias* GetRefAliasAt(unsigned int auiAliasIndex) const;
};

// src: PC_PDB_2019 0x1405f4110
BGSRefAlias* TESQuest::GetRefAliasAt(unsigned int auiAliasIndex) const
{
    BGSRefAlias* result = 0;
    BGSBaseAlias* alias = pAliasesA[auiAliasIndex];
    if (alias) {
        if (alias->GetTypeString() == DAT_1459da838 || alias->GetTypeString() == DAT_1458e29a8) {
            result = static_cast<BGSRefAlias*>(alias);
        }
    }
    return result;
}
}   // namespace f4m_1405f4110

// @f4 0x1405f41d0
namespace f4m_1405f41d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1405f41d0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1405f41d0

// @f4 0x1405f42c0
namespace f4m_1405f42c0 {
// src: PC_PDB_2019 0x1405f42c0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: RTTI
class TESQuest {
public:
    struct AliasesAccess; // src: PC_PDB_2019 0x1405f42c0
};

// src: RTTI and reasoned field names
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    const char* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

// src: PC_PDB_2019 0x1405f42c0
struct BSTSmallIndexScatterTableUtil {
    static uint32_t ResizeTable(uint32_t*& table, uint32_t capacity, uint32_t requested);
    static void InitializeToUnoccupied(uint32_t* table, uint32_t capacity);
};

extern uint32_t DAT_143845978[];

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits {
    typedef Container ContainerType;
};

// src: PC_PDB_2019 0x1405f42c0 and reasoned field names
template <class Traits>
class BSTSmallIndexScatterTable {
public:
    void InitFrom(const typename Traits::ContainerType& arContainer, unsigned short ausContainerSize);

private:
    const typename Traits::ContainerType* container;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeIndex;
};

typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> AliasArray;
typedef BSTSmallIndexScatterTableTraits<AliasArray, TESQuest::AliasesAccess> AliasTableTraits;

// src: PC_PDB_2019 0x1405f42c0
template <>
void BSTSmallIndexScatterTable<AliasTableTraits>::InitFrom(const AliasArray& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        capacity = BSTSmallIndexScatterTableUtil::ResizeTable(entries, capacity, ausContainerSize);
        freeCount = capacity;
        mask = capacity - 1;
        freeIndex = mask;
        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases = arContainer;
            const uint32_t bucketMask = mask;
            uint32_t hash = aliases[i]->aliasID & bucketMask;
            uint32_t* slot = &entries[hash];
            if (entries[hash] == 0xFFFFFFFF) {
                *slot = (i << 16) | 0xFFFF;
                --freeCount;
            } else if (freeCount) {
                do {
                    freeIndex = (freeIndex - 1) & bucketMask;
                } while (entries[freeIndex] != 0xFFFFFFFF);
                uint32_t freeIdx = freeIndex;
                uint32_t other = *slot;
                uint32_t otherHash = aliases[other >> 16]->aliasID & bucketMask;
                if (otherHash == hash) {
                    entries[freeIdx] = (i << 16) | (other & 0xFFFF);
                    entries[hash] = (entries[hash] & 0xFFFF0000) | freeIdx;
                } else {
                    uint32_t prev = otherHash;
                    uint32_t next = entries[prev] & 0xFFFF;
                    while (next != hash) {
                        prev = next;
                        next = entries[next] & 0xFFFF;
                    }
                    entries[freeIdx] = other;
                    entries[prev] = (entries[prev] & 0xFFFF0000) | freeIdx;
                    entries[hash] = (i << 16) | 0xFFFF;
                }
                --freeCount;
            }
        }
    } else if (entries != DAT_143845978) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(entries, capacity);
    }
}
}   // namespace f4m_1405f42c0

// @f4 0x1405f4480
namespace f4m_1405f4480 {
struct Objective {
    uint8_t pad0[0x1c];
    uint16_t hashKey;
};

struct ObjectiveArray {
    Objective** data;
};

extern unsigned char DAT_143845978[];
extern "C" {
void FUN_141b16980(uint32_t*, uint32_t);
uint32_t FUN_141b169b0(uint32_t**, uint32_t, uint32_t);
}

struct ScatterTable {
    uint8_t pad0[0x8];
    uint32_t* pTable;
    uint32_t uiSize;
    uint32_t uiMask;
    uint32_t uiFree;
    uint32_t uiLastFree;

    void FUN_1405f4480(const ObjectiveArray& arContainer, uint16_t ausContainerSize);
};

void ScatterTable::FUN_1405f4480(const ObjectiveArray& arContainer, uint16_t ausContainerSize) {
    if (ausContainerSize != 0) {
        uint32_t newSize = FUN_141b169b0(&pTable, uiSize, ausContainerSize);
        uiSize = newSize;
        uiFree = newSize;
        uiMask = newSize - 1;
        uiLastFree = newSize - 1;

        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            uint32_t bucket = arContainer.data[i]->hashKey & uiMask;
            if (pTable[bucket] == 0xffffffff) {
                pTable[bucket] = (i << 16) | 0xffff;
                --uiFree;
            } else if (uiFree != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & uiMask;
                } while (pTable[uiLastFree] != 0xffffffff);

                uint32_t freeIdx = uiLastFree;
                uint32_t existing = pTable[bucket];
                uint32_t existingBucket = arContainer.data[existing >> 16]->hashKey & uiMask;
                if (existingBucket == bucket) {
                    pTable[freeIdx] = (existing & 0xffff) | (i << 16);
                    pTable[bucket] = (pTable[bucket] & 0xffff0000) | freeIdx;
                } else {
                    uint32_t cur = existingBucket;
                    uint32_t next = pTable[cur] & 0xffff;
                    while (next != bucket) {
                        cur = next;
                        next = pTable[cur] & 0xffff;
                    }
                    pTable[freeIdx] = existing;
                    pTable[cur] = (pTable[cur] & 0xffff0000) | freeIdx;
                    pTable[bucket] = (i << 16) | 0xffff;
                }
                --uiFree;
            }
        }
    } else if (pTable != (uint32_t*)DAT_143845978) {
        FUN_141b16980(pTable, uiSize);
    }
}
}   // namespace f4m_1405f4480

// @f4 0x1405f4640
namespace f4m_1405f4640 {
// src: PC_PDB_2019 0x1405f4640
// void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*,BSTArrayHeapAllocator>,
//     TESQuest::ListStagesAccess> >::InitFrom(const BSTArray<TESQuestStage*,BSTArrayHeapAllocator>& arContainer,
//     unsigned short ausContainerSize) (Shared/TESForms/Character/TESQuest.cpp): rebuilds the quest's stage lookup
// table for the first ausContainerSize stages, or clears it when there are none.

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return ((T*)this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESQuestStage, reduced)
class TESQuestStage
{
public:
    char unk00[0x18];
    unsigned short usIndex;   // 18 (reasoned name: the stage number)
};

class TESQuest
{
public:
    // src: PC_PDB_2019 (TESQuest::ListStagesAccess): reads a stage's key out of the quest's stage list.
    struct ListStagesAccess
    {
        static unsigned int GetKey(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned int auiIndex)
        {
            return arContainer[auiIndex]->usIndex;
        }
    };
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTableUtil)
struct BSTSmallIndexScatterTableUtil
{
    static void InitializeToUnoccupied(unsigned int* apTable, unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTable, unsigned int auiOldSize, unsigned int auiNewSize);
};

// The shared table every empty BSTSmallIndexScatterTable points at.
extern unsigned int DAT_143845978[];

// src: PC_PDB_2019 (BSTSmallIndexScatterTableTraits<Container, Access>)
template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<Traits>): buckets hold the item index in the high 16 bits and the
// next bucket of the chain in the low 16 bits; 0xffffffff marks an unoccupied bucket.
template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType ContainerType;
    typedef typename Traits::AccessType AccessType;

    enum
    {
        UNOCCUPIED = 0xffffffff,
        INDEX_END = 0xffff
    };

    // InitFrom (named by its address here)
    void FUN_1405f4640(const ContainerType& arContainer, unsigned short ausContainerSize);

private:
    bool BaseInsert(unsigned int auiIndex, const ContainerType& arContainer)
    {
        unsigned int uiMask = this->uiMask;
        unsigned int uiBucket = AccessType::GetKey(arContainer, auiIndex) & uiMask;
        unsigned int* pEntry = &pTable[uiBucket];
        if (*pEntry == UNOCCUPIED) {
            *pEntry = (auiIndex << 16) | INDEX_END;
            --uiFree;
            return true;
        }
        if (uiFree == 0)
            return false;

        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
        } while (pTable[uiLastFree] != UNOCCUPIED);
        unsigned int uiFreeBucket = uiLastFree;

        unsigned int uiOccupant = *pEntry;
        unsigned int uiOccupantBucket = AccessType::GetKey(arContainer, uiOccupant >> 16) & uiMask;
        if (uiOccupantBucket == uiBucket) {
            pTable[uiFreeBucket] = (auiIndex << 16) | (uiOccupant & INDEX_END);
            pTable[uiBucket] = (pTable[uiBucket] & 0xffff0000) | uiFreeBucket;
        } else {
            unsigned int uiPrev = uiOccupantBucket;
            unsigned int uiNext;
            while ((uiNext = pTable[uiPrev] & INDEX_END) != uiBucket)
                uiPrev = uiNext;
            pTable[uiFreeBucket] = uiOccupant;
            pTable[uiPrev] = (pTable[uiPrev] & 0xffff0000) | uiFreeBucket;
            pTable[uiBucket] = (auiIndex << 16) | INDEX_END;
        }
        --uiFree;
        return true;
    }

    void* pTraits;              // 00
    unsigned int* pTable;       // 08
    unsigned int uiSize;        // 10
    unsigned int uiMask;        // 14
    unsigned int uiFree;        // 18
    unsigned int uiLastFree;    // 1c
};

template <class Traits>
void BSTSmallIndexScatterTable<Traits>::FUN_1405f4640(const ContainerType& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        uiSize = BSTSmallIndexScatterTableUtil::ResizeTable(pTable, uiSize, ausContainerSize);
        uiFree = uiSize;
        uiMask = uiSize - 1;
        uiLastFree = uiSize - 1;
        for (unsigned int i = 0; i < ausContainerSize; ++i)
            BaseInsert(i, arContainer);
    } else if (pTable != DAT_143845978) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTable, uiSize);
    }
}

template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
                                                                       TESQuest::ListStagesAccess> >::FUN_1405f4640(
    const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned short ausContainerSize);
}   // namespace f4m_1405f4640

// @f4 0x1405f4800
namespace f4m_1405f4800 {
struct DispatchView1405f4800 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1405f4800* view, uint32_t index, uint32_t width);

void FUN_1405f4800(void* self, uint32_t index)
{
    DispatchView1405f4800 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1405f4800

// @f4 0x1405f48a0
namespace f4m_1405f48a0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1405f48a0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1405f48a0

// @f4 0x1405f4910
namespace f4m_1405f4910 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1405f4910(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1405f4910(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1405f4910

// @f4 0x1405f4950
namespace f4m_1405f4950 {
extern "C" void* DAT_1459da588;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* FUN_1405f4950(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == DAT_1459da588) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1405f4950

// @f4 0x1405f4990
namespace f4m_1405f4990 {
extern "C" void* DAT_1458e29a8;

struct VTable_1402ac990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*getType)(void*);
};

struct Object_1402ac990 {
    VTable_1402ac990* vtable;
};

extern "C" void* FUN_1405f4990(Object_1402ac990* obj)
{
    void* result = nullptr;
    if (obj != nullptr) {
        void* type = obj->vtable->getType(obj);
        if (*reinterpret_cast<void**>(type) == DAT_1458e29a8) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_1405f4990

// @f4 0x1405f4b60
namespace f4m_1405f4b60 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuestStatus_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace f4m_1405f4b60

// @f4 0x1405f4b90
namespace f4m_1405f4b90 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESQuestEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace f4m_1405f4b90

// @f4 0x1405f4bc0
namespace f4m_1405f4bc0 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_1405f4bc0(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_1405f4bc0

// @f4 0x1405f4bf0
namespace f4m_1405f4bf0 {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSQuestInstanceTextPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSQuestInstanceText*));
}
}   // namespace f4m_1405f4bf0

// @f4 0x1405f4c20
namespace f4m_1405f4c20 {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSScenePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSScene*));
}
}   // namespace f4m_1405f4c20

// @f4 0x1405f4c50
namespace f4m_1405f4c50 {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESGlobalPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESGlobal*));
}
}   // namespace f4m_1405f4c50

// @f4 0x1405f4c80
namespace f4m_1405f4c80 {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESTopicPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESTopic*));
}
}   // namespace f4m_1405f4c80

// @f4 0x1405f4cb0
namespace f4m_1405f4cb0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace f4m_1405f4cb0

// @f4 0x1405f4ce0
namespace f4m_1405f4ce0 {
extern "C" void FUN_141b10d10(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f4ce0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void FUN_1405f4ce0(Array_1405f4ce0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    FUN_141b10d10(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_1405f4ce0

// @f4 0x1405f4d20
namespace f4m_1405f4d20 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_1405f4d20(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1405f4d20

// @f4 0x1405f4da0
namespace f4m_1405f4da0 {
// BSTObjectArenaScrapAlloc::Allocate  // src: PDB 1.10.155
void* FUN_141b138a0(void* arena, unsigned int size);

// BSTScrapSet<TESQuest const *>::Entry  // src: PDB 1.10.155
struct QuestScrapEntry
{
    const void* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct QuestBTreeNode
{
    QuestScrapEntry Entries[6];
    QuestBTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<...>  // src: PDB 1.10.155
struct QuestBTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    QuestBTreeNode* pRoot;
    QuestBTreeNode* pAvailNodes;
};

// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode  // src: PDB 1.10.155
QuestBTreeNode* FUN_1405f4da0(QuestBTreePolicy* apPolicy)
{
    QuestBTreeNode* result = apPolicy->pAvailNodes;
    if (result != nullptr)
    {
        apPolicy->pAvailNodes = result->pNodes[0];
    }
    else
    {
        result = (QuestBTreeNode*)FUN_141b138a0(apPolicy, 0x80);
        apPolicy->uiAllocatedSize += 6;
    }
    result->pNodes[0] = nullptr;
    result->uiUsedEntries = 0;
    return result;
}
}   // namespace f4m_1405f4da0

// @f4 0x1405f4df0
namespace f4m_1405f4df0 {
// Does nothing (an empty override or callback).
void FUN_1405f4df0()
{
}
}   // namespace f4m_1405f4df0

// @f4 0x1405f4e00
namespace f4m_1405f4e00 {
// Does nothing (an empty override or callback).
void FUN_1405f4e00()
{
}
}   // namespace f4m_1405f4e00

// @f4 0x1405f4e10
namespace f4m_1405f4e10 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f4e10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1405f4e10Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1405f4e10;
class Unknown1405f4e10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405f4e10 {
public:
    virtual ~UnknownSink1405f4e10();
    virtual int ProcessEvent(const UnknownEvent1405f4e10* event, Unknown1405f4e10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405f4e10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405f4e10*> sinks;
    BSTArray<UnknownSink1405f4e10*> pendingRegisters;
    BSTArray<UnknownSink1405f4e10*> pendingUnregisters;
    int8_t notifying;

    void FUN_1405f4e10(const UnknownEvent1405f4e10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405f4e10::FUN_1405f4e10(const UnknownEvent1405f4e10* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1405f4e10

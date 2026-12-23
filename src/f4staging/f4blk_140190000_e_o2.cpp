// src/f4staging/f4blk_140190000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x14019e090
namespace f4m_14019e090 {
class ScrapHeap;  // src: PDB 1.10.155

extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// CollectQualifyingSubgraphsHelperData: 0x30 bytes  // src: PDB 1.10.155
struct CollectQualifyingSubgraphsHelperData {
    char pad0[0x20];
    uint64_t identifier;
    uint32_t flags;
    uint32_t pad2c;
};

struct SubgraphIdentifier {  // src: PDB 1.10.155
    uint64_t identifier;
};

struct BSTSmallArray_BGSKeyword {
    char pad[1]; // opaque, passed by pointer
};

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_CollectQualifyingSubgraphsHelperData {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* a)
        : vftable(DAT_142c49db8), pAllocator(a) {}
};

// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::BSTArray<BGSKeyword const *>  // src: PDB 1.10.155
void FUN_14019df80(CollectQualifyingSubgraphsHelperData* record, const BSTSmallArray_BGSKeyword* keywords);

// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_14019e090(
    BSTArray_CollectQualifyingSubgraphsHelperData* thisPtr,
    const SubgraphIdentifier* pIdentifier,
    const BSTSmallArray_BGSKeyword* pKeywords,
    uint32_t flags)
{
    ScrapAllocatorFunctor functor(&thisPtr->allocator);
    uint32_t capacity = thisPtr->allocator.capacity;
    uint32_t index = thisPtr->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x30u);
    functor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFF) {
        CollectQualifyingSubgraphsHelperData* record =
            static_cast<CollectQualifyingSubgraphsHelperData*>(thisPtr->allocator.data) + index;
        if (record != nullptr) {
            FUN_14019df80(record, pKeywords);
            record->identifier = pIdentifier->identifier;
            record->flags = flags;
        }
    }
    return index;
}
}   // namespace f4m_14019e090

// @f4 0x14019e2a0
namespace f4m_14019e2a0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void FUN_140431bf0(void* pDst, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_14019e2a0 {
    void* vftable;
    void* m_pArray;
};

struct Array_14019e2a0 {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t FUN_14019e2a0(Array_14019e2a0* pThis, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_14019e2a0 functor;
    functor.vftable = &DAT_142c49db8;
    functor.m_pArray = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o8) + (static_cast<size_t>(idx) << 5);
        if (pElem != nullptr) {
            FUN_140431bf0(pElem, pArg2, pArg3, pArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_14019e2a0

// @f4 0x14019e3e0
namespace f4m_14019e3e0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void FUN_141b10d00(void* pObj);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Scrap_14019e3e0 {
    void* m_o00;
    void* m_o08;
};

struct Elem_14019e3e0 {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
};

struct Array_14019e3e0 {
    uint64_t m_o00;
    Elem_14019e3e0* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t FUN_14019e3e0(Array_14019e3e0* pThis, uint64_t arg2, const void* arg3, const uint64_t* arg4) {
    BSTArrayAllocatorFunctor_Scrap_14019e3e0 functor;
    functor.m_o00 = &DAT_142c49db8;
    functor.m_o08 = pThis;
    uint32_t idx = FUN_141b10d80(pThis->m_o18, &functor, pThis->m_o10, 0x38);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_14019e3e0* pElem = &pThis->m_o08[(uint64_t)idx];
        if (pElem) {
            pElem->m_o00 = 0;
            pElem->m_o08 = 0;
            pElem->m_o10 = 0;
            FUN_141b10d00(&pElem->m_o18);
            pElem->m_o20 = *arg4;
            FUN_141b41d70(&pElem->m_o28, arg3);
            pElem->m_o30 = arg2;
        }
    }
    return idx;
}
}   // namespace f4m_14019e3e0

// @f4 0x14019e4a0
namespace f4m_14019e4a0 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

struct BSTArrayAllocatorFunctor_14019e4a0 {
    void* m_o0;
    void* m_o8;
};

struct Elem_14019e4a0 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
};

struct Array_14019e4a0 {
    uint64_t m_o0;
    Elem_14019e4a0* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18;
};

extern uint32_t FUN_141b10d80(void* pBase, BSTArrayAllocatorFunctor_14019e4a0* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

uint32_t FUN_14019e4a0(Array_14019e4a0* pThis, uint64_t a2, const void* a3, const void* a4, const uint64_t* a5) {
    BSTArrayAllocatorFunctor_14019e4a0 functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xFFFFFFFF) {
        Elem_14019e4a0* pDst = &pThis->m_o8[idx];
        if (pDst) {
            pDst->m_o0 = *a5;
            FUN_141b41d70(&pDst->m_o8, a3);
            FUN_141b41d70(&pDst->m_o10, a4);
            pDst->m_o18 = a2;
        }
    }
    return idx;
}
}   // namespace f4m_14019e4a0

// @f4 0x14019e560
namespace f4m_14019e560 {
// Scrap-array allocator state: a spin lock, the current block and its capacity.
// src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    BSSpinLock lock;
    void* data;
    uint32_t capacity;
};

// A BSTArray whose storage comes from the process-wide scrap allocator.
// src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
};

struct Entry {
    void* ptr;
    uint32_t value;
};

// Append an entry to the scrap-backed array.
void FUN_14019e560(BSScrapArray* self, void* value, uint32_t number)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->array.AddUninitialized(functor, self->capacity, sizeof(Entry));
    if (index == static_cast<uint32_t>(-1))
        return;

    uint64_t wideIndex = *(uint64_t*)(void*)&index & 0xFFFFFFFFull;
    Entry* data = static_cast<Entry*>(self->data);
    Entry* entry = &data[wideIndex];
    if (!entry)
        return;

    entry->ptr = value;
    entry->value = number;
}
}   // namespace f4m_14019e560

// @f4 0x14019e5d0
namespace f4m_14019e5d0 {
// addr: 0x14019e5d0
// src: reasoned name

class BSScrapArrayAllocator;

struct ScrapArray_14019e5d0 {
    void* heap;
    const void** data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

struct Obj_14019e5d0 {
    char pad[0x50];
    char sub;
};

uint32_t FUN_14019e5d0(ScrapArray_14019e5d0* array, const Obj_14019e5d0* obj)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(const void*));
    if (index != 0xffffffff) {
        new (array->data + index) const void*(obj ? &obj->sub : 0);
    }
    return index;
}
}   // namespace f4m_14019e5d0

// @f4 0x14019e650
namespace f4m_14019e650 {
class ScrapHeap;

struct BSScrapArrayOfPointers_14019e650 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_14019e650::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_14019e650

// @f4 0x14019e700
namespace f4m_14019e700 {
void FUN_141b41d70(void* dest, const void* source); // copies a name string

// src: reasoned (a name table)
struct NameTable_14019e700
{
    int32_t FUN_14019e700(const void* name);
    int32_t FUN_14019f1b0(const void* name, uint32_t* hint);
    void*   FUN_140036a00(); // adds an empty slot

    uint8_t unk00[0x38];
    int32_t count; // 0x38
};

// The index of the name, adding it when it is missing.
int32_t NameTable_14019e700::FUN_14019e700(const void* name)
{
    uint32_t hint;
    int32_t index = FUN_14019f1b0(name, &hint);
    if (index == -1)
    {
        index = count;
        void* slot = FUN_140036a00();
        if (slot)
            FUN_141b41d70(slot, name);
    }
    return index;
}
}   // namespace f4m_14019e700

// @f4 0x14019e760
namespace f4m_14019e760 {
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const DAT_142c49db8[];
bool FUN_141b10f40(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

void FUN_14019e760(ScrapArray* array, uint32_t additional)
{
    const uint32_t elementSize = 32;
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        ScrapAllocatorView allocator = { DAT_142c49db8, array };
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, elementSize);
    }
}
}   // namespace f4m_14019e760

// @f4 0x14019e7a0
#pragma push_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")
namespace f4m_14019e7a0 {
#ifndef F4_SCRAP_ARRAY_RESERVE_TYPES
#define F4_SCRAP_ARRAY_RESERVE_TYPES
namespace RE {
struct ScrapHeap;

struct ScrapAllocatorFunctor {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

struct BSTArrayBase {
    uint32_t size;
    bool FUN_141b10f40(ScrapAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct ScrapArrayStorage {
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};
}
#endif

extern const void* const DAT_142c49db8[];

extern "C" void FUN_14019e7a0(RE::ScrapArrayStorage& array, uint32_t additional)
{
    const uint32_t requested = array.elements.size + additional;
    if (requested > array.allocator.capacity) {
        RE::ScrapAllocatorFunctor allocator = { DAT_142c49db8, &array.allocator };
        array.elements.FUN_141b10f40(allocator, array.allocator.capacity, requested, 32);
    }
}
}   // namespace f4m_14019e7a0
#pragma pop_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")

// @f4 0x14019e7e0
namespace f4m_14019e7e0 {
// addr: 0x14019e7e0
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array_14019e7e0 {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void FUN_14019e7e0(uint32_t n);
};

void Array_14019e7e0::FUN_14019e7e0(uint32_t n)
{
    if (base.size + n > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        FUN_141b10f40(&base, functor, capacity, base.size + n, 0x28);
    }
}
}   // namespace f4m_14019e7e0

// @f4 0x14019e820
namespace f4m_14019e820 {
// addr: 0x14019e820
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array_14019e820 {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void FUN_14019e820(uint32_t n);
};

void Array_14019e820::FUN_14019e820(uint32_t n)
{
    if (base.size + n > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        FUN_141b10f40(&base, functor, capacity, base.size + n, 0x38);
    }
}
}   // namespace f4m_14019e820

// @f4 0x14019e8c0
namespace f4m_14019e8c0 {
// src: PC_PDB_2019 0x14019e8c0
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::ConstructItems<InteractionUtils::EntryPoint const&>
// (Shared/misc/BGSInteractionUtils.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESIdleForm;

struct SubgraphIdentifier {
    unsigned __int64 uiId;
};

namespace InteractionUtils {
struct EntryPoint {
    NiPoint3 Position;
    const TESIdleForm* pIdle;
    SubgraphIdentifier SubGraphID;
    float fRotation;
    float fLeftFootAnimTime;
    float fRightFootAnimTime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::ConstructItems<const InteractionUtils::EntryPoint&>(unsigned int, unsigned int, const InteractionUtils::EntryPoint&);
}   // namespace f4m_14019e8c0

// @f4 0x14019eab0
namespace f4m_14019eab0 {
struct Item_14019eab0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    void* boundPointer;          
    uint32_t boundValue;         
    uint32_t unk2c;              
};

struct Owner_14019eab0
{
    uint64_t unk00;              
    Item_14019eab0* items;       
};

void FUN_14019df80(Item_14019eab0* item, void* context);

void FUN_14019eab0(Owner_14019eab0* owner, uint32_t index, uint32_t count, void** source, void* context, uint32_t value)
{
    uint64_t wideIndex = index;
    Item_14019eab0* item = &owner->items[wideIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
        {
            FUN_14019df80(item, context);
            void* pointer = *source;
            item->boundValue = value;
            item->boundPointer = pointer;
        }
        ++item;
    }
}
}   // namespace f4m_14019eab0

// @f4 0x14019ebd0
namespace f4m_14019ebd0 {
void FUN_140431bf0(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item_14019ebd0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner_14019ebd0
{
    void* unk00;
    Item_14019ebd0* items;
};

void FUN_14019ebd0(Owner_14019ebd0* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item_14019ebd0* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            FUN_140431bf0(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ebd0

// @f4 0x14019ec60
namespace f4m_14019ec60 {
void FUN_140431bf0(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Item* items;
};

void FUN_14019ec60(Owner* owner, uint32_t index, uint32_t count, void* a4, void* a5, void* a6, uint8_t flag)
{
    Item* item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            FUN_140431bf0(item, a4, a5, a6, flag);
        ++item;
    }
}
}   // namespace f4m_14019ec60

// @f4 0x14019ecf0
namespace f4m_14019ecf0 {
class ScrapHeap;
class BSFixedString { const void* entry; };
struct SubgraphIdentifier { size_t identifier; };
struct BGSBehaviorRootData;
extern void FUN_140431bf0(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&,
                          const SubgraphIdentifier&, bool) throw();

struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;

    BGSBehaviorRootData(const BSFixedString& root, const BSFixedString& filename,
                        const SubgraphIdentifier& id, bool first) {
        FUN_140431bf0(this, root, filename, id, first);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ecf0
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0,
    const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    BGSBehaviorRootData* next = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_14019ecf0

// @f4 0x14019ed80
namespace f4m_14019ed80 {
struct ScrapHeap;
struct RecordValue;
struct RecordContext;

struct FixedString
{
    const char* text;

    FixedString* FUN_141b41d70(const FixedString* source);
};

struct ScrapAllocator
{
    ScrapHeap* heap;
    void* buffer;
    uint32_t capacity;
};

struct ScratchArray
{
    ScrapAllocator allocator;
    uint32_t count;

    void Initialize()
    {
        allocator.heap = 0;
        allocator.buffer = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&count);
    }

    static void FUN_141b10d00(uint32_t* count);
};

struct ScratchRecord
{
    ScratchArray contents;
    RecordValue* value;
    FixedString name;
    RecordContext* context;

    void Initialize(RecordContext* owner, const FixedString& label, RecordValue* const& data)
    {
        contents.Initialize();
        value = data;
        name.FUN_141b41d70(&label);
        context = owner;
    }
};

struct ScratchRecords
{
    ScrapHeap* heap;
    ScratchRecord* entries;
};

void FUN_14019ed80(ScratchRecords* records, uint32_t first, uint32_t count,
                   RecordContext* context, const FixedString& name, RecordValue* const& value)
{

    ScratchRecord* record = records->entries + first;
    for (uint32_t index = 0; index < count; ++index, ++record)
    {
        if (record)
            record->Initialize(context, name, value);
    }
}
}   // namespace f4m_14019ed80

// @f4 0x14019ef20
namespace f4m_14019ef20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14019ef20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14019ef20Functor {
    const void* const* vtable;
    Unknown14019ef20Allocator* allocator;
};

class Unknown14019ef20Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown14019ef20Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_1401a2720(Unknown14019ef20Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14019ef20Iterator {
public:
    explicit Unknown14019ef20Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14019ef20Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14019ef20Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14019ef20Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14019ef20Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14019ef20Iterator<void*>(first);
    }
    Unknown14019ef20Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14019ef20Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown14019ef20Array& other) const;

    Unknown14019ef20Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14019ef20Array::CopyTo(Unknown14019ef20Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_1401a2720(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14019ef20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14019ef20

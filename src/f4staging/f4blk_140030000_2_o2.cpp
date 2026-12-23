// src/f4staging/f4blk_140030000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400324d0
namespace f4m_1400324d0 {
// src: PC_PDB_2019 0x1400324d0

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    char pad08[0x68];
};

struct SubGraphDataArray {
    SubGraphData* pData;
    unsigned __int64 uiCapacity;
    unsigned int uiSize;
    char pad14[0x1c];

    template <class F>
    BSContainer::ForEachResult ForEach(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::Continue; ++i) {
            eResult = f(pData[i]);
        }
        return eResult;
    }
};

struct FindByIdentifier {
    FindByIdentifier(const SubgraphIdentifier& arIdentifier, const SubGraphData*& arpResult)
        : rIdentifier(arIdentifier), rpResult(arpResult) {}
    BSContainer::ForEachResult operator()(const SubGraphData& arData) const
    {
        rpResult = arData.Identifier.ulIdentifier == rIdentifier.ulIdentifier ? &arData : 0;
        return rpResult == 0 ? BSContainer::Continue : BSContainer::Stop;
    }
    const SubgraphIdentifier& rIdentifier;
    const SubGraphData*& rpResult;
};

class RaceSubGraphData {
public:
    const SubGraphData* RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const;

    template <class F>
    BSContainer::ForEachResult ForEachSubGraphData(const F& f) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < 10 && eResult == BSContainer::Continue; ++i) {
            const SubGraphDataArray& rArray = SubGraphDataArrayA[i];
            for (unsigned int j = 0; j < rArray.uiSize && eResult == BSContainer::Continue; ++j) {
                eResult = f(rArray.pData[j]);
            }
        }
        return eResult;
    }

    SubGraphDataArray SubGraphDataArrayA[10];
};

const SubGraphData* RaceSubGraphData::RetrieveDataFromIdentifier(const SubgraphIdentifier& arIdentifier) const
{
    const SubGraphData* pResult = 0;
    ForEachSubGraphData(FindByIdentifier(arIdentifier, pResult));
    return pResult;
}
}   // namespace f4m_1400324d0

// @f4 0x140032540
namespace f4m_140032540 {
// src: PC_PDB_2019 0x140032540

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return sizeFlags & 0x7fffffff; }
    void* GetData() const
    {
        return (sizeFlags & 0x80000000) ? const_cast<BSTSmallArrayHeapAllocator*>(this)->inlineData : heapData;
    }

    uint32_t sizeFlags;  // 0x00
    uint32_t unk04;      // 0x04
    union
    {
        uint8_t inlineData[N];  // 0x08
        void* heapData;         // 0x08
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t FindIndex(T const& arValue) const
    {
        uint32_t index = uint32_t(-1);
        for (uint32_t i = 0; i < base.size && index == uint32_t(-1); ++i)
        {
            if (static_cast<T const*>(allocator.GetData())[i] == arValue)
                index = i;
        }
        return index;
    }

    uint32_t AppendValue(T const& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
                *pEntry = arValue;
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

class RaceSubGraphData
{
public:
    unsigned short GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC);

    uint8_t SubGraphDataArrayA[480];                                              // 0x000
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8> > OwnedRaceA;            // 0x1e0
    uint8_t ucUseCount;                                                           // 0x1f8
};

unsigned short RaceSubGraphData::GetOrCreateAddingRaceIndex(unsigned int aAddingRaceIDC)
{
    unsigned int index = OwnedRaceA.FindIndex(aAddingRaceIDC);
    if (index == uint32_t(-1))
        index = OwnedRaceA.AppendValue(aAddingRaceIDC);
    return index < 0xffff ? static_cast<unsigned short>(index) : 0xffff;
}
}   // namespace f4m_140032540

// @f4 0x140032600
namespace f4m_140032600 {
extern void FUN_140035ce0(void*, uint32_t, uint32_t);
extern void FUN_141b11be0(void*);
void FUN_140032600(uint8_t* self)
{
    if (--*(uint8_t*)(self + 0x1f8) != 0) return;
    uint8_t* end = self + 0x1e0;
    for (uint8_t* p = self; p != end; p += 0x30) {
        if (*(void**)p) {
            FUN_140035ce0(p, 0, *(uint32_t*)(p + 0x10));
            ((BSTArrayHeapAllocator*)p)->Deallocate();
            *(uint32_t*)(p + 0x10) = 0;
        }
    }
    void* q = (*(uint32_t*)end & 0x80000000u) ? (void*)(end + 8) : *(void**)(end + 8);
    if (q) {
        FUN_141b11be0(end);
        *(uint32_t*)(end + 0x10) = 0;
    }
}
}   // namespace f4m_140032600

// @f4 0x1400328a0
namespace f4m_1400328a0 {
// BGSKeyword: the form type that carries a typed keyword (KYWD). Only the parts
// this file needs are declared; IsType resolves to the engine's own function.
class BGSKeyword
{
public:
    enum KeywordType : uint32_t
    {
        kNone,
        kComponentTechLevel,
        kAttachPoint,
        kComponentProperty,
        kInstantiationFilter,
        kModAssociation,
        kSound,
        kAnimArchetype,
        kFunctionCall,
        kRecipeFilter,
        kAttractionType,
        kDialogueSubtype,
        kQuestTarget,
        kAnimFlavor,
        kAnimGender,
        kAnimFaceArchetype,
        kQuestGroup,
        kAnimInjured,
        kDispelEffect,

        kTotal
    };

    bool IsType(KeywordType type) const;
};

// BSTSmallArray: a BSTArray that keeps its first elements inline. The high bit
// of the flags word says the element storage starts at the data member itself;
// otherwise the data member holds the heap block.
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    uint32_t size() const { return count; }

    bool empty() const { return count == 0; }

    const T* data() const { return (flags & 0x80000000) ? inlineStorage : heapData; }

    const T* begin() const { return empty() ? nullptr : data(); }

    const T* end() const { return empty() ? nullptr : data() + size(); }

private:
    uint32_t flags;
    union
    {
        T* heapData;
        T inlineStorage[N];
    };
    uint32_t count;
};

namespace
{
    // Ranks a keyword array: bit 1 for an animation archetype keyword, bit 0
    // for an animation gender keyword.
    // src: PC_PDB_2019 0x1400328a0
    unsigned int CalculateKeywordArrayRank(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA)
    {
        unsigned int rank = 0;
        const BGSKeyword* const* keyword = arKeywordA.begin();
        const BGSKeyword* const* keywordEnd = arKeywordA.end();
        while (keyword != keywordEnd)
        {
            const BGSKeyword* pKeyword = *keyword;
            if (pKeyword->IsType(BGSKeyword::kAnimArchetype))
            {
                rank |= 2;
                ++keyword;
                continue;
            }
            if (pKeyword->IsType(BGSKeyword::kAnimGender))
                rank |= 1;
            ++keyword;
        }
        return rank;
    }
}
}   // namespace f4m_1400328a0

// @f4 0x140032970
namespace f4m_140032970 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140032970(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140032970

// @f4 0x1400329f0
namespace f4m_1400329f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400329f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400329f0

// @f4 0x140032a80
namespace f4m_140032a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140032a80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140032a80

// @f4 0x140032ad0
namespace f4m_140032ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140032ad0(ManagedObject* const& object)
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
}   // namespace f4m_140032ad0

// @f4 0x140032b50
namespace f4m_140032b50 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140032b50(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140032b50

// @f4 0x140032b70
namespace f4m_140032b70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140032b70(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140032b70

// @f4 0x140032ba0
namespace f4m_140032ba0 {
class BGSKeyword;
class ScrapHeap;

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140032ba0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140032ba0Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray of keywords.
struct Unknown140032ba0Iterator {
    explicit Unknown140032ba0Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const*& Get() { return item; }
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown140032ba0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140032ba0Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown140032ba0Source : public BSScrapArrayAllocator {
public:
    Unknown140032ba0Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BGSKeyword* const*>(pBuffer);
        }
        return Unknown140032ba0Iterator(first);
    }
    Unknown140032ba0Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BGSKeyword* const*>(pBuffer) + base.size;
        }
        return Unknown140032ba0Iterator(last);
    }

    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140032ba0
class Unknown140032ba0Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown140032ba0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown140032ba0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(const BGSKeyword*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            const BGSKeyword** pData;
            if (allocator.capacityAndFlag & 0x80000000) {
                pData = &local;
            } else {
                pData = static_cast<const BGSKeyword**>(heap);
            }
            new (&pData[index]) const BGSKeyword*(item);
        }
    }

    // Builds the array as a copy of a scrap array.  src: PC_PDB_2019 0x140032ba0 (copy constructor)
    Unknown140032ba0Array* FUN_140032ba0(const Unknown140032ba0Source& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

Unknown140032ba0Array* Unknown140032ba0Array::FUN_140032ba0(const Unknown140032ba0Source& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_140032ba0

// @f4 0x140032ca0
namespace f4m_140032ca0 {
void FUN_140032cc0(void* apThis);

void* FUN_140032ca0(void* apThis)
{
	FUN_140032cc0(apThis);
	return apThis;
}
}   // namespace f4m_140032ca0

// @f4 0x140032e50
namespace f4m_140032e50 {
void FUN_140032ba0(void* apThis);

void* FUN_140032e50(void* apThis)
{
	FUN_140032ba0(apThis);
	return apThis;
}
}   // namespace f4m_140032e50

// @f4 0x140032e70
namespace f4m_140032e70 {
struct Array_140032e70 : public BSTArrayHeapAllocator
{
    void FUN_140033e20(uint32_t index, uint32_t flag, void* a, void* b, void* c, void* d, void* e);

    BSTArrayBase base;      // 0x10
};

uint32_t FUN_140032e70(Array_140032e70* array, void* a, void* b, void* c, void* d, void* e)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    uint32_t index = array->base.AddUninitialized(functor, capacity, 0x70);
    if (index != 0xffffffff)
        array->FUN_140033e20(index, 1, a, b, c, d, e);
    return index;
}
}   // namespace f4m_140032e70

// @f4 0x140032f20
namespace f4m_140032f20 {
struct Outer_f20 {
    void* data;
    uint32_t cap;
    char pad[4];
    BSTArrayBase array;
};
extern "C" void FUN_140033f20(void*, uint32_t, uint32_t, uint32_t);

uint32_t FUN_140032f20(Outer_f20* self, uint32_t v)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(functor, cap, 0x200);
    if (idx != 0xFFFFFFFFu)
        FUN_140033f20(self, idx, 1, v);
    return idx;
}
}   // namespace f4m_140032f20

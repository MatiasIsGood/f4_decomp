// src/f4staging/f4blk_140e80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140e88060
namespace f4m_140e88060 {
// src: PC_PDB_2019 0x140e88060
// <lambda_b0ccfa3fc6b75fb6191ae534292a3eac>::operator()  (Game/AI/AIProcess_MiddleHigh.cpp)

struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamMarker {
    void* buffer;
};

extern uint8_t DAT_145a66b78[];
extern uint8_t DAT_145a66b84[];
void FUN_140af0a00(StreamHeader* header, void* unused, void* a, void* b);

struct StreamPair {
    int32_t FUN_140e88060(const StreamSource* source);

    StreamHeader* header;
    StreamMarker* marker;
};

int32_t StreamPair::FUN_140e88060(const StreamSource* source) {
    int32_t result = 1;
    if (source) {
        StreamHeader* current = header;
        void* buffer = source->buffer;
        uint32_t bits = source->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        if (header->buffer == marker->buffer) {
            FUN_140af0a00(header, 0, DAT_145a66b78, DAT_145a66b84);
            result = 0;
        }
        return result;
    }
    return result;
}
}   // namespace f4m_140e88060

// @f4 0x140e880e0
namespace f4m_140e880e0 {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

void FUN_140e6ee50(unsigned __int64, unsigned __int64, Arg1*, unsigned int);

unsigned int FUN_140e880e0(Object* apThis, Arg1* apArg1)
{
	FUN_140e6ee50(apArg1->u20, apThis->p0->u0, apArg1, apArg1->u18);
	return 1;
}
}   // namespace f4m_140e880e0

// @f4 0x140e88120
namespace f4m_140e88120 {
struct Object_140e88120;
struct Object2_140e88120;
struct Object3_140e88120;

struct Object_140e88120
{
    uint8_t pad0[0x20];
    Object2_140e88120* m20; // +0x20
};

struct Object2_140e88120
{
    uint8_t pad0[0x40];
    Object3_140e88120* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3_140e88120
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416afe80(void*);
void FUN_141b111f0(void*);

int FUN_140e88120(void* apArg1, Object_140e88120* apArg2)
{
    void* value8 = apArg2->m20;
    void* value9 = apArg2->m20->m40;
    if (apArg2->m20->m40 != 0)
    {
        Object2_140e88120* value6 = apArg2->m20;
        void* value7 = apArg2->m20->m40;
        if (apArg2->m20->m50 != 0)
        {
            void* value = apArg2->m20;
            void* value2 = &apArg2->m20->m40->m8;
            int value3 = apArg2->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_1416afe80(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2_140e88120*)value;
            value7 = cur;
        }
        FUN_141b111f0(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e88120

// @f4 0x140e88270
namespace f4m_140e88270 {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void FUN_140d24430(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (FUN_140d24430), clears it and returns 1.
uint32_t FUN_140e88270(void* owner, ReleasedValueEvent* event)
{
    ReleasedValueHolder* holder = event->holder;
    FUN_140d24430(holder->value);
    holder->value = 0;
    return 1;
}
}   // namespace f4m_140e88270

// @f4 0x140e882c0
namespace f4m_140e882c0 {
struct Form_140e882c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e882c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e882c0** form);

struct Functor_140e882c0
{
    const uint8_t* formType;
    Collector_140e882c0** collector;

    uint32_t operator()(Form_140e882c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e882c0(Functor_140e882c0* self, Form_140e882c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e882c0

// @f4 0x140e88360
namespace f4m_140e88360 {
uint64_t FUN_140e6ee50(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t FUN_140e88360(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
    FUN_140e6ee50(value7, value9, arg2, value6);
    return 1;
}
}   // namespace f4m_140e88360

// @f4 0x140e88510
namespace f4m_140e88510 {
extern "C" void FUN_140d24430(void* self);

extern "C" int FUN_140e88510(void** self, void** other)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(*self);
    uint8_t* b = reinterpret_cast<uint8_t*>(*other);
    if (b[0x1A] == *a) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(other[4]);
        FUN_140d24430(*reinterpret_cast<void**>(obj + 0x28));
        *reinterpret_cast<void**>(obj + 0x28) = nullptr;
    }
    return 1;
}
}   // namespace f4m_140e88510

// @f4 0x140e886e0
namespace f4m_140e886e0 {
// A work item whose trailing count is returned after an optional lookup/merge step.
struct WorkItem {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t count38;
};

extern "C" void* FUN_140e8e770(WorkItem* item, void* a2, void* a3, void* a4);
extern "C" void FUN_140431bf0(void* entry, void* a2, void* a3, void* a4, bool a5);

uint32_t FUN_140e886e0(WorkItem* item, void* a2, void* a3, void* a4, bool a5) {
    void* entry = FUN_140e8e770(item, a2, a3, a4);
    if (entry) {
        FUN_140431bf0(entry, a2, a3, a4, a5);
    }
    return item->count38 - 1;
}
}   // namespace f4m_140e886e0

// @f4 0x140e88750
namespace f4m_140e88750 {
// The same machine code as AllocateSufficient<BGSHeadPart*,BSScrapArrayAllocator>(BSTArray<BGSHeadPart*,BSScrapArrayAllocator>&,uint) (0x140691190); the declarations below are named after that copy's types.

struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void FUN_140e88750(BGSHeadPartPtrArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace f4m_140e88750

// @f4 0x140e889b0
namespace f4m_140e889b0 {
struct SubgraphIdentifier { size_t identifier; };
class BSFixedString;
extern void FUN_141b41d70(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
};

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count, activeCount;
    bool forFirstPerson;

    SubGraphIdleRootData(const SubgraphIdentifier& id, const BSFixedString& name, bool firstPerson)
        : subGraphID(id), idleRootName(name), count(0), activeCount(0), forFirstPerson(firstPerson) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2);
};

template<> template<>
// src: PC_PDB_2019 0x140e889b0
void BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>::ConstructItems<const SubgraphIdentifier&, const BSFixedString&, bool>(
    unsigned aiStartIndex, unsigned aiCount, const SubgraphIdentifier& aP0, const BSFixedString& aP1, bool aP2)
{
    SubGraphIdleRootData* next = static_cast<SubGraphIdleRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SubGraphIdleRootData(aP0, aP1, aP2);
}
}   // namespace f4m_140e889b0

// @f4 0x140e88a80
namespace f4m_140e88a80 {
class BSClothExtraData;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e88a80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown140e88a80Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>.
class Unknown140e88a80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSClothExtraData*,BSTArrayHeapAllocator>::SetSize)
    bool FUN_140e8ea50(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(BSClothExtraData* const& item)
    {
        Unknown140e88a80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(BSClothExtraData*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSClothExtraData** pSlot = static_cast<BSClothExtraData**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown140e88a80Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return FUN_141b10f40(this, functor, capacity, auiSize, sizeof(BSClothExtraData*));
        }
        return true;
    }
    BSClothExtraData*& operator[](uint32_t auiIndex) { return static_cast<BSClothExtraData**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140e88a80
class Unknown140e88a80Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        BSClothExtraData* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(BSClothExtraData** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        BSClothExtraData* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            BSClothExtraData** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        BSClothExtraData** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        BSClothExtraData** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool FUN_140e88a80(Unknown140e88a80Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    BSClothExtraData** pCurrAddPos;
    BSClothExtraData** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown140e88a80Arena::FUN_140e88a80(Unknown140e88a80Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.FUN_140e8ea50(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140e88a80

// @f4 0x140e88d00
namespace f4m_140e88d00 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140e88d00(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140e88d00

// @f4 0x140e88d50
namespace f4m_140e88d50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140e88d50(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140e88d50

// @f4 0x140e88da0
namespace f4m_140e88da0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140e88da0 {
    void* items[32];
    PointerBlock140e88da0* next;
};

struct SegmentIterator140e88da0 {
    void** current;
    PointerBlock140e88da0* block;

    SegmentIterator140e88da0(void** position, PointerBlock140e88da0* owner) : current(position), block(owner) {}
    SegmentIterator140e88da0(const SegmentIterator140e88da0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140e88da0 {
    void* unk00;
    PointerBlock140e88da0* readBlock;
    void* unk10;
    PointerBlock140e88da0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140e88da0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140e88da0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140e88da0(Normalize(writeCursor), 0)
                                         : SegmentIterator140e88da0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140e88da0(SegmentedPointerArray140e88da0* array, void* const* value)
{
    int index = 0;
    SegmentIterator140e88da0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140e88da0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140e88da0

// @f4 0x140e88ec0
namespace f4m_140e88ec0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex_140e88ec0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e88ec0

// @f4 0x140e88f10
namespace f4m_140e88f10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e88f10

// @f4 0x140e88f60
namespace f4m_140e88f60 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct SubgraphIdentifier { size_t identifier; };
class BSFixedString { const char* data; };

struct SubGraphIdleRootData {
    SubgraphIdentifier subGraphID;
    BSFixedString idleRootName;
    signed char count;
    signed char activeCount;
    bool forFirstPerson;
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x140e88f60
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool RootPredicate(const SubGraphIdleRootData&, const SubgraphIdentifier&);
template unsigned Find<SubGraphIdleRootData, RootPredicate, BSTArrayHeapAllocator, SubgraphIdentifier>(
    const BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator>&, const SubgraphIdentifier&, unsigned, RootPredicate&);
}   // namespace f4m_140e88f60

// src/f4staging/f4blk_1400d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1400da050
namespace f4m_1400da050 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<ExtraAnimSounds::SoundData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* FUN_1400da050(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_1400da050(BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerExtraAnimSounds_SoundDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1400da050

// @f4 0x1400da140
namespace f4m_1400da140 {
class BGSKeyword;
class TBO_InstanceData;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};
class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* keyword) const;
};

template <class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V> struct BSTScatterTableTraits {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class K, class V> class BSTScatterTableKernel : BSTScatterTableTraits<K,V>, BSTScatterTableDefaultHashPolicy<K> {
protected:
    typedef BSTScatterTableEntry<K,V> Entry;
    uint32_t uiSize, uiFree, uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned hash, const K& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class K, class V> class BSTDefaultScatterTable : BSTScatterTableKernel<K,V> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
public:
    bool GetAt(K key, V& value) const
    {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern BSTDefaultScatterTable<const BGSRefAlias*, BGSKeywordForm*> DAT_143714258;

// src: PC_PDB_2019 0x1400da140
bool BGSRefAlias::HasKeyword(const BGSKeyword* keyword) const
{
    BGSKeywordForm* keywords = 0;
    DAT_143714258.GetAt(this, keywords);
    if (keywords)
        return keywords->HasKeyword(keyword, 0);
    return false;
}
}   // namespace f4m_1400da140

// @f4 0x1400da1c0
namespace f4m_1400da1c0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1400da1c0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1400da1c0

// @f4 0x1400da320
namespace f4m_1400da320 {
// FUN_1400da320: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da320 {
    void FUN_1400da320(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1400da320::FUN_1400da320(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_1400da320

// @f4 0x1400da360
namespace f4m_1400da360 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTSmallArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1400da360 {
    BSTSmallArrayHeapAllocator<0x28> allocator;  // 00
    BSTArrayBase base;                // 30

    bool FUN_1400da360(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1400da360::FUN_1400da360(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x28> > functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1400da360

// @f4 0x1400da3a0
namespace f4m_1400da3a0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1400da3a0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1400da3a0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1400da3a0::FUN_1400da3a0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1400da3a0

// @f4 0x1400da3e0
namespace f4m_1400da3e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1400da3e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1400da3e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1400da3e0::FUN_1400da3e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1400da3e0

// @f4 0x1400da420
namespace f4m_1400da420 {
// FUN_1400da420: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da420 {
    void FUN_1400da420(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1400da420::FUN_1400da420(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_1400da420

// @f4 0x1400da460
namespace f4m_1400da460 {
// FUN_1400da460: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da460 {
    void FUN_1400da460(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1400da460::FUN_1400da460(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_1400da460

// @f4 0x1400da4a0
namespace f4m_1400da4a0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1400da4a0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1400da4a0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1400da4a0::FUN_1400da4a0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1400da4a0

// @f4 0x1400da4e0
namespace f4m_1400da4e0 {
// FUN_1400da4e0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 280-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da4e0 {
    void FUN_1400da4e0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1400da4e0::FUN_1400da4e0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 280);
}
}   // namespace f4m_1400da4e0

// @f4 0x1400da520
namespace f4m_1400da520 {
// FUN_1400da520: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da520 {
    void FUN_1400da520(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1400da520::FUN_1400da520(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 32);
}
}   // namespace f4m_1400da520

// @f4 0x1400da560
namespace f4m_1400da560 {
// FUN_1400da560: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 1-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1400da560 {
    void FUN_1400da560(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1400da560::FUN_1400da560(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 1);
}
}   // namespace f4m_1400da560

// @f4 0x1400da5a0
namespace f4m_1400da5a0 {
template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heapStorage;
        char inlineStorage[InlineBytes];
    };
    uint32_t count;
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Allocate(uint32_t capacity, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* backingAllocator)
        : allocator(backingAllocator)
    {
    }
};

typedef BSTSmallArrayHeapAllocator<40> PointerArray;
typedef BSTArrayAllocatorFunctor<PointerArray> PointerArrayAllocator;
bool FUN_141b10d50(uint32_t* count, PointerArrayAllocator* allocator, uint32_t capacity, uint32_t elementSize);

void FUN_1400da5a0(PointerArray* array, uint32_t minimumCapacity, uint32_t count)
{
    array->count = 0;
    PointerArrayAllocator allocator(array);
    if (FUN_141b10d50(&array->count, &allocator, minimumCapacity > count ? minimumCapacity : count, sizeof(void*)) && count)
        array->count = count;
}
}   // namespace f4m_1400da5a0

// @f4 0x1400da600
namespace f4m_1400da600 {
// src: PDB 1.10.155

extern "C" void* DAT_142c4a948[];
extern "C" bool FUN_141b10d50(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);
extern "C" void FUN_141b10d00(void* arrBase);

struct LocalFunc_1400da600 {
    void* vftable;
    void* allocator;
};

struct SmallArr_1400da600 {
    uint32_t cap;
    uint32_t unk04;
    uint64_t f08;
    uint64_t f10;
    uint32_t uiSize;
    uint32_t unk1c;
    SmallArr_1400da600() : cap(0x80000000u) {
        FUN_141b10d00(&uiSize);
    }
};

struct Arr_1400da600 {
    SmallArr_1400da600* pData;
    uint32_t uiCapacity;
    uint32_t unk0c;
    uint32_t uiSize;

    bool InitialSetup_1400da600(uint32_t initCap, uint32_t initSize);
};

bool Arr_1400da600::InitialSetup_1400da600(uint32_t initCap, uint32_t initSize) {
    uiSize = 0;
    uint32_t allocCap = (initCap > initSize) ? initCap : initSize;
    LocalFunc_1400da600 func;
    func.vftable = DAT_142c4a948;
    func.allocator = this;
    bool ok = FUN_141b10d50(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(SmallArr_1400da600));
    if (ok && initSize) {
        SmallArr_1400da600* p = pData;
        for (uint32_t i = 0; i < initSize; ++i) {
            ::new (&p[i]) SmallArr_1400da600();
        }
        uiSize = initSize;
    }
    return ok;
}
}   // namespace f4m_1400da600

// @f4 0x1400da6f0
namespace f4m_1400da6f0 {
struct HeapPointerArray_1400da6f0 : BSTArrayHeapAllocator {
    BSTArrayBase count;                  
};

struct ArrayElement_1400da6f0 {
    void* object;                        
    uint8_t flags;                       
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_1400da6f0(HeapPointerArray_1400da6f0* array, uint32_t position, const ArrayElement_1400da6f0* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = FUN_141b10e10(&array->count, allocator, static_cast<void**>(array->data),
                            array->capacity, position, sizeof(ArrayElement_1400da6f0));
    if (ok) {
        ArrayElement_1400da6f0* target = static_cast<ArrayElement_1400da6f0*>(array->data) + position;
        if (target != 0) {
            target->object = value->object;
            target->flags = value->flags;
        }
    }
    return ok;
}
}   // namespace f4m_1400da6f0

// @f4 0x1400da770
namespace f4m_1400da770 {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct Item24 {
    uint64_t word0;
    uint64_t word1;
    uint64_t word2;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool FUN_1400da770(Item24Array* array, uint32_t index, const Item24* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index,
                                  sizeof(Item24));
    if (inserted) {
        Item24* slot = &static_cast<Item24*>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return inserted;
}
}   // namespace f4m_1400da770

// @f4 0x1400da800
namespace f4m_1400da800 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void *DAT_142c4a948[];

// BSTArrayBase::InsertUninitialized (FUN_141b10e10)
extern bool __fastcall FUN_141b10e10(
    BSTArrayBase* pBase,
    BSTArrayBase::IAllocatorFunctor* pFunctor,
    void* pBuffer,
    uint32_t iAllocSize,
    uint32_t aiIndex,
    uint32_t itemSize);

// BSTArray template instantiation layout // src: PDB 1.10.155
struct BSTArray_KeywordBool {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BSTTuple<BGSKeyword const *,bool>,BSTArrayHeapAllocator>::InsertUninitialized // src: PDB 1.10.155
bool __fastcall FUN_1400da800(
    BSTArray_KeywordBool* pArray,
    uint32_t aiIndex)
{
    uint32_t iAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(&pArray->allocator);
    
    return FUN_141b10e10(
        &pArray->base,
        &arFunctor,
        pBuffer,
        iAllocSize,
        aiIndex,
        0x10u);
}
}   // namespace f4m_1400da800

// @f4 0x1400da840
namespace f4m_1400da840 {
extern "C" uint32_t FUN_141b10e10(
    BSTArrayBase* array,
    BSTArrayBase::IAllocatorFunctor& allocator,
    void* data,
    uint32_t capacity,
    uint32_t index,
    uint32_t itemSize);

// src: reasoned name
uint32_t InsertUninitialized24(BSTArrayHeapAllocator* heap, uint32_t index)
{
    const uint32_t capacity = heap->capacity;
    void* const data = heap->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(heap);
    return FUN_141b10e10(reinterpret_cast<BSTArrayBase*>(heap + 1),
                         allocator, data, capacity, index, 0x18);
}
}   // namespace f4m_1400da840

// @f4 0x1400da910
namespace f4m_1400da910 {
struct Actor
{
    uint8_t unk000[0x108];
    uint64_t flags108;
    uint8_t unk110[0x1A0 - 0x110];
    float unk1A0;
};

extern bool DAT_1438c4e44;

// True unless flag bit 15 is clear, the global switch is on and the value at +0x1A0 is not positive.
bool FUN_1400da910(Actor* actor)
{
    bool flagged = (actor->flags108 >> 15) & 1;
    if (flagged)
        return true;
    if (DAT_1438c4e44 && actor->unk1A0 <= 0.0f)
        return false;
    return true;
}
}   // namespace f4m_1400da910

// @f4 0x1400da940
namespace f4m_1400da940 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int FUN_1400da940(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1400da940

// @f4 0x1400da960
namespace f4m_1400da960 {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int FUN_1400da960(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace f4m_1400da960

// @f4 0x1400da980
namespace f4m_1400da980 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400da980(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_1400da980

// @f4 0x1400da990
namespace f4m_1400da990 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400da990(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 8);
}
}   // namespace f4m_1400da990

// @f4 0x1400da9a0
namespace f4m_1400da9a0 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_1400da9a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 8);
}
}   // namespace f4m_1400da9a0

// @f4 0x1400da9b0
namespace f4m_1400da9b0 {
struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBGSKeywordBoolArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
}
}   // namespace f4m_1400da9b0

// @f4 0x1400da9e0
namespace f4m_1400da9e0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>) */);
}
}   // namespace f4m_1400da9e0

// @f4 0x1400daa10
namespace f4m_1400daa10 {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>
struct BSTTupleBSFixedStringBSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSFixedStringBSFixedStringArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
}
}   // namespace f4m_1400daa10

// @f4 0x1400daa40
namespace f4m_1400daa40 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BreakableFXManager_ActiveFXArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(BreakableFXManager::ActiveFX) */);
}
}   // namespace f4m_1400daa40

// @f4 0x1400daa70
namespace f4m_1400daa70 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRefAliasInstanceDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(BGSRefAliasInstanceData) */);
}
}   // namespace f4m_1400daa70

// @f4 0x1400daaa0
namespace f4m_1400daaa0 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraGuardedRefData_GuardInfoArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(ExtraGuardedRefData::GuardInfo) */);
}
}   // namespace f4m_1400daaa0

// @f4 0x1400daad0
namespace f4m_1400daad0 {
struct ExtraLinkedRef_LinkedRef;  // ExtraLinkedRef::LinkedRef

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>
struct ExtraLinkedRef_LinkedRefArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void ExtraLinkedRef_LinkedRefArraySmall16::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 16  /* sizeof(ExtraLinkedRef::LinkedRef) */);
}
}   // namespace f4m_1400daad0

// @f4 0x1400dab10
namespace f4m_1400dab10 {
struct MarkerUsedData;  // MarkerUsedData

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void MarkerUsedDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(MarkerUsedData) */);
}
}   // namespace f4m_1400dab10

// @f4 0x1400dab40
namespace f4m_1400dab40 {
struct AITimeStamp;  // AITimeStamp

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void AITimeStampArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(AITimeStamp) */);
}
}   // namespace f4m_1400dab40

// @f4 0x1400dab80
namespace f4m_1400dab80 {
// Does nothing (an empty override or callback).
void FUN_1400dab80()
{
}
}   // namespace f4m_1400dab80

// @f4 0x1400dab90
namespace f4m_1400dab90 {
void FUN_1400dab90()
{
}
}   // namespace f4m_1400dab90

// @f4 0x1400daba0
namespace f4m_1400daba0 {
void* FUN_1400daba0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1400daba0

// @f4 0x1400dabb0
namespace f4m_1400dabb0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1400dabb0(Obj* self) { return (Obj*)((char*)self + 0xe00); }
}   // namespace f4m_1400dabb0

// @f4 0x1400dabc0
namespace f4m_1400dabc0 {
void* FUN_1400dabc0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1400dabc0

// @f4 0x1400dabd0
namespace f4m_1400dabd0 {
struct Entry
{
    uint64_t data[3];
};

struct Object
{
    Entry entries[2];
    volatile uint32_t uiStep;
};

extern "C" void FUN_140011ed0(Entry*, void*);

void FUN_1400dabd0(Object* obj, void* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += obj->uiStep;
    uiBucket &= 1;
    FUN_140011ed0(&obj->entries[uiBucket], apEntry);
}
}   // namespace f4m_1400dabd0

// @f4 0x1400dabf0
namespace f4m_1400dabf0 {
// Looks up a pointer key in a global hash map and returns its value, or 0 when absent.

struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap DAT_1437142b0;

unsigned long long FUN_1400dabf0(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_1437142b0.GetAt(key, value);
    return value;
}
}   // namespace f4m_1400dabf0

// @f4 0x1400dac50
namespace f4m_1400dac50 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value;
    HashEntry* next;
};

struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap DAT_143714220;

unsigned long long FUN_1400dac50(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_143714220.GetAt(key, value);
    return value;
}
}   // namespace f4m_1400dac50

// @f4 0x1400dacb0
namespace f4m_1400dacb0 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int FUN_1400dacb0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1400dacb0

// @f4 0x1400dacc0
namespace f4m_1400dacc0 {
unsigned int FUN_1400dacc0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400dacc0

// @f4 0x1400dacd0
namespace f4m_1400dacd0 {
unsigned int FUN_1400dacd0(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400dacd0

// @f4 0x1400dace0
namespace f4m_1400dace0 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int FUN_1400dace0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1400dace0

// @f4 0x1400dacf0
namespace f4m_1400dacf0 {
struct UnknownRecord
{
    __int64 unk00;
    int unk08;
};
int FUN_1400dacf0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1400dacf0

// @f4 0x1400dad00
namespace f4m_1400dad00 {
unsigned int FUN_1400dad00(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400dad00

// @f4 0x1400dad10
namespace f4m_1400dad10 {
unsigned int FUN_1400dad10(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_1400dad10

// @f4 0x1400dad20
namespace f4m_1400dad20 {
// src: reasoned — dispatches a virtual operation on the indexed embedded task.
void DispatchIndexedEmbeddedTask(void* owner, int32_t index)
{
    void* task = static_cast<uint8_t*>(owner) + 0x2E8 + static_cast<int64_t>(index) * 0x30;
    typedef void (*TaskMethod)(void* task);
    TaskMethod* methods = *static_cast<TaskMethod**>(task);
    methods[7](task);
}
}   // namespace f4m_1400dad20

// @f4 0x1400dad40
namespace f4m_1400dad40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1400dad40 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_1400dad40();
};

void* Cls1400dad40::FUN_1400dad40()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_1400dad40

// @f4 0x1400dad60
namespace f4m_1400dad60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1400dade0(void*);

void FUN_1400dad60(Object* apArg1)
{
    FUN_1400dade0(&apArg1->m8);
}
}   // namespace f4m_1400dad60

// @f4 0x1400dad70
namespace f4m_1400dad70 {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t availableCount;
    uint32_t capacity;
    PointerEntry* entries;
    PointerEntry* chainEnd;
};

bool FUN_1400dad70(const PointerTable* table, PointerEntry* entries, uint32_t hash, const void* const* key)
{
    PointerEntry* found = 0;
    if (entries)
    {
        const size_t index = size_t(table->capacity - 1) & size_t(hash);
        PointerEntry* entry = entries + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1400dad70

// @f4 0x1400dade0
namespace f4m_1400dade0 {
// CRC32 of a 64-bit value.
void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed);

struct ScatterEntry
{
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Scatter table keyed by a 64-bit value: capacity at +4, end-of-chain sentinel at +0x10, entries at +0x20.
struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;

    bool FUN_1400dade0(const uint64_t& key) const;
};

// Returns whether the table holds an entry for the key.
bool ScatterTable::FUN_1400dade0(const uint64_t& key) const
{
    uint32_t crc;
    FUN_141b10830(crc, key, 0);
    ScatterEntry* found = 0;
    if (entries)
    {
        ScatterEntry* entry = &entries[crc & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1400dade0

// @f4 0x1400daec0
namespace f4m_1400daec0 {
extern "C" int FUN_141b42170();
bool FUN_1400daec0() { return FUN_141b42170() == 0; }
}   // namespace f4m_1400daec0

// @f4 0x1400daee0
namespace f4m_1400daee0 {
extern "C" int FUN_141b42a90();
bool FUN_1400daee0() { return FUN_141b42a90() == 0; }
}   // namespace f4m_1400daee0

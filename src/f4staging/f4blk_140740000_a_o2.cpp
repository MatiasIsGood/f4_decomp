// src/f4staging/f4blk_140740000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <utility>
#include <cstdint>

// @f4 0x14074a340
namespace f4m_14074a340 {
extern "C" void* FUN_14073dab0(void* self);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142cfea78[];

struct Cls_14074a340 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x48];
    uint32_t unk60;
};

extern "C" int FUN_14074a340(Cls_14074a340* self, char* buffer, uint32_t size)
{
    char text[0x200];
    void* obj = FUN_14073dab0(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, char*, uint32_t)>(vtbl[0x1a])(obj, text, 0x200);
    } else {
        text[0] = 0;
    }
    return FUN_1400431d0(buffer, size, DAT_142cfea78,
                         self->unk14, self->unk60, text);
}
}   // namespace f4m_14074a340

// @f4 0x14074a3d0
namespace f4m_14074a3d0 {
void FUN_140152ba0();

void FUN_14074a3d0(void)
{
    FUN_140152ba0();
    return;
}
}   // namespace f4m_14074a3d0

// @f4 0x14074a3e0
namespace f4m_14074a3e0 {
struct Factory_14074a3e0
{
    virtual void  unk00();
    virtual void  unk01();
    virtual void* Create(uint32_t id); // slot 2
};

extern Factory_14074a3e0* DAT_145a05f90;

struct Object_14074a3e0;
void FUN_140154800(Object_14074a3e0* object, uint32_t id, void* extra);

struct Object_14074a3e0
{
    void FUN_14074a3e0(uint32_t id);

    uint8_t unk000[0x210];
    void*   created; // 0x210
};

void Object_14074a3e0::FUN_14074a3e0(uint32_t id)
{
    FUN_140154800(this, id, NULL);
    if (id)
    {
        created = DAT_145a05f90->Create(id);
    }
}
}   // namespace f4m_14074a3e0

// @f4 0x14074a7b0
namespace f4m_14074a7b0 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int FUN_14074a7b0(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(obj) + 0x10);
        FUN_141b11250(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_14074a7b0

// @f4 0x14074a830
namespace f4m_14074a830 {
// FUN_14074a830: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int FUN_14074a830(void* context, HeapArray* array)
{
    delete array;
    return 1;
}
}   // namespace f4m_14074a830

// @f4 0x14074a8d0
namespace f4m_14074a8d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14074a8d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074a8d0

// @f4 0x14074a950
namespace f4m_14074a950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14074a950(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14074a950

// @f4 0x14074aa20
namespace f4m_14074aa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14074aa20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14074aa20

// @f4 0x14074aa70
namespace f4m_14074aa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14074aa70(ManagedObject* const& object)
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
}   // namespace f4m_14074aa70

// @f4 0x14074aaf0
namespace f4m_14074aaf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14074aaf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14074aaf0

// @f4 0x14074ab10
namespace f4m_14074ab10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14074ab10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14074ab10

// @f4 0x14074ab60
namespace f4m_14074ab60 {
// The scrap-heap block of a BSTArray: the scrap heap, then the data and its capacity.
class BSScrapArrayAllocator
{
public:
	void* pScrapHeap;
	void* data;
	uint32_t capacity;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

	uint32_t Find(const T& arValue)
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
		{
			if ((*this)[i] == arValue)
				uiIndex = i;
		}
		return uiIndex;
	}

	uint32_t Add(const T& arValue)
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		const uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
		if (uiIndex != (uint32_t)-1)
			new (&(*this)[uiIndex]) T(arValue);
		return uiIndex;
	}
};

// src: PC_PDB_2019 0x14074ab60
template <class T, class Allocator> unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue)
{
	unsigned int uiIndex = arArray.Find(arValue);
	if (uiIndex == (unsigned int)-1)
		uiIndex = arArray.Add(arValue);
	return uiIndex;
}

template unsigned int AddUnique<unsigned short, BSScrapArrayAllocator>(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                                                       const unsigned short& arValue);
}   // namespace f4m_14074ab60

// @f4 0x14074ac10
namespace f4m_14074ac10 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    unsigned char* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned char* QBuffer() const { return this->pBuffer; }
    T& operator[](unsigned index) { return reinterpret_cast<T*>(this->pBuffer)[index]; }
};
template<class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& value, const T& pivot) const;
};

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x14074ac10
unsigned ArrayPartitionRecursive(BSTArray<unsigned short, BSScrapArrayAllocator>& arArray,
                                 const ArrayQuickSortFunctor<unsigned short>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const size_t firstOffset = aiLowIndex * sizeof(unsigned short);
    const unsigned short& pivot = *reinterpret_cast<unsigned short*>(arArray.QBuffer() + firstOffset);
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arArray[last] > pivot)
            --last;
        while (left < last && arArray[left] <= pivot)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    unsigned char* storage = arArray.QBuffer();
    unsigned short& first = *reinterpret_cast<unsigned short*>(storage + firstOffset);
    unsigned short& end = reinterpret_cast<unsigned short*>(storage)[last];
    std::swap(first, end);
    return last;
}
}   // namespace f4m_14074ac10

// @f4 0x14074ace0
namespace f4m_14074ace0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_14074ac10(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_14074ace0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_14074ac10(sorter, data, low, high);
            if (pivot != 0)
                FUN_14074ace0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14074ace0

// @f4 0x14074ad70
namespace f4m_14074ad70 {
struct SearchObject
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchKey
{
    uint16_t value;
};

int FUN_14074ad70(SearchObject* object, SearchKey* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_14074ad70

// @f4 0x14074adc0
namespace f4m_14074adc0 {
uint32_t FUN_14074adc0(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14074adc0

// @f4 0x14074ae20
namespace f4m_14074ae20 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int32_t* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_14074ae20();
};

// Frees every array value held in the table.
void EntryTable::FUN_14074ae20()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace f4m_14074ae20

// @f4 0x14074af10
namespace f4m_14074af10 {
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

void FUN_14074af10(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14074af10

// @f4 0x14074afd0
namespace f4m_14074afd0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_14074ac10(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_14074ace0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_14074afd0(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_14074ac10(list, context, 0, last);
            if (pivot != 0)
                FUN_14074ace0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_14074ace0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14074afd0

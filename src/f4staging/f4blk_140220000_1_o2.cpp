// src/f4staging/f4blk_140220000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1402210b0
namespace f4m_1402210b0 {
int32_t FUN_1402210b0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1402210b0

// @f4 0x140221100
namespace f4m_140221100 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectREFR*, TESObjectREFR*>: tells whether two items are the same.
struct TESObjectREFREqualFunctor {
    bool operator()(const TESObjectREFR* a, const TESObjectREFR* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140221100(TESObjectREFRPtrArray& array, TESObjectREFR*& key, uint32_t start, TESObjectREFREqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectREFR**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140221100

// @f4 0x140221150
namespace f4m_140221150 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140221150 {
    void* items[32];
    PointerBlock140221150* next;
};

struct SegmentIterator140221150 {
    void** current;
    PointerBlock140221150* block;

    SegmentIterator140221150(void** position, PointerBlock140221150* owner) : current(position), block(owner) {}
    SegmentIterator140221150(const SegmentIterator140221150& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140221150 {
    void* unk00;
    PointerBlock140221150* readBlock;
    void* unk10;
    PointerBlock140221150* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140221150* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140221150 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221150(Normalize(writeCursor), 0)
                                         : SegmentIterator140221150(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_140221150(SegmentedPointerArray140221150* array, void* const* value)
{
    int index = 0;
    SegmentIterator140221150 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140221150* block = it.block;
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
}   // namespace f4m_140221150

// @f4 0x140221220
namespace f4m_140221220 {
int32_t FUN_140221220(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140221220

// @f4 0x140221290
namespace f4m_140221290 {
// FUN_140221290: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword140221290 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int FUN_140221290(const ArrQword140221290* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140221290

// @f4 0x1402212e0
namespace f4m_1402212e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1402212e0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1402212e0

// @f4 0x140221330
namespace f4m_140221330 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140221330(TESObjectREFRPtrArray& array, TESObjectREFR*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectREFR**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140221330

// @f4 0x140221380
namespace f4m_140221380 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int FUN_140221380(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries + startIndex;
        if (entry->first == target->first && entry->second == target->second)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_140221380

// @f4 0x1402213e0
namespace f4m_1402213e0 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int FUN_1402213e0(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1402213e0

// @f4 0x140221440
namespace f4m_140221440 {
// 12-byte element: an unordered pair of ids and a value.  src: reasoned layout (pair compared both ways)
struct IdPair140221440 {
    uint32_t first;
    uint32_t second;
    uint32_t value;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block140221440 {
    IdPair140221440 items[32];
    Block140221440* next;
};

struct SegmentIterator140221440 {
    IdPair140221440* current;
    Block140221440* block;

    SegmentIterator140221440(IdPair140221440* position, Block140221440* owner) : current(position), block(owner) {}
    SegmentIterator140221440(const SegmentIterator140221440& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray140221440 {
    void* unk00;
    Block140221440* readBlock;
    void* unk10;
    Block140221440* lastBlock;
    void* unk20;
    IdPair140221440* writeCursor;
    IdPair140221440* readCursor;

    inline IdPair140221440* Normalize(IdPair140221440* position) const
    {
        Block140221440* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (IdPair140221440*)block->next;
        }
        return position;
    }

    inline SegmentIterator140221440 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221440(Normalize(writeCursor), 0)
                                         : SegmentIterator140221440(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedEdgeArray_IndexOf_140221440(SegmentedArray140221440* array, const IdPair140221440* value)
{
    int index = 0;
    SegmentIterator140221440 it = array->Begin();
    IdPair140221440* end = array->Normalize(array->writeCursor);
    IdPair140221440* current = it.current;
    Block140221440* block = it.block;
    while (current != end) {
        if ((current->first == value->first && current->second == value->second) || (current->first == value->second && current->second == value->first))
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (IdPair140221440*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140221440

// @f4 0x140221520
namespace f4m_140221520 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt60Stride70FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 28 + 24] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140221520

// @f4 0x140221570
namespace f4m_140221570 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock140221570 {
    uint32_t items[32];
    DwordBlock140221570* next;
};

struct SegmentIterator140221570 {
    uint32_t* current;
    DwordBlock140221570* block;

    SegmentIterator140221570(uint32_t* position, DwordBlock140221570* owner) : current(position), block(owner) {}
    SegmentIterator140221570(const SegmentIterator140221570& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray140221570 {
    void* unk00;
    DwordBlock140221570* readBlock;
    void* unk10;
    DwordBlock140221570* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock140221570* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator140221570 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140221570(Normalize(writeCursor), 0)
                                         : SegmentIterator140221570(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf_140221570(SegmentedDwordArray140221570* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator140221570 it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock140221570* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace f4m_140221570

// @f4 0x140221650
namespace f4m_140221650 {
void FUN_140221670(void* apA, void* apB, void* apC, void* apOut);

void FUN_140221650(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FUN_140221670(apA, apB, apC, acBuffer);
}
}   // namespace f4m_140221650

// @f4 0x140221670
namespace f4m_140221670 {
struct TESForm;
struct WorkshopMenuNode;
struct WorkshopNodePointer {
  WorkshopMenuNode *node;
};
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {
  WorkshopMenuNode *get(unsigned index) const {
    return static_cast<const WorkshopNodePointer *>(data)[index].node;
  }
};
extern const char *FUN_1401599b0(TESForm *);
extern int FUN_1404b07c0(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = FUN_1401599b0(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), FUN_1401599b0(filterKeyword));
  }
};
// src: modding community workshop menu and constructible object layouts
static int compareNodes(const WorkshopMenuNode &left,
                        const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = FUN_1401599b0(a);
        const char *second = FUN_1401599b0(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = FUN_1404b07c0(a, left.form);
    int y = FUN_1404b07c0(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
int FUN_140221670(const WorkshopChildren &list, const WorkshopNodePointer &key,
                  void *, bool &found) {
  found = false;
  int result = -1;
  if (!list.size) {
    result = 0;
  } else {
    int low = 0;
    int high = list.size - 1;
    while (low <= high && result == -1) {
      int mid = low + ((high - low) >> 1);
      int cmp = compareNodes(*key.node, *list.get(mid));
      if (cmp > 0)
        low = mid + 1;
      else if (cmp < 0)
        high = mid - 1;
      else {
        result = mid;
        found = true;
      }
    }
    if (result == -1)
      result = low;
  }
  return result;
}
}   // namespace f4m_140221670

// @f4 0x1402219c0
namespace f4m_1402219c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct AllocationArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void** GetIterator(uint32_t index) const
    {
        void** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t FUN_1402219c0(const AllocationArray* allocations)
{
    for (void** entry = allocations->GetIterator(0), **end = allocations->GetIterator(allocations->count);
         entry != end; ++entry)
    {
        void* memory = *entry;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }
    return 1;
}
}   // namespace f4m_1402219c0

// @f4 0x140221a40
namespace f4m_140221a40 {
// PowerUtils::PowerGrid is a private element type.  src: PDB 1.10.155
struct PowerGrid;

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// PowerUtils::PowerGrid::~PowerGrid  // src: PDB 1.10.155
void FUN_14023a900(PowerGrid* grid);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* heap, PowerGrid* ptr, bool freeMemory);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>>  // src: PDB 1.10.155
__int64 FUN_140221a40(BSTArray<PowerGrid*, BSTArrayHeapAllocator>* array,
                      BSContainer::ArrayElementDeleter<PowerGrid>* deleter)
{
    PowerGrid** it = array->begin();
    PowerGrid** itEnd = array->end();
    for (; it != itEnd; ++it) {
        PowerGrid* element = *it;
        if (element != nullptr) {
            FUN_14023a900(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, element, false);
        }
    }
    return 1;
}
}   // namespace f4m_140221a40

// @f4 0x140221b70
namespace f4m_140221b70 {
struct Item;
struct Target;

void FUN_1403fcb00(Item* a_item, Target* a_target, void* a_extra, bool a_flag);

// The caller's context: a reference to the target every item is applied to.
struct ApplyContext
{
	Target*& target;
};

// An array of item pointers (block at +8, count at +0x18).
struct ItemList
{
	void* unk00;
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Item** begin() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data);
	}

	Item** end() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data) + base.size;
	}

	int FUN_140221b70(ApplyContext& a_context);
};

// Applies every item of the list to the context's target; always carries on.
int ItemList::FUN_140221b70(ApplyContext& a_context)
{
	for (Item* item : *this)
	{
		if (item)
			FUN_1403fcb00(item, a_context.target, 0, true);
	}
	return 1;
}
}   // namespace f4m_140221b70

// @f4 0x140221be0
namespace f4m_140221be0 {
extern "C" {
    void FUN_1402293a0(void* param_rcx, void* param_rdx);
}

void FUN_140221be0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_1402293a0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140221be0

// @f4 0x140221c10
namespace f4m_140221c10 {
// One entry of the engine's shared string pool.  src: PDB 1.10.155
namespace BSStringPool {
struct Entry;
}

// BSIntrusiveRefCounted  src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

namespace BSConnectPoint {
// BSConnectPoint::Parent: one connect-point parent definition; only the name
// fields are read here.  src: PDB 1.10.155
struct Parent : BSIntrusiveRefCounted {
    BSFixedString ParentName;
    BSFixedString Name;
};
}  // namespace BSConnectPoint

// BSTSmartPointer<T>: owning handle to a refcounted object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// WouldSnap's connect-point visitor lambda.  src: PDB 1.10.155
struct ConnectPointVisitor;

// ForEachConnectPoint's filter lambda: captures the parent-name filter and the
// visitor by reference.  src: PDB 1.10.155
struct ParentNameFilterVisitor {
    const BSFixedString** apParentNameFilter;
    const ConnectPointVisitor* arVisitor;
};

// `anonymous namespace'::ConnectPointNamesMatch  // src: PDB 1.10.155
bool FUN_1401fec90(const BSFixedString* a_expected, const BSFixedString* a_actual);

// WouldSnap::__l17::<lambda_9dace97028ed6782c305bf9b35cffcb0>::operator()  // src: PDB 1.10.155
int FUN_1401ff750(const ConnectPointVisitor* visitor,
                  const BSTSmartPointer<BSConnectPoint::Parent>* parent);

// The shared parent-name filter string.  src: STRING "Workshop"
extern BSFixedString DAT_1458e0b10;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::ForEach<<lambda_a3ebd9f70314a547167d74a7bfd74781> >  // src: PDB 1.10.155
int FUN_140221c10(BSTArray<BSTSmartPointer<BSConnectPoint::Parent>, BSTArrayHeapAllocator>* parents,
                  const ParentNameFilterVisitor* functor)
{
    int cont = 1;
    for (BSTSmartPointer<BSConnectPoint::Parent>* it = parents->begin(),
                                                  *itEnd = parents->end();
         it != itEnd; ++it) {
        auto visit = [&functor](BSTSmartPointer<BSConnectPoint::Parent>* item) -> int {
            int result = 1;
            if ((*functor->apParentNameFilter != nullptr &&
                 item->pPtr->ParentName.pData == DAT_1458e0b10.pData &&
                 FUN_1401fec90(*functor->apParentNameFilter, &item->pPtr->Name)) ||
                *functor->apParentNameFilter == nullptr) {
                result = FUN_1401ff750(functor->arVisitor, item);
            }
            return result;
        };
        cont = visit(it);
        if (cont != 1) {
            break;
        }
    }
    return cont;
}
}   // namespace f4m_140221c10

// @f4 0x140221ce0
namespace f4m_140221ce0 {
void FUN_140224fd0(void* self, void** value);

void FUN_140221ce0(void* self, void* value)
{
    void* saved = value;
    FUN_140224fd0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140221ce0

// @f4 0x140221d00
namespace f4m_140221d00 {
extern "C" {
    void FUN_140229450(void* param_rcx, void* param_rdx);
}

void FUN_140221d00(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_140229450(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140221d00

// @f4 0x140221d30
namespace f4m_140221d30 {
// FUN_140221d30: hands each item of an array that passes the filter to FUN_1402142b0 with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind DAT_1458e0da0 and FUN_1401fec90 matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* DAT_1458e0da0;
bool FUN_1401fec90(Name* name, ItemKey* key);
uint32_t FUN_1402142b0(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == DAT_1458e0da0 && FUN_1401fec90(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = FUN_1402142b0(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t FUN_140221d30(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140221d30(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140221d30

// @f4 0x140221e00
namespace f4m_140221e00 {
void FUN_1402250a0(void* self, void** value);

void FUN_140221e00(void* self, void* value)
{
    void* saved = value;
    FUN_1402250a0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140221e00

// @f4 0x140221e20
namespace f4m_140221e20 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140221e20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A connect point's parent; its intrusive reference count at 0x00.  src: PC_PDB_2019 (BSConnectPoint::Parent)
struct Unknown140221e20Parent {
    uint32_t refCount;
    uint32_t unk04;
    uint64_t unk08;
    const char* name;
};

// A BSTSmartPointer<BSConnectPoint::Parent>.  src: PC_PDB_2019 (BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>)
struct Unknown140221e20Ptr {
    Unknown140221e20Ptr(const Unknown140221e20Ptr& rhs)
    {
        pObject = rhs.pObject;
        if (rhs.pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pObject->refCount));
        }
    }

    Unknown140221e20Parent* pObject;
};

// The snap point name compared against.
extern const char* DAT_1458d5470;

// IsValidSnapPoint (anonymous namespace).  src: PC_PDB_2019 0x1401fc4e0
bool FUN_1401fc4e0(const Unknown140221e20Ptr& arspItemConnectPoint);

// A BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >.
struct Unknown140221e20Array {
    void Add(const Unknown140221e20Ptr& item)
    {
        Unknown140221e20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown140221e20Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140221e20Ptr*>(allocator.data) + index) Unknown140221e20Ptr(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The object that collects the snap points.
struct Unknown140221e20Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown140221e20Array snapPoints;
};

// The lambda visited on every parent: collects the valid snap points.
struct Unknown140221e20Lambda {
    Unknown140221e20Owner** owner;
};
// The array of parent pointers ForEach walks.  src: PC_PDB_2019 0x140221e20 (BSConnectPoint::Parents::ForEach)
class Unknown140221e20Parents {
public:
    const Unknown140221e20Ptr* begin() const
    {
        const Unknown140221e20Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown140221e20Ptr*>(data);
        }
        return first;
    }
    const Unknown140221e20Ptr* end() const
    {
        const Unknown140221e20Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown140221e20Ptr*>(data) + size;
        }
        return last;
    }

    // Collects the parents named like the snap point that are valid snap points.  src: PC_PDB_2019 0x140221e20
    BSContainer::ForEachResult FUN_140221e20(const Unknown140221e20Lambda& arFunc) const;

    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult Unknown140221e20Parents::FUN_140221e20(const Unknown140221e20Lambda& arFunc) const
{
    const Unknown140221e20Ptr* item = begin();
    const Unknown140221e20Ptr* last = end();
    for (; item != last; ++item) {
        const Unknown140221e20Ptr& arspParent = *item;
        if (arspParent.pObject->name == DAT_1458d5470) {
            Unknown140221e20Owner** ppOwner = arFunc.owner;
            if (FUN_1401fc4e0(arspParent)) {
                (*ppOwner)->snapPoints.Add(arspParent);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140221e20

// @f4 0x140221f20
namespace f4m_140221f20 {
struct Item_FUN_140221f20 {
    char pad[0x10];
    void* tag;
};

struct List_FUN_140221f20 {
    Item_FUN_140221f20** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_FUN_140221f20** begin() { return size == 0 ? 0 : data; }
    Item_FUN_140221f20** end() { return size == 0 ? 0 : data + size; }
};

extern void* DAT_1458d5470;
int FUN_1402001f0(void* ctx, Item_FUN_140221f20** item);

int FUN_140221f20(List_FUN_140221f20* list, void** ctx)
{
    Item_FUN_140221f20** it = list->begin();
    Item_FUN_140221f20** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == DAT_1458d5470)
            r = FUN_1402001f0(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140221f20

// @f4 0x140221fc0
namespace f4m_140221fc0 {
// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* ctx)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == ctx->key->key) {
            if (*ctx->override != 0 || p->value != 0)
                *ctx->found = 1;
        }
        keepGoing = (*ctx->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace f4m_140221fc0

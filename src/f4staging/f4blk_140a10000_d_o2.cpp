// src/f4staging/f4blk_140a10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a1d000
namespace f4m_140a1d000 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a1d000 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a1d000(PointerArray_140a1d000* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d000

// @f4 0x140a1d060
namespace f4m_140a1d060 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140a1d060 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a1d060(PointerArray_140a1d060* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d060

// @f4 0x140a1d0c0
namespace f4m_140a1d0c0 {
struct ArrayEntry;
extern const void* const DAT_142c4a948[];

struct EntryArray;
struct ArrayAllocatorCall
{
    const void* const* vtable;
    EntryArray* array;
};

struct ArrayCount
{
    uint32_t value;
};

uint32_t FUN_141b10d80(ArrayCount* count, ArrayAllocatorCall* allocator, uint32_t capacity, uint32_t stride);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArrayCount count;

    uint32_t FUN_140a1d0c0(ArrayEntry* entry);
};

uint32_t EntryArray::FUN_140a1d0c0(ArrayEntry* entry)
{
    ArrayAllocatorCall allocator = { DAT_142c4a948, this };
    uint32_t index = FUN_141b10d80(&count, &allocator, capacity, sizeof(*entries));
    if (index != uint32_t(-1))
    {
        ArrayEntry** slot = entries + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_140a1d0c0

// @f4 0x140a1d120
namespace f4m_140a1d120 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a1d120(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a1d120

// @f4 0x140a1d180
namespace f4m_140a1d180 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_140a1d180(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_140a1d180

// @f4 0x140a1d2a0
namespace f4m_140a1d2a0 {
extern "C" {
bool __fastcall FUN_140a39150(void* fieldB8, void* target);
}

struct Item_140a1d2a0 {
    uint8_t pad00[0xb8];
    uint8_t fieldB8[8];
};

struct Ctx_140a1d2a0 {
    void* target;
    Item_140a1d2a0** foundPtrOut;
    bool* foundBoolOut;
};

struct Array_140a1d2a0 {
    uint64_t pad00;
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    Item_140a1d2a0** Data() const { return static_cast<Item_140a1d2a0**>(alloc.data); }

    Item_140a1d2a0** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = base.size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        base.MoveItems(alloc.data, idx, base.size - count, count, sizeof(Item_140a1d2a0*));
        if (--base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item_140a1d2a0** RemoveOrderedAt(uint32_t idx) {
        if (base.size == 1) {
            if (alloc.data) {
                base.size = 0;
                return 0;
            }
        } else {
            base.MoveItems(alloc.data, idx, idx + 1, base.size - idx - 1, sizeof(Item_140a1d2a0*));
            --base.size;
        }
        if (base.size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_140a1d2a0* ctx, bool fastRemove);
};

struct EndIter_140a1d2a0 {
    Item_140a1d2a0** ptr;
    EndIter_140a1d2a0(const Array_140a1d2a0* arr)
        : ptr(!arr->base.size ? 0 : (arr->Data() + arr->base.size)) {}
    ~EndIter_140a1d2a0() {}
};

// Iterates array elements, outputs and removes the first matching entry.
// src: PC_PDB_2019 0x140a1d2a0
void Array_140a1d2a0::ForEachRemovable(Ctx_140a1d2a0* ctx, bool fastRemove) {
    Item_140a1d2a0** it;
    if (base.size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140a1d2a0(this).ptr && result == 1) {
        bool removeItem = false;
        if (FUN_140a39150((*it)->fieldB8, ctx->target)) {
            *ctx->foundPtrOut = *it;
            removeItem = true;
            *ctx->foundBoolOut = true;
        }
        result = !removeItem;
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140a1d2a0

// @f4 0x140a1d5a0
namespace f4m_140a1d5a0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a spin lock at +0x1398 and the part worked on under it at +0x1340.
struct LockedWorkOwner_1398_1340 {
    char unk000[0x1340];
    char part[8];  // 1340
    char unk1348[0x50];
    BSSpinLock lock;  // 1398
};

void FUN_140a1d620(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x140a1d620 on the part at +0x1340 with the argument while
// holding the object's lock.
void FUN_140a1d5a0(LockedWorkOwner_1398_1340* owner, void* argument)
{
    BSAutoSpinLock locker(&owner->lock);
    FUN_140a1d620(owner->part, argument);
}
}   // namespace f4m_140a1d5a0

// @f4 0x140a1d620
namespace f4m_140a1d620 {
struct CompassEntry {
  unsigned id;
  float position[3];
  void *reference;
  float values[3];
  unsigned kind;
  unsigned attributes[3];
  unsigned char flags[2];

  CompassEntry(const CompassEntry &other) {
    id = other.id;
    position[0] = other.position[0];
    position[1] = other.position[1];
    position[2] = other.position[2];
    reference = other.reference;
    values[0] = other.values[0];
    values[1] = other.values[1];
    values[2] = other.values[2];
    kind = other.kind;
    attributes[0] = other.attributes[0];
    attributes[1] = other.attributes[1];
    attributes[2] = other.attributes[2];
    flags[0] = other.flags[0];
    flags[1] = other.flags[1];
  }
};

struct MarkerBlock {
  CompassEntry entries[48];
  MarkerBlock *next;
};

struct MarkerIterator {
  CompassEntry *entry;
  MarkerBlock *block;
  MarkerIterator(CompassEntry *p, MarkerBlock *b) : entry(p), block(b) {}
  void advance() {
    if (++entry >= block->entries + 48) {
      block = block->next;
      if (block)
        entry = block->entries;
    }
  }
};

struct MarkerAllocator {
  void *heap;
};
struct EmptyAllocator {};
template <class Allocator> struct BlockQueue : Allocator {
  MarkerBlock *head, **tailLink, *tail, *freeBlocks;
  CompassEntry *write, *read;
  unsigned count;

  void recycle() {
    MarkerBlock *next = head->next;
    if (head == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else {
      read = next->entries;
    }
    head->next = freeBlocks;
    MarkerBlock *old = head;
    head = next;
    freeBlocks = old;
  }

  MarkerIterator end() const {
    CompassEntry *limit = write;
    if (tail && limit >= tail->entries + 48 && tail->next)
      limit = tail->next->entries;
    return MarkerIterator(limit, 0);
  }

  MarkerIterator begin() const {
    return read == write ? end() : MarkerIterator(head ? read : 0, head);
  }
};

extern MarkerBlock *FUN_141b138a0(MarkerAllocator *, unsigned);
typedef BlockQueue<MarkerAllocator> MarkerBuffer;
typedef BlockQueue<EmptyAllocator> MarkerQueue;

void FUN_140a1d620(const MarkerQueue &source, MarkerBuffer &destination) {
  while (destination.count) {
    if (++destination.read >= destination.head->entries + 48)
      destination.recycle();
    --destination.count;
  }
  while (destination.head)
    destination.recycle();
  destination.tailLink = &destination.head;
  destination.tail = 0;
  destination.write = 0;
  destination.read = 0;
  MarkerIterator it = source.begin();
  MarkerIterator end = source.end();
  for (; it.entry != end.entry; it.advance()) {
    if (!destination.tail ||
        destination.write == destination.tail->entries + 48) {
      MarkerBlock *block = destination.freeBlocks;
      if (block)
        destination.freeBlocks = block->next;
      else
        block = FUN_141b138a0(&destination, sizeof(MarkerBlock));
      if (block) {
        block->next = 0;
        *destination.tailLink = block;
        destination.tailLink = &block->next;
      } else {
        block = 0;
      }
      destination.tail = block;
      destination.write = reinterpret_cast<CompassEntry *>(block);
      if (!destination.read)
        destination.read = destination.write;
    }
    ++destination.count;
    new (destination.write++) CompassEntry(*it.entry);
  }
}
}   // namespace f4m_140a1d620

// @f4 0x140a1d8c0
namespace f4m_140a1d8c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a1d8c0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d8c0

// @f4 0x140a1d910
namespace f4m_140a1d910 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a1d910(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d910

// @f4 0x140a1d960
namespace f4m_140a1d960 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a1d960(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d960

// @f4 0x140a1d9b0
namespace f4m_140a1d9b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a1d9b0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a1d9b0

// @f4 0x140a1da00
namespace f4m_140a1da00 {
struct HandleArray
{
    uint64_t* entries;
    uint8_t unk08[8];
    uint32_t count;

    int32_t FUN_140a1da00(const uint64_t* value, uint32_t start);
};

// Returns the first index at or after start holding the value, or -1.
int32_t HandleArray::FUN_140a1da00(const uint64_t* value, uint32_t start)
{
    int32_t result = -1;
    for (uint32_t index = start; index < count && result == -1; ++index)
    {
        if (entries[index] == *value)
        {
            result = index;
        }
    }
    return result;
}
}   // namespace f4m_140a1da00

// @f4 0x140a1da50
namespace f4m_140a1da50 {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;

    int32_t FUN_140a1da50(void* const& value) const;
};

int32_t PointerArray::FUN_140a1da50(void* const& value) const
{
    const uint32_t entryCount = count;
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (entryCount)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < entryCount);
    }
    return foundIndex;
}
}   // namespace f4m_140a1da50

// @f4 0x140a1daa0
namespace f4m_140a1daa0 {
// src: reasoned name. What the walk is given: two values and where to record a find.
struct FindContext {
    void* first;   // 00
    void* second;  // 08
    bool* found;   // 10
};

void FUN_140a1d2a0(void* owner, FindContext* context, bool deep);  // the walk

// src: reasoned name. Whether the walk finds a match for the two values.
bool FUN_140a1daa0(void* owner, void* first, void* second)
{
    bool found = false;
    FindContext context = {first, second, &found};
    FUN_140a1d2a0(owner, &context, true);
    return found;
}
}   // namespace f4m_140a1daa0

// @f4 0x140a1dae0
namespace f4m_140a1dae0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a1e440(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ac0;   // the static object
extern LazyResult* DAT_145a60a40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a1dae0(LazyArgument* argument)
{
    if (!DAT_145a60a40) {
        DAT_145a60a40 = FUN_140a1e440(&DAT_145a60ac0, argument);
    }
}
}   // namespace f4m_140a1dae0

// @f4 0x140a1db10
namespace f4m_140a1db10 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a1e4f0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60a50;   // the static object
extern LazyResult* DAT_145a60a38;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a1db10(LazyArgument* argument)
{
    if (!DAT_145a60a38) {
        DAT_145a60a38 = FUN_140a1e4f0(&DAT_145a60a50, argument);
    }
}
}   // namespace f4m_140a1db10

// @f4 0x140a1db40
namespace f4m_140a1db40 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a1e440(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60ac0;   // the static object
extern LazyResult* DAT_145a60a40;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a1db40(LazyArgument* argument)
{
    if (!DAT_145a60a40) {
        DAT_145a60a40 = FUN_140a1e440(&DAT_145a60ac0, argument);
    }
}
}   // namespace f4m_140a1db40

// @f4 0x140a1db70
namespace f4m_140a1db70 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a1e4f0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a60a50;   // the static object
extern LazyResult* DAT_145a60a38;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a1db70(LazyArgument* argument)
{
    if (!DAT_145a60a38) {
        DAT_145a60a38 = FUN_140a1e4f0(&DAT_145a60a50, argument);
    }
}
}   // namespace f4m_140a1db70

// @f4 0x140a1dba0
namespace f4m_140a1dba0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a1dba0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dba0

// @f4 0x140a1dc00
namespace f4m_140a1dc00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a1dc00(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dc00

// @f4 0x140a1dc60
namespace f4m_140a1dc60 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a1dc60(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dc60

// @f4 0x140a1dcc0
namespace f4m_140a1dcc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a1dcc0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a1dcc0

// @f4 0x140a1dd20
namespace f4m_140a1dd20 {
struct Manager140a1dd20 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a1dd20 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a1dd20* DAT_145a60a40;
extern Source140a1dd20* DAT_1458cec18;
extern char DAT_145a60ac0[];
Manager140a1dd20* FUN_140a1e440(void* storage, void* source);
void FUN_140a20140(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a1dd20(void* item)
{
    Manager140a1dd20* manager = DAT_145a60a40;
    if (manager == NULL)
    {
        manager = FUN_140a1e440(DAT_145a60ac0, DAT_1458cec18->data);
        DAT_145a60a40 = manager;
    }
    FUN_140a20140(manager->items, item);
}
}   // namespace f4m_140a1dd20

// @f4 0x140a1ddf0
namespace f4m_140a1ddf0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a1ddf0(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1ddf0

// @f4 0x140a1de60
namespace f4m_140a1de60 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a1de60(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1de60

// @f4 0x140a1ded0
namespace f4m_140a1ded0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a1ded0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a1ded0

// @f4 0x140a1def0
namespace f4m_140a1def0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a1def0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a1def0

// @f4 0x140a1df10
namespace f4m_140a1df10 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a1df10(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1df10

// @f4 0x140a1df80
namespace f4m_140a1df80 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a1df80(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a1df80

// @f4 0x140a1dff0
namespace f4m_140a1dff0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x8);
    return fields;
}
}   // namespace f4m_140a1dff0

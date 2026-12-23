// src/f4staging/f4blk_1424e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1424e6020
namespace f4m_1424e6020 {
// One element of the table; 0xc0 bytes each.  src: reasoned name
struct TableElement {
    char pad00[0xc0];
};

// The table the element belongs to.  src: reasoned name
struct ElementTable {
    TableElement* data;  // +0x00
    char pad08[8];
    uint32_t count;  // +0x10
};

extern "C" void FUN_1424e5e00(ElementTable* self, uint32_t index, uint32_t mode);

// Locates the element's slot in the table and hands it back through the out
// pointer (NULL when the table is empty).  src: reasoned name
TableElement** FindElement(ElementTable* self, TableElement** out, TableElement* const* element)
{
    uint32_t index = (uint32_t)(*element - self->data);

    FUN_1424e5e00(self, index, 1);

    if (self->count == 0)
        *out = NULL;
    else
        *out = self->data + index;

    return out;
}
}   // namespace f4m_1424e6020

// @f4 0x1424e60b0
namespace f4m_1424e60b0 {
extern "C" void FUN_1424e6140(void* self, uint32_t index, uint32_t count);

struct Container_1424e5f90 {
    void* begin;
    void* end;
    uint32_t size;
};

extern "C" void** FUN_1424e60b0(Container_1424e5f90* self, void** result, void** range)
{
    intptr_t diff = reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(range))
                  - reinterpret_cast<intptr_t>(*reinterpret_cast<uint8_t**>(self));
    int64_t quotient = diff / 48;
    uint32_t index = static_cast<uint32_t>(quotient);
    FUN_1424e6140(self, index, 1);
    if (self->size == 0) {
        *result = nullptr;
        return result;
    }
    uint64_t offset = static_cast<uint64_t>(index) * 48;
    *result = reinterpret_cast<uint8_t*>(self->begin) + offset;
    return result;
}
}   // namespace f4m_1424e60b0

// @f4 0x1424e6140
namespace f4m_1424e6140 {
extern void FUN_1424e55a0(void* self, uint32_t index, uint32_t count);

void FUN_1424e6140(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_1424e55a0(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x30);
    base->size -= count;
}
}   // namespace f4m_1424e6140

// @f4 0x1424e61c0
namespace f4m_1424e61c0 {
template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void FUN_1424e6250(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
struct __declspec(align(16)) NiMatrix3 { float rows[3][4]; };
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class NavMesh;
class BSNavmeshObstacleData;
template<class T> struct NiPointer { T* ptr; };
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        NavMesh* spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};
typedef BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator> OperationArray;
typedef BSTArrayIterator<DynamicNavmesh::OperationRecord> OperationIterator;

template<>
// src: PC_PDB_2019 0x1424e61c0
OperationIterator OperationArray::RemoveFast(OperationIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    FUN_1424e6250(index, 1);
    return OperationIterator(*this, index);
}
}   // namespace f4m_1424e61c0

// @f4 0x1424e6250
namespace f4m_1424e6250 {
extern void FUN_1424e5690(void* self, uint32_t index, uint32_t count);

void FUN_1424e6250(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_1424e5690(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0xc0);
    base->size -= count;
}
}   // namespace f4m_1424e6250

// @f4 0x1424e62d0
namespace f4m_1424e62d0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_1424e62d0(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1424e62d0

// @f4 0x1424e6350
namespace f4m_1424e6350 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1424e6350(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424e6350(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 192);
}
}   // namespace f4m_1424e6350

// @f4 0x1424e6390
namespace f4m_1424e6390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1424e6390(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424e6390(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1424e6390

// @f4 0x1424e63e0
namespace f4m_1424e63e0 {
struct SetEntry
{
    uint16_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1424e63e0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1424e63e0

// @f4 0x1424e6580
namespace f4m_1424e6580 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int auiData, unsigned int auiSeed);
} // namespace BSCRC32

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    void* pScrapHeap;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hasher;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    unsigned int CalculateHash(const key_type& aKey) const { return typename Traits::hasher()(aKey); }

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue,
               Functor& arFunctor);

    uint32_t uiUnknown00;
    uint32_t uiUnknown04;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t uiUnknown14;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::key_type key_type;
    typedef typename Kernel::mapped_type mapped_type;
    typedef typename Kernel::entry_type entry_type;

protected:
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

private:
    void Rehash();

public:
    entry_type* pTable;
};

template <class Traits>
bool BSTScatterTableBase<Traits>::SetAtImpl(const key_type& aKey, const mapped_type& aValue) {
    typename Kernel::NoOpPreviousValueFunctor functor;
    const unsigned int uiHash = this->CalculateHash(aKey);
    bool bResult;
    while (!(bResult = this->SetAt(pTable, uiHash, aKey, aValue, functor))) {
        Rehash();
    }
    return bResult;
}

typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned short, unsigned short,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    ShortScrapTraits;

// src: PC_PDB_2019 0x1424e6580
template bool BSTScatterTableBase<ShortScrapTraits>::SetAtImpl(const unsigned short& aKey, const unsigned short& aValue);
}   // namespace f4m_1424e6580

// @f4 0x1424e6610
namespace f4m_1424e6610 {
extern "C" bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
extern "C" bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

namespace bst_ss_1424e6610 {

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

} // namespace bst_ss_1424e6610

extern "C" void FUN_1424e5380(bst_ss_1424e6610::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void FUN_1424e5690(bst_ss_1424e6610::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool FUN_1424e6610(bst_ss_1424e6610::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.data) {
            FUN_1424e5690(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        if (newSize > self->alloc.capacity) {
            if (self->alloc.capacity == 0) {
                ok = FUN_141b10ff0(&self->alloc, newSize, 0xc0);
            } else {
                ok = FUN_141b11070(&self->alloc, newSize, oldSize, 0, 0, 0xc0);
            }
            if (ok) {
                FUN_1424e5380(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            FUN_1424e5690(self, newSize, oldSize - newSize);
        } else {
            FUN_1424e5380(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}
}   // namespace f4m_1424e6610

// @f4 0x1424e66d0
namespace f4m_1424e66d0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleData : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1424e66d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSNavmeshObstacleData> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1424e66d0

// @f4 0x1424e68a0
namespace f4m_1424e68a0 {
struct Item_1424e68a0 {
    char bytes[0x38];
};

void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x38-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void FUN_1424e68a0(char* array, uint32_t first, uint32_t second)
{
    Item_1424e68a0* items = *reinterpret_cast<Item_1424e68a0**>(array + 8);
    char scratch[0x38];
    FUN_141b11260(&items[first], &items[second], scratch, 0x38);
}
}   // namespace f4m_1424e68a0

// @f4 0x1424e68f0
namespace f4m_1424e68f0 {
void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls FUN_141b11260 for 0x38-byte items with a one-item scratch buffer on the stack.
void FUN_1424e68f0(void* target, void* source)
{
    char scratch[0x38];
    FUN_141b11260(target, source, scratch, 0x38);
}
}   // namespace f4m_1424e68f0

// @f4 0x1424e6a50
namespace f4m_1424e6a50 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1424e6a50(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424e6a50

// @f4 0x1424e6cc0
namespace f4m_1424e6cc0 {
struct IMovementState;

// A movement agent: the virtual table, the intrusive reference count it inherits,
// and the movement state it delegates to. (// src: PDB 1.10.155)
struct MovementAgent
{
	void *__vftable;

	struct IntrusiveRefCount
	{
		unsigned int uiRefCount;
		IntrusiveRefCount() : uiRefCount(0) {}
	} refCount;

	const IMovementState *pMovementState;

	MovementAgent();
};

extern "C" const unsigned char DAT_14302ea78[];
const IMovementState *FUN_1424e7950();

// MovementAgent::MovementAgent (// src: PDB 1.10.155)
MovementAgent::MovementAgent()
{
	this->__vftable = (void *)DAT_14302ea78;
	this->pMovementState = FUN_1424e7950();
}
}   // namespace f4m_1424e6cc0

// @f4 0x1424e6d00
namespace f4m_1424e6d00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ea78[];
}

void FUN_1424e6d00(void* self)
{
    *(void**)self = DAT_14302ea78;
}
}   // namespace f4m_1424e6d00

// @f4 0x1424e6d20
namespace f4m_1424e6d20 {
class MovementAgent;

void FUN_1424e6d20(MovementAgent*)
{
}
}   // namespace f4m_1424e6d20

// @f4 0x1424e6d30
namespace f4m_1424e6d30 {
class MovementHandlerAgentAnimationDriven;

int FUN_1424e6d30(const MovementHandlerAgentAnimationDriven*)
{
    return 0;
}
}   // namespace f4m_1424e6d30

// @f4 0x1424e6d40
namespace f4m_1424e6d40 {
class MovementAgent;

void FUN_1424e6d40(MovementAgent*)
{
}
}   // namespace f4m_1424e6d40

// @f4 0x1424e6d50
namespace f4m_1424e6d50 {
class MovementHandlerAgentAnimationDriven;

void FUN_1424e6d50(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6d50

// @f4 0x1424e6d60
namespace f4m_1424e6d60 {
class MovementHandlerAgentAnimationDriven;

void FUN_1424e6d60(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6d60

// @f4 0x1424e6d70
namespace f4m_1424e6d70 {
class MovementHandlerAgentPlayerControls;

void FUN_1424e6d70(MovementHandlerAgentPlayerControls*)
{
}
}   // namespace f4m_1424e6d70

// @f4 0x1424e6d80
namespace f4m_1424e6d80 {
class MovementAgent;

void FUN_1424e6d80(MovementAgent*)
{
}
}   // namespace f4m_1424e6d80

// @f4 0x1424e6d90
namespace f4m_1424e6d90 {
class MovementAgent;

void FUN_1424e6d90(MovementAgent*)
{
}
}   // namespace f4m_1424e6d90

// @f4 0x1424e6da0
namespace f4m_1424e6da0 {
class MovementHandlerAgentDirectControl;

void FUN_1424e6da0(MovementHandlerAgentDirectControl*)
{
}
}   // namespace f4m_1424e6da0

// @f4 0x1424e6db0
namespace f4m_1424e6db0 {
class MovementHandlerAgentAnimationDriven;

void FUN_1424e6db0(MovementHandlerAgentAnimationDriven*)
{
}
}   // namespace f4m_1424e6db0

// @f4 0x1424e6dc0
namespace f4m_1424e6dc0 {
extern int32_t DAT_146593fe4;
extern uint32_t DAT_1465945f8;
extern uint8_t DAT_1438a3fec[];
extern char DAT_146593fd8[];
extern void* DAT_146593fdc;
extern void* __restrict DAT_146593fe8;
extern void* __restrict DAT_1465945f0;
void* FUN_1424e7c70(void*, void*, void*) throw();
void* FUN_142936bcc(void (*)(), void*);
void FUN_142c02290();

void FUN_1424e6dc0(char apArg1, void* apArg2)
{
    if ((DAT_1465945f8 & 0x1) == 0)
    {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f8 = DAT_1465945f8 | 1u;
        DAT_146593fe8 = DAT_1438a3fec;
        DAT_1465945f0 = 0;
        FUN_142936bcc(FUN_142c02290, apArg2);
    }
    FUN_1424e7c70(DAT_146593fd8, &apArg1, apArg2);
}
}   // namespace f4m_1424e6dc0

// @f4 0x1424e6e30
namespace f4m_1424e6e30 {
// src: PC_PDB_2019 0x1424e6e30
// MovementAgent::GetTypeFromSaveType

typedef class { public: void* pData; } BSFixedString;
typedef class {
public:
    static bool GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType);
} MovementAgent;

extern "C" {
extern unsigned int DAT_1465945f8;
extern unsigned __int64 DAT_146593fdc;
extern unsigned int DAT_146593fe4;
extern unsigned __int64 DAT_1465945f0;
extern void* DAT_146593fe8;
extern unsigned char DAT_1438a3fec;
extern void DAT_142c02290(void);
extern unsigned char DAT_146593fd8;
extern bool FUN_1424e77a0(void* self, unsigned char const& key, BSFixedString& out);
}

bool MovementAgent::GetTypeFromSaveType(unsigned char aucSaveType, BSFixedString& arsAgentType)
{
    if ((DAT_1465945f8 & 1) == 0) {
        DAT_146593fdc = 0;
        DAT_146593fe4 = 0;
        DAT_1465945f0 = 0;
        DAT_1465945f8 |= 1;
        DAT_146593fe8 = (void*)&DAT_1438a3fec;
        atexit(&DAT_142c02290);
    }
    return FUN_1424e77a0((void*)&DAT_146593fd8, aucSaveType, arsAgentType);
}
}   // namespace f4m_1424e6e30

// @f4 0x1424e6ea0
namespace f4m_1424e6ea0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1424e6ea0: returns the static table, built on first use (its destructor registered to run at exit). The table is
// a private stand-in; fields that are only set are named by offset.

extern uint32_t DAT_1438a3fec;   // what the table's pointer starts at

struct StaticTable
{
    StaticTable() : unknown00c(0), unknown010(0), unknown014(0), unknown018(&DAT_1438a3fec), unknown620(0) {}
    ~StaticTable();

    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t* unknown018;
    uint8_t unknown020[0x600];
    void* unknown620;
};

extern uint32_t DAT_1465945f8;         // guard bit of the table
extern StaticTable DAT_146593fd0;      // the table
void FUN_142c02290();                   // its destructor, run at exit
int FUN_142936bcc(void (*function)()); // atexit

StaticTable* FUN_1424e6ea0()
{
    if ((DAT_1465945f8 & 1) == 0)
    {
        DAT_1465945f8 |= 1;
        new (&DAT_146593fd0) StaticTable;
        FUN_142936bcc(FUN_142c02290);
    }
    return &DAT_146593fd0;
}
}   // namespace f4m_1424e6ea0

// @f4 0x1424e6f00
namespace f4m_1424e6f00 {
// Callee at 0x141b10740, declared by its address.
void FUN_141b10740(uint32_t* out, void* source, int mode, uint32_t value);

// Fetches a 32-bit result through the callee into a local and returns it.
uint32_t FUN_1424e6f00(void* source, uint32_t value)
{
    uint32_t result;
    FUN_141b10740(&result, source, 1, value);
    return result;
}
}   // namespace f4m_1424e6f00

// @f4 0x1424e6f30
namespace f4m_1424e6f30 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class uchar;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10740(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 1 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<uchar, 1>(uchar& data, uint32_t seed, BSIntToType<1>)
{
    uint32_t result;
    FUN_141b10740(result, &data, 1, seed);
    return result;
}
}   // namespace f4m_1424e6f30

// @f4 0x1424e6f60
namespace f4m_1424e6f60 {
struct HashEntry
{
    uint8_t key;
    uint8_t unknown001[7];
    uint8_t unknown008;
    uint8_t unknown009[7];
    HashEntry* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashEntry* endEntry;
};

void FUN_141b41ed0(void* context, void* value);

bool FUN_1424e6f60(HashTable* table, HashEntry* entries, uint32_t hash, const uint8_t* key, void* context)
{
    HashEntry* found = NULL;
    if (entries != NULL)
    {
        uint32_t index = (table->capacity - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint8_t wanted = *key;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        FUN_141b41ed0(context, &found->unknown008);
    return matched;
}
}   // namespace f4m_1424e6f60

// @f4 0x1424e6fd0
namespace f4m_1424e6fd0 {
// src: symbol map
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   
};

struct MapEntry_1424e6fd0
{
    BSFixedString key;              
    BSFixedString value;            
    MapEntry_1424e6fd0* next;       
};

struct HashMap_1424e6fd0
{
    uint32_t unk00;                 
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint8_t unk10[0x608];           
    MapEntry_1424e6fd0* buckets;    
};

typedef void (*EntryCallback_1424e6fd0)(MapEntry_1424e6fd0* entry, BSFixedString* value);

void FUN_1424e6fd0(HashMap_1424e6fd0* map, EntryCallback_1424e6fd0 callback, bool freeBuckets)
{
    MapEntry_1424e6fd0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1424e6fd0

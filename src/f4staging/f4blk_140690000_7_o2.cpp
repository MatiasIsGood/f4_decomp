// src/f4staging/f4blk_140690000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140697050
namespace f4m_140697050 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140697050(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140697050

// @f4 0x1406970e0
namespace f4m_1406970e0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406970e0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406970e0

// @f4 0x140697130
namespace f4m_140697130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140697130(ManagedObject* const& object)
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
}   // namespace f4m_140697130

// @f4 0x1406971b0
namespace f4m_1406971b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406971b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406971b0

// @f4 0x1406971d0
namespace f4m_1406971d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406971d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406971d0

// @f4 0x140697200
namespace f4m_140697200 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140697200(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697200

// @f4 0x140697270
namespace f4m_140697270 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140697270(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140697270

// @f4 0x140697470
namespace f4m_140697470 {
class NiAVObject;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

typedef NiAVObject* ItemPtr;
typedef int ItemOrder(const NiAVObject*, const NiAVObject*);

// src: PC_PDB_2019 0x140697470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140697470

// @f4 0x140697560
namespace f4m_140697560 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1406972e0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140697560(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1406972e0(range, items, low, high);
        if (split != 0) {
            FUN_140697560(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140697560

// @f4 0x1406975f0
namespace f4m_1406975f0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140697470(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1406975f0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140697470(range, items, low, high);
        if (split != 0) {
            FUN_1406975f0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1406975f0

// @f4 0x140697750
namespace f4m_140697750 {
struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];

    bool operator==(const NiPoint4& rhs) const {
        enum { allTrue = 0x80, allFalse = 0x20 };
        const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(m_pt), _mm_load_ps(rhs.m_pt)));
        const unsigned int conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
        return (conditions & allTrue) != 0;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    bool operator==(const NiMatrix3& rhs) const {
        return m_pEntry[0] == rhs.m_pEntry[0] && m_pEntry[1] == rhs.m_pEntry[1] && m_pEntry[2] == rhs.m_pEntry[2];
    }
};

template <class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class F, class A, class V>
unsigned int Find(const BSTArray<T, A>&, const V&, unsigned int, const F&);

// src: PC_PDB_2019 0x140697750
template <>
unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(
    const BSTArray<NiMatrix3, BSTArrayHeapAllocator>& arArray, const NiMatrix3& arValue,
    unsigned int aiStartIndex, const ArrayEqualFunctor<NiMatrix3, NiMatrix3>& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const NiMatrix3*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_140697750

// @f4 0x140697950
namespace f4m_140697950 {
int64_t FUN_141b158f0();  // current tick count
extern int64_t DAT_145a012e8;  // budget start tick
extern int64_t DAT_145a012f0;  // budget length

struct ItemData
{
	uint8_t unk000[0xE0];
	void*   unkE0;  // E0
};

struct Item
{
	bool IsActive() const { return ((flags >> 42) & 1) != 0; }

	uint8_t   unk000[0xA0];
	float     position[4];  // A0
	uint8_t   unk0B0[0x58];
	uint64_t  flags;        // 108
	ItemData* data;         // 110
	uint8_t   unk118[0xA8];
	float     distanceSq;   // 1C0
	uint32_t  pad1C4;       // 1C4
	uint32_t  pad1C8;       // 1C8
	float     elapsed;      // 1CC
};

struct ItemArray
{
	Item**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct UpdateContext
{
	__m128    origin;   // 00
	float     delta;    // 10
	uint32_t  pad14;    // 14
	uint32_t* counter;  // 18
};

void FUN_140697950(ItemArray& a_items, UpdateContext& a_context)
{
	for (uint32_t i = 0; i < a_items.size; ++i) {
		if ((i & 3) == 0 && FUN_141b158f0() - DAT_145a012e8 > DAT_145a012f0)
			return;
		Item* item = a_items.data[i];
		if (item && item->data && item->data->unkE0 && item->IsActive()) {
			item->elapsed += a_context.delta;
			__m128 diff = _mm_sub_ps(_mm_loadu_ps(item->position), a_context.origin);
			__m128 sq = _mm_mul_ps(diff, diff);
			__m128 yz = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 1, 2, 1));
			sq = _mm_add_ss(sq, yz);
			yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
			_mm_store_ss(&item->distanceSq, _mm_add_ss(sq, yz));
			++*a_context.counter;
		}
	}
}
}   // namespace f4m_140697950

// @f4 0x140697a20
namespace f4m_140697a20 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1406972e0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140697560(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140697a20(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1406972e0(list, key, 0, last);
            if (found != 0) {
                FUN_140697560(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140697560(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140697a20

// @f4 0x140697aa0
namespace f4m_140697aa0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140697470(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1406975f0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140697aa0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140697470(list, key, 0, last);
            if (found != 0) {
                FUN_1406975f0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1406975f0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140697aa0

// @f4 0x140697b20
namespace f4m_140697b20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140697b20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140697b20

// @f4 0x140697b40
namespace f4m_140697b40 {
struct Object_140697b40;

struct Object_140697b40
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj20_140697b40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
void FUN_141b10d00(void*);
unsigned char FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*, int, int);

void* FUN_140697b40(Object_140697b40* apArg1, int apArg2, int apArg3)
{
    StackObj20_140697b40 tmp;
    FUN_141b10fd0(apArg1, apArg2, apArg3);
    FUN_141b10d00(&apArg1->m10);
    tmp.m0 = DAT_142c4a948;
    apArg1->m10 = 0;
    tmp.m8 = apArg1;
    if ((FUN_141b10d50(&apArg1->m10, &tmp, ((unsigned int)apArg2 > (unsigned int)apArg3 ? apArg2 : apArg3), 0x40)) != 0 && apArg3 != 0)
    {
        apArg1->m10 = apArg3;
    }
    return apArg1;
}
}   // namespace f4m_140697b40

// @f4 0x140697bd0
namespace f4m_140697bd0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140697bd0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140697bd0

// @f4 0x140697bf0
namespace f4m_140697bf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140697bf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140697bf0

// @f4 0x140697c10
namespace f4m_140697c10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140697c10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140697c10

// @f4 0x140697c80
namespace f4m_140697c80 {
extern char DAT_142cebd28;

struct VtableObject {
    void* vtable;
};

void FUN_141bc4a60(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140697c80(VtableObject* object)
{
    FUN_141bc4a60(object);
    object->vtable = &DAT_142cebd28;
    return object;
}
}   // namespace f4m_140697c80

// @f4 0x140697cb0
namespace f4m_140697cb0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BoneData,BSTArrayHeapAllocator>::BSTArray(uint,uint)  // src: modding community (Buffout 4 PDB)
void FUN_140697b40(void* array, uint32_t count, uint32_t capacity);

// An array whose first block has a given size.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BoneDataArray {
    BoneDataArray(uint32_t count) { FUN_140697b40(this, count, count); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The bones of a tree model.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseTreeData {
public:
    BaseTreeData(uint32_t boneCount);

    uint32_t flags;
    BoneDataArray bones;
    BSTArray branches;
};

// src: modding community (Buffout 4 PDB)
BaseTreeData::BaseTreeData(uint32_t boneCount) : flags(0), bones(boneCount)
{
}
}   // namespace f4m_140697cb0

// @f4 0x140697d60
namespace f4m_140697d60 {
struct BSTreeNode;  // BSTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140697d60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTreeNodePtrArray::FUN_140697d60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140697d60

// @f4 0x140697da0
namespace f4m_140697da0 {
struct RefBase_140697da0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697da0 { RefBase_140697da0* obj; };

struct ScrapArr_140697da0 {
    Elem_140697da0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140697da0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697da0::FUN_140697da0() {
    Elem_140697da0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140697da0

// @f4 0x140697e10
namespace f4m_140697e10 {
struct RefBase_140697e10 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140697e10 { RefBase_140697e10* obj; };

struct ScrapArr_140697e10 {
    Elem_140697e10* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140697e10();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140697e10::FUN_140697e10() {
    Elem_140697e10* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140697e10

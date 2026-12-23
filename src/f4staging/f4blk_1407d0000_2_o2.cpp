// src/f4staging/f4blk_1407d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <cfloat>

// @f4 0x1407d2050
namespace f4m_1407d2050 {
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
unsigned int FUN_1407d2050(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1407d2050

// @f4 0x1407d20f0
namespace f4m_1407d20f0 {
// A 0x10-byte container element.  src: reasoned name
struct Element
{
    uint8_t m_auData[0x10];
};

// The cursor/source container.  src: reasoned name
struct Cursor
{
    Element* m_pAt0;      // 0x00
};

// The array container.  src: reasoned name
struct ElementArray
{
    Element* m_pAt0;      // 0x00
    uint8_t m_auUnk008[8];// 0x08
    uint32_t m_uiAt10;    // 0x10
};

// Moves the cursor to the erased element.  src: reasoned name
extern "C" void FUN_1407d2fd0(ElementArray* pArray, Cursor* pCursor, Element** ppElement);

// Removes one element and fixes the cursor.  src: reasoned name
Cursor* FUN_1407d20f0(Cursor* pCursor, ElementArray* pArray, Element** ppElement)
{
    Element* pElement = *ppElement;
    FUN_1407d2fd0(pArray, pCursor, &pElement);

    Element* pLast;
    if (pArray->m_uiAt10 == 0)
        pLast = NULL;
    else
        pLast = pArray->m_pAt0 - 1;

    if (pCursor->m_pAt0 != pLast)
        pCursor->m_pAt0 = pCursor->m_pAt0 - 1;

    return pCursor;
}
}   // namespace f4m_1407d20f0

// @f4 0x1407d2160
namespace f4m_1407d2160 {
void FUN_1407d2db0(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_1407d2160(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_1407d2db0(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1407d2160

// @f4 0x1407d21b0
namespace f4m_1407d21b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407d21b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407d21b0

// @f4 0x1407d2260
namespace f4m_1407d2260 {
uint64_t FUN_141b10fd0();
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

uint64_t FUN_1407d2260(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    FUN_141b10fd0();
    FUN_141b10d00(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    localState1.value2 = arg1;
    FUN_141b10d50(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(16) - 0x8), 16);
    return arg1;
}
}   // namespace f4m_1407d2260

// @f4 0x1407d2320
namespace f4m_1407d2320 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407d2320();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SubBoundArray::FUN_1407d2320()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407d2320

// @f4 0x1407d2360
namespace f4m_1407d2360 {
struct RefBase_1407d2360 {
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

struct Elem_1407d2360 { RefBase_1407d2360* obj; };

struct ScrapArr_1407d2360 {
    Elem_1407d2360* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1407d2360();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1407d2360::FUN_1407d2360() {
    Elem_1407d2360* p = data;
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
}   // namespace f4m_1407d2360

// @f4 0x1407d2440
namespace f4m_1407d2440 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1407d2440(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1407d2440

// @f4 0x1407d2500
namespace f4m_1407d2500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1407d2500(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407d2500

// @f4 0x1407d2580
namespace f4m_1407d2580 {
struct Item16 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Item16Array : BSTArrayHeapAllocator, BSTArrayBase {
};

uint32_t FUN_1407d2580(Item16Array* array, const Item16* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(Item16));
    Item16* slot = &static_cast<Item16*>(array->data)[index];
    if (slot)
        *slot = *item;
    return index;
}
}   // namespace f4m_1407d2580

// @f4 0x1407d25f0
namespace f4m_1407d25f0 {
// An area rectangle (16 bytes).
struct AreaRect {
    float minX;   // 00
    float minY;   // 04
    float maxX;   // 08
    float maxY;   // 0C

    AreaRect(float x0, float y0, float x1, float y1) : minX(x0), minY(y0), maxX(x1), maxY(y1) {}
};

// A list of area rectangles.
struct AreaRectList {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

extern float DAT_145a579cc;  // the margin around a point

void FUN_1407d2910(AreaRectList* list, AreaRect** grown);  // merges the rectangles overlapping a grown one

// src: reasoned name (adds a point to a set of areas; the real name is not known yet).
// When a rectangle contains the point, grows it to keep the margin around the point and, if it grew and there are
// others, merges the ones it now overlaps. Otherwise adds a new rectangle of the margin around the point.
void FUN_1407d25f0(AreaRectList* list, const float* point)
{
    AreaRect* rect = !list->base.size ? NULL : static_cast<AreaRect*>(list->allocator.data);
    for (; rect != (!list->base.size ? NULL : static_cast<AreaRect*>(list->allocator.data) + list->base.size); ++rect) {
        if (point[0] > rect->maxX || !(point[0] >= rect->minX) || point[1] > rect->maxY || !(point[1] >= rect->minY)) {
            continue;
        }
        const float margin = DAT_145a579cc;
        const float x = point[0];
        const float y = point[1];
        const float maxX = x + margin;
        const float minX = x - margin;
        const float maxY = y + margin;
        const float minY = y - margin;
        AreaRect* found = rect;
        bool grown = false;
        if (maxX > found->maxX) {
            found->maxX = maxX;
            grown = true;
        } else if (!(minX >= found->minX)) {
            found->minX = minX;
            grown = true;
        }
        if (maxY > found->maxY) {
            found->maxY = maxY;
            grown = true;
        } else if (!(minY >= found->minY)) {
            found->minY = minY;
            grown = true;
        }
        if (grown && list->base.size > 1) {
            FUN_1407d2910(list, &rect);
        }
        return;
    }
    const AreaRect around(point[0] - DAT_145a579cc, point[1] - DAT_145a579cc, point[0] + DAT_145a579cc,
                          point[1] + DAT_145a579cc);
    const uint32_t index = list->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&list->allocator),
                                                       list->allocator.capacity, sizeof(AreaRect));
    new (&static_cast<AreaRect*>(list->allocator.data)[index]) AreaRect(around);
}
}   // namespace f4m_1407d25f0

// @f4 0x1407d27e0
namespace f4m_1407d27e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1407d27e0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1407d27e0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_1407d27e0

// @f4 0x1407d2820
namespace f4m_1407d2820 {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSMultiBoundAABBArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace f4m_1407d2820

// @f4 0x1407d2860
namespace f4m_1407d2860 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_SubBoundArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d2860

// @f4 0x1407d2890
namespace f4m_1407d2890 {
struct RefBase_1407d2890 {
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

struct Elem8_1407d2890 {
    RefBase_1407d2890* obj;
};
struct Elem16_1407d2890 {
    RefBase_1407d2890* obj;
    uint64_t unk08;
};

struct ScrapArr_1407d2890 {
    Elem8_1407d2890* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1407d2890(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1407d2890::FUN_1407d2890(bool freeMem) {
    Elem8_1407d2890* p = data;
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
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1407d2890

// @f4 0x1407d2910
namespace f4m_1407d2910 {
template <class T>
class BSTArrayConstIterator {
public:
    const T* pEntry;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    T& operator*() const { return *const_cast<T*>(this->pEntry); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Entries() { return static_cast<T*>(this->data); }
    T* ReverseEnd() { return !size ? 0 : Entries() - 1; }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace {
inline float Min(float a, float b) { return !(a >= b) ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }

struct SubBound {
    float minX, minY, maxX, maxY; // inferred from the overlap test
    bool Overlaps(const SubBound& other) const
    {
        return maxX >= other.minX && !(minX > other.maxX)
                && maxY >= other.minY && !(minY > other.maxY);
    }

    void Expand(const SubBound& other)
    {
        minX = Min(minX, other.minX);
        minY = Min(minY, other.minY);
        maxX = Max(maxX, other.maxX);
        maxY = Max(maxY, other.maxY);
    }
};

class BoundBuilder {
public:
    void Coalesce(BSTArrayIterator<SubBound>& arItChanged);
    BSTArray<SubBound> bounds;
};

// src: PC_PDB_2019 0x1407d2910
void BoundBuilder::Coalesce(BSTArrayIterator<SubBound>& arItChanged)
{
    SubBound* it = !bounds.size ? 0 : bounds.Entries() + (bounds.size - 1);
    while (it != bounds.ReverseEnd()) {
        if (it != &*arItChanged && it->Overlaps(*arItChanged)) {
            (*arItChanged).Expand(*it);
            uint32_t index = static_cast<uint32_t>(it - bounds.Entries());
            bounds.Remove(index);
            it = !bounds.size ? 0 : bounds.Entries() + index;
            if (it == bounds.ReverseEnd())
                continue;
        }
        --it;
    }
}
}
}   // namespace f4m_1407d2910

// @f4 0x1407d2c30
namespace f4m_1407d2c30 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1407d2c30(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1407d2c30

// @f4 0x1407d2c90
namespace f4m_1407d2c90 {
struct ShapeParameters
{
    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

struct Shape
{
    const void* vtable;
    long referenceCount;
};

template <class Entry>
struct Array
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry* GetIterator(uint32_t index) const
    {
        Entry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct AllocatorDispatch;
extern const AllocatorDispatch DAT_142c4a948;
extern const AllocatorDispatch DAT_142c496c8;

struct ShapeAllocation
{
    const AllocatorDispatch* dispatch;
    Array<Shape*>* array;
};

Shape* FUN_1407d2b00(const ShapeParameters* parameters, float scale);
uint32_t FUN_141b10d80(uint32_t* count, ShapeAllocation* allocator, uint32_t capacity, uint32_t entrySize);

void FUN_1407d2c90(const Array<ShapeParameters>* source, Array<Shape*>* shapes, float scale)
{
    const ShapeParameters* current = source->GetIterator(0);
    const ShapeParameters* end = source->GetIterator(source->count);
    for (; current != end; ++current)
    {
        Shape* shape = FUN_1407d2b00(current, scale);
        const uint32_t capacity = shapes->capacity;
        ShapeAllocation allocator = {&DAT_142c4a948, shapes};
        const uint32_t index = FUN_141b10d80(&shapes->count, &allocator, capacity, sizeof(Shape*));
        allocator.dispatch = &DAT_142c496c8;
        if (index != uint32_t(-1))
        {
            Shape** slot = shapes->entries + index;
            if (slot)
            {
                *slot = shape;
                if (shape)
                {
                    _InterlockedIncrement(&shape->referenceCount);
                }
            }
        }
    }
}
}   // namespace f4m_1407d2c90

// @f4 0x1407d2d70
namespace f4m_1407d2d70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1407d2d70(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407d2d70(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_1407d2d70

// @f4 0x1407d2db0
namespace f4m_1407d2db0 {
// src: PC_PDB_2019 0x1407d2db0

namespace {

class SubBound {
public:
    float fMinX;
    float fMinY;
    float fMaxX;
    float fMaxY;
};

}  // namespace

class SubBoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

bool FUN_1407d2db0(SubBoundArray* pArray, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    pArray->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(static_cast<BSTArrayHeapAllocator*>(pArray));
    uint32_t uiCapacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool bReserved = FUN_141b10d50(static_cast<BSTArrayBase*>(pArray), &allocator, uiCapacity, sizeof(SubBound));
    if (bReserved)
    {
        if (aiInitialSize)
        {
            SubBound* pSubBound = static_cast<SubBound*>(pArray->data);
            size_t uiCount = aiInitialSize;
            do
            {
                if (pSubBound)
                {
                    pSubBound->fMinX = FLT_MAX;
                    pSubBound->fMinY = FLT_MAX;
                    pSubBound->fMaxX = FLT_MIN;
                    pSubBound->fMaxY = FLT_MAX;
                }
                ++pSubBound;
            } while (--uiCount);
            pArray->size = aiInitialSize;
        }
    }
    return bReserved;
}
}   // namespace f4m_1407d2db0

// @f4 0x1407d2ed0
namespace f4m_1407d2ed0 {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_SubBoundArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(`anonymous_namespace'::SubBound) */);
}
}   // namespace f4m_1407d2ed0

// @f4 0x1407d2f70
namespace f4m_1407d2f70 {
void FUN_1407d2f70(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407d2f70

// @f4 0x1407d2fd0
namespace f4m_1407d2fd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt_1407d2fd0(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d2fd0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt_1407d2fd0(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt_1407d2fd0(BSTArrayIterator<FACTION_RANK>);
}   // namespace f4m_1407d2fd0

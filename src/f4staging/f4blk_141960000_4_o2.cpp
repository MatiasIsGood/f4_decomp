// src/f4staging/f4blk_141960000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141964030
namespace f4m_141964030 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141964030(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141964030(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964030

// @f4 0x141964090
namespace f4m_141964090 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141964090(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141964090(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964090

// @f4 0x1419640f0
namespace f4m_1419640f0 {
struct Allocator_1419640f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

// An array of pointers.
struct Array_1419640f0
{
    void FUN_1419640f0(Allocator_1419640f0& allocator);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and returns its storage to the allocator.
void Array_1419640f0::FUN_1419640f0(Allocator_1419640f0& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        allocator.Free(data, (capacityAndFlags & 0x3FFFFFFF) * 8);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419640f0

// @f4 0x141964150
namespace f4m_141964150 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141964150(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141964150(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964150

// @f4 0x1419641b0
namespace f4m_1419641b0 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_1419641b0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_1419641b0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1419641b0

// @f4 0x141964210
namespace f4m_141964210 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141964210(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141964210(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964210

// @f4 0x141964270
namespace f4m_141964270 {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141964270(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141964270(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964270

// @f4 0x1419642d0
namespace f4m_1419642d0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1419642d0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1419642d0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1419642d0

// @f4 0x141964330
namespace f4m_141964330 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141964330(MemoryInterface& memory);
};
void Buffer::FUN_141964330(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141964330

// @f4 0x141964380
namespace f4m_141964380 {
struct Element { unsigned int values[10]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141964380(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::FUN_141964380(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964380

// @f4 0x1419643d0
namespace f4m_1419643d0 {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void FUN_1419643d0(hkMemoryAllocator& allocator);
};

// Empties the array and frees its buffer unless the buffer is not owned.
void Element16Array::FUN_1419643d0(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element16));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419643d0

// @f4 0x141964430
namespace f4m_141964430 {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141964430(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141964430(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141964430

// @f4 0x141964490
namespace f4m_141964490 {
class Allocator_141964490 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964490 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141964490 {
    Item_141964490* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964490 {
    ItemList_141964490* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_141964490* GlobalAllocator_141964490()
{
    return reinterpret_cast<Allocator_141964490*>(DAT_14382a4d0);
}

void FUN_141964490(ListArray_141964490* array, Allocator_141964490* allocator)
{
    ItemList_141964490* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964490& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964490()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964490

// @f4 0x141964560
namespace f4m_141964560 {
class Allocator_141964560 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964560 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList_141964560 {
    Item_141964560* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964560 {
    ItemList_141964560* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_141964560* GlobalAllocator_141964560()
{
    return reinterpret_cast<Allocator_141964560*>(DAT_14382a4d0);
}

void FUN_141964560(ListArray_141964560* array, Allocator_141964560* allocator)
{
    ItemList_141964560* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964560& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964560()->Free(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964560

// @f4 0x141964630
namespace f4m_141964630 {
class Allocator_141964630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemList_141964630 {
    Item_141964630* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964630 {
    ItemList_141964630* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_141964630* GlobalAllocator_141964630()
{
    return reinterpret_cast<Allocator_141964630*>(DAT_14382a4d0);
}

void FUN_141964630(ListArray_141964630* array, Allocator_141964630* allocator)
{
    ItemList_141964630* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964630& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964630()->Free(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964630

// @f4 0x141964700
namespace f4m_141964700 {
class Allocator_141964700 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141964700 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141964700 {
    Item_141964700* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141964700 {
    ItemList_141964700* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_141964700* GlobalAllocator_141964700()
{
    return reinterpret_cast<Allocator_141964700*>(DAT_14382a4d0);
}

void FUN_141964700(ListArray_141964700* array, Allocator_141964700* allocator)
{
    ItemList_141964700* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141964700& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141964700()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141964700

// @f4 0x1419647d0
namespace f4m_1419647d0 {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* FUN_1419647d0(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        FUN_1414d7140(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace f4m_1419647d0

// @f4 0x141964840
namespace f4m_141964840 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141964840(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141964840(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964840

// @f4 0x141964890
namespace f4m_141964890 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141964890(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141964890(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964890

// @f4 0x1419648e0
namespace f4m_1419648e0 {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, FUN_1414d7200),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element1419648e0
{
    Element1419648e0()
    {
        third = 0;
        first = 0;
        firstData = 0;
    }

    void* firstData;   // 00
    void* first;       // 08
    void* unk10;       // 10
    void* third;       // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1419648e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            FUN_1414d7200(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArrayBase1419648e0<Element1419648e0>;
}   // namespace f4m_1419648e0

// @f4 0x141964940
namespace f4m_141964940 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141964940(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141964940(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964940

// @f4 0x141964990
namespace f4m_141964990 {
// Stand-in for the 144-byte element type stored in the array; only its stride
// matters to this routine.  Fields are named at their byte offsets.
struct PushElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// A growable array: element pointer, current count and a capacity word whose
// upper bits are flags.
struct PushArray {
    PushElement* data;   // +0x00
    int32_t size;        // +0x08
    uint32_t capacity;   // +0x0C
};

// Grows the backing block of the array.  src: callee 0x1414d7200
void FUN_1414d7200(void* allocator, PushArray* array, uint32_t itemSize);

// Reserves the next element slot, growing the array when it is full.
void* FUN_141964990(PushArray* self, void* allocator) {
    if (self->size == (int32_t)(self->capacity & 0x3fffffff)) {
        FUN_1414d7200(allocator, self, 0x90);
    }
    return &self->data[self->size++];
}
}   // namespace f4m_141964990

// @f4 0x1419649e0
namespace f4m_1419649e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1419649e0 (the real name: struct hkgpMesh::SingleEdge & hkArrayBase<struct hkgpMesh::SingleEdge>::FUN_1419649e0(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

// src: PDB 1.10.155 (the members of hkgpMesh::SingleEdge and hkgpMeshBase::Edge)
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Edge() : m_triangle(0), m_index(0) {}

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

class hkgpMesh
{
public:
    struct SingleEdge
    {
        SingleEdge() : m_a(0), m_b(0), m_refs(0) {}

        const hkgpMeshBase::Vertex* m_a;
        const hkgpMeshBase::Vertex* m_b;
        hkgpMeshBase::Edge m_e;
        int m_refs;
    };
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& FUN_1419649e0(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x1419649e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::FUN_1419649e0(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

template hkgpMesh::SingleEdge& hkArrayBase<hkgpMesh::SingleEdge>::FUN_1419649e0(hkMemoryAllocator& alloc);
}   // namespace f4m_1419649e0

// @f4 0x141964a50
namespace f4m_141964a50 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141964a50(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141964a50(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964a50

// @f4 0x141964aa0
namespace f4m_141964aa0 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141964aa0(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141964aa0(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141964aa0

// @f4 0x141964af0
namespace f4m_141964af0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkAabb {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hkAabb& hkArrayBase<hkAabb>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::FUN_1414d7200(allocator, this, sizeof(hkAabb));
    }
    return m_data[m_size++];
}
}   // namespace f4m_141964af0

// @f4 0x141964b40
namespace f4m_141964b40 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141964b40(Allocator& allocator, const Element& value);
};
void Array::FUN_141964b40(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964b40

// @f4 0x141964b90
namespace f4m_141964b90 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141964b90(Allocator& allocator, const Element& value);
};
void Array::FUN_141964b90(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964b90

// @f4 0x141964be0
namespace f4m_141964be0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141964be0(Allocator& allocator, const Element& value);
};
void Array::FUN_141964be0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964be0

// @f4 0x141964c30
namespace f4m_141964c30 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_141964c30(Allocator& allocator, const Element& value);
};
void Array::FUN_141964c30(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141964c30

// @f4 0x141964c80
namespace f4m_141964c80 {
extern "C" void FUN_1414d7200(void* self, void* param_rdx, uint32_t param_r8);

struct FUN_141883ae0_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void FUN_141964c80(FUN_141883ae0_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        FUN_1414d7200(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace f4m_141964c80

// @f4 0x141964ce0
namespace f4m_141964ce0 {
extern "C" void FUN_1414d7200(void* self, void* param_rdx, uint32_t param_r8);

struct FUN_141883ae0_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void FUN_141964ce0(FUN_141883ae0_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        FUN_1414d7200(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace f4m_141964ce0

// @f4 0x141964d40
namespace f4m_141964d40 {
struct Allocator;struct Element{__m128 field0;__m128 field10;__m128 field20;__m128 field30;__m128 field40;__m128 field50;__m128 field60;__m128 field70;__m128 field80;Element(const Element& e){field0=e.field0;field10=e.field10;field20=e.field20;field30=e.field30;field40=e.field40;field50=e.field50;field60=e.field60;field70=e.field70;field80=e.field80;}};struct Array;void FUN_1414d7200(Allocator*,Array*,int);struct Array{Element* data;int count,capacity;void FUN_141964d40(Allocator&,const Element&);};void Array::FUN_141964d40(Allocator& alloc,const Element& e){if(count==(capacity&0x3fffffff))FUN_1414d7200(&alloc,this,144);new(data+count)Element(e);++count;}
}   // namespace f4m_141964d40

// @f4 0x141964de0
namespace f4m_141964de0 {
struct hkArray_141964de0
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

void FUN_1414d7140(int* result, void* allocator, hkArray_141964de0* array, int newCapacity, int elemSize);

int* FUN_141964de0(hkArray_141964de0* array, int* result, void* allocator, int n)
{
    int cap = array->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        FUN_1414d7140(result, allocator, array, newCap, 16);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141964de0

// @f4 0x141964e30
namespace f4m_141964e30 {
struct HavokAllocator;

struct HavokResult
{
    enum Code { Success, Failure };
    Code code;
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    HavokResult* FUN_141964e30(HavokResult* result, HavokAllocator* allocator, int32_t required);
};

void FUN_1414d7140(HavokResult* result, HavokAllocator* allocator, HavokPointerArray* array, int32_t capacity, int32_t elementSize);

HavokResult* HavokPointerArray::FUN_141964e30(HavokResult* result, HavokAllocator* allocator, int32_t required)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < required)
    {
        const int32_t doubled = capacity * 2;
        FUN_1414d7140(result, allocator, this, required < doubled ? doubled : required, sizeof(*data));
    }
    else
    {
        result->code = HavokResult::Success;
    }
    return result;
}
}   // namespace f4m_141964e30

// @f4 0x141964e80
namespace f4m_141964e80 {
struct ArrayAllocator;
struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator,
    PointerArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* FUN_141964e80(PointerArray* array, ReserveResult* result,
    ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        FUN_1414d7140(result, allocator, array,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
            sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace f4m_141964e80

// @f4 0x141964ed0
namespace f4m_141964ed0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141964ed0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964ed0

// @f4 0x141964f20
namespace f4m_141964f20 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141964f20(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964f20

// @f4 0x141964f70
namespace f4m_141964f70 {
class hkMemoryAllocator;

// Havok operation result (hkResult).
struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResult(Enum value) : m_enum(value) {}

    Enum m_enum;
};

struct hkArrayBase16;

hkResult FUN_1414d7140(hkMemoryAllocator& allocator, hkArrayBase16* array, int numElements, int elementSize);

// hkArray of 16-byte elements (hkArrayBase layout).
struct hkArrayBase16
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    void* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult FUN_141964f70(hkMemoryAllocator& allocator, int n);
};

// Makes room for at least n elements, at least doubling the capacity when it grows.
hkResult hkArrayBase16::FUN_141964f70(hkMemoryAllocator& allocator, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int doubled = 2 * capacity;
        int newSize = (n < doubled) ? doubled : n;
        return FUN_1414d7140(allocator, this, newSize, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace f4m_141964f70

// @f4 0x141964fc0
namespace f4m_141964fc0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141964fc0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141964fc0

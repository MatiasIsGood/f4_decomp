// src/f4staging/f4blk_141530000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14153c030
namespace f4m_14153c030 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_14153c030(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153c030

// @f4 0x14153c080
namespace f4m_14153c080 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_14153c080(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_14153c080

// @f4 0x14153c0d0
namespace f4m_14153c0d0 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_14153c0d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        FUN_1414d7140(arg2, arg3, arg1, arg4, 0x20);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_14153c0d0

// @f4 0x14153c120
namespace f4m_14153c120 {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

void FUN_14153c120(WordArray* array, ArrayAllocator* allocator, int32_t size, const uint16_t& fill)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        ReserveResult result;
        FUN_1414d7140(&result, allocator, array, newCapacity, sizeof(*array->entries));
    }

    int32_t count = size - array->size;
    uint16_t* appended = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace f4m_14153c120

// @f4 0x14153c400
namespace f4m_14153c400 {
// A 32-byte slot; free slots link through their first word.
struct Slot_14153c400
{
    uint16_t next;
    uint8_t  unk02[0x1E];
};

struct Pool_14153c400
{
    uint16_t FUN_14153c400();
    void     FUN_1415419a0(uint32_t* added, uint32_t count); // grows the pool

    Slot_14153c400* slots;    // 0x00
    uint64_t        unk08;
    uint16_t        freeHead; // 0x10
};

// Takes a slot off the free list, growing the pool when it is empty; returns its index.
uint16_t Pool_14153c400::FUN_14153c400()
{
    if (freeHead == 0)
    {
        uint32_t added;
        FUN_1415419a0(&added, 1);
    }
    uint16_t index = freeHead;
    freeHead = slots[index].next;
    return index;
}
}   // namespace f4m_14153c400

// @f4 0x14153c4d0
namespace f4m_14153c4d0 {
// src: PC_PDB_2019 0x14153c4d0
// hknpShapeUtil::calcScalingParameters(const hknpConvexShape&, ...) (Havok hknpDynamicCompoundShape.cpp): forwards the
// shape's type and vertex array to the overload that takes them explicitly.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkcdVertex)
class hkcdVertex : public hkVector4f
{
};

// src: PC_PDB_2019 (hkRelArray<T>: elements stored at a 16-bit offset from the array header)
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    uint16_t m_size;     // +00
    uint16_t m_offset;   // +02
};

// src: PC_PDB_2019 (hknpShapeType)
struct hknpShapeType
{
    enum Enum
    {
        CONVEX = 0
    };
};

// src: PC_PDB_2019 (hknpShape, reduced)
class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual hknpShapeType::Enum getType() const;   // slot 4
};

// src: PC_PDB_2019 (hknpConvexShape, reduced)
class hknpConvexShape : public hknpShape
{
public:
    char unused08[0x30 - 0x08];
    hkRelArray<hkcdVertex> m_vertices;   // +30
};

// src: PC_PDB_2019 (hknpShapeUtil)
class hknpShapeUtil
{
public:
    static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices,
                                      int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut,
                                      float* __restrict radiusInOut, hkVector4f* __restrict offsetOut);
    static void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                      hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut);
};

void hknpShapeUtil::calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode,
                                          hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut)
{
    calcScalingParameters(convexShape.getType(), convexShape.m_vertices.begin(), convexShape.m_vertices.getSize(), mode,
                          scaleInOut, radiusInOut, offsetOut);
}
}   // namespace f4m_14153c4d0

// @f4 0x14153c550
namespace f4m_14153c550 {
// Resets the object: empties its array of 32-byte elements, releasing the buffer when it owns one, and clears the
// trailing state fields.
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator14153c550 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0[];

// Array of 32-byte elements; the top bit of the capacity marks storage it does not own.
struct Object14153c550 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint16_t unk10;
    uint8_t unk12[6];
    void* unk18;
    uint16_t unk20;

    void FreeBuffer()
    {
        if (!(capacity & 0x80000000))
            reinterpret_cast<Allocator14153c550*>(DAT_14382a4d0)->Deallocate(data, (capacity & 0x3fffffff) * 32);
        data = 0;
        capacity = 0x80000000;
    }

    void FUN_14153c550();
};

void Object14153c550::FUN_14153c550()
{
    size = 0;
    FreeBuffer();
    unk10 = 0;
    unk20 = 0;
    unk18 = 0;
}
}   // namespace f4m_14153c550

// @f4 0x14153c5d0
namespace f4m_14153c5d0 {
class MemoryAllocator_14153c5d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14153c5d0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct Entry_14153c5d0 {
    ItemList_14153c5d0 items;       
    uint8_t unk10[0x30];
};

struct EntryArray_14153c5d0 {
    Entry_14153c5d0* data;  
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14153c5d0* Allocator_14153c5d0()
{
    return reinterpret_cast<MemoryAllocator_14153c5d0*>(DAT_14382a4d0);
}

void FUN_14153c5d0(EntryArray_14153c5d0* array)
{
    Entry_14153c5d0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_14153c5d0& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_14153c5d0()->unk20(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace f4m_14153c5d0

// @f4 0x14153c670
namespace f4m_14153c670 {
// The container heap allocator used by hkArray.
class hkContainerAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerAllocator DAT_14382a4d0;

static inline hkContainerAllocator& ContainerAllocator() { return DAT_14382a4d0; }

struct ShortArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint64_t unk10;

    void Clear() {
        size = 0;
        if (capacityAndFlags >= 0)
            ContainerAllocator().bufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct ShortArrayList {
    ShortArray* data;
    int size;
    int capacityAndFlags;
};

void FUN_14153c670(ShortArrayList* self)
{
    ShortArray* items = self->data;
    for (int i = self->size - 1; i >= 0; --i) {
        items[i].Clear();
    }
    self->size = 0;
}
}   // namespace f4m_14153c670

// @f4 0x14153c700
namespace f4m_14153c700 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14153c700(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153c700

// @f4 0x14153c760
namespace f4m_14153c760 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_14153c760(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14153c760

// @f4 0x14153c7c0
namespace f4m_14153c7c0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_14153c7c0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_14153c7c0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry_14153c7c0 {
    ItemList_14153c7c0 items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray_14153c7c0 {
    Entry_14153c7c0* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_14153c7c0* Allocator_14153c7c0()
{
    return reinterpret_cast<MemoryAllocator_14153c7c0*>(DAT_14382a4d0);
}

void FUN_14153c7c0(EntryArray_14153c7c0* array)
{
    Entry_14153c7c0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry_14153c7c0& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator_14153c7c0()->Free(entry.items.data, (capacity & 0x3fffffff) * 2);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_14153c7c0()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_14153c7c0

// @f4 0x14153c880
namespace f4m_14153c880 {
// src: PC_PDB_2019 0x14153c880
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class ArrShort_14153c880
{
public:
	short* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrShort_14153c880()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(short));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14153c880
{
	ArrShort_14153c880 m_items;
	char m_pad[8];
};

template <typename T, typename A>
class hkArray_14153c880
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14153c880
template <typename T, typename A>
void hkArray_14153c880<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray_14153c880<Elem_14153c880, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14153c880

// @f4 0x14153c940
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14153c940 {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    return getChild(node, 0);
                }
                Index prev = node;
                Index parent = this->getNode(node).m_parent;
                while (parent != root && getChild(parent, 1) == prev)
                {
                    prev = parent;
                    parent = this->getNode(parent).m_parent;
                }
                Index next = parent ? getChild(parent, 1) : prev;
                if (parent == root && next == prev)
                {
                    return 0;
                }
                return next;
            }
            return 0;
        }

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x14153c940
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    indices.pushBack(node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            indices.pushBack(node);
        }
    }
}
}   // namespace f4m_14153c940
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153cab0
namespace f4m_14153cab0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10;
    uint8_t pad12[0xe];
    unsigned short m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
    unsigned short m10;
    uint8_t pad12[0x6];
    void* m18;
    unsigned short m20;
};

extern unsigned char DAT_14382a4d0[];
extern "C" void FUN_141528b90(Object*, void*);
extern "C" void FUN_141541d90(void*, Object*);

void FUN_14153cab0(Object* apArg1)
{
    StackObj20 copy;
    if (apArg1->m20 != 0)
    {
        copy.m8 = 0;
        copy.m0 = 0;
        copy.m10 = 0;
        copy.m20 = 0;
        copy.m18 = 0;
        copy.mc = 0x80000000;
        FUN_141528b90(apArg1, &copy);
        FUN_141541d90(&copy, apArg1);
        unsigned short oldRoot = (&apArg1->m10)[0];
        unsigned short newRoot = copy.m10;
        unsigned int count = copy.mc;
        copy.m10 = oldRoot;
        apArg1->m10 = newRoot;
        copy.m8 = 0;
        apArg1->m20 = 1;
        if ((int)count >= 0)
        {
            ((Object2*)DAT_14382a4d0)->vf4(copy.m0, (count & 0x3fffffff) * 0x20);
        }
    }
}
}   // namespace f4m_14153cab0

// @f4 0x14153cbe0
namespace f4m_14153cbe0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned short u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned short u10;
};

void FUN_141541d90();

void FUN_14153cbe0(Object* apThis, Arg1* apArg1)
{
	FUN_141541d90();
	unsigned short v0 = apArg1->u10;
	unsigned short v1 = apThis->u10;
	apThis->u10 = (unsigned short)v0;
	apArg1->u10 = (unsigned short)v1;
}
}   // namespace f4m_14153cbe0

// @f4 0x14153cc20
namespace f4m_14153cc20 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 32-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element14153cc20
{
    char data[0x20];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153cc20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153cc20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14153cc20 : public hkArrayBase14153cc20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(DAT_14382a4d0, n); }
};

template class hkArray14153cc20<Element14153cc20>;
}   // namespace f4m_14153cc20

// @f4 0x14153cc90
namespace f4m_14153cc90 {
struct Elem {
    unsigned char bytes[0x30];
};

struct Array {
    Elem* data;
    int32_t size;
    uint32_t capacity;
};

struct AllocCtx {
    void* vtable;
};

extern AllocCtx DAT_14382a4d0;

void FUN_1414d7140(int* out, AllocCtx* alloc, Array* arr, int newCapacity, int itemSize);

Elem* FUN_14153cc90(Array* self, int count)
{
    int32_t oldSize = self->size;
    int32_t cap = (int32_t)(self->capacity & 0x3fffffff);
    int32_t newSize = oldSize + count;
    if (cap < newSize) {
        int32_t doubleCap = cap + cap;
        int32_t newCap = newSize;
        if (newCap < doubleCap) {
            newCap = doubleCap;
        }
        int grown;
        FUN_1414d7140(&grown, &DAT_14382a4d0, self, newCap, 0x30);
    }
    self->size += count;
    return self->data + oldSize;
}
}   // namespace f4m_14153cc90

// @f4 0x14153cd70
namespace f4m_14153cd70 {
struct Entry
{
    uint16_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* allocator, void* array, int entrySize);

Entry* FUN_14153cd70(Array* array)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_14153cd70

// @f4 0x14153cdc0
namespace f4m_14153cdc0 {
extern "C" {
    extern void FUN_1414d7200(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char DAT_14382a4d0;
}

// Fixed-size slot appended to the table.  src: reasoned name (opaque record).
struct SlotRecord {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
    uint64_t value5;
};

// src: reasoned name — growable slot table, append returning the new slot.
class SlotTable {
public:
    SlotRecord* append();

private:
    SlotRecord* slots;  // +0x00
    int count;          // +0x08
    uint32_t capacity;  // +0x0c
};

SlotRecord* SlotTable::append() {
    if (count == (capacity & 0x3fffffffu)) {
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(SlotRecord));
    }
    SlotRecord* slot = slots + count;
    ++count;
    return slot;
}
}   // namespace f4m_14153cdc0

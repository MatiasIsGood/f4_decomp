// src/f4staging/f4blk_141fd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

// @f4 0x141fdb0a0
namespace f4m_141fdb0a0 {
class hkIntVector
{
public:
    __m128i m_quad;
};

namespace hkAlgorithm
{
    // Keeps the first of each run of equal elements; returns the new count.
    // src: PC_PDB_2019 0x141fdb0a0
    template<typename T, typename EQUAL>
    int removeDuplicatesFromSortedList(T* __restrict elements, int numElements, EQUAL equal)
    {
        if (numElements == 0)
        {
            return 0;
        }
        int unique = 0;
        for (int i = 1; i < numElements; i++)
        {
            if (!equal(elements[unique], elements[i]))
            {
                unique++;
                elements[unique] = elements[i];
            }
        }
        return unique + 1;
    }

    template int removeDuplicatesFromSortedList<hkIntVector, unsigned int (*)(const hkIntVector&, const hkIntVector&)>(
        hkIntVector* __restrict elements, int numElements, unsigned int (*equal)(const hkIntVector&, const hkIntVector&));
}
}   // namespace f4m_141fdb0a0

// @f4 0x141fdb160
namespace f4m_141fdb160 {
class Allocator_141fde1a0;

// The heap every buffer's block comes from.
class Allocator;

extern Allocator_141fde1a0 DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141fdb160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141fdb160 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141fdb160& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141fdb160* FUN_141fdb160(ItemArray_141fdb160* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141fdb160::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141fdb160::Allocate(*reinterpret_cast<BufferHeap_141fdb160*>(reinterpret_cast<Allocator*>(&DAT_14382a4d0)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141fdb160::kNotOwned);
    return array;
}
}   // namespace f4m_141fdb160

// @f4 0x141fdb4f0
namespace f4m_141fdb4f0 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;

class __declspec(novtable) hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
	hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

	hkUint16 getMemorySizeAndFlags() const { return m_memSizeAndFlags; }

	void addReference() const
	{
		if (getMemorySizeAndFlags() != 0)
		{
			long oldVal, newVal;
			do
			{
				oldVal = m_memSizeAndRefCount;
				newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
			} while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
		}
	}

	union
	{
		mutable long m_memSizeAndRefCount;
		struct
		{
			hkUint16 m_referenceCount;
			hkUint16 m_memSizeAndFlags;
		};
	};
};

template <class T> class hkRefPtr
{
public:
	hkRefPtr(T* e)
	{
		if (e)
			e->addReference();
		m_pntr = e;
	}

	T* m_pntr;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject
{
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) : m_debugger(debugger) {}
	virtual ~hkcdPlanarEntity();

	hkcdPlanarEntityDebugger* getDebugger() const { return m_debugger.m_pntr; }

	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	struct VertexStorage;

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
	struct Cell;
	struct CellIdDiscriminant;
};

template <class T, int Invalid, class Discriminant> struct hkHandle
{
	T m_value;
};

template <class Cell, class CellId, class CellCollection> class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
	hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom);
	virtual ~hkcdConvexCellsTree();

	hkRefPtr<CellCollection> m_cells;
	hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

// src: PC_PDB_2019 0x141fdb4f0
template <class Cell, class CellId, class CellCollection>
hkcdConvexCellsTree<Cell, CellId, CellCollection>::hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom)
	: hkcdPlanarEntity(geom->getDebugger()), m_cells(cells), m_mesh(geom)
{
}

template hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                             hkcdConvexCellsCollection>::hkcdConvexCellsTree(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom);
}   // namespace f4m_141fdb4f0

// @f4 0x141fdb5b0
namespace f4m_141fdb5b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


extern int DAT_145b02960;
extern unsigned char DAT_142e62670[];
extern unsigned char DAT_142ea1750[];
extern unsigned char DAT_142eaba88[];
void* FUN_141f036d0(Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141fdb5b0(Object2* apArg1, Object* apArg2)
{
    void* value = apArg2->m10;
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e62670;
    if (value != 0)
    {
        HkAddReference(value);
    }
    apArg1->m10 = value;
    apArg1->m0 = DAT_142eaba88;
    (&apArg1->m18)[0] = 0;
    HkAddReference(apArg2);
    apArg1->m20 = apArg2;
    Object3* result = (Object3*)TlsGetValue(DAT_145b02960);
    Object5* result2 = (Object5*)result->m58->vf1(0xd90);
    Object5* value6;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = DAT_142ea1750;
        FUN_141f036d0(result2);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if (apArg1->m18 != 0 && (void*)apArg1->m18 != (void*)value6)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = value6;
    return apArg1;
}
}   // namespace f4m_141fdb5b0

// @f4 0x141fdb700
namespace f4m_141fdb700 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141fdb700(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141fdb700

// @f4 0x141fdb760
namespace f4m_141fdb760 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb760)

struct hkMemoryAllocator_141fdb760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fdb760 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fdb760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdb760*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fdb760<Elem_141fdb760>;
}   // namespace f4m_141fdb760

// @f4 0x141fdb7c0
namespace f4m_141fdb7c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb7c0)

struct hkMemoryAllocator_141fdb7c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fdb7c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fdb7c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdb7c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fdb7c0<Elem_141fdb7c0>;
}   // namespace f4m_141fdb7c0

// @f4 0x141fdb820
namespace f4m_141fdb820 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb820)

struct hkMemoryAllocator_141fdb820 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fdb820 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fdb820 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdb820*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fdb820<Elem_141fdb820>;
}   // namespace f4m_141fdb820

// @f4 0x141fdb880
namespace f4m_141fdb880 {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    void* m20;
};

extern unsigned char DAT_142c4a7c0[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141fdb880(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141fdb880

// @f4 0x141fdb980
namespace f4m_141fdb980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141fdb980(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141fdb980

// @f4 0x141fdb9c0
namespace f4m_141fdb9c0 {
// src: PC_PDB_2019 0x141fdb9c0
// hkcdConvexCellsTree<...>::operator delete

// The thread-local memory router of the Havok memory system.
extern "C" unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Memory interface of the Havok memory system: the third entry of the table
// frees a block of the given size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytesIn) = 0;
    virtual void BlockFree(void* p, int numBytesIn) = 0;
};

// The per-thread stack allocator, 0x50 bytes.
class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytesIn);
    virtual void BlockFree(void* p, int numBytesIn);

private:
    void* impl;                             // 0x08
    int slabSize;                           // 0x10
    void* cur;                              // 0x18
    void* end;                              // 0x20
    void* firstNonLifoEnd;                  // 0x28
    void* cachedEmptySlab;                  // 0x30
    hkMemoryAllocator* slabAllocator;       // 0x38
    hkMemoryAllocator* largeAllocator;      // 0x40
    hkMemoryAllocator* internalAllocator;   // 0x48
};

// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkLifoAllocator stack;                  // 0x00
    hkMemoryAllocator* temp;                // 0x50
    hkMemoryAllocator* heap;                // 0x58
    hkMemoryAllocator* debug;               // 0x60
    hkMemoryAllocator* solver;              // 0x68
    void* userData;                         // 0x70
    unsigned int refObjLocalStore;          // 0x78
};

class hkcdConvexCellsCollection
{
public:
    struct Cell;
    struct CellIdDiscriminant;
};

template <class T, unsigned int OFFSET, class DISCRIMINANT>
struct hkHandle
{
    T value;
};

template <class CELL, class HANDLE, class COLLECTION>
class hkcdConvexCellsTree
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// The block handed out for a tree node: its byte size sits at 0x0A, 0xFFFF
// marks a block too large to have been taken from the small-block pool.
struct hkcdConvexCellsTreeBlock
{
    unsigned __int64 header;    // 0x00
    unsigned short kind;        // 0x08
    unsigned short size;        // 0x0A
};

template <>
void hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,
                         hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                         hkcdConvexCellsCollection>::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkcdConvexCellsTreeBlock* block = static_cast<const hkcdConvexCellsTreeBlock*>(p);
    unsigned int size = static_cast<unsigned int>(nbytes);
    if (block->size != 0xFFFF)
        size = block->size;

    hkMemoryRouter::GetInstance()->heap->BlockFree(p, static_cast<int>(size));
}
}   // namespace f4m_141fdb9c0

// @f4 0x141fdba10
namespace f4m_141fdba10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141fdba10(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141fdba10

// @f4 0x141fdbac0
namespace f4m_141fdbac0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141fdbac0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141fdbac0

// @f4 0x141fdbb40
namespace f4m_141fdbb40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141fdb880(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141fdbb40(hkObj* self, uint32_t flags) {
    FUN_141fdb880(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fdbb40

// @f4 0x141fdbba0
namespace f4m_141fdbba0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141fd57b0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141fdbba0(hkObj* self, uint32_t flags) {
    FUN_141fd57b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141fdbba0

// @f4 0x141fdbc00
namespace f4m_141fdbc00 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141fdbc00
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

template PolygonId* hkArrayBase<PolygonId>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141fdbc00

// @f4 0x141fdbc70
namespace f4m_141fdbc70 {
class hkMemoryAllocator { public: virtual void v0(); };

class hkIntVector
{
public:
    __m128i m_quad;
};

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* _expandBy(hkMemoryAllocator& alloc, int n);
};

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

// src: PC_PDB_2019 0x141fdbc70
template <>
hkIntVector* hkArrayBase<hkIntVector>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, newSize < grown ? grown : newSize, 0x10);
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141fdbc70

// @f4 0x141fdbce0
namespace f4m_141fdbce0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::FUN_141fdbce0(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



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
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& FUN_141fdbce0(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::FUN_141fdbce0(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::FUN_141fdbce0(hkMemoryAllocator& alloc);
}   // namespace f4m_141fdbce0

// @f4 0x141fdbd40
namespace f4m_141fdbd40 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141fdbd40
template <>
void hkArrayBase<hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141fdbd40

// @f4 0x141fdbd90
namespace f4m_141fdbd90 {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
    template <class T> static void construct(T* t, int n, const T& tcopy) {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};
namespace hkcdPlanarSolid { struct NodeIdDiscriminant; }
template <class T, T INVALID, class D>
struct hkHandle {
    T m_value;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
typedef hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

// src: PC_PDB_2019 0x141fdbd90
template <>
void hkArrayBase<NodeId>::_pushBack(hkMemoryAllocator& alloc, const NodeId& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeId));
    hkArrayUtil::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141fdbd90

// @f4 0x141fdbde0
namespace f4m_141fdbde0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fdbde0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fdbde0
template <>
hkResult hkArrayBase<Elem_141fdbde0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fdbde0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141fdbde0

// @f4 0x141fdbe40
namespace f4m_141fdbe40 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141fdbe40)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141fdbe40 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_141fdbe40 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_141fdbe40() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_141fdbe40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fdbe40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_141fdbe40 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_141fdbe40* out, hkMemoryAllocator_141fdbe40& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_141fdbe40 {
    CellData_141fdbe40* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141fdbe40(hkMemoryAllocator_141fdbe40& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_141fdbe40 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_141fdbe40));
        }
        int numDestruct = m_size - n;
        CellData_141fdbe40* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_141fdbe40();
        }
        int numConstruct = n - m_size;
        CellData_141fdbe40* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_141fdbe40();
        }
        m_size = n;
    }
};

void call_141fdbe40(hkArrayBase_141fdbe40* a, hkMemoryAllocator_141fdbe40& alloc, int n) {
    a->FUN_141fdbe40(alloc, n);
}
}   // namespace f4m_141fdbe40

// @f4 0x141fdbf40
namespace f4m_141fdbf40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141fdbf40 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fdbf40
template <>
void hkArrayBase<Elem_141fdbf40>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141fdbf40)));
    }
    m_size = n;
}
}   // namespace f4m_141fdbf40

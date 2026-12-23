// src/f4staging/f4blk_141530000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x14153a6c0
namespace f4m_14153a6c0 {
struct hkMemoryAllocator_14153a6c0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_141539b90(const void* tree, void* stack, void* wrapper);
}

struct Elem_14153a6c0 {
    uint8_t raw[2];
};

struct hkLifoAllocator_14153a6c0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14153a6c0 {
    Elem_14153a6c0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_14153a6c0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14153a6c0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14153a6c0* lifo = static_cast<hkLifoAllocator_14153a6c0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_14153a6c0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_14153a6c0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_14153a6c0*>(cur);
        } else {
            mem = static_cast<Elem_14153a6c0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14153a6c0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_14153a6c0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_14153a6c0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14153a6c0* lifo = static_cast<hkLifoAllocator_14153a6c0*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14153a6c0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_14153a6c0)));
        }
    }
};

struct Ray_14153a6c0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_14153a6c0 {
    void* collector;
    uint64_t pad08;
    Ray_14153a6c0 ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14153a6c0
bool hkcdTreeQueries_visible_14153a6c0(const void* tree, const Ray_14153a6c0& ray, void* collector) {
    Wrapper_14153a6c0 w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray_14153a6c0 stack(0x40);
        FUN_141539b90(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace f4m_14153a6c0

// @f4 0x14153a8f0
namespace f4m_14153a8f0 {
extern "C" void* FUN_141506f20(void* self, uint32_t size);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c175d0;

struct Cls_14153a8f0 {
    void* data;
    uint32_t unk08;
    int32_t flags;
    void* unk10;
    uint32_t capacity;
};

extern "C" Cls_14153a8f0* FUN_14153a8f0(Cls_14153a8f0* self, int requested)
{
    int count = 0x40;
    self->flags = 0x80000000U;
    if (requested > count) {
        count = requested;
    }
    self->data = nullptr;
    self->unk08 = 0;
    self->capacity = static_cast<uint32_t>(count);
    void* result = nullptr;
    if (count != 0) {
        uint32_t tlsIndex = DAT_145b02960;
        typedef void*(__stdcall* TlsGetValueFn)(uint32_t);
        void* tls = reinterpret_cast<TlsGetValueFn>(DAT_142c175d0)(tlsIndex);
        uint32_t r8d = static_cast<uint32_t>((count * 2 + 0x7f)) & 0xffffff80U;
        uint8_t* base = static_cast<uint8_t*>(tls);
        uint8_t* cur = *reinterpret_cast<uint8_t**>(base + 0x18);
        uint8_t* next = cur + static_cast<int64_t>(static_cast<int32_t>(r8d));
        if (static_cast<int32_t>(r8d) <= *reinterpret_cast<int32_t*>(base + 0x10) &&
            next <= *reinterpret_cast<uint8_t**>(base + 0x20)) {
            *reinterpret_cast<uint8_t**>(base + 0x18) = next;
            result = cur;
        } else {
            result = FUN_141506f20(tls, r8d);
        }
    }
    self->data = result;
    self->unk10 = result;
    self->flags = static_cast<uint32_t>(count) | 0x80000000U;
    return self;
}
}   // namespace f4m_14153a8f0

// @f4 0x14153a9e0
namespace f4m_14153a9e0 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element_14153a9e0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner_14153a9e0
{
	hkArray<Element_14153a9e0> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner_14153a9e0* FUN_14153a9e0();
};

ElementArrayOwner_14153a9e0* ElementArrayOwner_14153a9e0::FUN_14153a9e0()
{
	m_elements.m_capacityAndFlags = hkArray<Element_14153a9e0>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace f4m_14153a9e0

// @f4 0x14153abe0
namespace f4m_14153abe0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<uint16_t>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<uint16_t>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_14153abe0

// @f4 0x14153ac80
namespace f4m_14153ac80 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element_14153ac80
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner_14153ac80
{
	hkArray<Element_14153ac80> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner_14153ac80* FUN_14153ac80();
};

ElementArrayOwner_14153ac80* ElementArrayOwner_14153ac80::FUN_14153ac80()
{
	m_elements.m_capacityAndFlags = hkArray<Element_14153ac80>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace f4m_14153ac80

// @f4 0x14153ad90
namespace f4m_14153ad90 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* DAT_142dbd7e8[];
void FUN_14153ac80(void* apThis);

Object* FUN_14153ad90(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142dbd7e8;
	FUN_14153ac80(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14153ad90

// @f4 0x14153adc0
namespace f4m_14153adc0 {
void FUN_14153ac80(void* apThis);

void* FUN_14153adc0(void* apThis)
{
	FUN_14153ac80(apThis);
	return apThis;
}
}   // namespace f4m_14153adc0

// @f4 0x14153ade0
namespace f4m_14153ade0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14153ade0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153ade0

// @f4 0x14153ae40
namespace f4m_14153ae40 {
// The per-thread scrap heap: a bump allocator whose last block can be returned by moving the top back.
struct ScrapHeap {
    void Deallocate(void* block, int32_t size);

    void* vtable;
    void* base;
    int32_t maxBlockSize;
    uint32_t pad14;
    char* top;
    void* end;
    void* lastAllocation;
};

// The engine's memory pool object; slot 4 frees a block of a known size.
struct MemoryPoolInterface {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Deallocate(void* block, uint32_t size);
};

extern uint32_t DAT_145b02960;
extern MemoryPoolInterface DAT_14382a4d0;
void FUN_141507190(ScrapHeap* heap, void* block, int32_t size);

// Returns a block; the most recent one is given back by moving the top down.
inline void ScrapHeap::Deallocate(void* block, int32_t size) {
    int32_t alignedSize = (size + 0xf) & ~0xf;
    if (size <= maxBlockSize && static_cast<char*>(block) + alignedSize == top && lastAllocation != block) {
        top = static_cast<char*>(block);
    } else {
        FUN_141507190(this, block, alignedSize);
    }
}

// A wide-character buffer with a scrap-heap work area.
struct ScrapWideBuffer {
    void FUN_14153ae40();

    wchar_t* data;
    uint32_t length;
    uint32_t capacity;
    wchar_t* scrap;
    uint32_t scrapLength;
};

// Returns the scrap work area to the thread's scrap heap and frees the owned buffer.
void ScrapWideBuffer::FUN_14153ae40() {
    wchar_t* block = scrap;
    if (block == data) {
        length = 0;
    }
    int32_t size = (scrapLength * sizeof(wchar_t) + 0x7f) & ~0x7f;
    ScrapHeap* heap = static_cast<ScrapHeap*>(TlsGetValue(DAT_145b02960));
    heap->Deallocate(block, size);
    length = 0;
    if ((capacity & 0x80000000) == 0) {
        MemoryPoolInterface& pool = DAT_14382a4d0;
        pool.Deallocate(data, (capacity & 0x3fffffff) * sizeof(wchar_t));
    }
    data = nullptr;
    capacity = 0x80000000;
}
}   // namespace f4m_14153ae40

// @f4 0x14153af00
namespace f4m_14153af00 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14153af00(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153af00

// @f4 0x14153af70
namespace f4m_14153af70 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14153af70(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153af70

// @f4 0x14153afd0
namespace f4m_14153afd0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14153afd0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14153afd0

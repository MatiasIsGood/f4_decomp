// src/f4staging/f4blk_1415d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1415df270
namespace f4m_1415df270 {
struct hkcdSimdTree : public hkBaseObject
{
    struct Node
    {
        void clear()
        {
            m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_data[0] = m_data[1] = m_data[2] = m_data[3] = 0;
        }

        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };

    void clear();

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

// src: PC_PDB_2019 0x1415df270
void hkcdSimdTree::clear()
{
    m_nodes.setSize(2);
    m_nodes[0].clear();
    m_nodes[1].clear();
}
}   // namespace f4m_1415df270

// @f4 0x1415df370
namespace f4m_1415df370 {
// src: PC_PDB_2019 0x1415df370
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<short, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_1415df370

// @f4 0x1415df3d0
namespace f4m_1415df3d0 {
class Object_1415d79b0;

// The heap every array's block comes from: an object with a virtual free entry.
class Object_1415df3d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1415df3d0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1415df3d0(PointerArray_1415df3d0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1415df3d0* allocator = reinterpret_cast<Object_1415df3d0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415df3d0

// @f4 0x1415df430
namespace f4m_1415df430 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df430)

struct hkMemoryAllocator_1415df430 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df430 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415df430 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df430*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df430<Elem_1415df430>;
}   // namespace f4m_1415df430

// @f4 0x1415df490
namespace f4m_1415df490 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df490)

struct hkMemoryAllocator_1415df490 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df490 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_1415df490 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415df490() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df490*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df490<Elem_1415df490>;
}   // namespace f4m_1415df490

// @f4 0x1415df4f0
namespace f4m_1415df4f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df4f0)

struct hkMemoryAllocator_1415df4f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df4f0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415df4f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415df4f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df4f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df4f0<Elem_1415df4f0>;
}   // namespace f4m_1415df4f0

// @f4 0x1415df550
namespace f4m_1415df550 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df550)

struct hkMemoryAllocator_1415df550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df550 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415df550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df550*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df550<Elem_1415df550>;
}   // namespace f4m_1415df550

// @f4 0x1415df5b0
namespace f4m_1415df5b0 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator_1415d7160 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1415d7160 DAT_14382a4d0;

struct Buffer_1415d7160 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1415df5b0(Buffer_1415d7160* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator_1415d7160* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415df5b0

// @f4 0x1415df610
namespace f4m_1415df610 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df610)

struct hkMemoryAllocator_1415df610 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df610 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415df610 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415df610() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df610*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df610<Elem_1415df610>;
}   // namespace f4m_1415df610

// @f4 0x1415df670
namespace f4m_1415df670 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df670)

struct hkMemoryAllocator_1415df670 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df670 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415df670 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df670*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df670<Elem_1415df670>;
}   // namespace f4m_1415df670

// @f4 0x1415df6d0
namespace f4m_1415df6d0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

struct hkcdStaticMeshTreeBase {
    struct Links {
        uint8_t pad[0x0C];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            int cap = m_capacityAndFlags & CAPACITY_MASK;
            alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df6d0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1415df6d0

// @f4 0x1415df730
namespace f4m_1415df730 {
// addr: 0x1400603a0
// src: reasoned name

class Allocator_1400603a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1400603a0 DAT_14382a4d0;

struct Buffer_1400603a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};


void FUN_1415df730(Buffer_1400603a0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator_1400603a0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1415df730

// @f4 0x1415df790
namespace f4m_1415df790 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df790)

struct hkMemoryAllocator_1415df790 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df790 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415df790 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415df790() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df790*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df790<Elem_1415df790>;
}   // namespace f4m_1415df790

// @f4 0x1415df7f0
namespace f4m_1415df7f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df7f0)

struct hkMemoryAllocator_1415df7f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df7f0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415df7f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df7f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df7f0<Elem_1415df7f0>;
}   // namespace f4m_1415df7f0

// @f4 0x1415df850
namespace f4m_1415df850 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df850)

struct hkMemoryAllocator_1415df850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df850 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_1415df850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415df850() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df850*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df850<Elem_1415df850>;
}   // namespace f4m_1415df850

// @f4 0x1415df8b0
namespace f4m_1415df8b0 {
// src: PC_PDB_2019 0x1415df8b0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem_1415df8b0
{
	char m_pad[2096];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415df8b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_1415df8b0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1415df8b0

// @f4 0x1415df920
namespace f4m_1415df920 {
// src: PC_PDB_2019 0x1415df920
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Inner_1415df920
{
	char m_pad[4];
};

struct Elem_1415df920
{
	hkArrayIn<Inner_1415df920, hkContainerHeapAllocator> m_items;
	char m_pad[80];

	~Elem_1415df920() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415df920
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem_1415df920, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1415df920

// @f4 0x1415df9e0
namespace f4m_1415df9e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df9e0)

struct hkMemoryAllocator_1415df9e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415df9e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415df9e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415df9e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415df9e0<Elem_1415df9e0>;
}   // namespace f4m_1415df9e0

// @f4 0x1415dfa40
namespace f4m_1415dfa40 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfa40)

struct hkMemoryAllocator_1415dfa40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415dfa40 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_1415dfa40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415dfa40() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415dfa40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415dfa40<Elem_1415dfa40>;
}   // namespace f4m_1415dfa40

// @f4 0x1415dfaa0
namespace f4m_1415dfaa0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfaa0)

struct hkMemoryAllocator_1415dfaa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415dfaa0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1415dfaa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415dfaa0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415dfaa0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415dfaa0<Elem_1415dfaa0>;
}   // namespace f4m_1415dfaa0

// @f4 0x1415dfb00
namespace f4m_1415dfb00 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb00)

struct hkMemoryAllocator_1415dfb00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415dfb00 {
    uint64_t f;
};

template <typename T>
struct hkArray_1415dfb00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415dfb00*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415dfb00<Elem_1415dfb00>;
}   // namespace f4m_1415dfb00

// @f4 0x1415dfb60
namespace f4m_1415dfb60 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb60)

struct hkMemoryAllocator_1415dfb60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1415dfb60 {
    uint32_t f;
};

template <typename T>
struct hkArray_1415dfb60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415dfb60*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1415dfb60<Elem_1415dfb60>;
}   // namespace f4m_1415dfb60

// @f4 0x1415dfbc0
namespace f4m_1415dfbc0 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x1415dfbc0)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_1415dfbc0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_1415dfbc0 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr_1415dfbc0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415dfbc0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_1415dfbc0 {
    InnerArr_1415dfbc0* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1415dfbc0();
};

hkArray_1415dfbc0::~hkArray_1415dfbc0() {
    InnerArr_1415dfbc0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_1415dfbc0();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_1415dfbc0*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_1415dfbc0)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1415dfbc0

// @f4 0x1415dfc80
namespace f4m_1415dfc80 {
// src: PC_PDB_2019 0x1415dfc80
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	~hkMapBase();

	char m_pad[16];
};

template <typename K, typename V, typename OPS>
class hkPointerMap : public hkMapBase<K, V, OPS>
{
public:
	~hkPointerMap()
	{
		this->clearAndDeallocate(DAT_14382a4d0);
	}
};

template <typename T, typename A>
class hkArrayOut_1415dfc80
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1415dfc80();
};

// src: PC_PDB_2019 0x1415dfc80
template <typename T, typename A>
hkArrayOut_1415dfc80<T, A>::~hkArrayOut_1415dfc80()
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
template hkArrayOut_1415dfc80<hkPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >, hkContainerHeapAllocator>::~hkArrayOut_1415dfc80();
}   // namespace f4m_1415dfc80

// @f4 0x1415dfd50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415dfd50 {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getDepth(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (!node)
            {
                return 0;
            }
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

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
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
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of collectLeaves: appends each leaf index.
        struct LeavesCollector
        {
            __forceinline LeavesCollector(hkArray<Index>& leaves) : m_leaves(leaves) {}
            __forceinline void append(const Tree& tree, Index leaf) { m_leaves.pushBack(leaf); }

            hkArray<Index>& m_leaves;
        };

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x1415dfd50
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    LeavesCollector collector(indices);
    collectLeavesWithCollector(node, collector);
}
}   // namespace f4m_1415dfd50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dfec0
namespace f4m_1415dfec0 {
struct TreeNode_5dfec0 {
    char pad[0x20];
    hkUint64 m_parent;
    hkUint64 m_left;
    hkUint64 m_right;
    char pad2[0x40 - 0x38];
};

struct Tree_1415dfec0 {
    TreeNode_5dfec0* m_nodes;

    hkUint64 nextNode(hkUint64 root, hkUint64 cur) const {
        if (!cur) return 0;
        if ((int)m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint64 p = m_nodes[cur].m_parent;
        hkUint64 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint64 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void FUN_1415dfec0(hkUint64 root, hkArray<hkUint64>& out) const;
};

void Tree_1415dfec0::FUN_1415dfec0(hkUint64 root, hkArray<hkUint64>& out) const {
    if (!root) {
        return;
    }
    out.pushBack(root);
    if ((int)m_nodes[root].m_left != 0) {
        hkUint64 cur = m_nodes[root].m_left;
        while (cur) {
            out.pushBack(cur);
            cur = nextNode(root, cur);
        }
    }
}
}   // namespace f4m_1415dfec0

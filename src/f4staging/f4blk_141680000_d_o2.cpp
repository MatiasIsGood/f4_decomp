// src/f4staging/f4blk_141680000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x14168d310
namespace f4m_14168d310 {
// src: PC_PDB_2019 0x14168d310

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static inline hkMemoryAllocator& get() {
        return DAT_14382a4d0;
    }
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    inline void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        Tree();
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    template <>
    Tree<DynamicStorage32>::Tree() {
        clear();
    }
}
}   // namespace f4m_14168d310

// @f4 0x14168d400
namespace f4m_14168d400 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_14168d400()
{
    return DAT_14382a4c8;
}

struct Element_14168d400 {
    char bytes[0x20];
};

struct Array_14168d400 {
    Element_14168d400* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14168d400 (hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_14168d400* FUN_14168d400(Array_14168d400* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_14168d400* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_14168d400);
        data = (Element_14168d400*)getAllocator_14168d400().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_14168d400);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_14168d400

// @f4 0x14168d5e0
namespace f4m_14168d5e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_142dbfde0[];
void FUN_1415df270(Object2*);

Object* FUN_14168d5e0(Object* apArg1)
{
    apArg1->m10 = 1;
    (&apArg1->m18)[0] = 0x20;
    apArg1->m8 = 0;
    apArg1->m1c = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = DAT_142dbfde0;
    Object2* sub = (Object2*)&apArg1->m30;
    sub->m0 = DAT_142dbdf48;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m14 = 0x80000000;
    FUN_1415df270(sub);
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_14168d5e0

// @f4 0x14168d6f0
namespace f4m_14168d6f0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d6f0)

struct hkMemoryAllocator_14168d6f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168d6f0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d6f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d6f0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d6f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d6f0<Elem_14168d6f0>;
}   // namespace f4m_14168d6f0

// @f4 0x14168d750
namespace f4m_14168d750 {
class hkContainerHeapAllocator
{
public:
    struct Allocator
    {
        virtual ~Allocator() {}
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
};

struct CodecRawUint
{
    unsigned int bits[12];
};

template <int N, typename Metric, typename Codec>
struct DynamicStorage;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : public AnisotropicMetric
{
    ~DynamicStorage();

    hkArray<CodecRawUint, hkContainerHeapAllocator> m_nodes;
    unsigned int m_firstFree;
};
}

// src: PC_PDB_2019 0x14168d750
hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::~DynamicStorage()
{
    m_nodes.m_size = 0;
    if (m_nodes.m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::Allocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(m_nodes.m_data, (m_nodes.m_capacityAndFlags & 0x3fffffff) * 48);
    }
    m_nodes.m_data = nullptr;
    m_nodes.m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168d750

// @f4 0x14168d7b0
namespace f4m_14168d7b0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d7b0)

struct hkMemoryAllocator_14168d7b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168d7b0 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d7b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d7b0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d7b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d7b0<Elem_14168d7b0>;
}   // namespace f4m_14168d7b0

// @f4 0x14168d810
namespace f4m_14168d810 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d810)

struct hkMemoryAllocator_14168d810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168d810 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168d810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d810() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d810*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d810<Elem_14168d810>;
}   // namespace f4m_14168d810

// @f4 0x14168d870
namespace f4m_14168d870 {
// src: PC_PDB_2019 0x141572400 (twin 0x14168d870)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_14168d870 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_14168d870 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

    ~InnerArr_14168d870() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d870*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_14168d870 {
    InnerArr_14168d870* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168d870();
};

hkArray_14168d870::~hkArray_14168d870() {
    InnerArr_14168d870* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_14168d870();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_14168d870*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_14168d870)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14168d870

// @f4 0x14168d930
namespace f4m_14168d930 {
// src: PC_PDB_2019 0x14168d930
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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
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

struct Elem_14168d930
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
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

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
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

template hkArrOut<Elem_14168d930, hkContainerHeapAllocator>::~hkArrOut();
}   // namespace f4m_14168d930

// @f4 0x14168d9f0
namespace f4m_14168d9f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168d9f0)

struct hkMemoryAllocator_14168d9f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14168d9f0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14168d9f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168d9f0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168d9f0<Elem_14168d9f0>;
}   // namespace f4m_14168d9f0

// @f4 0x14168da80
namespace f4m_14168da80 {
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
void FUN_14168da80(ValueBuffer* buffer)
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
}   // namespace f4m_14168da80

// @f4 0x14168dae0
namespace f4m_14168dae0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142dbfdc8[];
extern unsigned char DAT_14382a4d0[];

void FUN_14168dae0(Object* apArg1)
{
    apArg1->m0 = DAT_142dbfdc8;
    int value = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace f4m_14168dae0

// @f4 0x14168db50
namespace f4m_14168db50 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168db50)

struct hkMemoryAllocator_14168db50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168db50 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_14168db50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14168db50() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168db50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168db50<Elem_14168db50>;
}   // namespace f4m_14168db50

// @f4 0x14168dbb0
namespace f4m_14168dbb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dbb0)

struct hkMemoryAllocator_14168dbb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168dbb0 {
    uint32_t f;
};

template <typename T>
struct hkArray_14168dbb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168dbb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168dbb0<Elem_14168dbb0>;
}   // namespace f4m_14168dbb0

// @f4 0x14168dc10
namespace f4m_14168dc10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dc10)

struct hkMemoryAllocator_14168dc10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14168dc10 {
    uint32_t f;
};

template <typename T>
struct hkArray_14168dc10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14168dc10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14168dc10<Elem_14168dc10>;
}   // namespace f4m_14168dc10

// @f4 0x14168dcf0
namespace f4m_14168dcf0 {
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dbdf48[];
extern unsigned char DAT_142dbfdf8[];
extern unsigned char DAT_14382a4d0[];

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct hkBaseObject
{
    void* vftable;

    void destroyBase()
    {
        ((void**)this)[0] = DAT_142c4a7c0;
    }
};

template<int Stride>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void destroy()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            ((Object3*)DAT_14382a4d0)->vf4(m_data, (m_capacityAndFlags & 0x3fffffff) * Stride);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkcdSimdTree : hkBaseObject
{
    hkArray<0x70> m_nodes;

    void destroy()
    {
        ((void**)this)[0] = DAT_142dbdf48;
        m_nodes.destroy();
        destroyBase();
    }
};

struct hknpExternMeshShapeData : hkBaseObject
{
    uint8_t pad08[0x8];
    hkArray<6> m_triangles;
    uint8_t pad20[0x20];
    hkcdSimdTree m_tree;
    Object2* m_mesh;

    void FUN_14168dcf0();
};

void hknpExternMeshShapeData::FUN_14168dcf0()
{
    ((void**)this)[0] = DAT_142dbfdf8;
    if (m_mesh != 0)
    {
        m_mesh->vf0(1);
    }
    m_tree.destroy();
    m_triangles.destroy();
    destroyBase();
}
}   // namespace f4m_14168dcf0

// @f4 0x14168ddc0
namespace f4m_14168ddc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14168ddc0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace f4m_14168ddc0

// @f4 0x14168ddf0
namespace f4m_14168ddf0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_14168ddf0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14168ddf0

// @f4 0x14168de20
namespace f4m_14168de20 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14168de20(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace f4m_14168de20

// @f4 0x14168de60
namespace f4m_14168de60 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_14168de60(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace f4m_14168de60

// @f4 0x14168dea0
namespace f4m_14168dea0 {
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

void FUN_14168dea0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_14168dea0

// @f4 0x14168dee0
namespace f4m_14168dee0 {
extern uint32_t DAT_145b02960;
extern void *DAT_142c175d0;

struct DeferredTask_14168dee0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext_14168dee0
{
    uint8_t unk00[0x58];
    DeferredTask_14168dee0* unk58;
};

void FUN_14168dee0(DeferredTask_14168dee0* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))DAT_142c175d0)(DAT_145b02960);
    ThreadContext_14168dee0* context = (ThreadContext_14168dee0*)tls;
    DeferredTask_14168dee0* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask_14168dee0*, DeferredTask_14168dee0*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace f4m_14168dee0

// @f4 0x14168df20
namespace f4m_14168df20 {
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

void FUN_14168df20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14168df20

// @f4 0x14168df70
namespace f4m_14168df70 {
// Havok container allocator: a hkMemoryAllocator with buffer helpers.
struct hkContainerHeapAllocatorAllocator {
    virtual ~hkContainerHeapAllocatorAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkContainerHeapAllocatorAllocator DAT_14382a4d0;

inline hkContainerHeapAllocatorAllocator& ContainerHeapAllocator() { return DAT_14382a4d0; }

template <typename T>
inline void hkArrayUtilCopy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

struct hkArrayUint {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    unsigned int* m_data;       // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkArrayUint& FUN_14168df70(const hkArrayUint& a);
};

// src: PC_PDB_2019 0x14168df70
// hkArray<unsigned int, hkContainerHeapAllocator>::operator=
hkArrayUint& hkArrayUint::FUN_14168df70(const hkArrayUint& a)
{
    const int capacity = getCapacity();
    if (capacity < a.m_size) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            ContainerHeapAllocator().bufFree(m_data, capacity * sizeof(unsigned int));
        }
        int n = a.m_size * sizeof(unsigned int);
        m_data = static_cast<unsigned int*>(ContainerHeapAllocator().bufAlloc(n));
        m_capacityAndFlags = n / (int)sizeof(unsigned int);
    }
    m_size = a.m_size;
    hkArrayUtilCopy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_14168df70

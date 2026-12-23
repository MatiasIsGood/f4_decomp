// src/f4staging/f4blk_141fa0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x141fab030
namespace f4m_141fab030 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab030)

struct hkMemoryAllocator_141fab030 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fab030 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141fab030 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fab030& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fab030<Elem_141fab030>;
}   // namespace f4m_141fab030

// @f4 0x141fab090
namespace f4m_141fab090 {
// src: PC_PDB_2019 0x141fab090
// hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::_clearAndDeallocate
// Frees the array's element storage through the allocator it is given and resets the array.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

class hkaQuantizedAnimationBuilder
{
public:
	// One bone's static rotation: the lower and upper end of every component's range.
	struct StaticRotation
	{
		float m_min[4];   // 0x00
		float m_max[4];   // 0x10
	};
};

template <typename T>
class hkArrayBase
{
public:
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;                // 0x0
	int m_size;               // 0x8
	int m_capacityAndFlags;   // 0xc
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		alloc.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template class hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>;
}   // namespace f4m_141fab090

// @f4 0x141fab0f0
namespace f4m_141fab0f0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab0f0)

struct hkMemoryAllocator_141fab0f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fab0f0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141fab0f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fab0f0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fab0f0<Elem_141fab0f0>;
}   // namespace f4m_141fab0f0

// @f4 0x141fab150
namespace f4m_141fab150 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab150)

struct hkMemoryAllocator_141fab150 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141fab150 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141fab150 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141fab150& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141fab150<Elem_141fab150>;
}   // namespace f4m_141fab150

// @f4 0x141fab1b0
namespace f4m_141fab1b0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::FUN_141fab1b0(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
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
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_141fab1b0(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_141fab1b0(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::FUN_141fab1b0(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace f4m_141fab1b0

// @f4 0x141fab210
namespace f4m_141fab210 {
struct hkMemoryAllocator;

namespace hkaQuantizedAnimationBuilder
{
    struct DynamicScalar
    {
        __m128 m_range[2];
        uint16_t m_trackElement;
        uint16_t m_boneElement;
    };
}

template <class T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int elementSize);

// src: PC_PDB_2019 0x141fab210
void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_pushBack(hkMemoryAllocator& alloc, const hkaQuantizedAnimationBuilder::DynamicScalar& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(alloc, this, 0x30);
    }

    hkaQuantizedAnimationBuilder::DynamicScalar* slot = m_data + m_size;
    if (slot != 0)
    {
        slot->m_range[0] = t.m_range[0];
        slot->m_range[1] = t.m_range[1];
        __m128 value = _mm_load_ps((const float*)((const uint8_t*)&t + 0x20));
        _mm_store_ps((float*)((uint8_t*)slot + 0x20), value);
    }

    ++m_size;
}
}   // namespace f4m_141fab210

// @f4 0x141fab280
namespace f4m_141fab280 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_141fab280(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141fab280

// @f4 0x141fab2e0
namespace f4m_141fab2e0 {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase_1418a6030 {};
struct hkArrayUtil : hkArrayUtilBase_1418a6030 {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry_1418a6030
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_1418a6030
{
    Entry_1418a6030* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void FUN_141fab2e0(EntryArray_1418a6030* array, hkMemoryAllocator& allocator, const Entry_1418a6030* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry_1418a6030* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141fab2e0

// @f4 0x141fab3d0
namespace f4m_141fab3d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab3d0)

struct hkMemoryAllocator_141fab3d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab3d0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141fab3d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab3d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab3d0<Elem_141fab3d0>;
}   // namespace f4m_141fab3d0

// @f4 0x141fab430
namespace f4m_141fab430 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fab430)

struct hkMemoryAllocator_141fab430 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab430 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141fab430 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141fab430() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab430*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab430<Elem_141fab430>;
}   // namespace f4m_141fab430

// @f4 0x141fab490
namespace f4m_141fab490 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab490)

struct hkMemoryAllocator_141fab490 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab490 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fab490 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab490*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab490<Elem_141fab490>;
}   // namespace f4m_141fab490

// @f4 0x141fab4f0
namespace f4m_141fab4f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab4f0)

struct hkMemoryAllocator_141fab4f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab4f0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fab4f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab4f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab4f0<Elem_141fab4f0>;
}   // namespace f4m_141fab4f0

// @f4 0x141fab550
namespace f4m_141fab550 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab550)

struct hkMemoryAllocator_141fab550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab550 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141fab550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab550*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab550<Elem_141fab550>;
}   // namespace f4m_141fab550

// @f4 0x141fab5b0
namespace f4m_141fab5b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab5b0)

struct hkMemoryAllocator_141fab5b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141fab5b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141fab5b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141fab5b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141fab5b0<Elem_141fab5b0>;
}   // namespace f4m_141fab5b0

// @f4 0x141fab6e0
namespace f4m_141fab6e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::FUN_141fab6e0(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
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
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_141fab6e0(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_141fab6e0(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::FUN_141fab6e0(const hknpMotionId& e);
}   // namespace f4m_141fab6e0

// @f4 0x141fab740
namespace f4m_141fab740 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkaQuantizedAnimationBuilder
{
public:
    __declspec(align(16)) struct DynamicScalar
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fab740
template <>
void hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::pushBack(const hkaQuantizedAnimationBuilder::DynamicScalar& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkaQuantizedAnimationBuilder::DynamicScalar));
    }
    new (m_data + m_size) hkaQuantizedAnimationBuilder::DynamicScalar(e);
    ++m_size;
}
}   // namespace f4m_141fab740

// @f4 0x141fab7b0
namespace f4m_141fab7b0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_141fab7b0(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141fab7b0

// @f4 0x141fab810
namespace f4m_141fab810 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_141fab810(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_141fab810

// @f4 0x141fab890
namespace f4m_141fab890 {
class hkQsTransformf;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;     // 0x38
    hkArray<float> m_referenceFloats;            // 0x48 (pointer field read at +0x48)
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
    char pad08[0x30];
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(const unsigned char* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* refPose, const float* refFloats, float time, bool useSlerp, float frameSteppingTolerance);
    void sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;

    hkArray<unsigned char> m_data;   // 0x38
    unsigned int m_endian;           // 0x48
    int pad4c;
    const hkaSkeleton* m_skeleton;   // 0x50
};

// src: PC_PDB_2019 0x141fab890
void hkaQuantizedAnimation::sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, *(const unsigned short*)(m_data.m_data + 2), *(const unsigned short*)(m_data.m_data + 4), bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab890

// @f4 0x141fab920
namespace f4m_141fab920 {
class hkQsTransformf;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T* data() const { return m_data; }
    T* data() { return m_data; }
};

class hkaSkeleton {
public:
    char m_pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
};

class hkaQuantizedAnimation {
public:
    char m_pad[0x38];
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    char m_pad2[4];
    const hkaSkeleton* m_skeleton;

    static void sampleFullPose(unsigned char const* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf const* referencePose, float const* referenceFloats, float time, bool useSlerp, float frameSteppingTolerance);

    // src: PC_PDB_2019 0x141fab920
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.data(), numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.data(), m_skeleton->m_referenceFloats.data(), time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab920

// @f4 0x141fab9a0
namespace f4m_141fab9a0 {
// src: PC_PDB_2019 0x141fab9a0 (Havok/Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.cpp)
// hkaQuantizedAnimation::sampleFullPose (member): forwards to the static sampler with this animation's data and the
// skeleton's reference pose.

typedef unsigned char hkUint8;
typedef float hkReal;

class hkQsTransformf;
class hkaAnnotationTrack;
class hkaAnimatedReferenceFrame;

// src: Havok SDK (hkArray)
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

// src: Havok SDK (hkaSkeleton, fields up to the reference floats)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                          // +0x10
    hkArray<short> m_parentIndices;              // +0x18
    hkArray<void*> m_bones;                      // +0x28
    hkArray<hkQsTransformf> m_referencePose;     // +0x38
    hkArray<hkReal> m_referenceFloats;           // +0x48
};

// src: Havok SDK (hkaAnimation)
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                                         // +0x10
    hkReal m_duration;                                  // +0x14
    int m_numberOfTransformTracks;                      // +0x18
    int m_numberOfFloatTracks;                          // +0x1c
    hkaAnimatedReferenceFrame* m_extractedMotion;       // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;     // +0x28
};

// src: PC_PDB_2019 (hkaQuantizedAnimation)
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut,
                        float* floatWeightsOut, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                        float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                        float frameSteppingTolerance) const;

    static void sampleFullPose(const hkUint8* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                               float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose,
                               const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                               float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                               float frameSteppingTolerance);

    hkArray<hkUint8> m_data;            // +0x38
    unsigned int m_endian;              // +0x48
    const hkaSkeleton* m_skeleton;      // +0x50
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                                           float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf* bonesScratch0,
                                           hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1,
                                           float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut,
                   m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, bonesScratch0, bonesScratch1,
                   floatsScratch0, floatsScratch1, time, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fab9a0

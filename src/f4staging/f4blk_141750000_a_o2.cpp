// src/f4staging/f4blk_141750000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14175a000
namespace f4m_14175a000 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpDeactivatedIsland;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175a000
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpDeactivatedIsland*>::_pushBack(hkMemoryAllocator& alloc, hknpDeactivatedIsland* const& t);
}   // namespace f4m_14175a000

// @f4 0x14175a050
namespace f4m_14175a050 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::FUN_14175a050(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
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
    void FUN_14175a050(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_14175a050(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::FUN_14175a050(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace f4m_14175a050

// @f4 0x14175a260
namespace f4m_14175a260 {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a260)

struct hkMemoryAllocator_14175a260 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14175a260 {
    uint64_t f;
};

template <typename T>
struct hkArray_14175a260 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14175a260*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14175a260<Elem_14175a260>;
}   // namespace f4m_14175a260

// @f4 0x14175a2c0
namespace f4m_14175a2c0 {
// src: PC_PDB_2019 0x14175a2c0

class hknpIslandIdDiscriminant
{
};

template <typename T, unsigned short MAX_VALUE, typename DISCRIMINANT>
class hkHandle
{
public:
	T m_value;
};

class hkMemoryRouter
{
public:
	virtual void* allocateChunk(int numBytes, int memoryClass);
	virtual void  deallocateChunk(void* p, int memoryClass);
	virtual void* blockAlloc(int numBytes);
	virtual void  blockFree(void* p);
	virtual void  deallocate(void* p, int numBytes);
};

extern hkMemoryRouter DAT_14382a4d0;

inline hkMemoryRouter& router()
{
	return DAT_14382a4d0;
}

template <typename T>
class hkArrayBase
{
public:
	T*  m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkContainerHeapAllocator
{
public:
	static void deallocate(void* p, int numBytes)
	{
		hkMemoryRouter* r = &router();
		r->deallocate(p, numBytes);
	}
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	this->m_size = 0;
	if ((this->m_capacityAndFlags & 0x80000000) == 0)
	{
		A::deallocate(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	this->m_data = 0;
	this->m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>;
}   // namespace f4m_14175a2c0

// @f4 0x14175a320
namespace f4m_14175a320 {
class hkContainerHeapAllocator {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void blockFree(void* ptr, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

namespace hknpDeactivatedIsland {

class ActivationInfo;

}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14175a320
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator* allocator = &DAT_14382a4d0;
        allocator->blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = static_cast<int>(0x80000000u);
}

template class hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator>;
}   // namespace f4m_14175a320

// @f4 0x14175a380
namespace f4m_14175a380 {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a380)

struct hkMemoryAllocator_14175a380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14175a380 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14175a380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14175a380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14175a380<Elem_14175a380>;
}   // namespace f4m_14175a380

// @f4 0x14175a3e0
namespace f4m_14175a3e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a3e0)

struct hkMemoryAllocator_14175a3e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14175a3e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14175a3e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14175a3e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14175a3e0<Elem_14175a3e0>;
}   // namespace f4m_14175a3e0

// @f4 0x14175a440
namespace f4m_14175a440 {
struct IndexSource_14175a440
{
    uint64_t unk00;
    uint8_t selector;
};

struct Target_14175a440;

struct HandlerBlock_14175a440
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0;
    Target_14175a440* handlers[1];
};

struct Holder_14175a440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HandlerBlock_14175a440* block;
};

struct Target_14175a440
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(Holder_14175a440* holder, void* third, IndexSource_14175a440* first, void* fourth, void* ninth, void* tenth, void* eleventh, uint32_t twelfth) = 0;
};

void FUN_14175a440(IndexSource_14175a440* first, Holder_14175a440* second, void* third, void* fourth, void* ninth, void* tenth, void* eleventh, uint32_t twelfth)
{
    Target_14175a440* target = second->block->handlers[first->selector];
    target->unk10(second, third, first, fourth, ninth, tenth, eleventh, twelfth);
}
}   // namespace f4m_14175a440

// @f4 0x14175a4b0
namespace f4m_14175a4b0 {
struct QwordArray_14175a4b0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_14175a4b0* array, uint32_t itemSize);

uint64_t* FUN_14175a4b0(QwordArray_14175a4b0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_14175a4b0

// @f4 0x14175a500
namespace f4m_14175a500 {
struct QwordArray_14175a4b0;

struct Object_14175a500
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray_14175a500
{
    Object_14175a500* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_14175a4b0*,uint32_t);

Object_14175a500* FUN_14175a500(EntryArray_14175a500* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_14175a4b0*)array, 0x10);

    Object_14175a500* entry = array->data + array->size;
    if (entry != 0)
        entry->unk0c = 0;

    return array->data + array->size++;
}
}   // namespace f4m_14175a500

// @f4 0x14175a770
namespace f4m_14175a770 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14175a770(int64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  int64_t *value1;

  value1 = *(int64_t **)
            (*(int64_t *)(argument2 + 0x30) + 0x5a8 + (uint64_t)*(uint8_t *)(argument1 + 8) * 8);
  if ((*(uint8_t *)(argument1 + 8) == 1) && (2 < *(uint8_t *)(argument1 + 9))) {
    *(uint64_t *)(argument1 + 0x28) = 0;
    *(uint16_t *)(argument1 + 0x30) = 0;
  }
  if ((int)value1[1] != 0) {
    ((Callback6V)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  }
  return;
}
}   // namespace f4m_14175a770

// @f4 0x14175a820
namespace f4m_14175a820 {
// FUN_14175a820: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_14175a820(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_14175a820(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_14175a820(const uint64_t& t);
}   // namespace f4m_14175a820

// @f4 0x14175a880
namespace f4m_14175a880 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::FUN_14175a880(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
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

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void FUN_14175a880(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::FUN_14175a880(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::FUN_14175a880(const hknpCollisionCacheRange& e);
}   // namespace f4m_14175a880

// @f4 0x14175a8e0
namespace f4m_14175a8e0 {
void FUN_1416dcbc0(void*, void*);

void* FUN_14175a8e0(void* apArg1, void* apArg2)
{
    FUN_1416dcbc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_14175a8e0

// @f4 0x14175ad50
namespace f4m_14175ad50 {
struct Obj_14175ad50
{
    char pad[3];
    unsigned char f;
};

unsigned char FUN_14175ad50(Obj_14175ad50* p)
{
    return p->f;
}
}   // namespace f4m_14175ad50

// @f4 0x14175ad60
namespace f4m_14175ad60 {
struct Obj_14175ad60
{
    char pad[7];
    unsigned char f;
    unsigned char FUN_14175ad60();
};

unsigned char Obj_14175ad60::FUN_14175ad60()
{
    return f;
}
}   // namespace f4m_14175ad60

// @f4 0x14175ad70
namespace f4m_14175ad70 {
struct Obj_14175ad70
{
    char pad[11];
    unsigned char f;
    unsigned char FUN_14175ad70();
};

unsigned char Obj_14175ad70::FUN_14175ad70()
{
    return f;
}
}   // namespace f4m_14175ad70

// @f4 0x14175afa0
namespace f4m_14175afa0 {
struct DoubleQuad_14175afa0
{
    double x;   
    double y;   
    double z;   
    double w;   
};

void FUN_14175afa0(const DoubleQuad_14175afa0* src, __m128* dst)
{
    __m128 hi = _mm_cvtpd_ps(*(const __m128d*)&src->z);
    __m128 lo = _mm_cvtpd_ps(*(const __m128d*)&src->x);
    *dst = _mm_movelh_ps(lo, hi);
}
}   // namespace f4m_14175afa0

// @f4 0x14175afb0
namespace f4m_14175afb0 {
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void FUN_14175afb0(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}
}   // namespace f4m_14175afb0

// @f4 0x14175afc0
namespace f4m_14175afc0 {
// src: PC_PDB_2019 0x14175afc0

// The Havok packed integer vector is not part of the shared headers, so it is declared here:
// four 32-bit lanes held in one SSE register.
class hkIntVector
{
public:
    void setSubU32(const hkIntVector& a, const hkIntVector& b);

    __m128i m_quad;      // 0x00
};

// Sets this vector to the lane-wise difference of the two arguments, unsigned 32-bit lanes.
void hkIntVector::setSubU32(const hkIntVector& a, const hkIntVector& b)
{
    m_quad = _mm_sub_epi32(a.m_quad, b.m_quad);
}
}   // namespace f4m_14175afc0

// @f4 0x14175afd0
namespace f4m_14175afd0 {
struct FlagsObject_14175afd0
{
    uint64_t unk00;
    uint16_t flags;   
};

void FUN_14175afd0(FlagsObject_14175afd0* object)
{
    object->flags |= 0x8000;
}
}   // namespace f4m_14175afd0

// @f4 0x14175afe0
namespace f4m_14175afe0 {
extern uint64_t DAT_145b06b68;

void FUN_14175afe0(uint32_t *argument1)
{
  if (((*(uint16_t *)(argument1 + 2) & 0x8000) != 0) || (DAT_145b06b68 == 0)) {
    *argument1 = 0xfffffff1;
    *(uint16_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14175afe0

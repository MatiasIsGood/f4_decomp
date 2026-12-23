// src/f4staging/f4blk_141db0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <windows.h>

// @f4 0x141db4500
namespace f4m_141db4500 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_141db4500(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db4500

// @f4 0x141db4510
namespace f4m_141db4510 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_141db4510(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace f4m_141db4510

// @f4 0x141db4520
namespace f4m_141db4520 {
class hclInstantiationUtil;

// src: RTTI (slot 9 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141db4520(hclInstantiationUtil* object)
{
}
}   // namespace f4m_141db4520

// @f4 0x141db4530
namespace f4m_141db4530 {
class hclInstantiationUtil;

// src: RTTI (slot 8 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141db4530(hclInstantiationUtil* object)
{
}
}   // namespace f4m_141db4530

// @f4 0x141db4540
namespace f4m_141db4540 {
extern char DAT_14382a4c8;
void FUN_1414d7200(void* allocator, void* array, int elemSize);

static inline void ConstructWithCopy_141db4540(uint16_t* p, int n, const uint16_t& t) { for (int i = 0; i < n; ++i) p[i] = t; }
struct Array_141db4540
{
    uint16_t* data;             // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void FUN_141db4540(const uint16_t* value);
};

void Array_141db4540::FUN_141db4540(const uint16_t* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, this, 2);
    ConstructWithCopy_141db4540(data + size, 1, *value);
    ++size;
}
}   // namespace f4m_141db4540

// @f4 0x141db45a0
namespace f4m_141db45a0 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_14382a4c8[];

uint64_t FUN_141db45a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        FUN_1414d7140(arg2, reinterpret_cast<uintptr_t>(DAT_14382a4c8), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141db45a0

// @f4 0x141db4600
namespace f4m_141db4600 {
struct hkMemoryAllocator;

// Heap allocator shared by Havok containers.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

// hkArrayUtil::_reserve: grows an array's block to the requested capacity.
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// Array with the capacity's top two bits used as flags (a negative capacity means the block is not owned).
template <class T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3fffffff;
	}
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
struct hkArray : public hkArrayBase<T>
{
	void setSize(int size);
};

// Bit set stored in an array of 32-bit words.
struct hkBitField
{
	hkBitField() : m_numBits(0) {}

	hkArray<unsigned int, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

struct hclTransformSetUsage
{
	// Which transforms are read, read before being written, and written.
	struct TransformTracker
	{
		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
};

// Default-constructs n trackers in place.
inline void constructTrackers(hclTransformSetUsage::TransformTracker* t, int n)
{
	for (int i = 0; i < n; ++i)
	{
		new (t + i) hclTransformSetUsage::TransformTracker();
	}
}

// hclTransformSetUsage::TransformTracker::~TransformTracker
void FUN_141db2150(hclTransformSetUsage::TransformTracker* tracker);

// Resizes the array, destroying the trackers past the new size and default-constructing new ones.
// src: PC_PDB_2019 0x141db4600
template <>
void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int size)
{
	const int cap = getCapacity();
	if (cap < size)
	{
		int cap2 = 2 * cap;
		int newCap = (size < cap2) ? cap2 : size;
		FUN_1414d7140(DAT_14382a4d0, this, newCap, sizeof(hclTransformSetUsage::TransformTracker));
	}

	hclTransformSetUsage::TransformTracker* tail = m_data + size;
	for (int i = m_size - size - 1; i >= 0; --i)
	{
		FUN_141db2150(tail + i);
	}

	constructTrackers(m_data + m_size, size - m_size);
	m_size = size;
}
}   // namespace f4m_141db4600

// @f4 0x141db4710
namespace f4m_141db4710 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141db4710
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int n, hkMatrix4f const& fill);
}   // namespace f4m_141db4710

// @f4 0x141db47c0
namespace f4m_141db47c0 {
// src: PC_PDB_2019 0x141db47c0 (types)
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 00
    hkQuaternionf m_rotation;   // 10
    hkVector4f m_scale;         // 20
};

struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;

// The container heap allocator instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size, const T& fill);
};

// src: PC_PDB_2019 0x141db47c0
template <>
void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int size, const hkQsTransformf& fill)
{
    int capacity = m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size)
    {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkQsTransformf));
    }
    int count = size - m_size;
    hkQsTransformf* dst = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_141db47c0

// @f4 0x141db4870
namespace f4m_141db4870 {
struct Arg3;
struct Arg1;

struct Arg3
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141db4870(void*, Arg1* apArg1, unsigned int auiArg2, Arg3* apArg3)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate((unsigned __int64)((unsigned int)auiArg2) << 4, 0x10, true);
	apArg3->u0 = r1;
	apArg1->u10 = 1;
	apArg1->uc = 0x10;
	apArg1->u8 = (unsigned int)auiArg2;
	apArg1->u0 = 0;
}
}   // namespace f4m_141db4870

// @f4 0x141db49e0
namespace f4m_141db49e0 {
struct Object_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
    uint8_t unk44[0x1c];   
};

struct Container_141db49e0
{
    uint8_t unk00[0x20];   
    Object_141db49e0* entries;  
    int32_t count;         
};

struct Query_141db49e0
{
    uint8_t unk00[0x40];   
    int32_t key;           
};

void FUN_14151ed80(Container_141db49e0* container);

void FUN_141db49e0(Container_141db49e0* container, Query_141db49e0* query)
{
    int64_t count = container->count;
    bool found = false;
    int64_t i = 0;
    if (count > 0)
    {
        do
        {
            if (found)
                return;
            found = container->entries[i].key == query->key;
            ++i;
        } while (i < count);
    }
    if (!found)
        FUN_14151ed80(container);
}
}   // namespace f4m_141db49e0

// @f4 0x141db4a30
namespace f4m_141db4a30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x3f0];
    Object2* m3f0; // +0x3f0
};

struct Object2
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};

struct Object3
{
    uint8_t pad0[0x4e8];
    unsigned char m4e8; // +0x4e8
};


void FUN_1416a5250(void*, void*);
void FUN_141db4b00();
void FUN_141db4d90(void*, void*, void (*)(), int);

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

void FUN_141db4a30(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m3f0 != 0)
    {
        FUN_1416a5250(&apArg1->m3f0->m4e8, apArg1);
    }
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m3f0 != 0)
    {
        HkRemoveReference(apArg1->m3f0);
    }
    apArg1->m3f0 = (Object2*)apArg2;
    FUN_141db4d90(&apArg2->m4e8, apArg1, FUN_141db4b00, 0);
}
}   // namespace f4m_141db4a30

// @f4 0x141db4b00
namespace f4m_141db4b00 {
class hknpWorld;
struct hknpBodyId
{
    unsigned int m_value;
};
struct HitRecord
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned int m_bodyId;      // 0x40
    uint32_t unk44;
    uint64_t unk48, unk50, unk58;
};
class hknpUniqueBodyIdHitCollector
{
public:
    void FUN_141db4b00(hknpWorld* world, hknpBodyId removedId);

    uint64_t unk00, unk08, unk10, unk18;
    hkArray<HitRecord> m_hits;          // 0x20
};

// Subscribed to the signal that a body is destroyed: removes the hit of that body from the collected hits.
void hknpUniqueBodyIdHitCollector::FUN_141db4b00(hknpWorld*, hknpBodyId removedId)
{
    const int notFound = 0x7fffffff;
    int found = notFound;
    for (int i = 0; i < m_hits.getSize() && found == notFound; ++i)
    {
        if (m_hits[i].m_bodyId == removedId.m_value)
            found = i;
    }
    if (found != notFound)
        m_hits.removeAt(found);
}
}   // namespace f4m_141db4b00

// @f4 0x141db4b90
namespace f4m_141db4b90 {
// src: PC_PDB_2019 0x141db4b90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142e43358[];

extern __m128 DAT_143828470;
void* FUN_140237b50(void* self);

class hknpClosestUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector();

    uint8_t base00[0x400];   // hknpUniqueBodyIdHitCollector (constructor 0x140237b50)
    struct { __m128 unk00; } Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector()
{
    FUN_140237b50(this);
    ((void**)this)[0] = (void*)DAT_142e43358;
    Center.unk00 = DAT_143828470;
}
}   // namespace f4m_141db4b90

// @f4 0x141db4bd0
namespace f4m_141db4bd0 {
// src: PC_PDB_2019 0x141db4bd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hknpUniqueBodyIdHitCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    uint8_t pad08[0x3f8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
public:
    hknpClosestUniqueBodyIdHitCollector(hkVector4f const&);

    hkVector4f Center;   // 400 hkVector4f
};

hknpClosestUniqueBodyIdHitCollector::hknpClosestUniqueBodyIdHitCollector(hkVector4f const& arCenter)
    : hknpUniqueBodyIdHitCollector(), Center(*(const __m128*)((const uint8_t*)&arCenter + 0x0))
{
}
}   // namespace f4m_141db4bd0

// @f4 0x141db4d40
namespace f4m_141db4d40 {
// Stores a 16-byte vector into the object's member at offset 0x400.
void FUN_141db4d40(char* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(object + 0x400) = *value;
}
}   // namespace f4m_141db4d40

// @f4 0x141db4d50
namespace f4m_141db4d50 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142c86ac8[];
extern unsigned char DAT_142cbe5e8[];

Object* FUN_141db4d50(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c86ac8;
    uintptr_t value = *(uintptr_t*)apArg2;
    (&apArg1->m8)[0] = (void*)(value & 0xfffffffffffffffc);
    apArg1->m10 = apArg3;
    uintptr_t low = *(uint32_t*)apArg2 & 3;
    *(uintptr_t*)apArg2 = low | (uintptr_t)apArg1;
    apArg1->m0 = DAT_142cbe5e8;
    return apArg1;
}
}   // namespace f4m_141db4d50

// @f4 0x141db4d90
namespace f4m_141db4d90 {
// FUN_141db4d90: subscribes a member function of a hknpUniqueBodyIdHitCollector to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_141db4d90(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance hknpUniqueBodyIdHitCollector;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpUniqueBodyIdHitCollector::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::FUN_141db4d90<hknpUniqueBodyIdHitCollector, SlotMethod>(hknpUniqueBodyIdHitCollector* object, SlotMethod method, const char* name);
}   // namespace f4m_141db4d90

// @f4 0x141db4e70
namespace f4m_141db4e70 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_141db4e70()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141db4e70

// @f4 0x141db4ea0
namespace f4m_141db4ea0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141db4ea0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141db4ea0

// @f4 0x141db4ee0
namespace f4m_141db4ee0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141db4ee0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x410);
    }
}
}   // namespace f4m_141db4ee0

// @f4 0x141db4f30
namespace f4m_141db4f30 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* FUN_141db4f30(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace f4m_141db4f30

// @f4 0x141db4f70
namespace f4m_141db4f70 {
struct Object_141db4f70;
struct Object2_141db4f70;

struct Object_141db4f70
{
    uint8_t pad0[0x58];
    Object2_141db4f70* m58; // +0x58
};

struct Object2_141db4f70
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int DAT_145b02960;
void* FUN_141db48f0(void*, int);

void* FUN_141db4f70(void* apArg1, int apArg2)
{
    FUN_141db48f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        Object_141db4f70* result2 = (Object_141db4f70*)((Object_141db4f70*)TlsGetValue(DAT_145b02960));
        result2->m58->unk10(apArg1, 0x410);
    }
    return apArg1;
}
}   // namespace f4m_141db4f70

// @f4 0x141db4fc0
namespace f4m_141db4fc0 {
// FUN_141db4fc0: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void FUN_141db4fc0(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance hknpUniqueBodyIdHitCollector;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpUniqueBodyIdHitCollector, void (hknpUniqueBodyIdHitCollector::*)(hknpWorld*, hknpBodyId)>::FUN_141db4fc0(hknpWorld* p0, hknpBodyId p1);
}   // namespace f4m_141db4fc0

// @f4 0x141db4fe0
namespace f4m_141db4fe0 {
int FUN_141db4fe0(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141db4fe0

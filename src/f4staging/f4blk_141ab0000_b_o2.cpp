// src/f4staging/f4blk_141ab0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141abb070
namespace f4m_141abb070 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb070)

struct hkMemoryAllocator_141abb070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141abb070 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb070*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb070<Elem_141abb070>;
}   // namespace f4m_141abb070

// @f4 0x141abb0d0
namespace f4m_141abb0d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb0d0)

struct hkMemoryAllocator_141abb0d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141abb0d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb0d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb0d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb0d0<Elem_141abb0d0>;
}   // namespace f4m_141abb0d0

// @f4 0x141abb150
namespace f4m_141abb150 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141abb150(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141abb150

// @f4 0x141abb180
namespace f4m_141abb180 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141abb180 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141abb180();
};

hkRefPtr_141abb180::~hkRefPtr_141abb180() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141abb180

// @f4 0x141abb1f0
namespace f4m_141abb1f0 {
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

void FUN_141abb1f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141abb1f0

// @f4 0x141abb240
namespace f4m_141abb240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141aba750(void* self);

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

hkObj* target_141abb240(hkObj* self, uint32_t flags) {
    FUN_141aba750(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x158 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141abb240

// @f4 0x141abb2c0
namespace f4m_141abb2c0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141abb2c0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141abb2c0

// @f4 0x141abb320
namespace f4m_141abb320 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141abb320(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141abb320

// @f4 0x141abb380
namespace f4m_141abb380 {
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

namespace hkTrackerScanSnapshot { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141abb380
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

template void hkArrayBase<hkTrackerScanSnapshot::Block*>::_pushBack(hkMemoryAllocator& alloc, hkTrackerScanSnapshot::Block* const& t);
}   // namespace f4m_141abb380

// @f4 0x141abb3d0
namespace f4m_141abb3d0 {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141abb3d0
{
    uint32_t value;
};

struct HashTable_141abb3d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141abb3d0* FUN_141abb3d0(HashTable_141abb3d0* table, HashSlot_141abb3d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141abb3d0

// @f4 0x141abb420
namespace f4m_141abb420 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141abb420 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abb420
template <>
void hkArrayBase<Elem_141abb420>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141abb420)));
    }
    m_size = n;
}
}   // namespace f4m_141abb420

// @f4 0x141abb4d0
namespace f4m_141abb4d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb4d0)

struct hkMemoryAllocator_141abb4d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141abb4d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb4d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb4d0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb4d0<Elem_141abb4d0>;
}   // namespace f4m_141abb4d0

// @f4 0x141abb530
namespace f4m_141abb530 {
// src: PC_PDB_2019 0x140060630 (twin 0x141abb530)

struct hkMemoryAllocator_141abb530 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141abb530 {
    uint64_t f;
};

template <typename T>
struct hkArray_141abb530 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141abb530*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141abb530<Elem_141abb530>;
}   // namespace f4m_141abb530

// @f4 0x141abb630
namespace f4m_141abb630 {
// FUN_141abb630: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141abb630(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141abb630(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141abb630(const uint64_t& t);
}   // namespace f4m_141abb630

// @f4 0x141abb690
namespace f4m_141abb690 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141abb690 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141abb690 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141abb690
template <>
void hkArray<Elem_141abb690, Alloc_141abb690>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141abb690::get(), this, newCap, static_cast<int>(sizeof(Elem_141abb690)));
    }
    m_size = n;
}
}   // namespace f4m_141abb690

// @f4 0x141abba10
namespace f4m_141abba10 {
typedef unsigned __int64 hk_size_t;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
	hkResult(hkResultEnum e) : m_enum(e) {}
	hkResult(const hkResult& o) : m_enum(o.m_enum) {}
	hkResultEnum m_enum;
};

template <typename T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkMemoryAllocator;

struct hkMemorySnapshot
{
	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_status;
	};
	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	char m_pad[0x60 - 0x18];
};

struct hkDefaultMemoryTracker
{
	struct ClassAlloc
	{
		enum { FLAG_REFERENCED_OBJECT = 1, FLAG_EXTERNAL = 2 };
		const char* m_typeName;
		hk_size_t m_size;
		void* m_ptr;
		int m_flags;
	};
};

class hkTrackerSnapshot
{
public:
	hkResult checkConsistent() const;

	hkMemoryAllocator* m_mem;
	hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
	hkMemorySnapshot m_rawSnapshot;
	hkArrayBase<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141abba10
hkResult hkTrackerSnapshot::checkConsistent() const
{
	const hkArrayBase<hkMemorySnapshot::Allocation>& allocs = m_rawSnapshot.m_allocations;

	for (int i = 0; i < allocs.getSize() - 1; i++)
	{
		if (allocs[i].m_start > allocs[i + 1].m_start)
		{
			return HK_FAILURE;
		}
	}

	const int numClassAllocs = m_classAllocations.getSize();
	for (int i = 0; i < numClassAllocs; i++)
	{
		const hkDefaultMemoryTracker::ClassAlloc& classAlloc = m_classAllocations[i];
		if (classAlloc.m_flags & hkDefaultMemoryTracker::ClassAlloc::FLAG_EXTERNAL)
		{
			continue;
		}

		int j = 0;
		for (; j < allocs.getSize(); j++)
		{
			const hkMemorySnapshot::Allocation& alloc = allocs[j];
			const char* start = (const char*)alloc.m_start;
			const char* end = start + alloc.m_size;
			const char* ptr = (const char*)classAlloc.m_ptr;
			if (ptr < start)
			{
				return HK_FAILURE;
			}
			if (ptr < end)
			{
				if (ptr + classAlloc.m_size > end)
				{
					return HK_FAILURE;
				}
				break;
			}
		}
		if (j >= allocs.getSize())
		{
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_141abba10

// @f4 0x141abbb80
namespace f4m_141abbb80 {
// src: PC_PDB_2019 0x141abbb80

namespace hkMemorySnapshot {
struct Allocation {
    const void* m_start;
    int m_size;
    int m_sourceId;
    int m_traceId;
    signed char m_status;
};
}

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    const char* m_typeName;
    unsigned __int64 m_size;
    void* m_ptr;
    int m_flags;
};
}

struct hkTrackerSnapshot {
    char m_pad00[0x20];
    hkMemorySnapshot::Allocation* m_allocations;
    int m_numAllocations;
    char m_pad2c[0x68];

    hkMemorySnapshot::Allocation const* findAllocationForClassAllocation(
        hkDefaultMemoryTracker::ClassAlloc const& classAlloc);
};

// src: PC_PDB_2019 0x141abbb80
hkMemorySnapshot::Allocation const* hkTrackerSnapshot::findAllocationForClassAllocation(
    hkDefaultMemoryTracker::ClassAlloc const& classAlloc)
{
    hkMemorySnapshot::Allocation* base = m_allocations;
    int num = m_numAllocations;

    for (;;) {
        if (num <= 0) return 0;
        const char* ws = (const char*)classAlloc.m_ptr;
        const char* we = ws + classAlloc.m_size;
        int half = num / 2;
        hkMemorySnapshot::Allocation* a = base + half;
        const char* as = (const char*)a->m_start;

        if (we < as) {
            num = half;
        } else if (ws >= as + a->m_size) {
            num = num + (-1 - half);
            base = base + (half + 1);
        } else {
            if (ws < as || we > as + a->m_size) return 0;
            return a;
        }
    }
}
}   // namespace f4m_141abbb80

// @f4 0x141abbc70
namespace f4m_141abbc70 {
extern uint8_t DAT_143841110[];
extern void FUN_141a7c620(uint64_t, uint64_t);

uint64_t * FUN_141abbc70(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_143841110);
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0x80000000;
  FUN_141a7c620((uint64_t)(argument1 + 3), (uint64_t)(0));
  argument1[0xf] = 0;
  *(uint32_t *)(argument1 + 0x10) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x84) = 0x80000000;
  return argument1;
}
}   // namespace f4m_141abbc70

// @f4 0x141abbcd0
namespace f4m_141abbcd0 {
// src: PC_PDB_2019 0x141abbcd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkMemoryAllocator;

struct hkArrayBase_hkDefaultMemoryTracker_ClassAlloc
{
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator*);
    ~hkMemorySnapshot();

    uint8_t data[0x60];
};

struct hkArrayBase_char
{
    hkArrayBase_char() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkTrackerSnapshot
{
public:
    hkTrackerSnapshot(hkMemoryAllocator*);

    hkMemoryAllocator* m_mem;   // 00
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc m_classAllocations;   // 08 hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>
    hkMemorySnapshot m_rawSnapshot;   // 18
    hkArrayBase_char m_memSysStatistics;   // 78 hkArrayBase<char>
};

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator* mem)
    : m_mem(mem), m_classAllocations(), m_rawSnapshot(0), m_memSysStatistics()
{
}
}   // namespace f4m_141abbcd0

// @f4 0x141abbd30
namespace f4m_141abbd30 {
class hkMemoryAllocator {};

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    uint64_t m_data;
};
}

template <class T>
struct hkArrayBase {
    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* items, int count);

    T* m_data;
    int m_size;
    int m_capacity;
};

class hkMemorySnapshot {
public:
    hkMemorySnapshot(const hkMemorySnapshot& rhs);
    char m_storage[96];
};

class hkTrackerSnapshot {
public:
    hkMemoryAllocator* m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
    hkMemorySnapshot m_rawSnapshot;
    hkArrayBase<char> m_memSysStatistics;

    hkTrackerSnapshot(const hkTrackerSnapshot& rhs);
};

// src: PC_PDB_2019 0x141abbd30
hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot& rhs)
    : m_mem(rhs.m_mem)
    , m_classAllocations()
    , m_rawSnapshot(rhs.m_rawSnapshot)
    , m_memSysStatistics()
{
    m_classAllocations._append(*m_mem, rhs.m_classAllocations.m_data, rhs.m_classAllocations.m_size);
}
}   // namespace f4m_141abbd30

// @f4 0x141abbdc0
namespace f4m_141abbdc0 {
class Allocator_141abbdc0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

void FUN_141a7c970(void* nested);

struct Nested_141abbdc0 {
    uint8_t unk00[0x60];              
};

struct DualBuffer_141abbdc0 {
    Allocator_141abbdc0* allocator;   
    void* data1;                      
    uint32_t unk10;                   
    int32_t count1;                   
    Nested_141abbdc0 nested;          
    void* data2;                      
    uint32_t unk80;                   
    int32_t count2;                   
};

void FUN_141abbdc0(DualBuffer_141abbdc0* object)
{
    Allocator_141abbdc0* allocator = object->allocator;
    int32_t count1 = object->count1;
    object->unk10 = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        allocator->unk20(object->data1, bytes1);
    }
    object->data1 = 0;
    (&object->count1)[0] = static_cast<int32_t>(0x80000000u);
    int32_t count2 = object->count2;
    allocator = object->allocator;
    object->unk80 = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff);
        allocator->unk20(object->data2, bytes2);
    }
    object->data2 = 0;
    object->count2 = static_cast<int32_t>(0x80000000u);
    FUN_141a7c970(&object->nested);
}
}   // namespace f4m_141abbdc0

// @f4 0x141abbe50
namespace f4m_141abbe50 {
struct Record_141abbe50 { unsigned char unknown[16]; uint64_t key; };

int FUN_141abbe50(const Record_141abbe50* left, const Record_141abbe50* right)
{
    return left->key < right->key;
}
}   // namespace f4m_141abbe50

// @f4 0x141abbe70
namespace f4m_141abbe70 {
struct SwapItem_141abbe70
{
    void* unk00;      
    uint32_t unk08;   
    uint32_t unk0c;   
};

void FUN_141abbe70(SwapItem_141abbe70* a, SwapItem_141abbe70* b)
{
    void* aPtr = a->unk00;
    uint32_t aField8 = a->unk08;
    uint32_t aFieldC = a->unk0c;

    uint32_t bFieldC = b->unk0c;
    uint32_t bField8 = b->unk08;
    void* bPtr = b->unk00;

    a->unk00 = bPtr;
    a->unk08 = bField8;
    a->unk0c = bFieldC;

    b->unk00 = aPtr;
    b->unk08 = aField8;
    b->unk0c = aFieldC;
}
}   // namespace f4m_141abbe70

// @f4 0x141abbf50
namespace f4m_141abbf50 {
// src: PC_PDB_2019 0x141abbf50

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkDefaultMemoryTracker { public: struct ClassAlloc { const char* m_typeName; uint64_t m_size; void* m_ptr; int m_flags; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef unsigned int (*CmpFn_t)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&);
template <>
void hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, CmpFn_t>(hkDefaultMemoryTracker::ClassAlloc* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkDefaultMemoryTracker::ClassAlloc* pi = pArr + i;
                hkDefaultMemoryTracker::ClassAlloc* pj = pArr + j;
                __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141abbf50

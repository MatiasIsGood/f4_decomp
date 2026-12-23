// src/f4staging/f4blk_141770000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x14177c0a0
namespace f4m_14177c0a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

template <class T>
class hkLocalArray;

class hknpCsContactJacRange;

class hkLifoAllocator
{

public:
    void* unk00;
    void* unk08;
    int m_slabSize;
    char* m_cur;
    char* m_end;

    void* fastBlockAlloc(int numBytes)
    {
        char* memory = m_cur;
        char* next = memory + numBytes;
        if (numBytes > m_slabSize || next > m_end)
            return allocateFromNewSlab(numBytes);
        m_cur = next;
        return memory;
    }

protected:
    void* allocateFromNewSlab(int numBytes);
};

template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    return static_cast<T*>(lifo->fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14177c0a0
template <>
hkLocalArray<const hknpCsContactJacRange*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<const hknpCsContactJacRange*>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_14177c0a0

// @f4 0x14177c260
namespace f4m_14177c260 {
extern uint32_t DAT_145b02f18;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14177c260(uint64_t *argument1)
{
  uint64_t value1;

  value1 = (uint64_t)TlsGetValue((uint32_t)(DAT_145b02f18));
  *argument1 = value1;
  return argument1;
}
}   // namespace f4m_14177c260

// @f4 0x14177c340
namespace f4m_14177c340 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c340)

struct hkMemoryAllocator_14177c340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c340 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c340*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c340<Elem_14177c340>;
}   // namespace f4m_14177c340

// @f4 0x14177c3a0
namespace f4m_14177c3a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c3a0)

struct hkMemoryAllocator_14177c3a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c3a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c3a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c3a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c3a0<Elem_14177c3a0>;
}   // namespace f4m_14177c3a0

// @f4 0x14177c400
namespace f4m_14177c400 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177c400)

struct hkMemoryAllocator_14177c400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c400 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177c400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177c400() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c400*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c400<Elem_14177c400>;
}   // namespace f4m_14177c400

// @f4 0x14177c460
namespace f4m_14177c460 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c460)

struct hkMemoryAllocator_14177c460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c460 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177c460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c460*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c460<Elem_14177c460>;
}   // namespace f4m_14177c460

// @f4 0x14177c4c0
namespace f4m_14177c4c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c4c0)

struct hkMemoryAllocator_14177c4c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c4c0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14177c4c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c4c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c4c0<Elem_14177c4c0>;
}   // namespace f4m_14177c4c0

// @f4 0x14177c520
namespace f4m_14177c520 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177c520)

struct hkMemoryAllocator_14177c520 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177c520 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_14177c520 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177c520*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177c520<Elem_14177c520>;
}   // namespace f4m_14177c520

// @f4 0x14177c580
namespace f4m_14177c580 {
// src: PC_PDB_2019 0x14177c580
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

namespace hknpNarrowPhaseTask
{
	class ThreadOutput
	{
	public:
		~ThreadOutput();

		char m_pad[1808];
	};
}

template <typename T, typename A>
class hkArrayOut_14177c580
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_14177c580();
};

// src: PC_PDB_2019 0x14177c580
template <typename T, typename A>
hkArrayOut_14177c580<T, A>::~hkArrayOut_14177c580()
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
template hkArrayOut_14177c580<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArrayOut_14177c580();
}   // namespace f4m_14177c580

// @f4 0x14177c680
namespace f4m_14177c680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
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

extern unsigned char DAT_14382a4d0[];

void FUN_14177c680(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace f4m_14177c680

// @f4 0x14177c870
namespace f4m_14177c870 {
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

struct hkRefPtr_14177c870 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c870();
};

hkRefPtr_14177c870::~hkRefPtr_14177c870() {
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
}   // namespace f4m_14177c870

// @f4 0x14177c8d0
namespace f4m_14177c8d0 {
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

struct hkRefPtr_14177c8d0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c8d0();
};

hkRefPtr_14177c8d0::~hkRefPtr_14177c8d0() {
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
}   // namespace f4m_14177c8d0

// @f4 0x14177c930
namespace f4m_14177c930 {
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

struct hkRefPtr_14177c930 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c930();
};

hkRefPtr_14177c930::~hkRefPtr_14177c930() {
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
}   // namespace f4m_14177c930

// @f4 0x14177c990
namespace f4m_14177c990 {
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

struct hkRefPtr_14177c990 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_14177c990();
};

hkRefPtr_14177c990::~hkRefPtr_14177c990() {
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
}   // namespace f4m_14177c990

// @f4 0x14177c9f0
namespace f4m_14177c9f0 {
class hknpPrepareNarrowPhaseTask {
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    // Called when the last reference is dropped.
    virtual void OnLastRelease() {}

    union {
        long refCountAndFlags;
        struct {
            uint16_t refCount;
            uint16_t flags;
        };
    };
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x14177c9f0
template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* obj = m_pntr;
    if (obj && obj->flags != 0) {
        long expected;
        long desired;
        do {
            expected = obj->refCountAndFlags;
            desired = static_cast<long>(
                (static_cast<uint32_t>(expected) & 0xffff0000u) |
                (static_cast<uint32_t>(expected - 1) & 0xffffu));
        } while (_InterlockedCompareExchange(&obj->refCountAndFlags, desired, expected) != expected);
        if ((desired & 0xffff) == 0) {
            obj->OnLastRelease();
        }
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hknpPrepareNarrowPhaseTask>;
}   // namespace f4m_14177c9f0

// @f4 0x14177ca50
namespace f4m_14177ca50 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr();
    T* m_pntr;
};

class hknpSolverTask : public hkReferencedObject {};

// src: PC_PDB_2019 0x14177ca50
template <>
hkRefPtr<hknpSolverTask>::~hkRefPtr() {
    if (m_pntr)
        m_pntr->removeReference();
    m_pntr = 0;
}
}   // namespace f4m_14177ca50

// @f4 0x14177cab0
namespace f4m_14177cab0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14177cab0)

struct hkMemoryAllocator_14177cab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177cab0 {
    uint32_t f[3];
};

template <typename T>
struct hkArray_14177cab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14177cab0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177cab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177cab0<Elem_14177cab0>;
}   // namespace f4m_14177cab0

// @f4 0x14177cb10
namespace f4m_14177cb10 {
// src: PC_PDB_2019 0x140060630 (twin 0x14177cb10)

struct hkMemoryAllocator_14177cb10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14177cb10 {
    uint64_t f;
};

template <typename T>
struct hkArray_14177cb10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14177cb10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14177cb10<Elem_14177cb10>;
}   // namespace f4m_14177cb10

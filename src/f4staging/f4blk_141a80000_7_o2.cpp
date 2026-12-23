// src/f4staging/f4blk_141a80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a87020
namespace f4m_141a87020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a86aa0(void* self);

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

hkObj* target_141a87020(hkObj* self, uint32_t flags) {
    FUN_141a86aa0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a87020

// @f4 0x141a87080
namespace f4m_141a87080 {
// src: PC_PDB_2019 0x141a87080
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

class hkContainerTempAllocator : public hkMemoryAllocator
{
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

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct hkMeshBoneIndexMapping
{
	hkArray<short, hkContainerHeapAllocator> m_map;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a87080
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141a87080
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkMeshBoneIndexMapping>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141a87080

// @f4 0x141a87150
namespace f4m_141a87150 {
struct hkReferencedObject_141a87150 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a87150 {
    const hkReferencedObject_141a87150* m_pntr;
    ~hkRefPtr_141a87150() {
        const hkReferencedObject_141a87150* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141a87150 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141a87150 {
    hkRefPtr_141a87150* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a87150& alloc);
};

// src: PC_PDB_2019 0x141a87150
void hkArrayBase_141a87150::_clearAndDeallocate(hkMemoryAllocator_141a87150& alloc) {
    hkRefPtr_141a87150* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a87150();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141a87150));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141a87150

// @f4 0x141a87220
namespace f4m_141a87220 {
struct hkReferencedObject_141a87220 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a87220 {
    const hkReferencedObject_141a87220* m_pntr;
    ~hkRefPtr_141a87220() {
        const hkReferencedObject_141a87220* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_141a87220 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_141a87220 {
    hkRefPtr_141a87220* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a87220& alloc);
};

// src: PC_PDB_2019 0x141a87220
void hkArrayBase_141a87220::_clearAndDeallocate(hkMemoryAllocator_141a87220& alloc) {
    hkRefPtr_141a87220* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a87220();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_141a87220));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141a87220

// @f4 0x141a872f0
namespace f4m_141a872f0 {
// src: PC_PDB_2019 0x141a872f0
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

class hkContainerTempAllocator : public hkMemoryAllocator
{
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

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct hkMeshBoneIndexMapping
{
	hkArray<short, hkContainerHeapAllocator> m_map;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a872f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141a872f0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkMeshBoneIndexMapping>::clear();
}   // namespace f4m_141a872f0

// @f4 0x141a87390
namespace f4m_141a87390 {
struct hkReferencedObject_141a87390 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a87390 {
    const hkReferencedObject_141a87390* m_pntr;
    ~hkRefPtr_141a87390() {
        const hkReferencedObject_141a87390* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a87390 {
    hkRefPtr_141a87390* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a87390
void hkArrayBase_141a87390::clear() {
    hkRefPtr_141a87390* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a87390();
    }
    m_size = 0;
}
}   // namespace f4m_141a87390

// @f4 0x141a87440
namespace f4m_141a87440 {
struct hkReferencedObject_141a87440 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141a87440 {
    const hkReferencedObject_141a87440* m_pntr;
    ~hkRefPtr_141a87440() {
        const hkReferencedObject_141a87440* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141a87440 {
    hkRefPtr_141a87440* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141a87440
void hkArrayBase_141a87440::clear() {
    hkRefPtr_141a87440* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141a87440();
    }
    m_size = 0;
}
}   // namespace f4m_141a87440

// @f4 0x141a874f0
namespace f4m_141a874f0 {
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

namespace hkaMeshBinding
{
	struct hkMeshBoneIndexMapping
	{
		hkArray<short, hkContainerHeapAllocator> m_map;
	};
}


// src: PC_PDB_2019 0x141a874f0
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

// src: PC_PDB_2019 0x141a874f0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkaMeshBinding::hkMeshBoneIndexMapping, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141a874f0

// @f4 0x141a875b0
namespace f4m_141a875b0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxIndexBuffer : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a875b0
template <>
void hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkxIndexBuffer>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a875b0

// @f4 0x141a87680
namespace f4m_141a87680 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkxVertexAnimation : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a87680
template <>
void hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkxVertexAnimation>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a87680

// @f4 0x141a87980
namespace f4m_141a87980 {
extern uint64_t FUN_141654880(uint64_t, uint64_t);

uint64_t * FUN_141a87980(int64_t argument1,int64_t argument2)
{
  int value1;
  uint64_t value2;
  int value3;
  int64_t value4;
  uint64_t *value5;

  if (argument2 == 0) {
    return (uint64_t *)0x0;
  }
  value3 = 0;
  if (0 < *(int *)(argument1 + 0x18)) {
    value4 = 0;
    do {
      value5 = (uint64_t *)(*(int64_t *)(argument1 + 0x10) + value4);
      value2 = *value5 & 0xfffffffffffffffe;
      if ((value2 != 0) && (value1 = (int)FUN_141654880((uint64_t)(value2), (uint64_t)(argument2)), value1 == 0)) {
        return value5;
      }
      value3 = value3 + 1;
      value4 = value4 + 0x18;
    } while (value3 < *(int *)(argument1 + 0x18));
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_141a87980

// @f4 0x141a87cc0
namespace f4m_141a87cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void FUN_1414b0100(void*, void*);
void FUN_141a99210(void*, void*);

void* FUN_141a87cc0(Object* apArg1, void* apArg2)
{
    FUN_1414b0100(apArg1, apArg2);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    FUN_141a99210(apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_141a87cc0

// @f4 0x141a87d00
namespace f4m_141a87d00 {
// src: PC_PDB_2019 0x141a87d00
// Havok array copy assignment for one attribute group per element.

extern "C" {
void FUN_1414b0100(void* apStringPtr);
void FUN_141a692b0(void* apGroup);
void FUN_141a99210(void* apDest, const void* apSource);
}

class hkxAttributeGroup
{
public:
    void* mName;                        // 0x00 (a string pointer)
    void* mAttributes;                  // 0x08
    int mCount;                         // 0x10
    int mFlags;                         // 0x14

    hkxAttributeGroup(const hkxAttributeGroup& a)
    {
        FUN_1414b0100(this);
        mAttributes = 0;
        mCount = 0;
        mFlags = 0x80000000u;
        FUN_141a99210(this, &a);
    }

    hkxAttributeGroup& operator=(const hkxAttributeGroup& a)
    {
        FUN_141a99210(this, &a);
        return *this;
    }

    ~hkxAttributeGroup()
    {
        FUN_141a692b0(this);
    }
};

typedef hkArray<hkxAttributeGroup, hkContainerHeapAllocator> AttributeArray;

AttributeArray* FUN_141a87d00(AttributeArray* pThis, const AttributeArray& a)
{
    *pThis = a;
    return pThis;
}
}   // namespace f4m_141a87d00

// @f4 0x141a87e50
namespace f4m_141a87e50 {
struct HashSlot;
struct HashTable;

struct HashSlot_141a87e50
{
    uint32_t value;
};

struct HashTable_141a87e50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*, void*, HashTable*, int, int);

HashSlot_141a87e50* FUN_141a87e50(HashTable_141a87e50* table, HashSlot_141a87e50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot*>(slot), key, reinterpret_cast<HashTable*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141a87e50

// @f4 0x141a87ea0
namespace f4m_141a87ea0 {
void FUN_141a99210(unsigned __int64, unsigned __int64);

void FUN_141a87ea0(unsigned __int64 apArg1, unsigned __int64 apArg2, int apArg3)
{
    if (apArg3 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg3;
        do
        {
            FUN_141a99210(cur, (apArg2 - apArg1) + cur);
            cur = cur + 0x18;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace f4m_141a87ea0

// src/f4staging/f4blk_1419e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419ea030
namespace f4m_1419ea030 {
void FUN_141a7d920();

void FUN_1419ea030(void)
{
    FUN_141a7d920();
    return;
}
}   // namespace f4m_1419ea030

// @f4 0x1419ea040
namespace f4m_1419ea040 {
void FUN_141a7d920();

void FUN_1419ea040(void)
{
    FUN_141a7d920();
    return;
}
}   // namespace f4m_1419ea040

// @f4 0x1419ea050
namespace f4m_1419ea050 {
// src: PC_PDB_2019 0x1419ea050
//
// hkEnum<enum hkMemorySnapshot::StatusBits, signed char>::hkEnum
// Stores the enum value into the single-byte storage field and returns this.

namespace hkMemorySnapshot {
    enum StatusBits : signed char {
        STATUS_NONE = 0
    };
}

struct hkEnumStorage {
    char m_storage;
};

hkEnumStorage* FUN_1419ea050(hkEnumStorage* self, hkMemorySnapshot::StatusBits e) {
    self->m_storage = static_cast<char>(e);
    return self;
}
}   // namespace f4m_1419ea050

// @f4 0x1419ea060
namespace f4m_1419ea060 {
// src: PC_PDB_2019 0x1419ea060  hkFixedArray<hkFreeList::Element*>::hkFixedArray<hkFreeList::Element*>()
struct FUN_1419ea060
{
    FUN_1419ea060();
};

FUN_1419ea060::FUN_1419ea060()
{
}
}   // namespace f4m_1419ea060

// @f4 0x1419ea070
namespace f4m_1419ea070 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkFreeList { public: struct Element; };

// src: PC_PDB_2019 0x1419ea070
template <>
hkLocalBuffer<hkFreeList::Element*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkFreeList::Element*)) + 127) & ~127;
    m_data = reinterpret_cast<hkFreeList::Element**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1419ea070

// @f4 0x1419ea0e0
namespace f4m_1419ea0e0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419ea0e0
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1419ea0e0
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_1419ea0e0>;
}   // namespace f4m_1419ea0e0

// @f4 0x1419ea1b0
namespace f4m_1419ea1b0 {
bool* FUN_1419ea1b0(bool* result, uint64_t left, uint64_t right)
{
    *result = left < right;
    return result;
}
}   // namespace f4m_1419ea1b0

// @f4 0x1419ea200
namespace f4m_1419ea200 {
// src: PC_PDB_2019 0x1419ea200
// hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>,
//           hkContainerHeapAllocator>::hkMultiMap
// Sizes the map's pair table for the requested element count and starts it empty.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
};

// The heap allocator the engine's containers take their blocks from.
struct hkContainerHeapAllocator
{
	class Allocator : public hkMemoryAllocator
	{
	public:
		virtual void* blockAlloc(int numBytes);
		virtual void blockFree(void* p, int numBytes);
	};
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

template <typename KEY>
struct hkMultiMapOperations
{
};

template <typename KEY, typename VAL, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
	struct Pair
	{
		KEY key;     // 0x0
		VAL value;   // 0x8
	};

	hkMultiMap(int numElements);

	Pair* m_elem;     // 0x0
	int m_numElems;   // 0x8
	int m_hashMod;    // 0xc
};

// The map's own clear(), out of line.
void FUN_1419ea5c0(hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>* self);

template <typename KEY, typename VAL, typename OPS, typename ALLOC>
hkMultiMap<KEY, VAL, OPS, ALLOC>::hkMultiMap(int numElements)
{
	m_numElems = 0;
	int hashMod = 4;
	if (numElements * 3 > hashMod)
	{
		do
		{
			hashMod *= 2;
		} while (hashMod < numElements * 3);
	}
	hkMemoryAllocator& allocator = DAT_14382a4d0;
	m_elem = static_cast<Pair*>(allocator.blockAlloc(hashMod * (int)sizeof(Pair)));
	m_hashMod = hashMod - 1;
	FUN_1419ea5c0(this);
}

template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>;
}   // namespace f4m_1419ea200

// @f4 0x1419ea2b0
namespace f4m_1419ea2b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t DAT_14382a4d0;
extern void FUN_1419ea5c0(uint64_t);

int64_t * FUN_1419ea2b0(int64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(DAT_14382a4d0 + 8)))((uint64_t)(&DAT_14382a4d0), (uint64_t)(0x100));
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0xf;
  *argument1 = value1;
  if (value1 != 0) {
    FUN_1419ea5c0((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1419ea2b0

// @f4 0x1419ea300
namespace f4m_1419ea300 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
struct hkMultiMapIntegralOperations {};
template <typename K, typename V, typename OPS, typename Allocator>
class hkMultiMap {
public:
    enum { s_minimumCapacity = 4 };
    struct Pair { K key; V value; };
    hkMultiMap(int nelem);
    void FUN_1419ea5f0();   // clear()
    Pair* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

// src: PC_PDB_2019 0x1419ea300
template <>
hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::hkMultiMap(int nelem) {
    int sizeNeeded = nelem * 3;
    m_numElems = 0;
    int cap = s_minimumCapacity;
    while (cap < sizeNeeded)
        cap *= 2;
    m_elem = static_cast<Pair*>(hkContainerHeapAllocator::get().blockAlloc(cap * sizeof(Pair)));
    m_hashMod = cap - 1;
    FUN_1419ea5f0();
}
}   // namespace f4m_1419ea300

// @f4 0x1419ea3b0
namespace f4m_1419ea3b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t DAT_14382a4d0;
extern void FUN_1419ea5f0(uint64_t);

int64_t * FUN_1419ea3b0(int64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(DAT_14382a4d0 + 8)))((uint64_t)(&DAT_14382a4d0), (uint64_t)(0x100));
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0xf;
  *argument1 = value1;
  if (value1 != 0) {
    FUN_1419ea5f0((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace f4m_1419ea3b0

// @f4 0x1419ea400
namespace f4m_1419ea400 {
// addr: 0x1419ea430
// src: reasoned from allocator vtable layout and array record fields

struct Allocator1419ea430 {
    virtual void dtor();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

extern Allocator1419ea430 DAT_14382a4d0;

struct Array1419ea430 {
    void* data;
    uint32_t flags;
    uint32_t count;
};

void FUN_1419ea400(Array1419ea430* a1)
{
    if ((a1->flags & 0x80000000u) != 0)
        return;
    Allocator1419ea430* alloc = &DAT_14382a4d0;
    alloc->blockFree(a1->data, (a1->count + 1) * 16);
}
}   // namespace f4m_1419ea400

// @f4 0x1419ea430
namespace f4m_1419ea430 {
// addr: 0x1419ea430
// src: reasoned from allocator vtable layout and array record fields

struct Allocator1419ea430 {
    virtual void dtor();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

extern Allocator1419ea430 DAT_14382a4d0;

struct Array1419ea430 {
    void* data;
    uint32_t flags;
    uint32_t count;
};

void FUN_1419ea430(Array1419ea430* a1)
{
    if ((a1->flags & 0x80000000u) != 0)
        return;
    Allocator1419ea430* alloc = &DAT_14382a4d0;
    alloc->blockFree(a1->data, (a1->count + 1) * 16);
}
}   // namespace f4m_1419ea430

// @f4 0x1419ea460
namespace f4m_1419ea460 {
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

void* FUN_1419ea460()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1419ea460

// @f4 0x1419ea4a0
namespace f4m_1419ea4a0 {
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

void* FUN_1419ea4a0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1419ea4a0

// @f4 0x1419ea4f0
namespace f4m_1419ea4f0 {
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

void FUN_1419ea4f0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419ea4f0

// @f4 0x1419ea540
namespace f4m_1419ea540 {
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

void FUN_1419ea540(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1419ea540

// @f4 0x1419ea5c0
namespace f4m_1419ea5c0 {
void FUN_1419ea5c0(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1419ea5c0

// @f4 0x1419ea5f0
namespace f4m_1419ea5f0 {
void FUN_1419ea5f0(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1419ea5f0

// @f4 0x1419ea620
namespace f4m_1419ea620 {
// src: PC_PDB_2019 0x1419ea620
//
// hkMultiMapIntegralOperations::equal: the hash table compares two of its
// integral keys and reports the result as a number, so one is equal and zero is
// not.

struct hkMultiMapIntegralOperations
{
	static unsigned int equal(unsigned __int64 key0, unsigned __int64 key1);
};

unsigned int hkMultiMapIntegralOperations::equal(unsigned __int64 key0, unsigned __int64 key1)
{
	return key0 == key1;
}
}   // namespace f4m_1419ea620

// @f4 0x1419ea630
namespace f4m_1419ea630 {
// Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::findKey(unsigned __int64 key) const
// src: PC_PDB_2019 0x1419ea630
struct Dummy;

struct Pair_1419ea630
{
    unsigned __int64 key;
    unsigned __int64 val;
};

struct Map_1419ea630
{
    Pair_1419ea630* m_elem;
    int m_numElems;
    int m_hashMod;

    static unsigned int hash(unsigned __int64 key, unsigned int mod) { return (unsigned int)(key >> 4) * 2654435761U & mod; }
    static bool isValid(unsigned __int64 key) { return key != (unsigned __int64)-1; }
    Dummy* FUN_1419ea630(unsigned __int64 key) const;
};

Dummy* Map_1419ea630::FUN_1419ea630(unsigned __int64 key) const
{
    for (unsigned int i = hash(key, m_hashMod); isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        if (m_elem[i].key == key)
            return (Dummy*)(unsigned __int64)i;
    }
    return (Dummy*)(__int64)(m_hashMod + 1);
}
}   // namespace f4m_1419ea630

// @f4 0x1419ea680
namespace f4m_1419ea680 {
uint64_t FUN_1419ea680(int64_t *argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;

  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  value3 = (int)argument2 * -0x61c8864f & value1;
  value2 = *(int64_t *)(*argument1 + (uint64_t)value3 * 0x10);
  while( true ) {
    if (value2 == -1) {
      return (int64_t)(int)(value1 + 1);
    }
    if (value2 == argument2) break;
    value3 = value3 + 1 & value1;
    value2 = *(int64_t *)(*argument1 + (uint64_t)value3 * 0x10);
  }
  return (uint64_t)value3;
}
}   // namespace f4m_1419ea680

// @f4 0x1419ea6d0
namespace f4m_1419ea6d0 {
// src: PC_PDB_2019 0x1419ea6d0
struct Dummy { };

struct MultiMap {
    void *entries;
    unsigned int field8;
    int mask;
};

// public: class Dummy * __ptr64 __cdecl hkMultiMap<unsigned __int64,unsigned __int64,struct hkMultiMapOperations<unsigned __int64>,struct hkContainerHeapAllocator>::findKeyWithValue(unsigned __int64,unsigned __int64)const __ptr64
// src: PC_PDB_2019 0x1419ea6d0
Dummy *findKeyWithValue(const MultiMap *self, unsigned __int64 key, unsigned __int64 value)
{
    unsigned int idx = (unsigned int)(key >> 4) * 0x9e3779b1u;
    idx &= self->mask;
    for (;;) {
        unsigned __int64 *e = (unsigned __int64 *)self->entries + (unsigned __int64)idx * 2;
        if (*e++ == (unsigned __int64)-1) {
            int n = self->mask + 1;
            return (Dummy *)(__int64)n;
        }
        if (e[-1] == key && e[0] == value)
            return (Dummy *)(unsigned __int64)idx;
        idx = (idx + 1) & self->mask;
    }
}
}   // namespace f4m_1419ea6d0

// @f4 0x1419ea720
namespace f4m_1419ea720 {
// src: PC_PDB_2019 0x1419ea720
// Havok open-addressed multi-map: a hash probe for the pair (key, value).
// Entries are 16-byte key/value pairs; an empty slot is marked by a key of ~0.

class Dummy;

struct hkContainerHeapAllocator
{
};

struct hkMultiMapIntegralOperations
{
	static unsigned int hash(unsigned __int64 key) { return (unsigned int)key * 0x9e3779b1u; }
	static bool isValid(unsigned __int64 key) { return key != (unsigned __int64)-1; }
};

template <typename KEY, typename VAL, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
	struct Pair
	{
		KEY m_key;
		VAL m_val;
	};

	Pair* m_elem;
	int m_numElems;
	int m_hashMod;

	static bool matches(const Pair& elem, const KEY& key, const VAL& val)
	{
		return elem.m_key == key && elem.m_val == val;
	}

	Dummy* findKeyWithValue(KEY key, VAL val) const;
};

typedef hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations,
	hkContainerHeapAllocator> hkMultiMapULL;

Dummy* hkMultiMapULL::findKeyWithValue(unsigned __int64 key, unsigned __int64 val) const
{
	unsigned int index = hkMultiMapIntegralOperations::hash(key);
	for (;;)
	{
		index &= m_hashMod;
		if (!hkMultiMapIntegralOperations::isValid(m_elem[index].m_key))
			break;
		if (matches(m_elem[index], key, val))
			return (Dummy*)(unsigned __int64)index;
		index++;
	}
	return (Dummy*)(__int64)(m_hashMod + 1);
}
}   // namespace f4m_1419ea720

// @f4 0x1419ea760
namespace f4m_1419ea760 {
struct MultiMapEntry
{
    uint64_t key;
    uint64_t value;
};

struct MultiMap
{
    MultiMapEntry* entries;
    uint8_t unknown008[0x4];
    uint32_t mask;
};

int FUN_1419ea760(const MultiMap* object, uint64_t firstKey, uint64_t secondKey)
{
    uint32_t mask = object->mask;
    MultiMapEntry* entries = object->entries;
    int count = 0;
    uint32_t index = ((uint32_t)(firstKey >> 4) * 0x9e3779b1u) & mask;
    while (entries[index].key != -1)
    {
        if (entries[index].key == firstKey && entries[index].value == secondKey)
            ++count;
        index = (index + 1) & mask;
    }
    return count;
}
}   // namespace f4m_1419ea760

// @f4 0x1419ea820
namespace f4m_1419ea820 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Number of entries holding both key and val.
    // src: PC_PDB_2019 0x1419ea820
    int findNumEntries(KEY key, VAL val) const
    {
        int numFound = 0;
        for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key) && m_elem[i].val == val)
            {
                numFound++;
            }
        }
        return numFound;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

struct hkMultiMapIntegralOperations
{
    static hkUint32 hash(hkUlong key, hkUint32 mod)
    {
        return hkUint32(key) * 2654435761U & mod;
    }

    static void invalidate(hkUlong& key)
    {
        key = hkUlong(-1);
    }

    static hkBool32 isValid(hkUlong key)
    {
        return key != hkUlong(-1);
    }

    static hkBool32 equal(hkUlong key0, hkUlong key1)
    {
        return key0 == key1;
    }
};

template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::findNumEntries(unsigned __int64 key, unsigned __int64 val) const;
}   // namespace f4m_1419ea820

// @f4 0x1419ea8d0
namespace f4m_1419ea8d0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1419ea8d0
    Iterator findOrInsertKey(KEY key, VAL def)
    {
        if ((m_numElems + 1) * 2 > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64 key, unsigned __int64 def);
}   // namespace f4m_1419ea8d0

// @f4 0x1419ea990
namespace f4m_1419ea990 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1419ea990
    Iterator findOrInsertKey(KEY key, VAL def)
    {
        if ((m_numElems + 1) * 2 > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

struct hkMultiMapIntegralOperations
{
    static hkUint32 hash(hkUlong key, hkUint32 mod)
    {
        return hkUint32(key) * 2654435761U & mod;
    }

    static void invalidate(hkUlong& key)
    {
        key = hkUlong(-1);
    }

    static hkBool32 isValid(hkUlong key)
    {
        return key != hkUlong(-1);
    }

    static hkBool32 equal(hkUlong key0, hkUlong key1)
    {
        return key0 == key1;
    }
};

template Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64 key, unsigned __int64 def);
}   // namespace f4m_1419ea990

// @f4 0x1419eaa50
namespace f4m_1419eaa50 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1419eaa50
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::get(unsigned __int64 key, unsigned __int64* out) const;
}   // namespace f4m_1419eaa50

// @f4 0x1419eaac0
namespace f4m_1419eaac0 {
struct hkMultiMapIntegralOperations {};
struct hkContainerHeapAllocator {};
class Dummy;

struct hkResult
{
    hkResult(int e) throw() : m_enum(e) {}
    ~hkResult() throw() {}
    int m_enum;
};

template <typename K, typename V, typename Ops, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        uint64_t key;
        uint64_t value;
    };

    Dummy* findKey(uint64_t key) const;
    hkResult get(uint64_t key, uint64_t* out) const;

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1419eaac0
template <>
hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::get(unsigned __int64 key, unsigned __int64* out) const
{
    int it = (int)(intptr_t)findKey(key);
    if (it <= m_hashMod)
    {
        *out = m_elem[it].value;
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace f4m_1419eaac0

// @f4 0x1419eaba0
namespace f4m_1419eaba0 {
// src: PC_PDB_2019 0x1419eaba0

struct hkMultiMapIntegralOperations
{
};

struct hkContainerHeapAllocator
{
};

template <class KEY, class VALUE, class OPS, class ALLOC>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VALUE value;
    };

    int FUN_1419eaba0() const;

private:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eaba0
template <class KEY, class VALUE, class OPS, class ALLOC>
int hkMultiMap<KEY, VALUE, OPS, ALLOC>::FUN_1419eaba0() const
{
    return (m_hashMod + 1) * (int)sizeof(Pair);
}

template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>;
}   // namespace f4m_1419eaba0

// @f4 0x1419eabb0
namespace f4m_1419eabb0 {
// src: PC_PDB_2019 0x1419eabb0
//
// hkMultiMap::getMemSize: the hash table keeps m_hashMod + 1 buckets of key and
// value pairs, and reports how much memory that takes.

struct hkMultiMapIntegralOperations
{
};

struct hkContainerHeapAllocator
{
};

template <class Key, class Value, class Operations, class Allocator>
class hkMultiMap
{
public:
	struct Pair
	{
		Key key;      // +0
		Value value;  // +8
	};

	int getMemSize() const;

	Pair* m_elem;     // +0
	int m_numElems;   // +8
	int m_hashMod;    // +0xc
};

template <class Key, class Value, class Operations, class Allocator>
int hkMultiMap<Key, Value, Operations, Allocator>::getMemSize() const
{
	return (m_hashMod + 1) * (int)sizeof(Pair);
}

// The unit instantiates the table for its integral key and value type.
template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>;
}   // namespace f4m_1419eabb0

// @f4 0x1419eabc0
namespace f4m_1419eabc0 {
// src: PC_PDB_2019 0x1419eabc0  void* hkMultiMap<unsigned __int64,unsigned __int64,hkMultiMapIntegralOperations,hkContainerHeapAllocator>::getMemStart() const
struct FUN_1419eabc0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1419eabc0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419eabc0

// @f4 0x1419eabd0
namespace f4m_1419eabd0 {
// src: PC_PDB_2019 0x1419eabd0  void* hkMultiMap<unsigned __int64,unsigned __int64,hkMultiMapIntegralOperations,hkContainerHeapAllocator>::getMemStart() const
struct FUN_1419eabd0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1419eabd0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419eabd0

// @f4 0x1419eabe0
namespace f4m_1419eabe0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1419eabe0(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_1419eabe0

// @f4 0x1419eada0
namespace f4m_1419eada0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int FUN_1419ea630(void*, void*, void*);

void* FUN_1419eada0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1419ea630(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1419eada0

// @f4 0x1419eadd0
namespace f4m_1419eadd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int FUN_1419ea680(void*, void*, void*);

void* FUN_1419eadd0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1419ea680(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1419eadd0

// @f4 0x1419eae20
namespace f4m_1419eae20 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x1419eae20
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::insert(unsigned __int64 key, unsigned __int64 val);
}   // namespace f4m_1419eae20

// @f4 0x1419eaec0
namespace f4m_1419eaec0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x1419eaec0
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

struct hkMultiMapIntegralOperations
{
    static hkUint32 hash(hkUlong key, hkUint32 mod)
    {
        return hkUint32(key) * 2654435761U & mod;
    }

    static void invalidate(hkUlong& key)
    {
        key = hkUlong(-1);
    }

    static hkBool32 isValid(hkUlong key)
    {
        return key != hkUlong(-1);
    }

    static hkBool32 equal(hkUlong key0, hkUlong key1)
    {
        return key0 == key1;
    }
};

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::insert(unsigned __int64 key, unsigned __int64 val);
}   // namespace f4m_1419eaec0

// @f4 0x1419eaf80
namespace f4m_1419eaf80 {
template <typename KEY>
struct hkMultiMapOperations
{
    static unsigned hash(KEY key, unsigned mod) { return ((unsigned)((hkUint64)key >> 4) * 0x9e3779b1u) & mod; }
    static hkBool32 isValid(KEY key) { return key != KEY(-1); }
    static hkBool32 equal(KEY a, KEY b) { return a == b; }
};

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Entry
    {
        KEY key;
        VAL val;
    };

    hkBool isOk() const;

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eaf80
template <>
hkBool hkMultiMap<hkUint64, hkUint64, hkMultiMapOperations<hkUint64>, hkContainerHeapAllocator>::isOk() const
{
    typedef hkMultiMapOperations<hkUint64> OPS;
    for (int i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
            {
                j = (j + 1) & m_hashMod;
            }
        }
    }
    return true;
}
}   // namespace f4m_1419eaf80

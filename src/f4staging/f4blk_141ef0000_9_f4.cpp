// src/f4staging/f4blk_141ef0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ef90c0
namespace f4m_141ef90c0 {
// src: PC_PDB_2019 0x141ef90c0
extern "C" void* DAT_14382a4c8[];
extern "C" void* DAT_14382a4d0[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename K, typename V>
class hkCachedHashMap {
public:
    unsigned long long m_fields[3];
    hkCachedHashMap(K ops);
    void insert(unsigned long long key, unsigned long long val);
};

struct hkStringBuf;

class hkResourceHandle {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual const char* getName(hkStringBuf& buf) const = 0;
};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkStringBuf {
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_storage[128];

    hkStringBuf() {
        m_capacityAndFlags = (int)0x80000080;
        m_string = m_storage;
        m_length = 1;
        m_storage[0] = 0;
    }
    __forceinline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)DAT_14382a4c8)->bufFree(
                m_string, m_capacityAndFlags & 0x3fffffff);
        }
    }
};

class hkResourceContainer {
public:
    void findAllResourceRecursively(hkArray<hkResourceHandle*, hkContainerHeapAllocator>& out);
};

class hkContainerResourceMap {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

    hkContainerResourceMap(hkResourceContainer* container);
    virtual ~hkContainerResourceMap() {}
};

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer* container)
    : m_map(hkStringMapOperations()) {
    hkArray<hkResourceHandle*> handles;
    container->findAllResourceRecursively(handles);
    for (int i = 0; i < handles.m_size; ++i) {
        hkResourceHandle* h = handles.m_data[i];
        hkStringBuf buf;
        const char* name = h->getName(buf);
        m_map.insert((unsigned long long)name, (unsigned long long)h);
    }
}
}   // namespace f4m_141ef90c0

// @f4 0x141ef9410
namespace f4m_141ef9410 {
// src: PC_PDB_2019 0x0x141ef9410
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x141ef9410
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_141ef9410
{
	hkStringPtr m_a;
	hkStringPtr m_b;

	~Elem_141ef9410() {}
};

template void hkArrayUtil::destruct<Elem_141ef9410>(Elem_141ef9410* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141ef9410

// @f4 0x141ef99b0
namespace f4m_141ef99b0 {
// src: PC_PDB_2019 0x141ef99b0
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

namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
	};
}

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

// src: PC_PDB_2019 0x141ef99b0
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

// src: PC_PDB_2019 0x141ef99b0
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

template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141ef99b0

// src/f4staging/f4blk_141540000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14154b3d0
namespace f4m_14154b3d0 {
// Node in the tree's packed six-byte storage. // src: PDB 1.10.155
struct hkcdStaticTreeNode
{
    unsigned char unused[3];
    signed char m_hiData;
    unsigned short m_loData;
};

// Array of leaf indices gathered by the collector. // src: PDB 1.10.155
struct hkIntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Collects leaf indices while walking the tree. // src: PDB 1.10.155
struct LeafIndexCollector
{
    hkIntArray* m_indicesArray;
};

// Static collision tree with dynamically stored nodes. // src: PDB 1.10.155
struct hkcdStaticTree
{
    hkcdStaticTreeNode* m_nodeData;
};

extern "C" unsigned char DAT_14382a4d0[];
extern "C" void FUN_1414d7200(void* allocator, void** data, int itemSize);

// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeavesWithCollector
// // src: PDB 1.10.155
void collectLeavesWithCollector(hkcdStaticTree* tree, int node, LeafIndexCollector* collector)
{
    int currentNode = node;
    int lastNode = node;
    int cursor = node;
    do
    {
        uintptr_t nodeAddr = (uintptr_t)(cursor * 6) + (uintptr_t)tree->m_nodeData;
        signed char hiData = *(signed char*)(nodeAddr + 3);
        if (hiData < 0)
        {
            int childIndex = currentNode + 2 * (*(unsigned short*)(nodeAddr + 4) | (((unsigned char)hiData & 0x7F) << 16));
            if (lastNode > childIndex)
                childIndex = lastNode;
            lastNode = childIndex;
        }
        else
        {
            hkIntArray* indices = collector->m_indicesArray;
            if (indices->m_size == (indices->m_capacityAndFlags & 0x3FFFFFFF))
                FUN_1414d7200(DAT_14382a4d0, (void**)&indices->m_data, 4);
            indices->m_data[indices->m_size++] = currentNode;
        }
        ++currentNode;
        ++cursor;
    } while (currentNode <= lastNode);
}
}   // namespace f4m_14154b3d0

// @f4 0x14154b660
namespace f4m_14154b660 {
// The query record passed to FUN_14154b480.
struct Query_14154b660
{
    __m128  a;      // 0x00
    __m128  b;      // 0x10
    int32_t flags;  // 0x20
    uint8_t unk24[0xc];
    void*   owner;  // 0x30
};

struct Object_14154b660;
bool FUN_14154b480(Object_14154b660* object, Query_14154b660* query, void* result);

struct Object_14154b660
{
    bool FUN_14154b660(void* result);

    void*    owner;   // 0x00
    uint32_t enabled; // 0x08
    uint8_t  unk0C[4];
    __m128   a;       // 0x10
    __m128   b;       // 0x20
};

bool Object_14154b660::FUN_14154b660(void* result)
{
    if (enabled)
    {
        Query_14154b660 query;
        query.a = a;
        query.b = b;
        query.flags = 0;
        query.owner = owner;
        return FUN_14154b480(this, &query, result);
    }
    return false;
}
}   // namespace f4m_14154b660

// @f4 0x14154be10
namespace f4m_14154be10 {
// src: PC_PDB_2019 0x14154be10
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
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

// src: PC_PDB_2019 0x14154be10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class Arr_14154be10
{
public:
	__int64* m_data;
	int m_size;
	int m_capacityAndFlags;

	~Arr_14154be10()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(__int64));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem_14154be10
{
	Arr_14154be10 m_items;
	char m_pad[0x30];
};

template void hkArrayUtil::destruct<Elem_14154be10>(Elem_14154be10* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14154be10

// @f4 0x14154be90
namespace f4m_14154be90 {
// One element of the array being released.  src: reasoned name
// (an array block: data, size, capacity packed with flags; the element stride
// is 32 bytes)
struct ArrayEntry {
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    int32_t capacityAndFlags;   // 0x0c (bit 31: do not deallocate)
    uint8_t unknown010[0x10];   // 0x10
};

// The engine's global memory allocator.  src: reasoned name
// (the object at DAT_14382a4d0; its vtable entry +0x20 releases a block)
struct MemoryAllocator {
    virtual void v0();                              // 0x00
    virtual void v1();                              // 0x08
    virtual void v2();                              // 0x10
    virtual void v3();                              // 0x18
    virtual void bufFree(void* block, int bytes);   // 0x20
};

extern "C" MemoryAllocator DAT_14382a4d0;

// Releases every element's block and marks the element as not owning memory.
// src: reasoned name (array block release helper)
void FUN_14154be90(ArrayEntry* entries, int count)
{
    MemoryAllocator* allocator = &DAT_14382a4d0;

    for (int i = count - 1; i >= 0; --i)
    {
        ArrayEntry& entry = entries[i];
        entry.size = 0;
        if (entry.capacityAndFlags >= 0)
            allocator->bufFree(entry.data,
                               static_cast<int>((entry.capacityAndFlags & 0x3fffffffu) * 8));
        entry.data = 0;
        entry.capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
}
}   // namespace f4m_14154be90

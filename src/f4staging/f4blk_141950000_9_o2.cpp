// src/f4staging/f4blk_141950000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141959c60
namespace f4m_141959c60 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkTrait { template <int N> struct TraitBool {}; }
struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x141959c60
template <>
void hkArrayUtil::destruct<EdgeArray>(EdgeArray* t, int n, hkTrait::TraitBool<0>) {
    for (int64_t i = n - 1; i >= 0; --i)
        t[i].~EdgeArray();
}
}   // namespace f4m_141959c60

// @f4 0x141959ce0
namespace f4m_141959ce0 {
class Object_141959ce0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item_141959ce0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList_141959ce0 {
    Item_141959ce0* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

static inline Object_141959ce0* GlobalAllocator_141959ce0()
{
    return reinterpret_cast<Object_141959ce0*>(DAT_14382a4d0);
}

void FUN_141959ce0(ItemList_141959ce0* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_141959ce0& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141959ce0()->unk20(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_141959ce0

// @f4 0x141959d60
namespace f4m_141959d60 {
class Object_141959d60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_141959d60 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

void FUN_141959d60(ItemList_141959d60* lists, uint32_t count)
{
    Object_141959d60* allocator = reinterpret_cast<Object_141959d60*>(DAT_14382a4d0);
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_141959d60& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_141959d60

// @f4 0x141959de0
namespace f4m_141959de0 {
// src: PC_PDB_2019 0x141959de0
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

struct VertexPointer
{
	char m_pad[16];
};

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

// src: PC_PDB_2019 0x141959de0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<VertexPointer, hkContainerHeapAllocator> >(
	hkArray<VertexPointer, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141959de0

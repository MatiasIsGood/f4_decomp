// src/f4staging/f4blk_141680000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14168f090
namespace f4m_14168f090 {
// rewrite: shlmul (insights R1800)

// src: PC_PDB_2019 0x14168f090 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14382a4d0[];
void FUN_14167be80(uint8_t*, uint8_t*);
void FUN_141696de0(uint8_t*, uint8_t*);

void FUN_14168f090(uint8_t* self)
{
    uint64_t l38[6];
    uint32_t t0;
    uint32_t t1;
    if ((*(uint32_t*)(self + 0x20) != 0)) {
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint64_t*)((uint8_t*)l38) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x10) = 0;
        *(uint64_t*)((uint8_t*)l38 + 0x1c) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l38 + 0x18) = 0;
        *(uint32_t*)((uint8_t*)l38 + 0xc) = 0x80000000u;
        FUN_14167be80(self, ((uint8_t*)l38));
        FUN_141696de0(((uint8_t*)l38), self);
        t0 = *(uint32_t*)((uint8_t*)l38 + 0x10);
        *(uint32_t*)((uint8_t*)l38 + 0x10) = ((uint32_t*)(self + 0x10))[0];
        t1 = *(uint32_t*)((uint8_t*)l38 + 0xc);
        *(uint32_t*)(self + 0x10) = t0;
        *(uint32_t*)((uint8_t*)l38 + 0x8) = 0;
        *(uint32_t*)(self + 0x20) = 1;
        if (((int32_t)t1 >= 0)) {
            ((void (*)(uint8_t*, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)DAT_14382a4d0 + 0x20))(DAT_14382a4d0, *(uint64_t*)((uint8_t*)l38), (((t1 & 0x3fffffff) + ((t1 & 0x3fffffff) * 2)) * 16));
        }
    }
}
}   // namespace f4m_14168f090

// @f4 0x14168f160
namespace f4m_14168f160 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x14168f160
template <>
hkArrayBase<unsigned int>& hkArrayBase<unsigned int>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned int>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned int>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned int>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_14168f160

// @f4 0x14168f2b0
namespace f4m_14168f2b0 {
extern void FUN_141696de0(void);

void FUN_14168f2b0(int64_t argument1,int64_t argument2)
{
  uint32_t value1;

  FUN_141696de0();
  value1 = *(uint32_t *)(argument1 + 0x10);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  *(uint32_t *)(argument2 + 0x10) = value1;
  return;
}
}   // namespace f4m_14168f2b0

// @f4 0x14168f2e0
namespace f4m_14168f2e0 {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree { 
struct CodecRawUint
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
} 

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
    // src: PC_PDB_2019 0x14168f2e0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdDynamicTree::CodecRawUint* hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace f4m_14168f2e0

// @f4 0x14168f9a0
namespace f4m_14168f9a0 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
        explicit MetricData(const hkAabb &box) {
            m_center.setAdd(box.m_min, box.m_max);
            m_extent.setSub(box.m_max, box.m_min);
        }
    };
    template <class Codec>
    int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                     const Codec *__restrict b) const {
        hkVector4f cx, cy, ex, ey;
        const hkAabb ax = a->m_aabb, ay = b->m_aabb;
        ax.getCenter2(cx);
        ax.getExtents(ex);
        ay.getCenter2(cy);
        ay.getExtents(ey);
        cx.sub(leaf.m_center);
        ex.add(leaf.m_extent);
        cy.sub(leaf.m_center);
        ey.add(leaf.m_extent);
        return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()) >
               (cy.lengthSquared<3>() * ey.horizontalAdd<3>());
    }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    NodeId m_firstFree;
    hkResult reserveNodes(int count);
    NodeId allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        NodeId result = m_firstFree;
        m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
        return result;
    }
    Codec &node(NodeId id) { return m_nodes.begin()[id]; }
    NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    NodeId m_root;

  protected:
    void internalInsert(NodeId, NodeId);
};
// src: PC_PDB_2019 0x14168f9a0
template <> void Tree<DynamicStorage32>::internalInsert(NodeId leafIndex, NodeId insertionPoint) {
    hkAabb bounds;
    bounds.m_min = node(leafIndex).m_aabb.m_min;
    bounds.m_max = node(leafIndex).m_aabb.m_max;
    NodeId root = insertionPoint;
    if (root) {
        NodeId branch = allocateNode();
        Node *sibling = &node(root);
        Node *parent = &node(branch);
        NodeId left;
        while ((left = sibling->m_children[0]) != 0) {
            Node *children[2] = {&node(left), &node(sibling->m_children[1])};
            sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
            AnisotropicMetric::MetricData metric(bounds);
            sibling = children[metricSelect(metric, children[0], children[1]) != 0];
        }
        NodeId parentId = id(parent);
        if (sibling->m_parent) {
            NodeId old = sibling->m_parent;
            node(old).m_children[node(old).m_children[1] == id(sibling)] = parentId;
        } else {
            m_root = parentId;
        }
        parent->m_parent = sibling->m_parent;
        parent->m_children[0] = id(sibling);
        parent->m_children[1] = leafIndex;
        sibling->m_parent = parentId;
        node(leafIndex).m_parent = parentId;
        const hkAabb siblingBounds = sibling->m_aabb;
        parent->m_aabb.setUnion(siblingBounds, bounds);
    } else {
        m_root = leafIndex;
        node(leafIndex).m_parent = 0;
    }
}
}
}   // namespace f4m_14168f9a0

// @f4 0x14168fc50
namespace f4m_14168fc50 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		__forceinline hkBool32 isInternal() const { return m_children[0]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<unsigned int>
	{
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.dot<3>(cx) * ex.horizontalAdd<3>()).isGreater(cy.dot<3>(cy) * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(unsigned int i) { return m_nodes.begin()[i]; }
		__forceinline unsigned int getIndex(const Node* n) const { return (unsigned int)(n - m_nodes.begin()); }
		__forceinline unsigned int allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const unsigned int newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const unsigned int*>(&m_nodes[newNode]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		unsigned int m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		__forceinline void replaceChild(unsigned int parent, unsigned int child, unsigned int newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).m_children[1] == child, newChild);
		}
	protected:
		void internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb);

	public:
		unsigned int m_numLeaves;
		unsigned int m_path;
		unsigned int m_root;
	};

	// src: PC_PDB_2019 0x14168fc50
	template <>
	void Tree<DynamicStorage32>::internalInsert(unsigned int leafIndex, unsigned int insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &getNode(allocateNode());
			Node* sibling = &getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					sibling = children[metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const unsigned int newParentIndex = getIndex(newParent);
			if (sibling->m_parent)
			{
				replaceChild(sibling->m_parent, getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->m_parent);
			newParent->setChild(0, getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace f4m_14168fc50

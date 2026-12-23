// src/f4staging/f4blk_141f30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f38400
namespace f4m_141f38400 {
// hkcdTreeQueriesStacks::Dynamic<64, unsigned int>  // src: PDB 1.10.155
// A scratch array that keeps its first buffer on the thread's lifo stack.
template <int SIZE, typename T>
class TreeQueryStack : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline TreeQueryStack() : m_initialCapacity(SIZE)
	{
		T* memory = static_cast<T*>(hkAllocateStack<T>(SIZE));
		m_data = memory;
		m_localMemory = memory;
		m_capacityAndFlags = SIZE | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	__forceinline ~TreeQueryStack()
	{
		if (m_localMemory == begin())
		{
			clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// WrappedAabbHitsQuery: appends the key of every leaf that overlaps the box.  // src: PDB 1.10.155
class WrappedAabbHitsQuery
{
public:
	WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator>& hits, hkResult& resultOut)
		: m_hits(&hits), m_resultOut(&resultOut)
	{
	}

	hkArray<unsigned int, hkContainerTempAllocator>* m_hits;
	hkResult* m_resultOut;
};

// AabbOverlapsNoEarlyExitWrapper: the box and the callback the query walks with.  // src: PDB 1.10.155
class AabbOverlapsNoEarlyExitWrapper
{
public:
	AabbOverlapsNoEarlyExitWrapper(WrappedAabbHitsQuery& queryContext, const hkAabb& aabb)
		: m_query(&queryContext), m_aabb(aabb)
	{
	}

	WrappedAabbHitsQuery* m_query;
	hkAabb m_aabb;
};

namespace hkcdDynamicTree
{
	class DefaultTree48Storage;
}

extern "C" void FUN_141f39930(const void* treePtr, TreeQueryStack<64, unsigned int>& stackInstance,
                              AabbOverlapsNoEarlyExitWrapper& query);

// hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>  // src: PC_PDB_2019 0x141f38400
// Collects the keys of all leaves of the dynamic tree that overlap the box.
template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb,
                                   hkArray<unsigned int, hkContainerTempAllocator>& hits)
{
	hkResult result = HK_SUCCESS;
	WrappedAabbHitsQuery wahq(hits, result);
	AabbOverlapsNoEarlyExitWrapper query(wahq, aabb);
	TreeQueryStack<64, unsigned int> stackInstance;
	FUN_141f39930(treePtr, stackInstance, query);
	return result;
}

template hkResult hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(
	const void* treePtr, const hkAabb& aabb, hkArray<unsigned int, hkContainerTempAllocator>& hits);
}   // namespace f4m_141f38400

// @f4 0x141f38e80
namespace f4m_141f38e80 {
namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Storage>
struct WrappedRaycastQuery;

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

struct hkcdTreeQueriesStacks
{
    template <int Capacity, class T>
    struct Dynamic : hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(Capacity) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, class> class Stacks, int Capacity, int Options>
class hkcdTreeQueries
{
public:
    template <class Query>
    struct RayCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
        hkUint32 m_hitNode;

        __forceinline RayCastWrapper(Query& query, const hkcdRay& ray) : m_query(query), m_ray(ray), m_hitNode(-1) {}
    };

    template <class Tree, class Stack, class Query>
    static void unary(const Tree& tree, Stack& stack, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdDynamicTree::DefaultTree48Storage TreeStorage;
typedef WrappedRaycastQuery<TreeStorage> RaycastQuery;

// src: PC_PDB_2019 0x141f38e80
template <>
template <>
hkSimdFloat32 TreeQueries::rayCast(const TreeStorage& tree, const hkcdRay& ray, RaycastQuery& query)
{
    RayCastWrapper<RaycastQuery> wrapper(query, ray);
    {
        hkcdTreeQueriesStacks::Dynamic<64, hkUint32> stack;
        unary(tree, stack, wrapper);
    }
    return wrapper.m_ray.m_direction.getComponent<3>();
}
}   // namespace f4m_141f38e80

// src/f4staging/f4blk_141f30000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f390e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f390e0 {
// src: PC_PDB_2019 0x141f390e0
// hkcdTreeQueries<Dynamic,64,0>::sphereCast<DefaultTree48Storage, WrappedRaycastQuery<DefaultTree48Storage>>: wrap the
// query in a SphereCastWrapper (masterQuery), run the stack-based unary walk with a 64-entry local stack and return
// the hit fraction left in the ray direction's w.
// Havok 2014.1 unit (hkcdDynamicAabbTree.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in for hkLocalArray: an hkArray whose initial storage comes from the LIFO stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkcdDynamicTree
{
public:
    struct DynamicStorage32
    {
        typedef hkUint32 Index;
        hkUint8 m_pad0[0x28];
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    };
};

namespace hkcdAabbTreeQueries
{
    class RaycastCollector;
}

template <typename TREE>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    hkUint32 m_hasHit;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic : public hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        __forceinline BaseWrapper(QUERY* query) : m_query(query) {}

        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        __forceinline SphereCastWrapper(QUERY* query, const hkcdRay& ray, hkSimdRealParameter radius)
            : BaseWrapper<QUERY>(query), m_ray(ray), m_selectResult(-1)
        {
            m_radius.setAll(radius);
        }

        __forceinline const hkSimdReal getFraction() const { return m_ray.getFraction(); }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static __forceinline void unary(const TREE& tree, QUERY& query)
    {
        STACK<STACK_SIZE, typename TREE::Index> stack;
        unary(tree, stack, query);
    }

    template <typename TREE, typename QUERY>
    static hkSimdReal sphereCast(const TREE& tree, const hkcdRay& ray, hkSimdRealParameter radius, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
hkSimdReal hkcdDynamicQueries64::sphereCast<hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage& tree, const hkcdRay& ray, hkSimdRealParameter radius,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>& query)
{
    SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > masterQuery(&query, ray, radius);
    unary(tree, masterQuery);
    return masterQuery.getFraction();
}
}   // namespace f4m_141f390e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

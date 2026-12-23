// src/f4staging/f4blk_141520000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x14152a240
namespace f4m_14152a240 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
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
			hkAabb ay; ay.m_max.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the second centre sum)
			y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};


	// Modelled body of the real same-unit DynamicStorage::reserveNodes (0x1415419a0): it gives c2 the callee summary
	// (result written through its pointer, never kept). It is not the compared function.
	template <int N, typename METRIC, typename CODEC>
	hkResult DynamicStorage<N, METRIC, CODEC>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			const int firstNode = hkMath::max2(m_nodes.getSize(), 1);
			if (m_nodes.reserve(m_nodes.getSize() + numNodes + 1) != HK_SUCCESS)
			{
				return HK_FAILURE;
			}
			const int oldSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
			hkString::memSet(m_nodes.begin() + oldSize, 0, (m_nodes.getSize() - oldSize) * int(sizeof(Node)));
			const int lastNode = m_nodes.getSize() - 1;
			for (int i = firstNode; i <= lastNode; ++i)
			{
				*reinterpret_cast<Index*>(&m_nodes[i]) = (i < lastNode) ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = Index(firstNode);
		}
		return HK_SUCCESS;
	}

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	public:
		template <typename T> Index insert(const hkAabb& aabb, T data);
	protected:
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint)
		{
			hkAabb leafAabb; leafAabb.m_min.setZero(); // Q14: dead early store, kept for the bytes (sets the operand order of the leaf centre sum)
			this->getNode(leafIndex).getAabb(leafAabb);
			internalInsert(leafIndex, insertionPoint, leafAabb);
		}
		__forceinline void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
		{
			if (insertionPoint)
			{
				Node* newParent = &this->getNode(this->allocateNode());
				Node* sibling = &this->getNode(insertionPoint);
				if (sibling->isInternal())
				{
					AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
					do
					{
						Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
						sibling->include(leafAabb);
						sibling = children[this->metricSelect(metric, children[0], children[1])];
					} while (sibling->isInternal());
				}
				const Index newParentIndex = this->getIndex(newParent);
				if (sibling->getParent())
				{
					replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
				}
				else
				{
					m_root = newParentIndex;
				}
				newParent->setParent(sibling->getParent());
				newParent->setChild(0, this->getIndex(sibling));
				newParent->setChild(1, leafIndex);
				sibling->setParent(newParentIndex);
				this->getNode(leafIndex).setParent(newParentIndex);
				hkAabb aabb; sibling->getAabb(aabb);
				newParent->merge(aabb, leafAabb);
			}
			else
			{
				m_root = leafIndex;
				this->getNode(leafIndex).setParent(0);
			}
		}

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14152a240
	template <>
	template <>
	Tree<DynamicStorage16>::Index Tree<DynamicStorage16>::insert<hkUint16>(const hkAabb& aabb, hkUint16 data)
	{
		const Index leaf = this->allocateNode();
		Node& node = this->getNode(leaf);
		node.setChild(0, 0);
		node.setChild(1, data);
		node.setAabb(aabb);
		internalInsert(leaf, m_root);
		m_numLeaves++;
		return leaf;
	}
}
}   // namespace f4m_14152a240

// @f4 0x14152a630
namespace f4m_14152a630 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdRealf, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }
    __forceinline void setXYZ_0(const hkVector4& xyz) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(xyz.m_quad), 4), 4)); }

    __forceinline hkSimdReal horizontalAdd3() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd3();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct hkAabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree, Havok/Physics/Internal/Collide/Shape/Composite/Compound/Dynamic/hknpDynamicCompoundShape.cpp)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::Codec32: the w lanes of the box hold node links)
    struct Codec32
    {
        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_min = m_aabb.m_min;
            aabb.m_max.setXYZ_0(m_aabb.m_max);
        }

        hkAabb m_aabb;    // 00
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14152a630
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    hkAabb xAabb; x->getAabb(xAabb);
    hkAabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::Codec32>(const MetricData& metricData, const hkcdDynamicTree::Codec32* __restrict x, const hkcdDynamicTree::Codec32* __restrict y) const;
}   // namespace f4m_14152a630

// @f4 0x14152a760
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14152a760 {
// twin propagate: copied from matched 0x141527a60 (byte-identical normalised body), references renamed positionally
// src: PC_PDB_2019 0x141527a60
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x48];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int FUN_14152a760(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14152a760
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14152a960
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14152a960 {
// src: PC_PDB_2019 0x14152a960
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpDynamicCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpDynamicCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpDynamicCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
    }

class hkcdDynamicTree
{
public:
    class Codec32;
    struct DynamicStorage16
    {
    public:
        typedef Codec32 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const typename STORAGE::Node* m_node;
            hkUint16 m_index;
        };
    };
};

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            return hkcdRayCastProcessChildrenStandIn(*this, children);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpDynamicCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14152a960
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

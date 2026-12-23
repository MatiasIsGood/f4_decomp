// src/f4staging/f4blk_141600000_6_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141606610
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141606610 {
// src: PC_PDB_2019 0x141606610
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" { extern const signed char DAT_142dcb8d0[64][4]; }

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
	enum
	{
		UNARY_STACK_SIZE = 256
	};

	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		template <int I>
		__forceinline hkUint32 getChildData() const { return m_data[I]; }

		__forceinline hkUint32 getChildData(int i) const { return m_data[i]; }
	};

	struct TransposedAabb : hkcdFourAabb
	{
		__forceinline TransposedAabb() {}
		__forceinline TransposedAabb(const hkAabb& aabb)
		{
			splat(aabb);
		}

		__forceinline void splat(const hkAabb& aabb)
		{
			m_lx.setBroadcast<0>(aabb.m_min);
			m_ly.setBroadcast<1>(aabb.m_min);
			m_lz.setBroadcast<2>(aabb.m_min);
			m_hx.setBroadcast<0>(aabb.m_max);
			m_hy.setBroadcast<1>(aabb.m_max);
			m_hz.setBroadcast<2>(aabb.m_max);
		}
	};

	hkArray<Node, hkContainerHeapAllocator> m_nodes;

	template <typename QUERY>
	void closestFromAabb(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, QUERY& query, unsigned int root) const;
};

namespace hkcdSimdTreeUtils
{
	__forceinline int sortVector(const hkVector4f& v)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(v);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(v);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(v);
		const int m0 = v.less(yzwx).getMask() & 7;
		const int m1 = v.less(zwxy).getMask() & 3;
		const int m2 = v.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	template <int A, int B>
	__forceinline unsigned int sortPushTwo(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		if (values(A) < values(B))
		{
			*stack++ = node->getChildData<B>();
			return node->getChildData<A>();
		}
		else
		{
			*stack++ = node->getChildData<A>();
			return node->getChildData<B>();
		}
	}

	template <int MASK>
	__forceinline unsigned int sortPushT(const hkVector4f& values, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(values, stack, node);
		case 5: return sortPushTwo<0, 2>(values, stack, node);
		case 9: return sortPushTwo<0, 3>(values, stack, node);
		case 6: return sortPushTwo<1, 2>(values, stack, node);
		case 10: return sortPushTwo<1, 3>(values, stack, node);
		case 12: return sortPushTwo<2, 3>(values, stack, node);
		default:
			{
				const int order = sortVector(values);
				const signed char* indices = DAT_142dcb8d0[order];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(indices[3]); }
				if (count > 2) { *stack++ = node->getChildData(indices[2]); }
				if (count > 1) { *stack++ = node->getChildData(indices[1]); }
				return node->getChildData(indices[0]);
			}
		}
	}

	__forceinline unsigned int sortPush(const hkVector4f& values, int mask, unsigned int*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPushT<1>(values, stack, node);
		case 2: return sortPushT<2>(values, stack, node);
		case 3: return sortPushT<3>(values, stack, node);
		case 4: return sortPushT<4>(values, stack, node);
		case 5: return sortPushT<5>(values, stack, node);
		case 6: return sortPushT<6>(values, stack, node);
		case 7: return sortPushT<7>(values, stack, node);
		case 8: return sortPushT<8>(values, stack, node);
		case 9: return sortPushT<9>(values, stack, node);
		case 10: return sortPushT<10>(values, stack, node);
		case 11: return sortPushT<11>(values, stack, node);
		case 12: return sortPushT<12>(values, stack, node);
		case 13: return sortPushT<13>(values, stack, node);
		case 14: return sortPushT<14>(values, stack, node);
		default: return sortPushT<15>(values, stack, node);
		}
	}
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		unsigned int processLeaf(int leafKey, hkSimdFloat32& maxDistanceSquared);
	};
}

template <>
void hkcdSimdTree::closestFromAabb<hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>(
	const hkAabb& aabb,
	const hkSimdFloat32& maxDistanceSquared,
	hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled& query,
	unsigned int root) const
{
	TransposedAabb aabbT(aabb);
	hkVector4f maxDist2;
	maxDist2.setAll(maxDistanceSquared);
	hkUint32 stack[UNARY_STACK_SIZE];
	stack[UNARY_STACK_SIZE - 1] = 0xcf213844u;
	hkUint32* top = stack;
	*top++ = root << 1;
	const hkVector4f zero = hkVector4f::getZero();
	do
	{
		hkUint32 cur = *--top;
		for (;;)
		{
			if (false == (cur & 1))
			{
				const Node& node = m_nodes[cur >> 1];
				hkVector4f dx; dx.setSub(aabbT.m_lx, node.m_hx); dx.setMax(zero, dx);
				hkVector4f dx1; dx1.setSub(aabbT.m_hx, node.m_lx); dx.setMin(dx, dx1);
				dx.mul(dx);

				hkVector4f dy; dy.setSub(aabbT.m_ly, node.m_hy); dy.setMax(zero, dy);
				hkVector4f dy1; dy1.setSub(aabbT.m_hy, node.m_ly); dy.setMin(dy, dy1);
				dy.mul(dy);

				hkVector4f dz; dz.setSub(aabbT.m_lz, node.m_hz); dz.setMax(zero, dz);
				hkVector4f dz1; dz1.setSub(aabbT.m_hz, node.m_lz); dz.setMin(dz, dz1);
				dz.mul(dz);

				hkVector4f dist2; dist2.setAdd(dy, dx); dist2.add(dz);
				hkVector4fComparison valid = node.m_lx.lessEqual(node.m_hx);
				hkVector4fComparison hit; hit.setAnd(valid, dist2.lessEqual(maxDist2));
				const int mask = hit.getMask();
				if (mask)
				{
					cur = hkcdSimdTreeUtils::sortPush(dist2, mask, top, &node);
					continue;
				}
				break;
			}
			else
			{
				hkSimdFloat32 d = maxDist2.getComponent<0>();
				query.processLeaf((int)(cur >> 1), d);
				maxDist2.setAll(d);
				break;
			}
		}
	}
	while (top != stack);

	if (stack[UNARY_STACK_SIZE - 1] != 0xcf213844u)
	{
		do
		{
			char assertBuf[0x200];
			hkErrStream ostr(assertBuf, 0x200);
			ostr << "Stack overflow";
			if (hkError::messageError((int)0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x5a9))
			{
				__debugbreak();
			}
		} while (0);
	}
}
}   // namespace f4m_141606610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

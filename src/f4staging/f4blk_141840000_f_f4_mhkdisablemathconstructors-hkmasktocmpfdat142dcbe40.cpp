// src/f4staging/f4blk_141840000_f_f4_mhkdisablemathconstructors-hkmasktocmpfdat142dcbe40.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dcbe40
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <tmmintrin.h>
#include <nmmintrin.h>
extern "C" { extern __declspec(align(16)) const int DAT_142dcbe40[64]; }

// @f4 0x14184f5a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14184f5a0 {
// src: // src: PC_PDB_2019 0x14184f5a0
#define HK_DISABLE_MATH_CONSTRUCTORS

#define HK_MASKTOCMP_F DAT_142dcbe40

struct hkSystemInfoStub { unsigned char _pad[0x14]; unsigned int m_flags; };
extern "C" {
	extern __declspec(align(16)) const __m128i DAT_142dcb7d0[16];
	extern const int DAT_142dcb9d0[16];
	extern hkSystemInfoStub* DAT_145b07260;
}

struct hkVectorSort {
	template <hkMathSortDir ORDER>
	static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) {
		return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a);
	}
	template <hkMathSortDir ORDER, typename KEYS, typename VALUES>
	static __forceinline void sort(const KEYS& keys, const VALUES& values, KEYS* __restrict keysOut, VALUES* __restrict valuesOut) {
		VALUES yxwz_v; yxwz_v.template setPermutation<hkVectorPermutation::YXWZ>(values);
		KEYS yxwz_k; yxwz_k.template setPermutation<hkVectorPermutation::YXWZ>(keys);
		KEYS yyww; yyww.template setPermutation<hkVectorPermutation::YYWW>(keys);
		KEYS xxzz; xxzz.template setPermutation<hkVectorPermutation::XXZZ>(keys);
		hkVector4Comparison c1 = vectorCompareT<ORDER>(yyww, xxzz);
		KEYS k1; k1.setSelect(c1, yxwz_k, keys);
		VALUES v1; v1.setSelect(c1, yxwz_v, values);
		VALUES zwxy_v; zwxy_v.template setPermutation<hkVectorPermutation::ZWXY>(v1);
		KEYS zwxy_k; zwxy_k.template setPermutation<hkVectorPermutation::ZWXY>(k1);
		KEYS zwzw; zwzw.template setPermutation<hkVectorPermutation::ZWZW>(k1);
		KEYS xyxy; xyxy.template setPermutation<hkVectorPermutation::XYXY>(k1);
		hkVector4Comparison c2 = vectorCompareT<ORDER>(zwzw, xyxy);
		KEYS k2; k2.setSelect(c2, zwxy_k, k1);
		VALUES v2; v2.setSelect(c2, zwxy_v, v1);
		VALUES xzyw_v; xzyw_v.template setPermutation<hkVectorPermutation::XZYW>(v2);
		KEYS xzyw_k; xzyw_k.template setPermutation<hkVectorPermutation::XZYW>(k2);
		KEYS xzzw; xzzw.template setPermutation<hkVectorPermutation::XZZW>(k2);
		KEYS xyyw; xyyw.template setPermutation<hkVectorPermutation::XYYW>(k2);
		hkVector4Comparison c3 = vectorCompareT<ORDER>(xzzw, xyyw);
		KEYS k3; k3.setSelect(c3, xzyw_k, k2);
		VALUES v3; v3.setSelect(c3, xzyw_v, v2);
		*keysOut = k3; *valuesOut = v3;
	}
};

struct hkcdFourAabb { hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz; };
struct hkcdSimdTree : hkBaseObject {
	struct Node : hkcdFourAabb { hkUint32 m_data[4]; };
	struct TransposedAabb : hkcdFourAabb {};
	struct LeafCollector {
		virtual ~LeafCollector();
		virtual void addLeaves(const unsigned int* leaves, int numLeaves);
	};
	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils {
	__forceinline hkVector4fComparison overlaps_aabb_1v4(const hkcdSimdTree::TransposedAabb& a, const hkcdFourAabb& b) {
		hkVector4fComparison x, y, z, xy, xyz;
		x.setAnd(a.m_lx.lessEqual(b.m_hx), a.m_hx.greaterEqual(b.m_lx));
		y.setAnd(a.m_ly.lessEqual(b.m_hy), a.m_hy.greaterEqual(b.m_ly));
		z.setAnd(a.m_lz.lessEqual(b.m_hz), a.m_hz.greaterEqual(b.m_lz));
		xy.setAnd(x, y);
		xyz.setAnd(xy, z);
		return xyz;
	}
	struct LeafCollectorQuery {
		hkUint32 m_leaves[64];
		int m_numLeaves;
		hkcdSimdTree::LeafCollector* m_collector;
		__forceinline LeafCollectorQuery() : m_numLeaves(0) {}
		__forceinline void processSimdTreeLeaves(const hkIntVector& leaves, int count) {
			leaves.store<4, HK_IO_NATIVE_ALIGNED>(&m_leaves[m_numLeaves]);
			m_numLeaves += count;
			flush(false);
		}
		__forceinline void flush(bool force) {
			if (m_numLeaves > 0 && (force || m_numLeaves >= 60)) {
				m_collector->addLeaves(m_leaves, m_numLeaves);
			}
		}
	};
	struct CompactAndCount_SSE42 {
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
			hkVector4ComparisonMask::Mask m = mask.getMask();
			valsOut->m_quad = _mm_shuffle_epi8(vals.m_quad, DAT_142dcb7d0[m]);
			return (int)_mm_popcnt_u32((unsigned int)m);
		}
	};
	struct CompactAndCount_GenericSimd {
		static __forceinline int compactAndCount(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector* __restrict valsOut) {
			hkVector4f keys = hkVector4f::getConstant<HK_QUADREAL_8421>();
			keys.zeroIfFalse(mask);
			hkVector4f sortedKeys;
			hkVectorSort::sort<HK_SORT_DESCENDING>(keys, vals, &sortedKeys, valsOut);
			return DAT_142dcb9d0[mask.getMask()];
		}
	};
	template <typename COMPACT>
	struct processA_leaves {
		template <typename QUERY>
		static __forceinline void process(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* __restrict nodes, const hkcdSimdTree::Node* node, QUERY& query, unsigned int* __restrict& stack) {
			hkIntVector data; data.load<4>(node->m_data);
			hkIntVector dataMasked; dataMasked.setShiftLeft32<31>(data);
			hkIntVector dataValues; dataValues.setShiftRight32<1>(data);
			hkVector4fComparison internals = dataMasked.equalZeroS32();
			hkVector4fComparison overlaps = overlaps_aabb_1v4(aabbT, *node);
			hkVector4fComparison validInternals; validInternals.setAnd(overlaps, internals);
			hkVector4fComparison validLeaves; validLeaves.setAndNot(overlaps, internals);
			hkIntVector internalData; int numInternals = COMPACT::compactAndCount(validInternals, dataValues, &internalData);
			internalData.store<4, HK_IO_NATIVE_ALIGNED>(stack); stack += numInternals;
			hkIntVector leavesData; int numLeaves = COMPACT::compactAndCount(validLeaves, dataValues, &leavesData);
			query.processSimdTreeLeaves(leavesData, numLeaves);
		}
	};
	template <typename COMPACT, bool B0, bool B1, bool HAS_FLUSH, typename QUERY>
	__forceinline void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabb, const hkcdSimdTree::Node* __restrict nodes, QUERY& query, const unsigned int* stack, unsigned int* __restrict top) {
		size_t count = top - stack;
		if (count != 0) {
			do {
				if (B0 && count >= 2) {
					const hkcdSimdTree::Node* node0 = &nodes[top[-2]];
					const hkcdSimdTree::Node* node1 = &nodes[top[-1]];
					top -= 2;
					processA_leaves<COMPACT>::process(aabb, nodes, node0, query, top);
					processA_leaves<COMPACT>::process(aabb, nodes, node1, query, top);
				} else {
					--top;
					processA_leaves<COMPACT>::process(aabb, nodes, &nodes[*top], query, top);
				}
				count = top - stack;
				if (HAS_FLUSH) { query.flush(false); }
			} while (count != 0);
		}
	}
	template <bool HAS_FLUSH, typename QUERY>
	void aabbOverlaps_Trampoline(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabb, QUERY& query, unsigned int root) {
		const hkcdSimdTree::Node* __restrict nodes = tree->m_nodes.begin();
		unsigned int stack[256];
		stack[255] = 0xcf213844u;
		unsigned int* top = stack;
		*top++ = root;
		if ((DAT_145b07260->m_flags & 0x820040) == 0x820040) {
			aabbOverlaps_Internal<CompactAndCount_SSE42, true, false, HAS_FLUSH>(aabb, nodes, query, stack, top);
		} else {
			aabbOverlaps_Internal<CompactAndCount_GenericSimd, true, false, HAS_FLUSH>(aabb, nodes, query, stack, top);
		}
		if (stack[255] != 0xcf213844u) {
			do {
				char assertBuf[0x200];
				hkErrStream ostr(assertBuf, 0x200);
				ostr << "Stack overflow";
				if (hkError::messageError((int)0xca3f6c0f, assertBuf, "D:\\depot\\Clients\\Bethesda\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x2f3)) {
					__debugbreak();
				}
			} while (0);
		}
	}
	template void aabbOverlaps_Trampoline<false, LeafCollectorQuery>(const hkcdSimdTree*, const hkcdSimdTree::TransposedAabb&, LeafCollectorQuery&, unsigned int);
}
}   // namespace f4m_14184f5a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// src/f4staging/f4blk_141840000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <nmmintrin.h>

// @f4 0x14184f240
namespace f4m_14184f240 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i DAT_142dcb7d0[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compact(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, DAT_142dcb7d0[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void process(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void process(const hkIntVector& leaves, int n)

		{

			m_query.process(m_operand, leaves, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compact(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compact(leafMask, leaves);

			stackSize = stack - stackBase;

			query.process(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f240

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<1, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<1, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace f4m_14184f240

// @f4 0x14184f3f0
namespace f4m_14184f3f0 {
struct hkcdFourAabb

{

	hkVector4 m_lx;

	hkVector4 m_hx;

	hkVector4 m_ly;

	hkVector4 m_hy;

	hkVector4 m_lz;

	hkVector4 m_hz;

};

namespace hkcdSimdTree

{

	struct TransposedAabb : public hkcdFourAabb

	{

	};

	struct Node : public hkcdFourAabb

	{

		unsigned int m_data[4];

	};

}

extern "C" const __m128i DAT_142dcb7d0[16];

namespace hkcdSimdTreeUtils

{

	struct CompactAndCount_SSE42

	{

		static __forceinline int compact(hkVector4ComparisonParameter mask, hkIntVector& v)

		{

			const int m = mask.getMask();

			v.m_quad = _mm_shuffle_epi8(v.m_quad, DAT_142dcb7d0[m]);

			return _mm_popcnt_u32(m);

		}

	};

	struct BufferedQueryCallback

	{

		virtual ~BufferedQueryCallback();

		virtual void processPairs(const unsigned int* a, const unsigned int* b, int count) = 0;

	};

	struct BufferedQuery

	{

		unsigned int m_bufferA[256];

		unsigned int m_bufferB[256];

		BufferedQueryCallback* m_callback;

		int m_count;

		__forceinline void process(const hkIntVector& a, const hkIntVector& b, int n)

		{

			a.storeNotAligned<4>(m_bufferA + m_count);

			b.storeNotAligned<4>(m_bufferB + m_count);

			m_count += n;

		}

		__forceinline void flushIfNeeded()

		{

			if (m_count >= 192)

			{

				m_callback->processPairs(m_bufferA, m_bufferB, m_count);

				m_count = 0;

			}

		}

	};

	template <int N, typename QUERY>

	struct PairwiseQueryWrapper

	{

		hkIntVector m_operand;

		QUERY& m_query;

		__forceinline void process(const hkIntVector& leaves, int n)

		{

			m_query.process(leaves, m_operand, n);

		}

		__forceinline void flushIfNeeded()

		{

			m_query.flushIfNeeded();

		}

	};

	template <typename COMPACT, int A, int B, int C, typename QUERY>

	void aabbOverlaps_Internal(const hkcdSimdTree::TransposedAabb& aabbT, const hkcdSimdTree::Node* nodes, QUERY& query, const unsigned int* stackBase, unsigned int* __restrict stack)

	{

		hk_size_t stackSize = stack - stackBase;

		while (stackSize)

		{

			const hkcdSimdTree::Node& node = nodes[*--stack];

			hkIntVector data; data.load<4>(node.m_data);
			hkIntVector children; children.setShiftRight32<1>(data);

			hkVector4Comparison y; y.setAnd(aabbT.m_ly.lessEqual(node.m_hy), node.m_ly.lessEqual(aabbT.m_hy));

			hkVector4Comparison x; x.setAnd(aabbT.m_lx.lessEqual(node.m_hx), node.m_lx.lessEqual(aabbT.m_hx));

			hkVector4Comparison z; z.setAnd(aabbT.m_lz.lessEqual(node.m_hz), node.m_lz.lessEqual(aabbT.m_hz));

			hkVector4Comparison mask; mask.setAnd(y, x); mask.setAnd(mask, z);

			hkIntVector lowBit; lowBit.setShiftLeft32<31>(data);

			const hkVector4Comparison isInternal = lowBit.equalZeroS32();

			hkVector4Comparison leafMask; leafMask.setAndNot(mask, isInternal);

			mask.m_mask = _mm_and_ps(mask.m_mask, isInternal.m_mask);

			hkIntVector internals = children;

			const int numInternals = COMPACT::compact(mask, internals);

			internals.storeNotAligned<4>(stack);

			stack += numInternals;

			hkIntVector leaves = children;

			const int numLeaves = COMPACT::compact(leafMask, leaves);

			stackSize = stack - stackBase;

			query.process(leaves, numLeaves);

			query.flushIfNeeded();

		}

	}

	// src: PC_PDB_2019 0x14184f3f0

	template void aabbOverlaps_Internal<CompactAndCount_SSE42, 0, 0, 1, PairwiseQueryWrapper<0, BufferedQuery> >(const hkcdSimdTree::TransposedAabb&, const hkcdSimdTree::Node*, PairwiseQueryWrapper<0, BufferedQuery>&, const unsigned int*, unsigned int* __restrict);

}
}   // namespace f4m_14184f3f0

// @f4 0x14184fef0
namespace f4m_14184fef0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void FUN_14184fef0(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14184fef0

// @f4 0x14184ff40
namespace f4m_14184ff40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void FUN_14184ff40(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14184ff40

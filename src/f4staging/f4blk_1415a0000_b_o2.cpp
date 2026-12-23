// src/f4staging/f4blk_1415a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1415ab9d0
namespace f4m_1415ab9d0 {
extern const __m128 DAT_143828470;  // lower bound for the early-out distance

class hkAabb;

class hkSimdFloat32
{
public:
	__m128 m_real;
};

namespace hkcdStaticTree
{
	class DynamicStorage4;

	template <class Storage>
	class Tree
	{
	public:
		struct NodeContext
		{
			uint8_t unk00[0x30];
			const uint8_t* m_node;  // 30
		};
	};
}

namespace hknpCompressedMeshShapeInternals
{
	struct QueryCollector
	{
		uint8_t unk00[0x10];
		hkSimdFloat32 m_earlyOutHitFraction;  // 10
	};

	class GetClosestPointsToConvexQueryBase
	{
	public:
		unsigned processLeaf(int key);

		uint8_t unk000[0x128];
		QueryCollector* m_collector;  // 128
	};

	class GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
	public:
		template <class T> unsigned processLeaf(const T& leaf, const hkAabb&, hkSimdFloat32& distanceSquaredOut);
	};

	// src: PC_PDB_2019 0x1415ab9d0
	template <>
	unsigned GetClosestPointsToConvexQueryUnscaled::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkAabb&, hkSimdFloat32& distanceSquaredOut)
	{
		const unsigned result = GetClosestPointsToConvexQueryBase::processLeaf(leaf.m_node[3] >> 1);
		const __m128 d = _mm_max_ps(DAT_143828470, m_collector->m_earlyOutHitFraction.m_real);
		distanceSquaredOut.m_real = _mm_mul_ps(d, d);
		return result;
	}
}
}   // namespace f4m_1415ab9d0

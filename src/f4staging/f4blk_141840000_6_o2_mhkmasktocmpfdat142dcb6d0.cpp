// src/f4staging/f4blk_141840000_6_o2_mhkmasktocmpfdat142dcb6d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dcb6d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142dcb6d0[16*4]; }

// @f4 0x141846ac0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141846ac0 {
#define HK_MASKTOCMP_F DAT_142dcb6d0

struct hkcdFourAabb {
  hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};
struct hkcdSimdTree {
  struct Node : hkcdFourAabb {
    hkUint32 m_data[4];
  };
  struct IParallelBuild;
  struct BuildContext {
    virtual ~BuildContext();
    IParallelBuild *m_parallel;
    int m_numLevelToUnfold, m_log2ClusterSize, m_singlePassThreshold;
    bool m_refitOnly;
    hkArray<hkVector4f> m_points;
  };
};
namespace hkcdSimdTreeUtils {
struct Build {
  struct Range {
    int m_origin, m_size, m_root;
  };
  static void createChildren(const hkcdSimdTree::BuildContext &, const Range *, int,
                             const hkcdSimdTree::Node *, hkcdSimdTree::Node *__restrict,
                             hkcdSimdTree::Node *__restrict &, Range *__restrict, int &);
};
} // namespace hkcdSimdTreeUtils
extern const hkVector4ComparisonMask::Mask DAT_142dcbaf8[];
extern const hkIntVector DAT_142dccd00;
extern const hkIntVector DAT_142dccd10;

// src: PC_PDB_2019 0x141846ac0
void hkcdSimdTreeUtils::Build::createChildren(const hkcdSimdTree::BuildContext &context,
                                              const Range *subRanges, int numSubRanges,
                                              const hkcdSimdTree::Node *nodeBase,
                                              hkcdSimdTree::Node *__restrict root,
                                              hkcdSimdTree::Node *__restrict &children,
                                              Range *__restrict rangeStack, int &stackSize) {

  const int log2ClusterSize = context.m_log2ClusterSize;
  const int clusterSize = 1 << log2ClusterSize;
  const hkVector4f *points = context.m_points.begin();
  hkIntVector rootData;
  rootData.setZero();
  for (int i = 0; i < numSubRanges; ++i) {
    const Range &range = subRanges[i];
    int subRangeSizeInClusters = (range.m_size + clusterSize - 1) >> log2ClusterSize;
    if (subRangeSizeInClusters > 1) {
      int childIndex = int(children - nodeBase);
      rootData.setComponent(i, childIndex << 1);
      if (subRangeSizeInClusters <= 4 && log2ClusterSize == 0) {
        hkIntVector data;
        data.set(points[range.m_origin].getInt24W(), points[range.m_origin + 1].getInt24W(),
                 points[range.m_origin + 2].getInt24W(), points[range.m_origin + 3].getInt24W());
        data.setShiftLeft32<1>(data);
        data.setOr(data, DAT_142dccd10);
        hkVector4fComparison mask;
        mask.set(DAT_142dcbaf8[range.m_size]);
        data.setSelect(mask, data, DAT_142dccd00);
        data.store<4>(children->m_data);
      } else {
        Range next = {range.m_origin, range.m_size, childIndex};
        rangeStack[stackSize++] = next;
      }
      ++children;
    } else {
      unsigned data = log2ClusterSize ? ((range.m_origin << log2ClusterSize) | (range.m_size - 1))
                                      : points[range.m_origin].getInt24W();
      rootData.setComponent(i, (data << 1) | 1);
    }
  }
  rootData.store<4>(root->m_data);
}
}   // namespace f4m_141846ac0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141846d30
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141846d30 {
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F DAT_142dcb6d0


namespace hkcdSimdTree
{
	struct Node
	{
		hkVector4f m_bounds[6];
		hkUint32 m_data[4];
	};
}

namespace hkcdSimdTreeUtils
{
	struct Build
	{
		struct Range
		{
			__forceinline Range() {}
			__forceinline Range(int origin, int size, int root) : m_origin(origin), m_size(size), m_root(root) {}

			int m_origin;
			int m_size;
			int m_root;
		};

		static void createInternals(const Range* subRanges, int numSubRanges, const hkcdSimdTree::Node* nodeBase, hkcdSimdTree::Node* __restrict root, hkcdSimdTree::Node* __restrict& children, Range* __restrict rangeStack, int& stackSize);
	};
}

// src: PC_PDB_2019 0x141846d30
void hkcdSimdTreeUtils::Build::createInternals(const Range* subRanges, int numSubRanges, const hkcdSimdTree::Node* nodeBase, hkcdSimdTree::Node* __restrict root, hkcdSimdTree::Node* __restrict& children, Range* __restrict rangeStack, int& stackSize)
{
	hkIntVector rootData;
	rootData.setZero();
	for (int i = 0; i < numSubRanges; i++)
	{
		const int childIndex = int(children - nodeBase);
		rootData.setComponent(i, childIndex * 2);
		rangeStack[stackSize++] = Range(subRanges[i].m_origin, subRanges[i].m_size, childIndex);
		children++;
	}
	rootData.store<4>(root->m_data);
}
}   // namespace f4m_141846d30
#pragma pop_macro("HK_MASKTOCMP_F")

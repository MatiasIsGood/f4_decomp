// src/f4staging/f4blk_142490000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14249c1c0
namespace f4m_14249c1c0 {
// AngleSinCosArc::WithinRange: whether arAngle lies on the arc from Start to End (going in Dir).

// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04

    float GetAngle() const { return atan2f(fSin, fCos); }
    int GetQuadrant() const
    {
        int iQuadrant = fSin < 0.0f ? 3 : 0;
        if (fCos < 0.0f)
            iQuadrant ^= 1;
        return iQuadrant;
    }
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * arOther.fCos + fSin * arOther.fSin;
        kResult.fSin = fSin * arOther.fCos - fCos * arOther.fSin;
        return kResult;
    }
};

// src: PC_PDB_2019 (layout)
enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_INCREASING = 0,
    ANGLE_DIRECTION_DECREASING = 1
};

// src: PC_PDB_2019 (layout)
struct AngleSinCosArc
{
    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10

    bool WithinRange(const AngleSinCos& arAngle) const;
};

// src: PC_PDB_2019 0x14249c1c0
bool AngleSinCosArc::WithinRange(const AngleSinCos& arAngle) const
{
    const AngleSinCos& kFrom = Dir == ANGLE_DIRECTION_INCREASING ? Start : End;
    const AngleSinCos& kTo = Dir == ANGLE_DIRECTION_INCREASING ? End : Start;
    const AngleSinCos kArc = kTo - kFrom;
    const AngleSinCos kAngle = arAngle - kFrom;
    const int iAngleQuadrant = kAngle.GetQuadrant();
    const int iArcQuadrant = kArc.GetQuadrant();
    return iAngleQuadrant < iArcQuadrant
        || (iAngleQuadrant == iArcQuadrant
            && (((iAngleQuadrant == 0 || iAngleQuadrant == 3) && kAngle.fSin <= kArc.fSin)
                || ((iAngleQuadrant == 1 || iAngleQuadrant == 2) && kAngle.fSin >= kArc.fSin)));
}
}   // namespace f4m_14249c1c0

// @f4 0x14249cbd0
namespace f4m_14249cbd0 {
class BSVirtualPathingNode
{
public:
	float x;
	float y;
	float z;
	unsigned int unk0C;
	unsigned int unk10;
	unsigned int unk14;
	unsigned int unk18;
	unsigned int unk1C;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2C;
	unsigned int unk30;
	unsigned int unk34;

	bool IsVirtualTeleportDoorNode() const;
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	unsigned int uiFlags;
	union
	{
		T* pHeap;
		char cLocal[sizeof(T) * N];
	};
	unsigned int uiSize;
	const T* GetData() const { return (uiFlags & 0x80000000) ? (const T*)cLocal : pHeap; }
	const T& operator[](unsigned int i) const { return GetData()[i]; }
};

class BSIntrusiveRefCounted
{
public:
	volatile unsigned int uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
	BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
	int iFirstLoadedVirtualNodeIndex;
	int iLastLoadedVirtualNodeIndex;

	float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
};

// src: PC_PDB_2019 0x14249cbd0
float BSPathingSolution::ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const
{
	float fLength = 0.0f;
	for (unsigned int i = aiFirstNode + 1; i <= aiLastNode; ++i)
	{
		const BSVirtualPathingNode& kPrev = VirtualPathingNodes[i - 1];
		if (!kPrev.IsVirtualTeleportDoorNode())
		{
			const BSVirtualPathingNode& kCur = VirtualPathingNodes[i];
			float fDX = kCur.x - kPrev.x;
			float fDY = kCur.y - kPrev.y;
			fLength += sqrtf(fDX * fDX + fDY * fDY);
		}
	}
	return fLength;
}
}   // namespace f4m_14249cbd0

// @f4 0x14249ccb0
namespace f4m_14249ccb0 {
struct Point2 {
  float x, y;
  Point2(float a, float b) : x(a), y(b) {}
  Point2 operator-(const Point2 &b) const { return Point2(x - b.x, y - b.y); }
  float length() const { return sqrtf(x * x + y * y); }
};
struct PathNode {
  Point2 position;
  char pathState[48];
};

extern bool FUN_1424fba00(const PathNode *node);

struct SmallPathNodes {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    PathNode *heap;
    unsigned char local[sizeof(PathNode) * 2];
  } nodes;
  unsigned count;

  const PathNode *data() const {
    return local ? reinterpret_cast<const PathNode *>(nodes.local) : nodes.heap;
  }
  const PathNode &operator[](unsigned i) const { return data()[i]; }
};
struct Path {
  void *owner;
  SmallPathNodes points;
  const PathNode &operator[](unsigned i) const { return points[i]; }
  float segmentLength(unsigned i, unsigned next) const {
    const PathNode &a = (*this)[i];
    const PathNode &b = (*this)[next];
    return (b.position - a.position).length();
  }
};

float FUN_14249ccb0(const Path &path, float start, float end) {
  float total = 0.0f;
  if (path.points.count >= 2) {
    float span = end - start;
    if (span > 0.0001f) {
      unsigned first = static_cast<unsigned>(start);
      unsigned last = static_cast<unsigned>(end - 0.0001f);
      if (first == last) {

        const PathNode &a = path[first];
        const PathNode &b = path[first + 1];
        if (!FUN_1424fba00(&a)) {
          Point2 delta = b.position - a.position;
          total = delta.length() * span;
        }
      } else {
        float beginFraction = start - first;
        total = beginFraction * path.segmentLength(first, first + 1);
        float endFraction = end - last;
        total += endFraction * path.segmentLength(last, last + 1);
        for (unsigned i = first + 1; i < last; ++i)
          total += path.segmentLength(i, i + 1);
      }
    }
  }
  return total;
}
}   // namespace f4m_14249ccb0

// src/f4staging/f4blk_142490000_e_o2_mbstarrayheap-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <float.h>

// @f4 0x14249e0b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14249e0b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class MovementMessage;
class BSVirtualPathingNode;

class BSPathingNode {
public:
  BSPathingLocation Location;
  MovementMessage *spActionAtNode;
  NiPoint3 Tangent;
};

class BSPathingSpline {
public:
  NiPoint3 c3, c2, c1, c0, SplineDelta;
  float fOneOverDeltaSqrXYLength;
  BSPathingSpline()
      : c3(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c2(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c1(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        c0(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        SplineDelta(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z),
        fOneOverDeltaSqrXYLength(FLT_MAX) {}
  void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
               const NiPoint3 &, bool);
  void FindTangentOnSpline(float, NiPoint3 &) const;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  // The two inline virtual nodes share a 112-byte buffer.
  BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

  const BSPathingNode *Nodes() const {
    return static_cast<const BSPathingNode *>(CurrentPathingNodes.QBuffer());
  }
  const BSPathingNode *Begin() const {
    return CurrentPathingNodes.size ? Nodes() : 0;
  }
  bool FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const;
};

// src: PC_PDB_2019 0x14249e0b0
bool BSPathingSolution::FindTangentOnPath(float afCurrentParameter, NiPoint3 &arReturnTangent) const {
  const int index = static_cast<int>(afCurrentParameter);
  unsigned count = CurrentPathingNodes.size;
  const int last = static_cast<int>(count) - 1;
  if (index < last) {
    BSPathingSpline spline;
    const BSPathingNode *nodes = Nodes();
    const BSPathingNode &start = nodes[static_cast<unsigned>(index)];
    const BSPathingNode &end = nodes[static_cast<unsigned>(index) + 1];
    spline.SetKeys(start.Location.Location, start.Tangent,
                   end.Location.Location, end.Tangent, false);
    spline.FindTangentOnSpline(afCurrentParameter - static_cast<float>(index), arReturnTangent);
    return true;
  }

  const BSPathingNode *tail = CurrentPathingNodes.size ? &Begin()[--count] : 0;
  if (tail) {
    arReturnTangent.x = tail->Tangent.x;
    arReturnTangent.y = tail->Tangent.y;
    arReturnTangent.z = tail->Tangent.z;
    if (index == last && !(afCurrentParameter - static_cast<float>(last) >= 0.0001f))
      return true;
  }
  return false;
}
}   // namespace f4m_14249e0b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

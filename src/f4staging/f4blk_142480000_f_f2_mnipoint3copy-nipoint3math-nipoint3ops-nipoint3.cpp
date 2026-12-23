// src/f4staging/f4blk_142480000_f_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14248f460
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14248f460 {

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const NiPoint3 DAT_1438487c0, DAT_145c08da0;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x47; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation() throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  bool Check(BSPathingLocation &start, BSPathingLocation &goal,
             BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckCastSphere(BSPathingLocation &, float, unsigned char, const NiPoint3 &);
};
extern const char DAT_14302e0a8[];
extern bool FUN_14249b410(void *, unsigned short, int, const void *, unsigned char);
struct CheckSphereVisitor {
  const void *vtable;
  NiPoint3 center;
  float radius;
  bool clear;
  CheckSphereVisitor(const NiPoint3 &p, float r) : vtable(DAT_14302e0a8), center(p), radius(r), clear(true) {}
};
extern void FUN_142498480(decltype(FUN_14249b410) &, BSPathingLocation &, float, unsigned char, CheckSphereVisitor &) throw();
static inline bool CheckSphere(BSPathingLocation &location, float radius, unsigned char flags) {
  CheckSphereVisitor visitor(location.Location, radius);
  FUN_142498480(FUN_14249b410, location, radius, flags, visitor);
  return visitor.clear;
}
// src: PC_PDB_2019 0x14248f460
bool BSPathing::CheckCastSphere(BSPathingLocation &aSphereCenter, float afRadius, unsigned char aucActorTraversalFlags, const NiPoint3 &aCastVector) {
  MemoryContext scope;
  BSPathingLocation goalLocation(aSphereCenter.Location + aCastVector, aSphereCenter);
  if (!CheckSphere(aSphereCenter, afRadius, aucActorTraversalFlags) || !Check(aSphereCenter, goalLocation, 0, 0))
    return false;
  NiPoint3 offset = (goalLocation.Location - aSphereCenter.Location).UnitCross(DAT_1438487c0) * afRadius;
  BSPathingLocation startLeft(aSphereCenter.Location - offset, aSphereCenter);
  BSPathingLocation goalLeft(goalLocation.Location - offset, goalLocation);
  if (!Check(startLeft, goalLeft, 0, 0))
    return false;
  BSPathingLocation startRight(offset + aSphereCenter.Location, aSphereCenter);
  BSPathingLocation goalRight(NiPoint3(offset.x + goalLocation.Location.x, offset.y + goalLocation.Location.y, offset.z + goalLocation.Location.z), goalLocation);
  return Check(startRight, goalRight, 0, 0) && CheckSphere(goalLocation, afRadius, aucActorTraversalFlags);
}
}   // namespace f4m_14248f460
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

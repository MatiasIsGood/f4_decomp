// src/f4staging/f4blk_140d80000_7_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include <xmmintrin.h>

// @f4 0x140d87600
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140d87600 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
  T *pObject;
};

class bhkCharacterController {
public:
  struct CheckGoodType {
    bool bNotPlayer;
    bool bFlag1, bFlag2, bFlag3, bFlag4;
  };
};

extern bool FUN_140e0f3d0(Actor const *self, NiPointer<Actor> &arspRider);
extern const NiPoint3 &FUN_140e760f0(AIProcess const *self);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern bool FUN_141d98730(bhkCharacterController *self, const NiPoint3 &arPosition,
                          const bhkCharacterController::CheckGoodType &arCheckType, bool abCastToPoint);
extern Actor *DAT_145aa4388;

struct ReferenceMethods {
  void *beforeGet3D[140];
  void *(*Get3D)(const Actor *);
};
extern const float DAT_142c5c8d8;
static __forceinline AIProcess *GetCurrentProcess(const Actor *apActor) { return apActor->pCurrentProcess; }

// src: PC_PDB_2019 0x140d87600
void FUN_140d87600(Actor *self) { // Actor::CalculateMountPointClear
  NiPointer<Actor> sprider;
  if (FUN_140e0f3d0(self, sprider) && (*reinterpret_cast<ReferenceMethods **>(self))->Get3D(self)) {
    NiPoint3 entryPoint = FUN_140e760f0(GetCurrentProcess(sprider));
    bhkCharacterController *controller = FUN_140e72d50(GetCurrentProcess(sprider));
    if (controller) {
      bhkCharacterController::CheckGoodType checkGoodType = {sprider != DAT_145aa4388, false, false, false, false};
      if (FUN_141d98730(controller, entryPoint, checkGoodType, false)) {
        __declspec(align(16)) NiPoint3A entryA;
        entryA.x = entryPoint.x; entryA.y = entryPoint.y; entryA.z = entryPoint.z;
        __m128 diff = _mm_sub_ps(_mm_load_ps(&self->data.Location.x), _mm_load_ps(&entryA.x));
        NiPoint3 dir(diff.m128_f32[0], diff.m128_f32[1], diff.m128_f32[2]);
        dir.Unitize();
        entryPoint = dir * DAT_142c5c8d8 + entryPoint;
        if (!FUN_141d98730(FUN_140e72d50(GetCurrentProcess(sprider)), entryPoint, checkGoodType, false))
          self->uiFlags &= ~4u;
        else
          self->uiFlags |= 4;
        return;
      }
      self->uiFlags &= ~4u;
      return;
    }
  }
  self->uiFlags |= 4;
}
}   // namespace f4m_140d87600
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

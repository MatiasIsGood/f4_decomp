// src/f4staging/f4blk_142540000_e_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"

// @f4 0x14254ef50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14254ef50 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_142c48d60;

static inline __m128 loadRow(const NiPoint4 &row) {
    return _mm_load_ps(row.m_pt);
}

static inline NiPoint4 rotate(const __m128& basisX, const __m128& basisY, const __m128& basisZ, __m128 v) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), basisX);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), basisY);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), basisZ);
    NiPoint4 row;
    _mm_store_ps(row.m_pt, _mm_add_ps(_mm_add_ps(x, y), z));
    return row;
}

static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
    NiMatrix3 result;
    const __m128& basisX = loadRow(rhs.m_pEntry[0]);
    const __m128& basisY = loadRow(rhs.m_pEntry[1]);
    const __m128& basisZ = loadRow(rhs.m_pEntry[2]);
    NiPoint4 first = lhs.m_pEntry[0];
    NiPoint4 second = lhs.m_pEntry[1];
    NiPoint4 rotatedFirst = rotate(basisX, basisY, basisZ, loadRow(first));
    NiPoint4 third = lhs.m_pEntry[2];
    NiPoint4 rotatedSecond = rotate(basisX, basisY, basisZ, loadRow(second));
    NiPoint4 rotatedThird = rotate(basisX, basisY, basisZ, loadRow(third));
    result.m_pEntry[0] = rotatedFirst;
    result.m_pEntry[1] = rotatedSecond;
    result.m_pEntry[2] = rotatedThird;
    return result;
}

struct BSPathingLocation;

// Slot nine is unresolved on IMovementState. The call passes a point by reference.
class MovementRotationSource : public IMovementInterface {
public:
  virtual ~MovementRotationSource();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};

class IMovementTransformInterface {
public:
  virtual ~IMovementTransformInterface();
  virtual void unresolved_vfunc_1();
  virtual void GetTransform(NiTransform &) const = 0;
};

extern const char DAT_146594740;

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual IMovementTransformInterface *QueryInterface(const void *) = 0;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
};

class MovementStateTransformOverride : public MovementRotationSource {};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

// Slot nine supplies Euler angles. The separate matrix getter takes the state as its first argument.
extern void FUN_1424cb5b0(const IMovementState *self, NiMatrix3 &arRetRotation);

// src: PC_PDB_2019 0x14254ef50
void MovementStateFollowPath::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiPoint3 actorMovementRotEuler;
  reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
  if (pRegisterInterface) {
    IMovementTransformInterface *pTweener = pRegisterInterface->QueryInterface(&DAT_146594740);
    if (pTweener) {
      NiMatrix3 actorMovementRot;
      NiMatrix3 untweenedMovementRot;
      FUN_1424cb5b0(pMovementState, untweenedMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = DAT_142c48d60;
      pTweener->GetTransform(tweenerXForm);
      actorMovementRot = multiply(untweenedMovementRot, tweenerXForm.m_Rotate);
      actorMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  arRetMovementRotation = actorMovementRotEuler;
}
}   // namespace f4m_14254ef50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

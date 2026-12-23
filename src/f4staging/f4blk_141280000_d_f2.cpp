// src/f4staging/f4blk_141280000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14128d950
namespace f4m_14128d950 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion operator-() const;
  static float Dot(const NiQuaternion &p, const NiQuaternion &q) {
    return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
  }
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
class EaseInEaseOutInterpolator;
class GetCurrentRotationPositionFunctor;
template <class T, class Interp, class Functor> class BSTInterpolator {
public:
  void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  void *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char modelData[0x40 - 0x2c];
  BSTInterpolator<RotationPositionInfo, EaseInEaseOutInterpolator, GetCurrentRotationPositionFunctor> Interpolator;
};
extern float DAT_143807be8;

class Inventory3DManager {
  char baseData[0x10];

protected:
  void StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                              RotationPositionInfo finish);
};

// src: PC_PDB_2019 0x14128d950
void Inventory3DManager::StartItemInterpolation(LoadedInventoryModel &arModel, RotationPositionInfo start,
                                                RotationPositionInfo finish) {
  if (start.position.y < 0.0f)
    start.position.y = -start.position.y;
  if (finish.position.y < 0.0f)
    finish.position.y = -finish.position.y;
  if (NiQuaternion::Dot(start.rotation, finish.rotation) < 0.0f)
    finish.rotation = -finish.rotation;
  arModel.Interpolator.StartInterpolation(start, finish, DAT_143807be8, 0.0f);
}
}   // namespace f4m_14128d950

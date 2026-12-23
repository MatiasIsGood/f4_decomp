// src/f4staging/f4blk_1419f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419f7860
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419f7860 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hkbCharacterControllerControlData {
  char m_pad0[0x10];
  float m_verticalGain;
  char m_pad1[4];
  float m_maxVerticalDisplacement;
  float m_maxHorizontalDisplacement;
};

struct hkbCharacterControllerDriverUtils {
  static void updateWorldFromModelPosition(const hkVector4f &worldUp,
                                           const hkVector4f &actualCharacterControllerPosition,
                                           const hkVector4f &expectedCharacterControllerPosition,
                                           const hkbCharacterControllerControlData &controlData,
                                           const float verticalDisplacement, hkVector4f &horizontalDisplacementInOut,
                                           hkVector4f &worldFromModelPositionInOut);
};

// src: PC_PDB_2019 0x1419f7860
void hkbCharacterControllerDriverUtils::updateWorldFromModelPosition(
    const hkVector4f &worldUp, const hkVector4f &actualCharacterControllerPosition,
    const hkVector4f &expectedCharacterControllerPosition, const hkbCharacterControllerControlData &controlData,
    const float verticalDisplacement, hkVector4f &horizontalDisplacementInOut,
    hkVector4f &worldFromModelPositionInOut)
{
  hkVector4f actualHorizontal;
  actualHorizontal.setAddMul(actualCharacterControllerPosition, worldUp,
                             -actualCharacterControllerPosition.dot<3>(worldUp));
  hkVector4f expectedHorizontal;
  expectedHorizontal.setAddMul(expectedCharacterControllerPosition, worldUp,
                               -expectedCharacterControllerPosition.dot<3>(worldUp));
  horizontalDisplacementInOut.setSub(expectedHorizontal, actualHorizontal);
  if (horizontalDisplacementInOut.length<3>().getReal() > controlData.m_maxHorizontalDisplacement) {
    horizontalDisplacementInOut.normalize<3>();
    horizontalDisplacementInOut.mul(hkSimdFloat32::convert(_mm_set1_ps(controlData.m_maxHorizontalDisplacement)));
  }

  hkVector4f newPosition;
  newPosition.setAdd(horizontalDisplacementInOut, actualHorizontal);
  const float targetHeight = actualCharacterControllerPosition.dot<3>(worldUp).getReal() + verticalDisplacement;
  const float currentHeight = worldFromModelPositionInOut.dot<3>(worldUp).getReal();
  float newHeight = (targetHeight - currentHeight) * controlData.m_verticalGain + currentHeight;
  const float delta = newHeight - targetHeight;
  if (delta > controlData.m_maxVerticalDisplacement) {
    newHeight = controlData.m_maxVerticalDisplacement + targetHeight;
  }
  if (delta < -controlData.m_maxVerticalDisplacement) {
    newHeight = targetHeight - controlData.m_maxVerticalDisplacement;
  }
  worldFromModelPositionInOut.setAddMul(newPosition, worldUp, hkSimdFloat32::convert(_mm_set1_ps(newHeight)));
}
}   // namespace f4m_1419f7860
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

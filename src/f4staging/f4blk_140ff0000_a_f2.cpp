// src/f4staging/f4blk_140ff0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ffa780
namespace f4m_140ffa780 {
class NiPoint3 {
public:
  float x;
  float y;
  float z;
  float GetZAngleFromVector() const;
};

template <class T> class BSScrapArray {};
namespace AnimationSystemUtils {
struct UtilsClipData {};
bool GetAnimationTranslation(const BSScrapArray<UtilsClipData>& clipData, NiPoint3& translation);
}

class TESObjectREFR {
public:
  float GetScale() const;
};

struct TESActionData {
  char pad0[8];
  TESObjectREFR* pRef;
};

float GetAngleDelta(float angle, float target);

extern "C" {
extern const float DAT_145ad72d4;
}

class CombatAnimation {
protected:
  TESActionData ActionData;
  char pad16[80];
  BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
  char pad104[24];
  int eState;
  bool LoadClipData();
  bool CheckAnimation(float afMinDistance, float afMaxDistance, float afDirection, float afDirectionThreshold);
  // src: PC_PDB_2019 0x140ffa780
};

bool CombatAnimation::CheckAnimation(float afMinDistance, float afMaxDistance, float afDirection,
                                     float afDirectionThreshold) {
  if (!LoadClipData())
    return false;
  NiPoint3 translation;
  if (!AnimationSystemUtils::GetAnimationTranslation(ClipData, translation))
    return false;
  float fScale = ActionData.pRef->GetScale();
  translation.x *= fScale;
  translation.y *= fScale;
  translation.z *= fScale;
  float fDistSq = translation.y * translation.y + translation.x * translation.x + translation.z * translation.z;
  if (!(fDistSq >= afMinDistance * afMinDistance && fDistSq <= afMaxDistance * afMaxDistance))
    return false;
  float fAngle = 0.0f;
  if (afDirectionThreshold < DAT_145ad72d4) {
    if (translation.x != 0.0f || translation.y != 0.0f) {
      fAngle = translation.GetZAngleFromVector();
      fAngle = GetAngleDelta(fAngle, afDirection);
      fAngle = fAngle < 0.0f ? -fAngle : fAngle;
    }
  }
  if (afDirectionThreshold >= fAngle)
    return true;
  return false;
}
}   // namespace f4m_140ffa780

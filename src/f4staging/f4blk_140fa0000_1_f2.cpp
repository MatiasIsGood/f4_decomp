// src/f4staging/f4blk_140fa0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140fa1b80
namespace f4m_140fa1b80 {
class BSFixedString;
class PlayerCamera;
struct NiPoint3A : NiPoint3 {
  float padding;
};
class hkbFootIkDriver {
public:
  hkBool getHitSomething() const;
};
struct CharacterData {
  char model[0x98];
  void *footIKInfo;
};
struct BehaviorCharacter {
  char characterFields[0x40];
  CharacterData *data;
};
class BShkbAnimationGraph {
public:
  char characterState[0x220];
  hkbFootIkDriver *footIKDriver;
  char graphState[0x18];
  BehaviorCharacter *character;
  char controls[0x181];
  bool bFootIKEnabled;
};
extern BSFixedString DAT_145ad6b50, DAT_145ad6b60, DAT_145ad6b58, DAT_1458d51d0,
    DAT_145ad6b48, DAT_145ad6b40;
extern PlayerCamera *DAT_1458ceb28;
extern float DAT_145b5b6d0;
extern const float DAT_142c69644;
extern __m128 DAT_142d51ce0, DAT_142c48f30, DAT_143828470;
extern bool FUN_141626af0(const BShkbAnimationGraph *, const BSFixedString &,
                          bool &);
extern bool FUN_14124e7f0(const PlayerCamera *, unsigned);
extern bool FUN_141626a10(BShkbAnimationGraph *, const BSFixedString &, float);
extern bool FUN_141626b00(const BShkbAnimationGraph *, const BSFixedString &,
                          float &);
extern void FUN_1417263c0(hkbFootIkDriver *, hkBool);
extern void FUN_1417262a0(const hkbFootIkDriver *, hkVector4f &);
extern void FUN_1417262b0(const hkbFootIkDriver *, hkQuaternionf &);
extern bool FUN_141626b20(const BShkbAnimationGraph *, const BSFixedString &,
                          NiPoint3 &);
extern bool FUN_141626c10(const BShkbAnimationGraph *, const BSFixedString &,
                          hkQuaternionf &);
namespace BSContainer {
enum ForEachResult { Continue };
}
namespace FootIKUtils {
struct FootIKUtilFunctor {
  __declspec(align(16)) NiPoint3A FootIKError;
  hkQuaternionf FootIKAlignment;
  bool bTranslError, bRotError, bHitSomething, bOnStairs, bHumanGraph,
      bIsPlayer;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140fa1b80
BSContainer::ForEachResult
FootIKUtilFunctor::operator()(BShkbAnimationGraph &arhkbGraph) {
  if (arhkbGraph.bFootIKEnabled) {
    if (arhkbGraph.character && arhkbGraph.character->data &&
        arhkbGraph.character->data->footIKInfo && arhkbGraph.footIKDriver) {
      bool bdisableFootIK = false;
      float fspeed = 0;
      if (FUN_141626af0(&arhkbGraph, DAT_145ad6b50, bdisableFootIK)) {
        if (bIsPlayer) {
          if (FUN_14124e7f0(DAT_1458ceb28, 12))
            FUN_141626a10(&arhkbGraph, DAT_145ad6b60, 0.1f);
          else
            FUN_141626a10(&arhkbGraph, DAT_145ad6b60, 0.6f);
        }
        bHumanGraph = true;
        if (!bdisableFootIK) {
          FUN_141626b00(&arhkbGraph, DAT_1458d51d0, fspeed);
          if (fspeed >= 200.f)
            FUN_141626a10(&arhkbGraph, DAT_145ad6b58, DAT_142c69644);
        }
        FUN_1417263c0(arhkbGraph.footIKDriver, bdisableFootIK);
      }
      if (!bdisableFootIK) {
        hkVector4f hkFootIKError;
        hkFootIKError.m_quad = DAT_143828470;
        FUN_1417262a0(arhkbGraph.footIKDriver, hkFootIKError);
        FUN_1417262b0(arhkbGraph.footIKDriver, FootIKAlignment);
        if (fspeed < 200.f) {
          float curGain = 0;
          FUN_141626b00(&arhkbGraph, DAT_145ad6b58, curGain);
          __m128 masked = _mm_and_ps(DAT_142d51ce0, hkFootIKError.m_quad);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
          masked = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0xb1), masked);
          if (_mm_cvtss_f32(_mm_and_ps(masked, DAT_142c48f30)) > 0.1f) {
            float raised = DAT_145b5b6d0 + curGain;
            curGain = raised < DAT_142c69644 ? raised : DAT_142c69644;
          } else {
            float lowered = curGain - DAT_145b5b6d0;
            curGain = lowered > 0.2f ? lowered : 0.2f;
          }
          FUN_141626a10(&arhkbGraph, DAT_145ad6b58, curGain);
        }
        _mm_store_ps(&FootIKError.x, hkFootIKError.m_quad);
        bHitSomething = arhkbGraph.footIKDriver->getHitSomething();
        bTranslError = true;
        bRotError = true;
      }
    } else {
      bTranslError = FUN_141626b20(&arhkbGraph, DAT_145ad6b48, FootIKError);
      bRotError = FUN_141626c10(&arhkbGraph, DAT_145ad6b40, FootIKAlignment);
      bHitSomething = true;
    }
  }
  return BSContainer::Continue;
}
} // namespace FootIKUtils
}   // namespace f4m_140fa1b80

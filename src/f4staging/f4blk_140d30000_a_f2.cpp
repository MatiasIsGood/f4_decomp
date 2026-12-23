// src/f4staging/f4blk_140d30000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d3a0a0
namespace f4m_140d3a0a0 {
struct NiPoint2 {
  float x, y;
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiColor {
  float r, g, b;
  NiColor() : r(0), g(0), b(0) {}
};
struct NiTransform {
  float rotation[3][4];
  NiPoint3 translate;
  float scale;
};
struct NiAVObject {
  char sceneState[0x70];
  NiTransform m_kWorld;
};
struct Sun {
  char skyObject[0x18];
  NiAVObject *spSunGlareNode;
};
namespace NVGodrays {
struct MediumSettings {
  NiColor scattering, absorption, emission;
  float anisotropy, density;
};
struct PostprocessSettings {
  float intensity;
};
} // namespace NVGodrays
struct Sky {
  char environment[0x80];
  Sun *pSun;
  void *skyObjects[4];
  NiColor SkyColor[19];
  void FUN_14064da60(float);
  void FUN_14064cb40(NVGodrays::MediumSettings *,
                     NVGodrays::PostprocessSettings *);
};
struct TES {
  char grid[0x58];
  void *pInteriorCell;
  char cellData[0x38];
  Sky *pSky;
};
struct NiCamera {
  bool FUN_141bad780(const NiPoint3 &, float &, float &, float) const;
};
struct SceneGraph {
  char viewState[0x140];
  NiCamera *camera;
};
struct SunEffect {
  char state[8];
  bool enabled;
};
struct EffectList {
  char state[0x10];
  SunEffect *sunEffect;
};
struct Effects {
  char state[0x18];
  EffectList *effects;
};
struct Main {
  char eventsAndVisibleActors[0x2a];
  bool bFreezeTime;
  char taskHeaps[0x1a5];
  bool bInMenuMode, bInDialog;
  void OnIdle_UpdateSky() const;
};
extern TES *DAT_145aa4288;
extern SceneGraph *DAT_145aa4358;
extern Effects *DAT_1467220e8;
extern bool DAT_146732914;
extern float DAT_146732910, DAT_145aa4260;
extern NiPoint2 DAT_146732918;
extern NiColor DAT_146732920;
bool FUN_142878580();
void FUN_142857a90(const NVGodrays::MediumSettings *,
                   const NVGodrays::PostprocessSettings *);

// src: PC_PDB_2019 0x140d3a0a0
void Main::OnIdle_UpdateSky() const {
  if ((bInMenuMode && !bInDialog) || bFreezeTime || !DAT_145aa4288 ||
      !DAT_145aa4288->pSky)
    return;
  SunEffect *effect = DAT_1467220e8->effects->sunEffect;
  if (DAT_146732914 && !DAT_145aa4288->pInteriorCell &&
      DAT_145aa4288->pSky->pSun) {
    NiPoint3 tpos =
        DAT_145aa4288->pSky->pSun->spSunGlareNode->m_kWorld.translate;
    NiPoint2 sunpos;
    DAT_145aa4358->camera->FUN_141bad780(tpos, sunpos.x, sunpos.y, 0.00001f);
    if (sunpos.x >= 0 && sunpos.x <= 1 && sunpos.y >= 0 && sunpos.y <= 1) {
      if (DAT_146732910 < 1) {
        DAT_146732910 += 0.05f;
        if (DAT_146732910 > 1)
          DAT_146732910 = 1;
      }
      DAT_146732918 = sunpos;
      DAT_146732920 = DAT_145aa4288->pSky->SkyColor[15];
      effect->enabled = true;
    } else {
      if (DAT_146732910 > 0) {
        DAT_146732910 -= 0.05f;
        if (DAT_146732910 < 0)
          DAT_146732910 = 0;
      }
      if (DAT_146732910 == 0)
        effect->enabled = false;
      else
        effect->enabled = true;
    }
  }
  DAT_145aa4288->pSky->FUN_14064da60(DAT_145aa4260);
  if (FUN_142878580()) {
    NVGodrays::MediumSettings mediumSettings;
    NVGodrays::PostprocessSettings postSettings;
    DAT_145aa4288->pSky->FUN_14064cb40(&mediumSettings, &postSettings);
    FUN_142857a90(&mediumSettings, &postSettings);
  }
}
}   // namespace f4m_140d3a0a0

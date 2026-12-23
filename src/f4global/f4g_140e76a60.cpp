#include "Setting.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "NiPointer.h"

class NiLight : public NiRefObject {};
class NiAVObject;
class BSLight : public NiRefObject {};
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<BSLight> spBSLight;
  float fWantDimmer;
};
class TESObjectCELL {
public:
  char formData[0x40];
  unsigned short sCellFlags;
};
// The location query dispatches through the primary actor table.
struct ActorMethods {
  void *methods[0x113];
  NiPoint3 *(*CalculateLOSLocation)(const Actor *, NiPoint3 *, int);
};
extern void FUN_140d70870(Actor *, NiAVObject *);
extern bool FUN_1403f8b20(const TESObjectREFR *, REFR_LIGHT &);
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
class AiFormulas {
public:
  static bool GetInDetectionExterior(Actor *);
};
extern Actor *DAT_1459d6fd0, *DAT_145aa4388;
extern Setting DAT_143719858, DAT_143719840, DAT_143719720, DAT_143719708;
extern float DAT_145ac7a08;
class BSBitFieldHeapAllocator {
public:
  BSBitFieldHeapAllocator() : data(0) {}
  unsigned *data;
  void Allocate(unsigned);
};
template <class Alloc> class BSBitField : public Alloc {
public:
  union {
    unsigned *words;
    unsigned local;
  };
  unsigned size;
  explicit BSBitField(unsigned bits) : words(0), size((bits + 31) >> 5) {
    if (size > 1) {
      this->Allocate(size);
      words = this->data;
    }
    if (size > 1)
      memset(words, 0, sizeof(unsigned) * size);
    else
      local = 0;
  }
  ~BSBitField() {
    if (size > 1) {
      void *p = this->data;
      MemoryManager::Instance().Deallocate(p, false);
    }
  }
  void Set(unsigned bit) {
    unsigned word = bit >> 5, shift = bit & 31;
    if (word < size)
      (size == 1 ? local : words[word]) |= 1u << shift;
  }
};
class BSShadowLight;

class ShadowSceneNode {
public:
  char sceneData[0x180];
  unsigned short shadowLightCount;
  char otherLights[0x1f8 - 0x182];
  BSLight *pSunLight, *pCloudSunLight;
  BSShadowLight *pSunShadowLight;
  float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *,
                            const BSBitField<BSBitFieldHeapAllocator> *);
};
extern ShadowSceneNode *DAT_146721b70;
extern BSShadowLight *FUN_142811800(const ShadowSceneNode *, unsigned);
class DetectionManager {
public:
  bool CheckLightVisibility(BSShadowLight *, Actor *, const NiPoint3 &);
};
extern DetectionManager *DAT_145ad4930;
struct LightingState {
  char state[0x98];
  float directionalScale;
};
extern LightingState *DAT_1467220e8;
class BSLightingShaderProperty;
struct MiddleHighProcessData {
  char state[0x218];
  NiPointer<BSLightingShaderProperty> pLightingProperty;
  char otherState[0x4ac - 0x220];
  bool bCalcLight;
};
struct MiddleLowProcessData;
class AIProcess;
struct LightVisitor {
  float *value;
};
struct LightVisitArgs {
  LightVisitor *visitor;
};
// The visitor receives the address of the running total through the argument block.
extern void FUN_140e8a590(const AIProcess *, unsigned char,
                          const LightVisitArgs &);
// The timestamp getter takes the process first and a return buffer second.
// The shared process layout omits this member and the light calculation.
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  __forceinline float CalculateDynamicLightValue() const {
    float extra = 0.0f;
    LightVisitor visitor = {&extra};
    LightVisitArgs args = {&visitor};
    FUN_140e8a590(this, 0x2b, args);
    return extra;
  }
  AITimeStamp GetLightLevelTimeStamp() const;
  void SetLightLevelTimeStamp(AITimeStamp);
  void SetActorLightLevel(float);
  static AITimeStamp CurrentTime() {
    AITimeStamp t = {DAT_145ac7a08};
    return t;
  }
  void CalculateLightValue(Actor *, bool);
};
template <class T>
static inline T NiMax(T a, T b) {
  return a > b ? a : b;
}
template <class T>
static inline T NiMin(T a, T b) {
  return a < b ? a : b;
}
// src: PC_PDB_2019 0x140e76a60
void AIProcess::CalculateLightValue(Actor *apActor, bool abIgnoreTorch) {
  if (!pMiddleHigh)
    return;
  bool interior =
      apActor->pParentCell && (apActor->pParentCell->sCellFlags & 1);
  if (!pMiddleHigh->bCalcLight && !interior)
    return;
  float sceneLight = 0.0f;
  float interval = apActor == DAT_1459d6fd0 ? DAT_143719858.Float()
                                            : DAT_143719840.Float();
  if (DAT_145ac7a08 - GetLightLevelTimeStamp().fTimeStamp > interval) {
    if (pMiddleHigh->pLightingProperty) {
      float fambientpoint = 0.0f, fdirpoint = 0.0f;
      NiLight *ignore = 0;
      if (abIgnoreTorch) {
        REFR_LIGHT lightData;
        if (FUN_1403f8b20(apActor, lightData))
          ignore = lightData.spLight;
      }
      ShadowSceneNode *scene = DAT_146721b70;
      if (!scene) {
        FUN_140d70870(apActor, FUN_140405e50(apActor));
      } else {
        bool exterior = AiFormulas::GetInDetectionExterior(apActor);
        BSLight *sun = scene->pSunLight;
        int inumberlights = 0;
        NiPoint3 point;
        const ActorMethods *methods =
            *reinterpret_cast<const ActorMethods *const *>(apActor);
        methods->CalculateLOSLocation(apActor, &point, 3);
        float luminance;
        if (apActor == DAT_145aa4388) {
          BSBitField<BSBitFieldHeapAllocator> shadowLightMask(
              scene->shadowLightCount);
          for (unsigned i = 0; i < scene->shadowLightCount; ++i) {
            BSShadowLight *shadow = FUN_142811800(scene, i);
            if (DAT_145ad4930->CheckLightVisibility(shadow, apActor, point))
              shadowLightMask.Set(i);
          }
          luminance =
              scene->GetLuminanceAtPoint(point, inumberlights, fambientpoint,
                                         fdirpoint, ignore, &shadowLightMask);
          BSShadowLight *shadow = scene->pSunShadowLight;
          if (exterior && shadow &&
              !DAT_145ad4930->CheckLightVisibility(shadow, apActor, point))
            sun = 0;
        } else {
          luminance = DAT_146721b70->GetLuminanceAtPoint(
              point, inumberlights, fambientpoint, fdirpoint, ignore, 0);
        }
        luminance += CalculateDynamicLightValue();
        float illumination =
            (interior || sun)
                ? fambientpoint + fdirpoint * DAT_1467220e8->directionalScale
                : fambientpoint;
        float level = (illumination + luminance) * 100.0f;
        if (exterior) {
          float baseline = static_cast<float>(DAT_143719720.uValue.i);
          sceneLight = NiMax(level - baseline, 0.0f);
        } else {
          float cap = static_cast<float>(DAT_143719708.uValue.i);
          float baseline = NiMin(fambientpoint * 100.0f, cap);
          sceneLight = NiMax(level - baseline, 0.0f);
        }
      }
    }
    SetActorLightLevel(sceneLight);
    // Extend the lifetime of the timestamp through the by-value call.
    const AITimeStamp &now = CurrentTime();
    SetLightLevelTimeStamp(now);
    pMiddleHigh->bCalcLight = false;
  }
}

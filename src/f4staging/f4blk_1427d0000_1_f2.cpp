// src/f4staging/f4blk_1427d0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1427d1000
namespace f4m_1427d1000 {
struct FadeView {
  float x, y, z, distanceScale;
};
struct NiCamera {
  char transform[0xa0];
  float x, y, z;
  char projection[0x194 - 0xac];
  float lodAdjust;
};
struct FadeRenderContext {
  char renderState[0x228];
  bool updateAll;
};
extern FadeRenderContext *DAT_146721b70[];
extern unsigned char DAT_146721c19;
extern bool DAT_1438c4e45, DAT_1438c4e44;
extern float DAT_146721b9c, DAT_1438c4e48, DAT_1438c4e68, DAT_146721974;
extern int DAT_1438c4e6c;

// src: BSFadeNode fade fields and the camera-dependent fade update
class BSFadeNode {
public:
  char transformAndBoundCenter[0xbc];
  float worldBoundRadius;
  char previousTransform[0x108 - 0xc0];
  struct ObjectFlags {
    unsigned __int64 bits;
    operator unsigned __int64() const { return bits; }
    void operator|=(unsigned __int64 mask) { bits |= mask; }
  } flags;
  char userData[8];
  float fadeAmount;
  signed char multType;
  char nodeData[0x1a0 - 0x11d];
  float currentFade, currentDecalFade, boundRadius, timeSinceUpdate;
  int frameCounter;
  float previousMaxA;

  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  float FUN_1427d2710(const FadeView &view, float &distance);
  void FUN_1427d1660(float distance);
  bool FUN_1427d1370(float maxAlpha, const FadeView &view);
  void FUN_142810dd0(FadeRenderContext *, unsigned, unsigned, bool, bool);
  void FUN_1427d1000(const NiCamera &camera, bool update);
};

void BSFadeNode::FUN_1427d1000(const NiCamera &camera, bool update) {
  if (DAT_1438c4e45 && (!flag(15) || fadeAmount != 1.0f ||
                        currentFade != 1.0f || currentDecalFade != 1.0f)) {
    float maxAlpha = fadeAmount;
    if (flag(37) && currentDecalFade < 1.0f) {
      if (flag(15)) {
        currentDecalFade = 1.0f;
      } else {
        float step = DAT_146721b9c / DAT_1438c4e48;
        float next =
            currentDecalFade + (step < DAT_1438c4e68 ? step : DAT_1438c4e68);
        if (next > 1.0f)
          next = 1.0f;
        currentDecalFade = next;
      }
    }
    if (multType == 6 && DAT_146721974 == -1.0f) {
      FadeView view = {camera.x, camera.y, camera.z, camera.lodAdjust};
      float distance;
      FUN_1427d2710(view, distance);
      if (currentFade == 0.0f)
        currentDecalFade = 0.0f;
      if (flag(12))
        FUN_1427d1660(distance);
      if (!DAT_1438c4e44) {
        previousMaxA = 1.0f;
        currentDecalFade = 1.0f;
        currentFade = 1.0f;
        flags |= 1ull << 37;
      }
      if (!flag(37)) {
        float step = DAT_146721b9c / DAT_1438c4e48;
        float next =
            currentFade + (step < DAT_1438c4e68 ? step : DAT_1438c4e68);
        if (next > 1.0f)
          next = 1.0f;
        currentFade = next;
        if (currentFade >= 1.0f)
          flags |= 1ull << 37;
      }
    } else {
      FadeView view = {camera.x, camera.y, camera.z, camera.lodAdjust};
      FUN_1427d1370(maxAlpha, view);
      if (currentFade == 0.0f)
        currentDecalFade = 0.0f;
    }
    frameCounter = DAT_1438c4e6c;
  }
  FadeRenderContext *context = DAT_146721b70[DAT_146721c19];
  if (!flag(51) && (flag(33) || context->updateAll ||
                    (currentFade < 1.0f && currentFade > 0.0f))) {
    if (worldBoundRadius < 150.0f)
      FUN_142810dd0(context, 0, 0, true, update);
    else
      FUN_142810dd0(context, 0, 0, false, update);
  }
}
}   // namespace f4m_1427d1000

// @f4 0x1427d1370
namespace f4m_1427d1370 {
struct FadeView {
  float position[3], distanceScale;
};
extern float DAT_1438c4e48, DAT_1438c4e4c, DAT_1438c4e50, DAT_1438c4e54,
    DAT_1438c4e68;
extern float DAT_146721b9c, DAT_146721a04;
extern int DAT_1438c4e6c;

// src: BSFadeNode runtime data and NiAVObject flags
class BSFadeNode {
public:
  char objectData[0x108];
  struct ObjectFlags {
    unsigned __int64 bits;
    operator unsigned __int64() const { return bits; }
    void operator|=(unsigned __int64 mask) { bits |= mask; }
    void operator&=(unsigned __int64 mask) { bits &= mask; }
  } flags;
  char fadeSettings[0xc];
  signed char multType;
  char nodeData[0x1a0 - 0x11d];
  float currentFade, currentDecalFade, boundRadius, timeSinceUpdate;
  int frameCounter;
  float previousMaxA;

  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  float FUN_1427d2710(const FadeView &view, float &distance);
  void FUN_1427d1660(float distance);
  bool FUN_1427d1370(float maxAlpha, const FadeView &view);
};

static inline float fadeStep(float duration) {
  float step = DAT_146721b9c / duration;
  return step < DAT_1438c4e68 ? step : DAT_1438c4e68;
}

bool BSFadeNode::FUN_1427d1370(float maxAlpha, const FadeView &view) {
  float distance = 0.0f;
  float visibility = FUN_1427d2710(view, distance);
  if (flag(12))
    FUN_1427d1660(distance);
  const unsigned __int64 visible = 1ull << 37;
  if (multType != 8 && frameCounter < DAT_1438c4e6c - 20 &&
      boundRadius < 600.0f) {
    if (visibility > DAT_1438c4e50 ||
        (flag(37) && visibility > DAT_1438c4e54)) {
      previousMaxA = 1.0f;
      currentDecalFade = 1.0f;
      currentFade = 1.0f;
      flags |= visible;
    } else {
      currentFade = 0.0f;
      currentDecalFade = 0.0f;
      previousMaxA = 1.0f;
      flags &= ~visible;
    }
  }
  if ((!flag(38) && flag(37) && maxAlpha != 1.0f) || previousMaxA != 1.0f) {
    if (multType == 3 && maxAlpha <= 1.0f) {
      currentFade = maxAlpha;
    } else {
      float step = fadeStep(DAT_146721a04);
      if (maxAlpha > 1.5f) {
        currentFade = maxAlpha - 2.0f;
      } else if (maxAlpha < previousMaxA) {
        float next = previousMaxA - step;
        currentFade = next > maxAlpha ? next : maxAlpha;
      } else {
        float next = previousMaxA + step;
        currentFade = next < maxAlpha ? next : maxAlpha;
      }
    }
    previousMaxA = currentFade;
    return true;
  }
  if (!flag(38) && ((!flag(37) && visibility > DAT_1438c4e50) ||
                    (currentFade > 0.0f && currentFade < 1.0f &&
                     visibility > DAT_1438c4e54))) {
    float next = currentFade + fadeStep(DAT_1438c4e48);
    if (next > 1.0f)
      next = 1.0f;
    currentFade = next;
    if (currentFade >= 1.0f)
      flags |= visible;
  } else if ((flag(37) && (flag(38) || visibility < DAT_1438c4e54)) ||
             (currentFade > 0.0f && currentFade < 1.0f &&
              (flag(38) || visibility < DAT_1438c4e50))) {
    float next = currentFade - fadeStep(DAT_1438c4e4c);
    if (next < 0.0f)
      next = 0.0f;
    currentFade = next;
    if (currentFade <= 0.0f)
      flags &= ~visible;
  }
  return false;
}
}   // namespace f4m_1427d1370

// @f4 0x1427d1660
namespace f4m_1427d1660 {
struct ObjectFlags { unsigned __int64 value; void clear(unsigned __int64 bit) { value &= ~bit; } void set(unsigned __int64 bit) { value |= bit; } };
struct NiAVObject {
    unsigned char transformsAndBound[0x100];
    void* collisionObject;
    ObjectFlags flags;
    void* userData;
    float fadeAmount;
    unsigned char multType;
    unsigned char meshLODFadingLevel;
    unsigned char currentMeshLODLevel;
    unsigned char previousMeshLODLevel;

};

struct NiNode : NiAVObject {
    unsigned char children[0x18];
    unsigned int dirtyState;
    float meshLODFadeAmount;
};
struct BSFadeNode : NiNode {
    unsigned char lightsAndGeometry[0x58];
    float nearDistSqr;
    float farDistSqr;
    float currentFade;
    float currentDecalFade;
    float boundRadius;
    float timeSinceUpdate;
    int frameCounter;
};

extern bool DAT_1438c4e44;
extern bool DAT_1438c4e46;
extern int DAT_1438c4e6c;
extern float DAT_146721b9c;
extern float DAT_1438c4e58;
extern void FUN_1427d1870(BSFadeNode*, float&, float&);

void FUN_1427d1660(BSFadeNode* object, float distance)
{
    const bool animate = object->frameCounter >= DAT_1438c4e6c - 20 && DAT_1438c4e44 && DAT_1438c4e46;
    object->previousMeshLODLevel = object->currentMeshLODLevel;
    object->flags.clear(0x80000000ULL);

    unsigned char desired = object->currentMeshLODLevel;
    if (!DAT_1438c4e46) {
        desired = 3;
    } else if ((object->meshLODFadingLevel == 2 && (object->currentFade == 1.0f || !animate)) || !DAT_1438c4e44) {
        float nearLimit = 0.0f;
        float farLimit = 0.0f;
        FUN_1427d1870(object, nearLimit, farLimit);
        desired = distance > nearLimit ? 1 : distance > farLimit ? 2 : 3;
    }

    if (animate) {
        if (object->meshLODFadingLevel > 2) {
            object->meshLODFadingLevel = 3;
            float meshLODFadeAmount = object->meshLODFadeAmount + DAT_146721b9c / DAT_1438c4e58;
            if (meshLODFadeAmount > 1.0f)
                meshLODFadeAmount = 1.0f;
            object->meshLODFadeAmount = meshLODFadeAmount;
            if (object->meshLODFadeAmount == 1.0f) {
                object->flags.set(0x80000000ULL);
                ++object->currentMeshLODLevel;
                object->meshLODFadingLevel = 2;
            }
        } else if (object->meshLODFadingLevel < 2) {
            object->meshLODFadingLevel = 1;
            float meshLODFadeAmount = object->meshLODFadeAmount - DAT_146721b9c / DAT_1438c4e58;
            if (meshLODFadeAmount < 0.0f)
                meshLODFadeAmount = 0.0f;
            object->meshLODFadeAmount = meshLODFadeAmount;
            if (object->meshLODFadeAmount == 0.0f) {
                object->flags.set(0x80000000ULL);
                object->meshLODFadingLevel = 2;
            }
        } else if (object->previousMeshLODLevel < desired) {
            object->flags.set(0x80000000ULL);
            object->meshLODFadingLevel = 4;
            object->meshLODFadeAmount = 0.0f;
        } else if (object->previousMeshLODLevel > desired) {
            object->flags.set(0x80000000ULL);
            object->meshLODFadingLevel = 0;
            object->meshLODFadeAmount = 1.0f;
            object->currentMeshLODLevel = desired;
        }
    } else {
        object->currentMeshLODLevel = desired;
        object->meshLODFadingLevel = 2;
    }
}
}   // namespace f4m_1427d1660

// @f4 0x1427d1970
namespace f4m_1427d1970 {
struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

struct BSFadeNode
{
    unsigned char pad0[0x108];
    union
    {
        unsigned __int64 m_uFlags;
        struct
        {
            unsigned __int64 unusedBits : 29;
            unsigned __int64 keepMergedBounds : 1;
            unsigned __int64 upperBits : 34;
        };
    };
    unsigned char pad110[0x18];
    void** m_pChildrenBase;
    unsigned char pad130[2];
    unsigned short m_usChildren;
    unsigned char pad134[0x44];
    unsigned int kGeomArraySize;
    unsigned char pad17C[0x30];
    float fTimeSinceUpdate;
};

extern unsigned char DAT_1438c4e44;
extern unsigned __int64 DAT_146721940;

void FUN_141c0f840(void* node);
void FUN_141b99400(BSFadeNode* actor, NiUpdateData* data, unsigned int flags);
void FUN_1427d2950(BSFadeNode* actor);
void FUN_1427d2840(BSFadeNode* actor);
void FUN_1427d28d0(BSFadeNode* actor);

void FUN_1427d1970(BSFadeNode* actor, NiUpdateData* data, unsigned int flags)
{
    ++data->FadeNodeDepth;

    if (DAT_1438c4e44 == 0)
    {
        actor->fTimeSinceUpdate = data->fTime;
        bool visible = 0.0f < data->fTime;
        if (visible)
        {
            if (DAT_146721940 != 0)
                visible = reinterpret_cast<int (*)(BSFadeNode*)>(DAT_146721940)(actor) == 0;
            if (visible)
            {
                void* child = actor->m_usChildren <= 0 ? 0 : actor->m_pChildrenBase[0];
                FUN_141c0f840(child);
            }
        }
    }

    unsigned int third = flags;
    if (data->FadeNodeDepth == 1)
    {
        data->RenderObjects = 0;
        FUN_141b99400(actor, data, third);
        if (((unsigned char)(data->Flags >> 1) & 1) == 0)
        {
            unsigned int count = data->RenderObjects;
            if (count == actor->kGeomArraySize &&
                ((unsigned char)(actor->m_uFlags >> 29) & 1) == 0)
            {
                FUN_1427d2950(actor);
            }
            else if (count != 0)
            {
                FUN_1427d2840(actor);
            }
            else
            {
                FUN_1427d28d0(actor);
                FUN_1427d2950(actor);
            }
        }
    }
    else
    {
        FUN_141b99400(actor, data, third);
    }

    if (data->FadeNodeDepth == 1)
    {
        if (((unsigned char)(data->Flags >> 0x15) & 1) != 0)
            actor->m_uFlags |= 0x200000000ull;
        else
            actor->m_uFlags &= 0xfffffffdffffffffull;
        data->Flags &= 0xffdfffff;
    }
    --data->FadeNodeDepth;
}
}   // namespace f4m_1427d1970

// @f4 0x1427d1cf0
namespace f4m_1427d1cf0 {
extern int32_t DAT_1438c4ea0;
extern float DAT_142c49180;

struct Object
{
    uint8_t pad0[0x198u];
    float fNearDistSqr;
    float fFarDistSqr;
    void FUN_1427d1cf0(float afNearDist, float afFarDist);
};

void Object::FUN_1427d1cf0(float afNearDist, float afFarDist)
{
    float minDist = (float)DAT_1438c4ea0;

    if (afNearDist < minDist)
    {
        float farLimit = 2.0f * minDist;

        this->fNearDistSqr = minDist;

        if (afFarDist < farLimit)
            this->fFarDistSqr = farLimit;
        else
            this->fFarDistSqr = afFarDist;
    }
    else
    {
        this->fNearDistSqr = afNearDist;
        this->fFarDistSqr = afFarDist;
    }
}
}   // namespace f4m_1427d1cf0

// @f4 0x1427d1d50
namespace f4m_1427d1d50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
  NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class NiUpdateData {
public:
  NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
  float fTime;
  void *pCamera;
  unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
};

class NiAVObject {};

class NiCamera {
public:
  char transform[0xa0];
  NiPoint3 kWorldPos;
  char projection[0x194 - 0xac];
  float fLODAdjust;
};

extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);

extern bool DAT_1438c4e44;
extern float DAT_1438c4e18[];
extern float DAT_1438c4e54, DAT_1438c4e64;
extern int DAT_1438c4e6c;

class BSFadeNode : public NiAVObject {
public:
  char transform[0xa0];
  NiPoint3 kWorldPos;
  char worldBound[0xbc - 0xac];
  float fWorldRadius;
  char previousTransform[0x108 - 0xc0];
  struct ObjectFlags {
    unsigned __int64 bits;
    operator unsigned __int64() const { return bits; }
    void operator|=(unsigned __int64 mask) { bits |= mask; }
    void operator&=(unsigned __int64 mask) { bits &= mask; }
  } flags;
  char userData[0x11c - 0x110];
  unsigned char ucMultType;
  char nodeData[0x198 - 0x11d];
  float fNearDistSqr;
  float fFarDistSqr;
  float fCurrentFade;
  float fCurrentDecalFade;
  float fBoundRadius;
  float fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;

  bool flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool CheckFadeRadius(NiCamera *apCamera);
};

// src: PC_PDB_2019 0x1427d1d50
bool BSFadeNode::CheckFadeRadius(NiCamera *apCamera) {
  if (DAT_1438c4e44 && !flag(15)) {
    if (fBoundRadius == 0.0f) {
      NiUpdateData upd;
      FUN_141ba3be0(this, upd);
    }
    unsigned char type = ucMultType;
    float fLODAdjust = apCamera->fLODAdjust;
    NiPoint3 kDiff = kWorldPos - apCamera->kWorldPos;
    float fMult = 1.0f;
    if (type >= 1 && type <= 10)
      fMult = DAT_1438c4e18[type];
    if (type == 6) {
      fCurrentFade = 0.0f;
      fCurrentDecalFade = 0.0f;
      fPreviousMaxA = 1.0f;
      flags &= ~(1ull << 37);
    }
    fBoundRadius = fWorldRadius;
    type = ucMultType;
    if (type == 1 || (type >= 4 && type <= 6))
      goto frame;
    if (fMult > 0.0f) {
      float fDist = kDiff.Length();
      float fScale = fLODAdjust / fMult;
      if (fDist < 0.0f)
        fDist = 0.0f;
      fDist *= fScale;
      float fNear = DAT_1438c4e64 * fNearDistSqr;
      float fFar = DAT_1438c4e64 * fFarDistSqr;
      if (fDist > fFar)
        goto fail;
      if (fDist > fNear) {
        float fFade = 1.0f - (fDist - fNear) / (fFar - fNear);
        if (fFade < DAT_1438c4e54)
          goto fail;
      }
    }
  }
  fPreviousMaxA = 1.0f;
  fCurrentDecalFade = 1.0f;
  fCurrentFade = 1.0f;
  flags |= 1ull << 37;
  return true;
frame:
  iFrameCounter = DAT_1438c4e6c;
fail:
  return false;
}
}   // namespace f4m_1427d1d50

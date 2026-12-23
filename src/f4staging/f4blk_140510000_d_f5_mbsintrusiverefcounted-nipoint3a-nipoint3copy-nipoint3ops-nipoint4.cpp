// src/f4staging/f4blk_140510000_d_f5_mbsintrusiverefcounted-nipoint3a-nipoint3copy-nipoint3ops-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "NiMatrix3.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <math.h>
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x14051d500
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14051d500 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);

extern const __m128 DAT_142c5aed0; // 0, 0, 1, 0
extern const __m128 DAT_142c5af30; // -1, 1, 1, 1

struct RotationMatrix4 {
  __m128 r[4];
};

static __forceinline RotationMatrix4 RotationZ(float afAngle) {
  float fSin;
  float fCos;
  FUN_14018a1b0(&fSin, &fCos, afAngle);

  __m128 vSin = _mm_set_ss(fSin);
  __m128 vCos = _mm_set_ss(fCos);
  vCos = _mm_unpacklo_ps(vCos, vSin);
  RotationMatrix4 M;
  M.r[0] = vCos;
  vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
  vCos = _mm_mul_ps(vCos, DAT_142c5af30);
  M.r[1] = vCos;
  M.r[2] = DAT_142c5aed0;
  M.r[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
  return M;
}

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};

static inline NiMatrix3 multiply(const NiMatrix3 &rotation, const NiMatrix3 &orientation) {
  NiMatrix3 product;
  AxisValue xAxis(loadRow(rotation.m_pEntry[0]));
  AxisValue yAxis(loadRow(rotation.m_pEntry[1]));
  AxisValue zAxis(loadRow(rotation.m_pEntry[2]));
  AxisValue first(loadRow(orientation.m_pEntry[0]));
  // Q14: Name the first row's X contribution before adding Y.
  AxisValue firstX = first.splat<0>() * xAxis;
  _mm_store_ps(product.m_pEntry[0].m_pt,
               (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis);
  AxisValue second(loadRow(orientation.m_pEntry[1]));
  _mm_store_ps(product.m_pEntry[1].m_pt,
               (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
  AxisValue third(loadRow(orientation.m_pEntry[2]));
  _mm_store_ps(product.m_pEntry[2].m_pt,
               (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
  return product;
}
static __forceinline void MakeZRotation(NiMatrix3 &kzrot, float angle) {
  RotationMatrix4 r = RotationZ(angle);
  _mm_store_ps(kzrot.m_pEntry[0].m_pt, r.r[0]);
  _mm_store_ps(kzrot.m_pEntry[1].m_pt, r.r[1]);
  _mm_store_ps(kzrot.m_pEntry[2].m_pt, r.r[2]);
}
class NiAVObject : public NiRefObject {
public:
  char objectData[0x140 - sizeof(NiRefObject)];
  void *collisionObject;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
struct RefMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *beforeRace[4];
  TESRace *(*GetRace)(TESObjectREFR *);
};
static inline RefMethods *Methods(TESObjectREFR *ref) {
  return *reinterpret_cast<RefMethods **>(ref);
}
// GetHandle writes its result through the second argument and returns that address.
extern Handle &FUN_140411410(TESObjectREFR *, Handle &);
inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
class BGSTextureSet;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSImpactData {
public:
  char form[0x68];
  BGSTextureSet *pDecalTextureSet;
  char impact[0x28];
  float minWidth, maxWidth;
};
class TESObjectWEAP {
public:
  struct InstanceData : BSIntrusiveRefCounted {
    virtual ~InstanceData();
    char data[0x58 - 12];
    BGSImpactDataSet *impactSet;
  };
  char weaponData[0x1f0];
  BGSImpactDataSet *impactSet;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *instance;
  ~BGSObjectInstanceT() {
    typename T::InstanceData *old = instance;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
class BGSEquipIndex {
public:
  unsigned value;
};
extern BGSEquipIndex DAT_1458e2998;
class PlayerCharacter : public Actor {};
typedef BGSObjectInstanceT<TESObjectWEAP> EquippedWeapon;
// The hidden instance result follows the actor and precedes the equip index.
extern EquippedWeapon &FUN_140dffd00(const Actor *, EquippedWeapon &, BGSEquipIndex);
extern PlayerCharacter *DAT_145aa4388;
class AvatarCamera {
public:
  char node[0x70];
  NiPoint3A forward;
  char orientation[0x20];
  NiPoint3 position;
};
class SceneGraph {
public:
  char scene[0x140];
  AvatarCamera *camera;
};
extern SceneGraph *DAT_145aa4358;
class TES {
public:
  char state[0x58];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL *GetCurrentCell();
};
extern TES *DAT_145aa4288;
class DECAL_CREATION_DATA {
public:
  NiMatrix3 kProjection;
  NiPoint3A pOrigin, pDirection, pSurfaceNormal;
  Handle hObjRefr;
  NiPointer<NiAVObject> spAVObj;
  void *pClone;
  BGSTextureSet *pTexSet, *pTexSet2;
  int iIndex;
  float fDecalWidth, fDecalHeight, fDecalDepth;
  TESObjectCELL *pParentCell;
  char otherSettings[0xb4 - 0xa0];
  float fDecalEpsilon;
  char color[0xc8 - 0xb8];
  unsigned iBodyParts;
  unsigned char cSubTex;
  char settings[0xf0 - 0xcd];
  DECAL_CREATION_DATA();
};
namespace BGSBodyPartDefs {
enum LIMB_ENUM { NoLimb = -1 };
}
extern BGSMaterialType *FUN_1406039a0(const TESRace *, BGSBodyPartDefs::LIMB_ENUM);
extern BGSImpactData *FUN_1404acde0(BGSImpactDataSet *, const BGSMaterialType *);
extern BGSImpactData *FUN_14034ccc0(const TESObjectWEAP *, unsigned,
                                    const TESObjectWEAP::InstanceData *);
extern BGSImpactData *FUN_1404ace70(BGSImpactDataSet *, unsigned);
extern BGSImpactDataSet *DAT_1459d9a50;
extern void FUN_141c93b60(const NiPoint3A &, NiMatrix3 &);
extern float FUN_141b12f80();
extern float FUN_141b12e50(float, float);
extern void FUN_1403bb610(TESObjectCELL *, DECAL_CREATION_DATA &, bool);
static inline BGSTextureSet *DecalTexture(BGSImpactData *impact) {
  if (impact)
    return impact->pDecalTextureSet;
  return 0;
}
static __forceinline BGSImpactData *GetImpact(TESObjectREFR *apRefObject,
                                              const EquippedWeapon &weapon) {
  if (AsActor(apRefObject)) {
    BGSMaterialType *material =
        FUN_1406039a0(Methods(apRefObject)->GetRace(apRefObject), BGSBodyPartDefs::NoLimb);
    if (weapon.object) {
      BGSImpactDataSet *set =
          weapon.instance ? weapon.instance->impactSet : weapon.object->impactSet;
      if (set)
        return FUN_1404acde0(set, material);
    }
  } else if (weapon.object)
    return FUN_14034ccc0(weapon.object, 0, weapon.instance);
  return 0;
}
struct DecalSelection {
  BGSImpactData *impact;
  BGSTextureSet *texture;
  // Q14: Read the texture before saving the impact for the width range.
  explicit DecalSelection(BGSImpactData *p) {
    texture = DecalTexture(p);
    impact = p;
  }
};
class Script {
public:
  static bool AddDecal(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *,
                       Script *, ScriptLocals *, float &, unsigned &);
};
// src: PC_PDB_2019 0x14051d500
bool Script::AddDecal(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                      ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
  AvatarCamera *camera = DAT_145aa4358->camera;
  DECAL_CREATION_DATA data;
  data.pOrigin = camera->position;
  TESObjectCELL *cell = 0;
  if (apRefObject) {
    cell = apRefObject->pParentCell;
    if (Methods(apRefObject)->Get3D(apRefObject)) {
      NiAVObject *object = Methods(apRefObject)->Get3D(apRefObject);
      EquippedWeapon weapon;
      FUN_140dffd00(DAT_145aa4388, weapon, DAT_1458e2998);
      DecalSelection decal(GetImpact(apRefObject, weapon));
      if (!decal.texture) {
        decal.impact = FUN_1404ace70(DAT_1459d9a50, 0);
        decal.texture = DecalTexture(decal.impact);
      }
      BGSImpactData *impact = decal.impact;
      data.pTexSet = decal.texture;
      if (AsActor(apRefObject))
        for (unsigned part = 1, mask = 1; part <= 26; ++part) {
          mask = _rotl(mask, 1);
          data.iBodyParts |= mask;
        }
      data.iIndex = -1;
      NiPoint3 direction = camera->forward;
      if (!object->collisionObject && !AsActor(apRefObject))
        direction = -direction;
      NiMatrix3 rot, kzrot;
      __declspec(align(16)) NiPoint3A axis(direction);
      FUN_141c93b60(axis, rot);
      MakeZRotation(kzrot, -FUN_141b12f80());
      data.kProjection = multiply(rot, kzrot);
      data.cSubTex = static_cast<unsigned char>(floorf(FUN_141b12e50(0, 4)));
      data.fDecalWidth = data.fDecalHeight =
          FUN_141b12e50(impact ? impact->minWidth : 1.0f, impact ? impact->maxWidth : 1.0f);
      data.pDirection = direction;
      data.fDecalDepth = 1000.0f;
      data.fDecalEpsilon = 90.0f;
      if (!object->collisionObject && !AsActor(apRefObject))
        data.spAVObj = Methods(apRefObject)->Get3D(apRefObject);
      else {
        Handle handle;
        data.hObjRefr = FUN_140411410(apRefObject, handle);
      }
      FUN_1403bb610(cell, data, true);
    }
  } else if (DAT_145aa4288->pInteriorCell)
    cell = DAT_145aa4288->GetCurrentCell();
  return true;
}
}   // namespace f4m_14051d500
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

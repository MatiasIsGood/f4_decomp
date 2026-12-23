#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint2.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>

class NiNode;
class NiAVObject;
class ExtraDataList;
class BGSKeyword;
class hknpBSWorld;
class bhkWorld {
public:
  char state[0x60];
  hknpBSWorld *spWorldNP;
};
class TESObjectCELL {
public:
  char form[0x48];
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  ExtraDataList *GetExtraList() const { return spExtraList.pPtr; }
};
class TESObjectLAND {
public:
  NiPoint2 GetMinMaxLandHeight();
};
extern const float DAT_142c8692c;
extern float DAT_1459d6ff8;
extern const __m128 DAT_142c66b00;
class TESWaterForm {
public:
  char form[0x210];
  NiPoint3 kLinearVelocity, kAngularVelocity;
};
class TESBoundObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
};
class TESObjectACTI : public TESBoundObject {
public:
  char activator[0x140 - sizeof(TESBoundObject)];
  unsigned short flags;
};
// The keyword interface invokes slot one with a keyword and a null context.
class KeywordForm {
public:
  struct Methods {
    void *destructor;
    bool (*HasKeyword)(KeywordForm *, BGSKeyword *, void *);
  } *methods;
};
class BGSDefaultObjectManager {
public:
  char forms[0x7c0];
  BGSKeyword *waterKeyword;
};
class CFilter {
public:
  unsigned filter;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *slots[0x2e];
    void (*AddToWorld)(bhkNPCollisionObject *, bhkWorld &);
    void *next;
    bool (*SetCollisionFilterInfo)(bhkNPCollisionObject *, CFilter);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
namespace BGSWaterCollisionManager {
class BGSWaterUpdateI {
public:
  char state[0x30];
  TESWaterForm *pWaterType;
};
class AutoWater : public BGSWaterUpdateI {
public:
  char currents[0x80 - sizeof(BGSWaterUpdateI)];
  hkAabb Aabb;
};
class bhkPlaceableWater : public BGSWaterUpdateI {
public:
  char state[0x78 - sizeof(BGSWaterUpdateI)];
};
} // namespace BGSWaterCollisionManager
using namespace BGSWaterCollisionManager;
static inline bool EqualBounds(const hkAabb &a, const hkAabb &b) {
  return (_mm_movemask_ps(_mm_and_ps(_mm_cmpeq_ps(a.m_max.m_quad, b.m_max.m_quad),
                                     _mm_cmpeq_ps(a.m_min.m_quad, b.m_min.m_quad))) &
          7) == 7;
}
namespace BSCurrent {
class ActionArray;
class Action {
public:
  enum TYPE { Velocity };
  __m128 linear, angular;
};
} // namespace BSCurrent
using BSCurrent::Action;
using BSCurrent::ActionArray;
extern __declspec(thread) bool DAT_146a8d539;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  void restore() { DAT_146a8c9c0 = previous; }
};
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner->spWorldNP;
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void release() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
extern AutoWater *FUN_1403b8e00(const TESObjectCELL *);
// Each constructor takes the allocated storage first and returns the initialized object.
extern AutoWater *FUN_1407d8950(void *, const hkAabb &, bhkWorld &);
extern bhkPlaceableWater *FUN_1407d8500(void *, bhkNPCollisionObject *);
extern Action *FUN_141ca9d80(const ActionArray *, Action::TYPE, Action *);
struct FindCollision {
  bhkNPCollisionObject *&result;
  FindCollision(bhkNPCollisionObject *&p) : result(p) {}
};
// The visitor captures the address of the collision object output.
extern void FUN_140423f60(NiAVObject *, const FindCollision &);
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern class NiNode *FUN_1403b30f0(TESObjectCELL const *self);
extern float FUN_1403b4d40(TESObjectCELL *self);
extern class TESObjectLAND *FUN_1403b1530(TESObjectCELL *self);
extern void FUN_1403b10f0(TESObjectCELL const *self, float &arX, float &arY);
extern void *FUN_1404271f0(unsigned __int64 blocksize);
extern void FUN_140099d50(ExtraDataList *self, BGSWaterUpdateI *apWater);
extern void FUN_1403b8dc0(TESObjectCELL *self, AutoWater *apWater);
extern ActionArray *FUN_14009a1a0(ExtraDataList *self, bool abCreate,
                                  unsigned int auiCreateSize);
extern Action *FUN_141ca9a90(ActionArray *self, union __m128 const &arLinear,
                             union __m128 const &arAngular);
extern void FUN_141ca8de0(union __m128 const &arVel, union __m128 &arDest);
extern void FUN_1407d79f0(BGSWaterUpdateI *self, ActionArray *apCurrents);
extern BGSWaterUpdateI *FUN_140099e90(ExtraDataList const *self);
extern class NiAVObject *FUN_140405e50(TESObjectREFR const *self);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern void FUN_1403b8bb0(TESObjectCELL *self, BGSWaterUpdateI &arWater);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
// The motion preset travels as a 32-bit argument.
extern void FUN_141d7ebe0(bhkNPCollisionObject const *self, int aeType);
static inline __m128 Vector(float x, float y, float z) {
  __declspec(align(16)) float components[4] = {x, y, z, 0.0f};
  return _mm_load_ps(components);
}

// TESObjectREFR::InitHavokForPlaceableWater takes the reference in the first argument.
// The shared class lacks this member declaration.
// src: PC_PDB_2019 0x140405ee0
void InitHavokForPlaceableWater(TESObjectREFR *self) {
  TESObjectCELL *cell = self->pParentCell;
  if (!cell)
    return;
  bhkWorld *world = FUN_1403b49a0(cell);
  unsigned char autoWater;
  if (self->IsWater()) {
    TESObjectACTI *activator = static_cast<TESObjectACTI *>(self->data.pObjectReference);
    autoWater = (static_cast<unsigned char>(activator->flags) >> 2) & 1;
  } else {
    autoWater = 0;
  }
  if (!world)
    return;
  TESWaterForm *water = self->data.pObjectReference->GetWaterType();
  if (autoWater) {
    MemoryContext context(0x37);
    FUN_1403b30f0(cell);
    float height = FUN_1403b4d40(cell);

    float depth = fabsf(height - FUN_1403b1530(cell)->GetMinMaxLandHeight().x) * 0.5f;
    hkVector4f hkmax;
    hkmax.m_quad.m128_f32[0] = 2048.0f * DAT_1459d6ff8;
    hkmax.m_quad.m128_f32[1] = 2048.0f * DAT_1459d6ff8;
    hkmax.m_quad.m128_f32[2] = depth * DAT_1459d6ff8;
    hkmax.m_quad.m128_f32[3] = 0.0f;
    hkVector4f hkmin;
    hkmin.m_quad = _mm_mul_ps(DAT_142c66b00, hkmax.m_quad);
    NiPoint3 loc;
    FUN_1403b10f0(cell, loc.x, loc.y);
    loc.x += DAT_142c8692c;
    loc.y += DAT_142c8692c;
    loc.z = height - depth;
    hkVector4f center;
    center.m_quad = Vector(loc.x * DAT_1459d6ff8, loc.y * DAT_1459d6ff8, loc.z * DAT_1459d6ff8);
    hkmin.add(center);
    hkmax.add(center);
    hkAabb aabb(hkmin, hkmax);
    if (!FUN_1403b8e00(self->pParentCell) ||
        !EqualBounds(FUN_1403b8e00(self->pParentCell)->Aabb, aabb)) {
      void *memory = FUN_1404271f0(sizeof(AutoWater));
      AutoWater *plane = memory ? FUN_1407d8950(memory, aabb, *world) : 0;
      FUN_140099d50(self->spExtraList.pPtr, plane);
      FUN_1403b8dc0(self->pParentCell, plane);
      plane->pWaterType = water;
      ActionArray *actions = FUN_14009a1a0(self->pParentCell->GetExtraList(), false, 1024);
      if (!(NiPoint3(water->kLinearVelocity) == NiPoint3::ZERO &&
            NiPoint3(water->kAngularVelocity) == NiPoint3::ZERO)) {
        __m128 linear;
        linear.m128_f32[0] = water->kLinearVelocity.x;
        linear.m128_f32[1] = water->kLinearVelocity.y;
        linear.m128_f32[2] = water->kLinearVelocity.z;
        linear.m128_f32[3] = 0.0f;
        __m128 angular;
        angular.m128_f32[0] = water->kAngularVelocity.x;
        angular.m128_f32[1] = water->kAngularVelocity.y;
        angular.m128_f32[2] = water->kAngularVelocity.z;
        angular.m128_f32[3] = 0.0f;
        if (!actions) {
          actions = FUN_14009a1a0(self->pParentCell->GetExtraList(), true, 6);
          FUN_141ca9a90(actions, linear, angular);
        } else {
          Action *action = FUN_141ca9d80(actions, Action::Velocity, 0);
          if (action) {
            __m128 lastAngular = action->angular;
            const __m128 zero = _mm_setzero_ps();
            if (_mm_movemask_ps(_mm_cmpeq_ps(action->linear, zero)) == 15)
              FUN_141ca8de0(linear, action->linear);
            if (_mm_movemask_ps(_mm_cmpeq_ps(lastAngular, zero)) == 15)
              FUN_141ca8de0(angular, action->angular);
          }
        }
      }
      FUN_1407d79f0(plane, actions);
    }
    context.restore();
  } else if (!FUN_140099e90(self->spExtraList.pPtr)) {
    MemoryContext context(0x37);
    NiAVObject *root = FUN_140405e50(self);
    bhkNPCollisionObject *pcolObj = 0;
    FUN_140423f60(root, FindCollision(pcolObj));
    if (pcolObj) {
      WorldLock lock(world);
      pcolObj->methods->AddToWorld(pcolObj, *world);
      void *memory = FUN_1400030d0(sizeof(bhkPlaceableWater));
      bhkPlaceableWater *plane = memory ? FUN_1407d8500(memory, pcolObj) : 0;
      FUN_140099d50(self->spExtraList.pPtr, plane);
      FUN_1403b8bb0(self->pParentCell, *plane);
      plane->pWaterType = water;
      FUN_1407d79f0(plane, FUN_14009a1a0(self->spExtraList.pPtr, false, 1024));
      BGSKeyword *keyword = FUN_14006b2a0().waterKeyword;
      KeywordForm *keywords =
          reinterpret_cast<KeywordForm *>(static_cast<IKeywordFormBase *>(self));
      if (keywords->methods->HasKeyword(keywords, keyword, 0))
        FUN_141d7ebe0(pcolObj, 2);
      CFilter bodyFilter = pcolObj->GetCollisionFilterInfo();
      bodyFilter.filter = (bodyFilter.filter & 0xffffu) | 0x20000u;
      pcolObj->methods->SetCollisionFilterInfo(pcolObj, bodyFilter);
      lock.release();
    }
    context.restore();
  }
}

// src/f4staging/f4blk_140480000_7_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x1404877b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1404877b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *m_pObject;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

static __forceinline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
  row.v.x = x;
  row.v.y = y;
  row.v.z = z;
  row.v.w = w;
}
static __forceinline void assignRow(NiPoint4 &row, const NiPoint4 &in) {
  setRow(row, in.v.x, in.v.y, in.v.z, in.v.w);
}
static __forceinline void assignRotation(NiMatrix3 &dest, const NiMatrix3 &source) {
  for (int i = 0; i < 3; ++i)
    assignRow(dest.m_pEntry[i], source.m_pEntry[i]);
}
static __forceinline void assignTransform(NiTransform &dest, const NiTransform &source) {
  assignRotation(dest.m_Rotate, source.m_Rotate);
  dest.m_Translate = source.m_Translate;
  dest.m_fScale = source.m_fScale;
}
// Both setters receive the resolved reference as their first argument.
extern void FUN_14040c060(TESObjectREFR *, const NiPoint3 &);
extern void FUN_14040bf90(TESObjectREFR *, float);
// The reference exposes this query through virtual slot 88.
static inline bool canUpdate(TESObjectREFR *ref) {
  typedef bool (*Query)(TESObjectREFR *);
  return (*reinterpret_cast<Query **>(ref))[0x58](ref);
}
static __forceinline NiTransform worldWithoutScale(const NiTransform &world) {
  NiTransform trans;
  trans.m_fScale = 1.0f;
  trans.m_Translate = world.m_Translate;
  for (int i = 0; i < 3; ++i) {
    NiPoint4 &row = trans.m_Rotate.m_pEntry[i];
    const NiPoint4 &source = world.m_Rotate.m_pEntry[i];
    row.v.y = source.v.y;
    row.v.x = source.v.x;
    row.v.w = source.v.w;
    row.v.z = source.v.z;
  }
  return trans;
}
class NiAVObject : public NiRefObject {
public:
  char objectState[0x20];
  NiTransform local, world;
};
class NiUpdateData;
class bhkNPCollisionObject : public NiRefObject {
public:
  bool GetTransform(hkTransformf &) const;
};
extern const __m128 DAT_142c49380, DAT_142c49390, DAT_1459d9670;

class NiTimeController : public NiRefObject {
public:
  char controllerState[0x28];
  NiAVObject *target;
  NiTimeController *nextController;
  virtual void Update(NiUpdateData &);
};
namespace TESObjectREFRSync {
class REFRSyncController : public NiTimeController {
public:
  ObjectRefHandle hTarget, hSource;
  NiPointer<NiAVObject> spSourceObject;
  NiPointer<bhkNPCollisionObject> spSource;
  NiTransform ExtraTrans;
  bool bSyncTranslation;
  virtual void Update(NiUpdateData &);
};
} // namespace TESObjectREFRSync

// src: PC_PDB_2019 0x1404877b0
void TESObjectREFRSync::REFRSyncController::Update(NiUpdateData &arUpdateData) {
  NiPointer<TESObjectREFR> spref;
  FUN_14000ab60(hTarget, spref);
  NiPointer<TESObjectREFR> spsource;
  FUN_14000ab60(hSource, spsource);
  TESObjectREFR *ref = spref.m_pObject;
  if (ref && canUpdate(ref)) {
    NiAVObject *object = target;
    // This update assumes a collision source or scene object supplies the transform.
    NiTransform newTrans;
    newTrans.m_fScale = 1.0f;
    if (spSource.m_pObject) {
      NiTransform rbTrans;
      rbTrans.m_fScale = 1.0f;
      hkTransformf hktrans;
      spSource.m_pObject->GetTransform(hktrans);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[0]) =
          _mm_and_ps(hktrans.getRotation().getColumn<0>().m_quad, DAT_142c49380);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[1]) =
          _mm_and_ps(hktrans.getRotation().getColumn<1>().m_quad, DAT_142c49380);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[2]) =
          _mm_and_ps(hktrans.getRotation().getColumn<2>().m_quad, DAT_142c49380);
      __m128 *pos = reinterpret_cast<__m128 *>(&rbTrans.m_Translate);
      const __m128i converted = _mm_or_si128(
          _mm_castps_si128(_mm_and_ps(*pos, DAT_142c49390)),
          _mm_castps_si128(_mm_mul_ps(hktrans.getTranslation().m_quad, DAT_1459d9670)));
      *pos = _mm_load_ps(reinterpret_cast<const float *>(&converted));
      assignTransform(newTrans, rbTrans * ExtraTrans);
    } else if (spSourceObject.m_pObject) {
      const NiTransform &world = spSourceObject.m_pObject->world;
      assignTransform(newTrans, worldWithoutScale(world) * ExtraTrans);
    }
    if (bSyncTranslation)
      object->local.m_Translate = newTrans.m_Translate;
    assignRotation(object->local.m_Rotate, newTrans.m_Rotate);
    FUN_14040c060(ref, newTrans.m_Translate);
    NiPoint3 rot;
    newTrans.m_Rotate.ToEulerAnglesXYZ(rot.x, rot.y, rot.z);
    FUN_14040bf90(ref, rot.z);
  }
}
}   // namespace f4m_1404877b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

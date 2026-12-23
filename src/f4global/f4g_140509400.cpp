#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define HK_MASKTOCMP_F DAT_142c9a2c0
extern "C" { extern __declspec(align(16)) const int DAT_142c9a2c0[16*4]; }
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "NiPoint3.h"

class hknpBSWorld : public hkReferencedObject {};
class CFilter {
public:
  union {
    unsigned uiFilter;
    struct {
      unsigned short flags, group;
    } parts;
  };
  CFilter() {}
  CFilter(unsigned layer, unsigned short group) {
    uiFilter = (unsigned(group) << 16) | layer;
  }
};

extern void FUN_140105f20(void *, CFilter, const NiPoint3 &, const NiPoint3 &);
class bhkPickData {
public:
  char npCastQuery[0x60];
  hkVector4f position, normal;
  char pad0[0xa8 - 0x80];
  unsigned shapeKey;
  char pad1[0xc0 - 0xac];
  char spCastWorld[8];
  unsigned __int64 CustomCollideLayers;
  char pad2[0xe0 - 0xd0];
  bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo) {
    FUN_140105f20(this, aiFilter, arFrom, arTo);
  }
  __forceinline ~bhkPickData() {
    reinterpret_cast<hkRefPtr<const hknpBSWorld> *>(spCastWorld)->~hkRefPtr();
  }
};
class NiPoint3A : public NiPoint3 {
public:
  float w;
};
struct NiMatrix3 {
  float m[3][4];
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, DAT_1438cce04;
extern void FUN_141b0f450(char *, unsigned *);
class ExtraDataList;
extern void FUN_140080790(ExtraDataList *);
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle() : value(DAT_1438cce04) {}
  ObjectRefHandle(const ObjectRefHandle &o) : value(o.value) {}
};
// ExtraDataList::SetAshPileRef: the by-value handle class is passed as the address of the caller's copy
class ExtraDataList;
extern void FUN_14008db60(ExtraDataList *, const ObjectRefHandle &);
class ExtraDataList {
public:
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount)) {
      FUN_140080790(this);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      DAT_1438cc980.Deallocate(this, false);
    }
  }
};
struct RefCount {
  virtual void destroy();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR;
class TESWorldSpace;
class TESObjectCELL;
class TESBoundObject;
struct ReferenceMethods {
  void *formOperations[13];
  void (*AddChange)(TESObjectREFR *, unsigned);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char form[8];
  unsigned formFlags;
  char form2[6];
  unsigned char formType;
  char form3[5];
  RefCount references;
  char services[136];
  TESObjectCELL *pParentCell;
  struct Placement {
    NiPoint3 angle;
    float angleW;
    NiPoint3 location;
  } data;
  char loadedData[36];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {};
extern ObjectRefHandle FUN_14000a8a0(TESObjectREFR *);
static __forceinline ObjectRefHandle GetHandle(TESObjectREFR *apRef) {
  if (apRef && !(apRef->references.count & 0x3ff))
    return ObjectRefHandle();
  return FUN_14000a8a0(apRef);
}
extern bool FUN_1404e37d0(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...);
extern bool FUN_140d71fa0(const Actor *, bool);
extern bool FUN_14000ac90(const ObjectRefHandle &, TESObjectREFR *&);
extern void FUN_1403f3890(TESObjectREFR *, bool);
extern void FUN_1403f4e00(TESObjectREFR *, bool);
extern void FUN_1401547a0(TESObjectREFR *, unsigned short, bool);
extern TESWorldSpace *FUN_14040f290(TESObjectREFR *);
extern bool FUN_141d72fd0(const bhkPickData *);
struct hknpBody {
  char pad[0x48];
  void *shape;
};
extern const hknpBody *FUN_141d72c70(const bhkPickData *);
extern unsigned FUN_141d8c310(const void *, unsigned);
extern bool FUN_141d8f650(unsigned);
extern void FUN_141c93da0(const NiPoint3A &, NiMatrix3 &);
extern bool FUN_141b906a0(const NiMatrix3 *, float &, float &, float &);
extern bool FUN_14248f360(void *, void *, NiPoint3 &);
extern void FUN_1424891c0(void *);
class BSPathingLocation {
public:
  ~BSPathingLocation() { FUN_1424891c0(this); }
  char data[0x30];
};
class Pathing {
public:
  BSPathingLocation FUN_140768620(const TESObjectREFR *);
};
class TES;
extern void *FUN_1400fbe70(TES *, bhkPickData &);
struct NEW_REFR_DATA {
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 location, direction;
  TESBoundObject *object;
  TESObjectCELL *interior;
  TESWorldSpace *world;
  TESObjectREFR *reference;
  void *addPrimitive;
  void *additionalData;
  struct ExtraOwner {
    ExtraDataList *ptr;
    ~ExtraOwner() {
      if (ptr)
        ptr->release();
    }
  } extra;
  void *instanceFilter;
  void *modExtra;
  unsigned short maxLevel;
  bool forcePersist, clearStillLoadingFlag, initializeScripts,
      initiallyDisabled;
};
class TESDataHandler {
public:
  ObjectRefHandle FUN_1401140b0(NEW_REFR_DATA &);
};
extern TES *DAT_145aa4288;
extern Pathing *DAT_1458cd038;
extern TESDataHandler *DAT_1458cf080;
extern TESBoundObject *DAT_1459d6f78, *DAT_1459d6f80;
extern float DAT_1436f0e18;
static __forceinline TESObjectREFR *GetSmartPointer(const ObjectRefHandle &h) {
  TESObjectREFR *p = 0;
  FUN_14000ac90(h, p);
  return p;
}
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr(TESObjectREFR *p) : ptr(p) {}
  ~RefPtr() { if (ptr) ptr->references.release(); }
  TESObjectREFR *operator->() const { return ptr; }
  operator TESObjectREFR *() const { return ptr; }
};
// Q14: the scalar SSE multiply keeps the scale as the destination operand
static __forceinline float ScaledComponent(float fScale,
                                           const hkSimdFloat32 &component) {
  return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(fScale), component.m_real));
}
class Script {
public:
  static bool AttachAshPileFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};
// src: PC_PDB_2019 0x140509400
bool Script::AttachAshPileFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  ObjectRefHandle ahRefObject;
  ahRefObject = GetHandle(apRefObject);
  int iparam = 0;
  if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &iparam))
    return false;
  if (!apRefObject)
    return true;
  Actor *pActor =
      apRefObject->formType == 0x41 ? static_cast<Actor *>(apRefObject) : 0;
  if (!pActor || FUN_140d71fa0(pActor, false))
    return true;
  NiPoint3 rotation(0, 0, apRefObject->data.angle.z);
  NiPoint3 loc = apRefObject->data.location;
  NiPoint3 from(loc.x, loc.y, loc.z + 32.0f);
  NiPoint3 to(loc.x, loc.y, loc.z - 256.0f);
  bool bHit = false;
  bhkPickData pd(CFilter(0u, 6), from, to);
  pd.CustomCollideLayers = 0x802280a;
  FUN_1400fbe70(DAT_145aa4288, pd);
  if (FUN_141d72fd0(&pd)) {
    unsigned mat =
        FUN_141d8c310(FUN_141d72c70(&pd)->shape,
                      pd.shapeKey);
    NiPoint3 hitNormal;
    if (FUN_141d8f650(mat)) {
      BSPathingLocation location = DAT_1458cd038->FUN_140768620(apRefObject);
      FUN_14248f360(DAT_1458cd038, &location, hitNormal);
    } else {
      hitNormal.x = ScaledComponent(DAT_1436f0e18, pd.normal.getComponent(0));
      hitNormal.y = ScaledComponent(DAT_1436f0e18, pd.normal.getComponent(1));
      hitNormal.z = DAT_1436f0e18 * pd.normal.getComponent(2).getReal();
    }
    NiPoint3A normal;
    normal.x = hitNormal.x;
    normal.y = hitNormal.y;
    normal.z = hitNormal.z;
    NiMatrix3 rot;
    FUN_141c93da0(normal, rot);
    FUN_141b906a0(&rot, rotation.x, rotation.y, rotation.z);
    bHit = true;
    loc.x = pd.position.getComponent(0).getReal() * DAT_1436f0e18;
    loc.y = pd.position.getComponent(1).getReal() * DAT_1436f0e18;
    loc.z = pd.position.getComponent(2).getReal() * DAT_1436f0e18;
  }
  TESBoundObject *pashpile = iparam == 2 ? DAT_1459d6f80 : DAT_1459d6f78;
  TESObjectCELL *cell = apRefObject->pParentCell;
  TESWorldSpace *world = FUN_14040f290(apRefObject);
  NEW_REFR_DATA refData;
  refData.location = loc;
  refData.direction = rotation;
  refData.object = pashpile;
  refData.interior = cell;
  refData.world = world;
  refData.reference = 0;
  refData.addPrimitive = 0;
  refData.additionalData = 0;
  refData.extra.ptr = 0;
  refData.instanceFilter = 0;
  refData.modExtra = 0;
  refData.maxLevel = 0;
  refData.forcePersist = false;
  refData.clearStillLoadingFlag = true;
  refData.initializeScripts = true;
  refData.initiallyDisabled = false;
  RefPtr spashpile(GetSmartPointer(DAT_1458cf080->FUN_1401140b0(refData)));
  FUN_1403f3890(spashpile, !bHit);
  spashpile->formFlags |= 0x8000000;
  FUN_1403f4e00(spashpile, true);
  FUN_1401547a0(spashpile, 0x40, true);
  ObjectRefHandle hCopy = ahRefObject;
  FUN_14008db60(spashpile->spExtraList, hCopy);
  FUN_14008db60(apRefObject->spExtraList, GetHandle(spashpile));
  spashpile->methods->AddChange(spashpile, 0x80000000);
  apRefObject->methods->AddChange(apRefObject, 0x80000000);
  return true;
}

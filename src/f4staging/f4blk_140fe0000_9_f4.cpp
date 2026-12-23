// src/f4staging/f4blk_140fe0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fe9340
namespace f4m_140fe9340 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formState[18];
  unsigned char formType;
  char formTail[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
  char otherData[0x110 - 0xdc];
  void SetLocationOnReference(const NiPoint3 &);
};

class BGSProjectile {
public:
  char formState[192];
  unsigned typeAndFlags;
  bool IsBeamLike() const { return (typeAndFlags & 0x7f0000) == 0x400000; }
};
class Projectile : public TESObjectREFR {
public:
  class ImpactData {
  public:
    NiPoint3 location;
    char impactState[20];
    BSPointerHandle<TESObjectREFR> collidee;
  };
  struct ImpactArray : BSTArrayHeapAllocator, BSTArrayBase {
    ImpactData *first() const {
      if (!size)
        return 0;
      return static_cast<ImpactData *>(data);
    }
  } ImpactsA;
  char trajectory[0x1ac - 0x128];
  BSPointerHandle<TESObjectREFR> hDesiredTarget;
  char movement[0x220 - 0x1b0];
  float fRange;
  char travel[0x254 - 0x224];
  float fDistanceMoved;
  char state[8];
  unsigned __int64 uiFlags;
  BGSProjectile *GetProjectileBase() const;
  const ImpactData *GetImpactData() const;
  void AimAtPoint(const NiPoint3 &);
  void Move(const NiPoint3 &, const NiPoint3 &);
  void Move(float);
  void RemoveImpacts();
};
class NiAVObject {
public:
  char transformData[160];
  NiPoint3 translate;
};
class Actor : public TESObjectREFR {};
extern Actor *DAT_145aa4388;
extern unsigned DAT_1458e2998;
extern void FUN_1410b2710(TESObjectREFR *, float, NiPoint3 &);
extern NiAVObject *FUN_140d979b0(const Actor *, unsigned);
extern int FUN_140daa520(Actor *, Actor *, int);
struct ActorMethods {
  void *previous[275];
  NiPoint3 *(*GetLOSLocation)(Actor *, NiPoint3 *, int);
};
namespace VATSUtils {
// src: PC_PDB_2019 0x140fe9340
void SimulatePredictionProjectile(Projectile &arProjectile,
                                  NiPointer<TESObjectREFR> &aspCollidedRef) {
  float elapsed = 0;
  if (arProjectile.GetProjectileBase()->IsBeamLike()) {
    NiPoint3 ptfrom = DAT_145aa4388->location;
    if (!(ptfrom.z >= arProjectile.location.z))
      ptfrom.z = arProjectile.location.z;
    arProjectile.Move(ptfrom, arProjectile.location);
  }
  const Projectile::ImpactData *impact = arProjectile.ImpactsA.first();
  if (!(arProjectile.uiFlags & 1)) {
    while (!impact && arProjectile.fDistanceMoved <= arProjectile.fRange &&
           !(elapsed >= 10.0f)) {
      if (arProjectile.hDesiredTarget.uiHandle) {
        NiPoint3 targetLoc = DAT_145c08da0;
        BSPointerHandleSmartPointer<TESObjectREFR> sptarget(
            arProjectile.hDesiredTarget);
        FUN_1410b2710(sptarget.pObject, elapsed, targetLoc);
        arProjectile.AimAtPoint(targetLoc);
      }
      arProjectile.Move(0.033f);
      impact = arProjectile.GetImpactData();
      elapsed += 0.033f;
    }
  }
  if (impact) {
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(impact->collidee,
                                                       aspCollidedRef);
    if (aspCollidedRef.pObject) {
      arProjectile.RemoveImpacts();
      if (arProjectile.GetProjectileBase()->IsBeamLike()) {
        NiAVObject *node = FUN_140d979b0(DAT_145aa4388, DAT_1458e2998);
        if (node) {
          NiPoint3 testLocFrom3rdP = node->translate;
          NiPoint3 collideeAnticipatedLoc = DAT_145c08da0;
          Actor *actor = aspCollidedRef.pObject->formType == 65
                             ? static_cast<Actor *>(
                                   static_cast<TESObjectREFR *>(aspCollidedRef))
                             : 0;
          if (actor) {
            NiPoint3 location;
            int kind = FUN_140daa520(DAT_145aa4388, actor, 3);
            collideeAnticipatedLoc =
                *(*reinterpret_cast<ActorMethods **>(actor))
                     ->GetLOSLocation(actor, &location, kind);
          } else
            collideeAnticipatedLoc = impact->location;
          arProjectile.SetLocationOnReference(testLocFrom3rdP);
          arProjectile.Move(testLocFrom3rdP, collideeAnticipatedLoc);
          impact = arProjectile.ImpactsA.first();
          if (impact) {
            NiPointer<TESObjectREFR> spcollideeFrom3rdP;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
                GetSmartPointer(impact->collidee, spcollideeFrom3rdP);
            if (spcollideeFrom3rdP.pObject &&
                spcollideeFrom3rdP.pObject != aspCollidedRef.pObject) {
              NiPointer<TESObjectREFR> old;
              old.pObject = aspCollidedRef.pObject;
              if (old.pObject)
                aspCollidedRef.pObject = 0;
            }
            arProjectile.RemoveImpacts();
          }
        }
      }
    }
  }
}
} // namespace VATSUtils
}   // namespace f4m_140fe9340

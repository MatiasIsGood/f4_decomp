// src/f4staging/f4blk_1410c0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1410cdf70
namespace f4m_1410cdf70 {
class Actor;
class HandleManager;
class TESObjectREFR;
class TESBoundObject;
class BGSLoadedReferenceCollection;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern NiPoint3 DAT_145c08da0;
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void CallDeleteThis() throw() { DeleteThis(); }
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      CallDeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned flags;
  bool IsFlagSet(unsigned bit) const { return ((flags >> bit) & 1u) != 0; }
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool operator==(const BSPointerHandle &h) const {
    return this->value == h.value;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

struct BSIntrusiveRefCounted {
  volatile long refCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  static void Destroy(T *p) throw() { delete p; }
  static void Release(T *p) throw() {
    if (p && !_InterlockedDecrement(&p->refCount))
      Destroy(p);
  }
  ~BSTSmartPointer() throw() { Release(ptr); }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy) throw();
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  const T *get() const { return static_cast<const T *>(pObject); }
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData = 0)
      : BGSObjectInstance(apObject, apInstanceData) {}
};

class CombatAcquireObject {
public:
  ObjectHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  CombatAcquireObject()
      : Object(0, 0), fRadius(-1.0f), Location(DAT_145c08da0),
        fAngle(-3.402823466e+38f) {}
  CombatAcquireObject(const ObjectHandle &ahRef, float afRadius,
                      const BGSObjectInstance &arObject)
      : hRef(ahRef), Object(arObject), fRadius(afRadius),
        Location(DAT_145c08da0), fAngle(-3.402823466e+38f) {}
  bool IsValid() const { return hRef.value != 0; }
};

class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};

class TESAmmo : public TESForm {};
class CombatInventory {
public:
  bool HasItem(const BGSObjectInstance &) const throw();
};
class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char pad20[0x198 - 0x20];
  InstanceData weaponData;
  char remainingWeaponData[0x2cf - 0x208];
  signed char weaponType;
  TESAmmo *GetAmmo(const InstanceData *apData) const {
    return apData ? apData->pAmmo : weaponData.pAmmo;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  NiPoint3A Rotation;
  NiPoint3A Location;
  TESForm *pObjectReference;
  char extraState[0x100 - 0xe8];
  class ExtraDataList *extraList;

  BGSWorldLocation FUN_14040bcb0() const throw();
  ObjectHandle FUN_140411410() throw();
  float FUN_1404083b0() const throw();
};

class Actor : public TESObjectREFR {
public:
  char pad110[0x2d0 - 0x110];
  unsigned uiFlags;
  bool IsTeammate() const { return (uiFlags >> 26) & 1; }
};

struct FindObjectData {
  ObjectHandle hRef;
  char pad04[0x14];
  float fDistanceSquared;
  unsigned pad1c;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return begin()[i]; }
};
extern void FUN_14037c320(void *self) throw();
extern void FUN_140379cd0(void *self, TESForm *apForm, TESObjectREFR *apRef,
                          const NiPoint3 &arLocation, float afRadius) throw();
class FindObjectIterator {
public:
  __forceinline FindObjectIterator(TESForm *apForm, TESObjectREFR *apRef,
                                   const NiPoint3 &arLocation, float afRadius) {
    FUN_140379cd0(this, apForm, apRef, arLocation, afRadius);
  }
  ~FindObjectIterator() throw() { FUN_14037c320(&ObjectArray); }
  char iteratorState[0x20];
  BSScrapArray<FindObjectData> ObjectArray;
  NiPoint3 SearchCenter;
  float fSearchRadius;
};

class CombatController {
public:
  char pad00[0x48];
  void *pTarget;
  CombatInventory *pInventory;
  CombatInventory *GetInventory() const { return pInventory; }
};
extern void FUN_14037a500(BGSLoadedReferenceCollection *self,
                          FindObjectIterator &arIterator,
                          unsigned auiFindFlags) throw();
extern bool FUN_14103e7a0(const CombatInventory *self,
                          const BGSObjectInstance &arItem) throw();
extern float FUN_14103f760(const CombatInventory *self,
                           const BGSObjectInstance &arItem,
                           TESForm *apSecondaryItem) throw();
extern BGSLoadedReferenceCollection *DAT_1459d64c8;
extern float DAT_143724aa0;
extern float DAT_143724a70;
extern float DAT_143724ae8;

class CombatRange {
public:
  float fMinRange, fMaxRange;
  float Interpolate(float fraction) const {
    return fMinRange + fraction * (fMaxRange - fMinRange);
  }
};
class CombatBehaviorFindObject {
public:
  class SearchData {
  public:
    CombatController *pCombatController;
    Actor *pAttacker;
    char pad10[0x48 - 0x10];
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    int FUN_1410d2130(const BGSWorldLocation &arWorldLocation,
                      float afDistanceSquared) const throw();
  };
  class ObjectArrayT : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    unsigned FUN_1410d30d0(CombatAcquireObject aP0, CombatAcquireObject aP1,
                           float aP2) throw();
  };
  ObjectArrayT ObjectArray;
  void *spPath;

protected:
  void EvaluateWeapon(TESObjectREFR *apWeaponRef,
                      const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                      float afDistanceSquared, const SearchData &arSearchData);
};

extern bool FUN_140d8eb70(const Actor *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          bool) throw();
extern bool FUN_14103ed30(const CombatInventory *,
                          const BGSObjectInstance &) throw();
extern unsigned FUN_140097490(const ExtraDataList *) throw();
extern float DAT_143724ba8, DAT_143724b90;

// src: PC_PDB_2019 0x1410cdf70
void CombatBehaviorFindObject::EvaluateWeapon(
    TESObjectREFR *apWeaponRef,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistanceSquared,
    const SearchData &arSearchData) {
  CombatAcquireObject ammoItem;
  if (apWeaponRef->IsFlagSet(23))
    return;
  if (arSearchData.bTargetUnreachable &&
      static_cast<unsigned char>(arWeapon.get()->weaponType - 7) > 2)
    return;
  if (arWeapon.get()->weaponType == 10 || arWeapon.get()->weaponType == 11)
    return;
  if (!FUN_140d8eb70(arSearchData.pAttacker, arWeapon, false) ||
      !FUN_14103ed30(arSearchData.pCombatController->GetInventory(), arWeapon))
    return;
  if (arSearchData.FUN_1410d2130(apWeaponRef->FUN_14040bcb0(),
                                 afDistanceSquared) != 13)
    return;
  TESAmmo *ammo =
      arWeapon.get()->GetAmmo(static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.spInstanceData.ptr));
  int result = 13;
  if (ammo && !FUN_140097490(apWeaponRef->extraList) &&
      !arSearchData.pCombatController->GetInventory()->HasItem(
          BGSObjectInstanceT<TESAmmo>(ammo))) {
    FindObjectIterator ammoIterator(reinterpret_cast<TESForm *>(ammo),
                                    arSearchData.pAttacker,
                                    apWeaponRef->Location, DAT_143724ba8);
    FUN_14037a500(DAT_1459d64c8, ammoIterator,
                  (arSearchData.pAttacker->IsTeammate() ? 0 : 8) | 3);
    for (unsigned i = 0;
         i < ammoIterator.ObjectArray.size && !ammoItem.IsValid(); ++i) {
      NiPointer<TESObjectREFR> spammoRef;
      ObjectManager::GetSmartPointer(ammoIterator.ObjectArray[i].hRef,
                                     spammoRef);
      if (spammoRef.ptr) {
        if (arSearchData.FUN_1410d2130(
                spammoRef.ptr->FUN_14040bcb0(),
                ammoIterator.ObjectArray[i].fDistanceSquared) != 0) {
          ammoItem = CombatAcquireObject(spammoRef.ptr->FUN_140411410(),
                                         spammoRef.ptr->FUN_1404083b0(),
                                         BGSObjectInstanceT<TESAmmo>(ammo));
        }
      }
    }
    result = ammoItem.IsValid() ? 13 : 10;
  }

  if (result != 13)
    return;
  float score = FUN_14103f760(arSearchData.pCombatController->GetInventory(),
                              arWeapon, ammo);
  score *= static_cast<unsigned>(arWeapon.get()->weaponType + 1) <= 7
               ? DAT_143724b90
               : 1.0f;
  const ObjectHandle ammoHandle = ammoItem.hRef;
  score *= ammoHandle.value && !(ammoHandle == apWeaponRef->FUN_140411410())
               ? DAT_143724aa0
               : 1.0f;
  if (!(score > arSearchData.fCurrentOffensiveScore * DAT_143724a70))
    return;
  float distance = arSearchData.AcquireRange.fMaxRange;
  float ratio = arSearchData.fCurrentOffensiveScore > 0.0f
                    ? score / arSearchData.fCurrentOffensiveScore
                    : 3.402823466e+38f;
  if (ratio < DAT_143724ae8) {
    distance = arSearchData.AcquireRange.Interpolate((ratio - 1.0f) /
                                                     (DAT_143724ae8 - 1.0f));
  }
  if (afDistanceSquared > distance * distance)
    return;
  CombatAcquireObject weaponItem(apWeaponRef->FUN_140411410(),
                                 apWeaponRef->FUN_1404083b0(), arWeapon);
  ObjectArray.FUN_1410d30d0(weaponItem, ammoItem, score);
}
}   // namespace f4m_1410cdf70

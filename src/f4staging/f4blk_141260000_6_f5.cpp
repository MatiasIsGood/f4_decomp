// src/f4staging/f4blk_141260000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412668d0
namespace f4m_1412668d0 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x12];
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x100 - 0x30];
  ExtraDataList *extraList;
  char refrData2[0x110 - 0x108];
};
class AIProcess {
public:
  bool GetPlantedExplosive() const throw();
};
class MagicTarget {
public:
  virtual ~MagicTarget() throw();
  virtual bool AddTarget() throw();
  virtual TESObjectREFR *GetTargetStatsObject() throw();
  virtual bool MagicTargetIsActor() const throw();
  virtual bool IsInvulnerable() const throw();
  char magicTargetData[0x10];
  bool QInvulnerable() const throw() { return IsInvulnerable(); }
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  char actorData[0x300 - 0x128];
  AIProcess *currentProcess;
};
class BGSExplosion;
class BGSProjectile : public TESForm {
public:
  char projData[0xe8 - 0x20];
  BGSExplosion *explosion;
};
class TESAmmo;
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData;
  char weapData[0x200 - 0x20];
  TESAmmo *ammo;
  char weapData2[0x2cf - 0x208];
  unsigned char type;
  BGSProjectile *GetProjectile(const TESAmmo *apAmmo, const InstanceData *apData) const throw();
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT {};
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner, ...) throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(reinterpret_cast<TESForm *>(reinterpret_cast<char *>(rEntry.spPointer.ptr) - 0x20));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->refCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
extern Actor *DAT_145aa4388;

class BGSInventoryItem {
public:
  TESForm *object;
};

class ContainerMenuBase {
public:
  virtual ~ContainerMenuBase();
  char pad08[0x410 - 0x8];
  int eMode;
  char pad414[0x428 - 0x414];
  BSPointerHandle<TESObjectREFR> hContainerRef;
  unsigned pad42c;
};
class ContainerMenu : public ContainerMenuBase {
public:
  void *pPickpocketInfo_mc;
  unsigned int uiValueStolenFromContainer;
  bool bContainerAccessed;
  bool bAddedTempItems;
  bool bPlantedExplosiveWeapon;
  bool ContainerIsAnimatingOpen;

protected:
  bool ShouldPlantExplosiveWeapon(const BGSInventoryItem &arItem) const;
};

// src: PC_PDB_2019 0x1412668d0
bool ContainerMenu::ShouldPlantExplosiveWeapon(const BGSInventoryItem &arItem) const {
  bool bResult = false;
  if (eMode == 2 && !bPlantedExplosiveWeapon) {
    float fhasPerk = 0.0f;
    NiPointer<TESObjectREFR> spcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, spcontainer);
    if (spcontainer.ptr) {
      BGSObjectInstance contRefInst(spcontainer.ptr, spcontainer.ptr->extraList->GetInstanceData());
      BGSEntryPoint::HandleEntryPoint((BGSEntryPoint::ENTRY_POINT)0x92, DAT_145aa4388, &contRefInst, &fhasPerk);
      if (fhasPerk != 0.0f) {
        TESForm *pObject = arItem.object;
        TESObjectWEAP *pWeapon = pObject->formType == 0x2b ? static_cast<TESObjectWEAP *>(pObject) : 0;
        if (pWeapon && (unsigned char)(pWeapon->type - 10) <= 1) {
          BGSProjectile *pProjectile = pWeapon->GetProjectile(pWeapon->ammo, 0);
          if (pProjectile && pProjectile->explosion) {
            Actor *pActor = spcontainer.ptr->formType == 0x41 ? static_cast<Actor *>(spcontainer.ptr) : 0;
            if (pActor && !pActor->QInvulnerable() && !pActor->currentProcess->GetPlantedExplosive())
              bResult = true;
          }
        }
      }
    }
  }
  return bResult;
}
}   // namespace f4m_1412668d0

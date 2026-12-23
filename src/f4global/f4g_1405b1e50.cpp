#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"

class BipedAnim;
struct BipedPtr {
  BipedAnim *ptr;
  operator BipedAnim *() const { return ptr; }
};

struct ReferenceMethods {
  void *other[161];
  const BipedPtr &(*GetBiped)(const TESObjectREFR *, bool);
};

static inline BipedAnim *GetBiped(TESObjectREFR *ref, bool firstPerson) {
  return (*reinterpret_cast<ReferenceMethods **>(ref))->GetBiped(ref, firstPerson);
}

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class NiAVObject;
class TESNPC;
class TESObjectARMO;
typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>
    BoneScaleMap;
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
template <class L> struct ReadPolicy {
  static void Lock(L &l) { FUN_141b10930(&l); }
  static void Unlock(L &l) { FUN_141b10bf0(&l); }
};

class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  bool IsEquipped(unsigned) const;
};

class BGSInventoryList {
public:
  char eventSource[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
      BGSInventoryItem *current;
      explicit Iterator(BGSInventoryItem *p) : current(p) {}
      Iterator &operator++() {
        ++current;
        return *this;
      }
      BGSInventoryItem &operator*() const { return *current; }
      bool operator!=(const Iterator &rhs) const {
        return current != rhs.current;
      }
    };
    Iterator begin() const {
      BGSInventoryItem *first = 0;
      if (size)
        first = static_cast<BGSInventoryItem *>(data);
      return Iterator(first);
    }
    Iterator end() const {
      BGSInventoryItem *last;
      if (!size)
        last = 0;
      else
        last = static_cast<BGSInventoryItem *>(data) + size;
      return Iterator(last);
    }
  } DataA;
  float fCachedWeight;
  ObjectHandle hOwner;
  mutable BSReadWriteLock RWLock;
  template <class F> void ForEach(const F &collect) const;
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  class ScrapHeap *pScrapHeap;
};

class ArmorQueue : public BSTObjectArenaScrapAllocBase {
public:
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  ArmorQueue()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  ~ArmorQueue();
};
extern void FUN_1405cbec0(ArmorQueue *);
inline ArmorQueue::~ArmorQueue() { FUN_1405cbec0(this); }
namespace BGSCharacterMorph {
struct Transform {
  NiPoint3 position, rotation, scale;
};

struct FacialBoneRegion {
  char regionDefinition[0x88];
  unsigned uiRegionID;
};
} // namespace BGSCharacterMorph
extern const NiPoint3 DAT_145c08da0;
enum SEX { Male, Female };

class TESRace {
public:
  struct FaceRelatedData {
    char morphs[0x48];
    BGSCharacterMorph::FacialBoneRegion *pNeckFatFacialBoneRegion;
    NiPoint3 kNeckFatAdjustmentScales;
  };
  char raceData[0x698];
  FaceRelatedData *pFaceRelatedData[2];
  const BGSCharacterMorph::FacialBoneRegion *
  GetNeckFatFacialBoneRegion(SEX sex) const {
    const FaceRelatedData *face = pFaceRelatedData[sex];
    return face ? face->pNeckFatFacialBoneRegion : 0;
  }
  NiPoint3 GetNeckFatAdjustment(SEX sex) const {
    const FaceRelatedData *f = pFaceRelatedData[sex];
    return f ? f->kNeckFatAdjustmentScales : DAT_145c08da0;
  }
};

struct CollectUnderarmor {
  const BoneScaleMap *&scales;
  const TESNPC *npc;
  TESObjectARMO *&underarmor;
  int FUN_1405c2980(BGSInventoryItem &) const;
};

struct CollectBiped {
  TESObjectARMO *&underarmor;
  NiAVObject *&object;
  ArmorQueue &objects;
};

struct ScaleBones {
  NiAVObject *&underarmorObject;
  ArmorQueue &objects;
  const TESNPC *npc;
  const BoneScaleMap *const &boneScales;
  const BoneScaleMap *&underarmorScales;
  bool &adjustNeck;
  NiPoint3 &adjustment;
};

extern void FUN_1405c63a0(BipedAnim *, const CollectBiped &);
extern void FUN_1405ca540(NiAVObject *, const ScaleBones &);
class TESActorBase {
public:
  virtual ~TESActorBase();
  SEX GetSex() const;
  char actorBaseData[0x1a8];
};

class TESRaceForm {
public:
  virtual ~TESRaceForm();
  TESRace *pRace;
};

class TESNPC : public TESActorBase, public TESRaceForm {
public:
  void GetFacialBoneRegionTransform(unsigned,
                                    BGSCharacterMorph::Transform &) const;
  float GetFacialBoneMorphIntensity() const;
  // The caller passes the handle copy by address. Lookup can clear that copy.
  void ScaleSkinBones(ObjectHandle &ahRequester, NiAVObject *apRoot,
                      const BoneScaleMap *apBoneScaleMap,
                      bool aFirstPerson) const;
};

template <class F>
__forceinline void BGSInventoryList::ForEach(const F &collect) const {
  BSAutoLock<BSReadWriteLock, ReadPolicy> guard(RWLock);
  for (BGSInventoryItem &item : DataA) {
    if (item.IsEquipped(0) && collect.FUN_1405c2980(item) != 1)
      break;
  }
}

// src: PC_PDB_2019 0x1405b1e50
void TESNPC::ScaleSkinBones(ObjectHandle &ahRequester, NiAVObject *apRoot,
                            const BoneScaleMap *apBoneScaleMap,
                            bool aFirstPerson) const {
  const BoneScaleMap *punderarmorScales = 0;
  TESObjectARMO *punderarmor = 0;
  NiAVObject *punderarmorObj = 0;
  ArmorQueue armorObjsToScale;
  NiPointer<TESObjectREFR> spref;
  FUN_14000ab60(ahRequester, spref);
  if (TESObjectREFR *ref = spref) {
    CollectUnderarmor collect = {punderarmorScales, this, punderarmor};
    if (BGSInventoryList *list = ref->pInventoryList) {
      list->ForEach(collect);
    }
    if (BipedAnim *biped = GetBiped(ref, aFirstPerson)) {
      CollectBiped collectBiped = {punderarmor, punderarmorObj,
                                   armorObjsToScale};
      FUN_1405c63a0(biped, collectBiped);
    }
  }
  const TESRace *race = pRace;
  NiPoint3 kneckFatAdjustment =
      race ? race->GetNeckFatAdjustment(GetSex()) : DAT_145c08da0;
  bool buseNeckFatAdjustment = kneckFatAdjustment != DAT_145c08da0;
  if (buseNeckFatAdjustment && race) {
    const BGSCharacterMorph::FacialBoneRegion *region =
        race->GetNeckFatFacialBoneRegion(GetSex());
    if (region) {
      BGSCharacterMorph::Transform ktransform = {DAT_145c08da0, DAT_145c08da0,
                                                 DAT_145c08da0};
      GetFacialBoneRegionTransform(region->uiRegionID, ktransform);
      if (ktransform.position.z > 0)
        kneckFatAdjustment *=
            ktransform.position.z * GetFacialBoneMorphIntensity();
      else
        buseNeckFatAdjustment = false;
    }
  }
  ScaleBones scale = {
      punderarmorObj,    armorObjsToScale,  this,
      apBoneScaleMap,    punderarmorScales, buseNeckFatAdjustment,
      kneckFatAdjustment};
  FUN_1405ca540(apRoot, scale);
}

// src/f4staging/f4blk_1403b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1403bb660
namespace f4m_1403bb660 {
class ScrapHeap;
class TESObjectCELL;
class TESWorldSpace;
class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1403bb660Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1403bb660Functor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base) throw();

// src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    TESObjectCELL* GetPersistentCell() const;
    TESForm* GetStartingWorldOrCell();
};

// The base of every form.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};

// The reference-counted part of a reference.  src: PC_PDB_2019 BSHandleRefObject (base NiRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019
class Unknown1403bb660ExtraListPtr {
public:
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class Actor;

// A placed object.  src: PC_PDB_2019 TESObjectREFR (BSHandleRefObject at 0x20, spExtraList at 0x100)
class TESObjectREFR : public TESForm {
public:
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual bool GetFullLODRef();

    Actor* AsActor();

    BSHandleRefObject kRefObject;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* pLoadedData;
    void* pInventoryList;
    Unknown1403bb660ExtraListPtr spExtraList;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// Holds a reference to a TESObjectREFR.  src: PC_PDB_2019 NiPointer<TESObjectREFR>
class Unknown1403bb660RefPtr {
public:
    Unknown1403bb660RefPtr(TESObjectREFR* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->kRefObject.IncRefCount();
        }
    }
    Unknown1403bb660RefPtr(const Unknown1403bb660RefPtr& o) : m_pObject(o.m_pObject)
    {
        TESObjectREFR* p = o.m_pObject;
        if (p) {
            p->kRefObject.IncRefCount();
        }
        m_pObject = p;
    }
    ~Unknown1403bb660RefPtr()
    {
        if (m_pObject) {
            m_pObject->kRefObject.DecRefCount();
        }
    }
    operator TESObjectREFR*() const { return m_pObject; }

    TESObjectREFR* m_pObject;
};

// A BSScrapArray<NiPointer<TESObjectREFR> >.  src: PC_PDB_2019 BSScrapArray
class Unknown1403bb660RefArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown1403bb660RefArray(uint32_t reserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1403bb660Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, reserve, sizeof(Unknown1403bb660RefPtr));
    }
    ~Unknown1403bb660RefArray()
    {
        if (pBuffer) {
            Unknown1403bb660RefPtr* item = static_cast<Unknown1403bb660RefPtr*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Unknown1403bb660RefPtr();
                ++item;
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    Unknown1403bb660RefPtr& operator[](uint32_t index) { return static_cast<Unknown1403bb660RefPtr*>(pBuffer)[index]; }
};

// src: PC_PDB_2019 TESWorldSpace
class TESWorldSpace {
public:
    TESObjectCELL* GetPersistentCell() const;
    void RemovePersistentRef(TESObjectREFR* apRef);
    void RemoveFromSky(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (UpdateUnlockedReferenceOwner)
void UpdateUnlockedReferenceOwner(void* apOwner, void* apRef);

// A cell.  src: PC_PDB_2019 TESObjectCELL (ReferencesA at 0x70, kSpinLock at 0xc0, pWorldSpace at 0xc8)
class TESObjectCELL : public TESForm {
public:
    void CellRefLockExit() { kSpinLock.Unlock(); }

    void ChangeWorldSpace(TESWorldSpace* apWorld);

    void* unk20;
    void* unk28;
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    BSTArrayHeapAllocator ReferencesAllocator;
    BSTArrayBase ReferencesA;
    void* spAutoWater;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;

private:
    void CellRefLockEnter();
};

// Moves an exterior cell to another worldspace: the persistent references of the old worldspace's persistent cell
// leave the old worldspace, except those still shown in its sky, which are removed from the sky instead.
// src: PC_PDB_2019 0x1403bb660
void TESObjectCELL::ChangeWorldSpace(TESWorldSpace* apWorld)
{
    if (!(sCellFlags & 1)) {
        TESWorldSpace* pOldWorld = pWorldSpace;
        if (pOldWorld != apWorld) {
            bool bRemoveFromSky = (iFormFlags >> 13) & 1;
            pWorldSpace = apWorld;
            if (pOldWorld && apWorld) {
                Unknown1403bb660RefArray removeFromSkyArray(16);
                CellRefLockEnter();
                for (int32_t i = ReferencesA.size - 1; i >= 0; --i) {
                    TESObjectREFR* pRef = static_cast<TESObjectREFR**>(ReferencesAllocator.data)[i];
                    if (pRef) {
                        Unknown1403bb660RefPtr spRef(pRef);
                        if (pRef->spExtraList->GetPersistentCell() == pOldWorld->GetPersistentCell()) {
                            if (bRemoveFromSky && !pRef->AsActor() && !pRef->GetFullLODRef() && pRef->spExtraList->GetStartingWorldOrCell() != reinterpret_cast<TESForm*>(apWorld)) {
                                Unknown1403bb660Functor functor;
                                functor.vtable = DAT_142c49db8;
                                functor.allocator = &removeFromSkyArray;
                                uint32_t index = removeFromSkyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), removeFromSkyArray.uiAllocSize, sizeof(Unknown1403bb660RefPtr));
                                functor.vtable = DAT_142c496c8;
                                if (index != 0xffffffff) {
                                    Unknown1403bb660RefPtr* slot = &removeFromSkyArray[index];
                                    if (slot) {
                                        new (slot) Unknown1403bb660RefPtr(spRef);
                                    }
                                }
                            } else {
                                pOldWorld->RemovePersistentRef(pRef);
                                UpdateUnlockedReferenceOwner(pWorldSpace, pRef);
                            }
                        }
                    }
                }
                for (uint32_t i = 0; i < removeFromSkyArray.size; ++i) {
                    pOldWorld->RemoveFromSky(removeFromSkyArray[i]);
                }
                CellRefLockExit();
            }
        }
    }
}
}   // namespace f4m_1403bb660

// @f4 0x1403bbb30
namespace f4m_1403bbb30 {
class Actor;
class BGSDestructibleObjectForm;
class BGSEncounterZone;
class BGSLocation;
class BGSSaveLoadGame;
class Calendar;
class DoorTeleportData;
class ExtraDataList;
class Hazard;
class Projectile;
class TES;
class TESDataHandler;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool operator==(const BSPointerHandle &h) const {
    return this->value == h.value;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T>
class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &p) : ptr(p.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  explicit NiPointer(const ObjectRefHandle &aHandle);
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};

struct BGSChangeFlags {
  unsigned flags;
  BGSChangeFlags(unsigned f) : flags(f) {}
};

class ExtraDataList {
public:
  ObjectRefHandle GetAshPileRef();
};
extern unsigned FUN_14008f990(ExtraDataList *self);
extern void FUN_14008f9c0(ExtraDataList *self, unsigned aiTime);
extern bool FUN_140023f30(const ExtraDataList *self, unsigned char acType);
extern bool FUN_140098a70(const ExtraDataList *self);
extern TESModel *FUN_140095970(const ExtraDataList *self);
extern void FUN_140095c80(ExtraDataList *self);
extern void FUN_140095e90(ExtraDataList *self);
extern void FUN_1400949f0(ExtraDataList *self);

enum ENUM_FORM_ID { kFormMax = 0x7fffffff };
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  char pad1b[5];
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};

struct ReferenceMethods {
  const void *m000[40];
  void (*SetDelete)(TESObjectREFR *, bool);
  const void *m041[136];
  void (*SetActorCause)(TESObjectREFR *, void *);
  const void *m178[4];
  Projectile *(*AsProjectile)(TESObjectREFR *);
  const void *m183[9];
  bool (*IsDead)(const Actor *, bool);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  TESForm *pBaseObject;
  char pade8[0xf8 - 0xe8];
  void *pLoadedData;
  ExtraDataList *spExtraList;
  ObjectRefHandle GetHandle();
  const ReferenceMethods *Methods() const {
    return *reinterpret_cast<const ReferenceMethods *const *>(this);
  }
  void SetDelete(bool abSet) { Methods()->SetDelete(this, abSet); }
  void ClearActorCause() { Methods()->SetActorCause(this, 0); }
  Projectile *AsProjectile() { return Methods()->AsProjectile(this); }
  bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
  bool GetFlagB() const { return (sInGameFormFlags >> 1) & 1; }
};
extern bool FUN_1403f5d50(const TESObjectREFR *self);
extern bool FUN_1403f5d70(const TESObjectREFR *self);
extern bool FUN_1403f7930(const TESObjectREFR *self);
extern bool FUN_1403f5de0(const TESObjectREFR *self);
extern Hazard *FUN_14040ee80(const TESObjectREFR *self);
extern void FUN_140fbc0c0(Hazard *self);
extern bool FUN_1403f3ae0(const TESObjectREFR *self);
extern bool FUN_1403fd7c0(TESObjectREFR *self, bool abIgnoreContainerExtraData);
extern bool FUN_14040ec60(const TESObjectREFR *self);
extern bool FUN_14040bbf0(const TESForm &arForm);
extern bool FUN_14000ac90(const ObjectRefHandle &aHandle,
                          TESObjectREFR *&apSmartPointerOut);
extern void FUN_14040ee00(TESObjectREFR *self);
extern BGSDestructibleObjectForm *FUN_14013a360(TESForm *apForm);
extern void FUN_14013c160(BGSDestructibleObjectForm *self,
                          TESObjectREFR *apRef);
extern void FUN_1401540f0(TESForm *self, bool abVal);
extern void FUN_1401540d0(TESForm *self, bool abVal);
extern BGSEncounterZone *FUN_14047f420(const TESObjectREFR *self);
extern bool FUN_1403f6b30(TESObjectREFR *self);
extern bool FUN_140143720(TESObjectREFR *apRef, bool abOpen, bool abSnap);
extern void FUN_140fcd540(Projectile *self);
extern bool FUN_1403f4da0(const TESObjectREFR *self);
extern bool FUN_1403f51d0(const TESObjectREFR *self);
extern void FUN_14040ef00(TESObjectREFR *self);
extern void FUN_140480260(TESObjectREFR *self);
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *self);
extern void FUN_140480020(TESObjectREFR *self);
extern void FUN_140437140(const NiPointer<TESObjectREFR> &ahObject);
static inline NiPointer<TESObjectREFR>
GetSmartPointer(const ObjectRefHandle &aHandle) {
  NiPointer<TESObjectREFR> spRef;
  FUN_14000ac90(aHandle, spRef.ptr);
  return spRef;
}
template <class T>
inline NiPointer<T>::NiPointer(const ObjectRefHandle &aHandle) {
  TESObjectREFR *pRef = 0;
  FUN_14000ac90(aHandle, pRef);
  ptr = static_cast<T *>(pRef);
}

class Actor : public TESObjectREFR {
public:
  char pad108[0x478 - 0x108];
  unsigned uiDeathTime;
  bool IsDead(bool abNotEssential) const {
    return Methods()->IsDead(this, abNotEssential);
  }
};
extern bool FUN_140d74d60(Actor *self, unsigned auiCurrentTime,
                          bool abAllowHigh);
extern void FUN_140d75180(Actor *self);
extern void FUN_140d74ed0(Actor *self, bool abForce);

class BGSEncounterZone {
public:
  char pad00[0x38];
  unsigned uiDetachTime;
  unsigned uiAttachTime;
};
extern void FUN_140372cb0(BGSEncounterZone *self, unsigned aiVal);
extern bool FUN_140372e30(BGSEncounterZone *self);
extern bool FUN_140372d10(BGSEncounterZone *self, TESObjectCELL *apCell);

class BGSLocation {
public:
  char pad00[0x134];
  bool bCleared;
};

class BGSSaveLoadGame {
public:
  char pad00[0x360];
  unsigned uiFlags;
};
extern bool FUN_140cdcf40(const BGSSaveLoadGame *self, TESForm *apForm,
                          BGSChangeFlags aiChanges);
extern void FUN_140cde490(BGSSaveLoadGame *self, TESForm *apForm);
extern void FUN_140cde4b0(BGSSaveLoadGame *self, TESObjectREFR &arRef);
extern unsigned FUN_140d1db40(const Calendar *self);
extern bool FUN_14011b060(TESDataHandler *self, unsigned aiFormID);
extern bool FUN_1400f73a0(TES *self, TESObjectCELL *apCell,
                          bool abIgnorebuffered);

extern Calendar *DAT_1458d0ac0;
extern BGSSaveLoadGame *DAT_145a73360;
extern TESDataHandler *DAT_1458cf080;
extern BGSEncounterZone *DAT_1459d6470;
extern TES *DAT_145aa4288;
extern unsigned DAT_1436e9b40;

class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
extern void FUN_1403d48b0(void *self);
template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0),
        size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end()
                                  : Iterator(head ? firstValue : 0, head);
  }
  __forceinline T *AddSlot() {
    if (!tail || endValue == tail->values + N) {
      Page *page = free;
      if (page)
        free = page->next;
      else
        page = static_cast<Page *>(this->Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        page = 0;
        tail = 0;
      }
      endValue = reinterpret_cast<T *>(page);
      if (!firstValue)
        firstValue = endValue;
    }
    T *slot = endValue++;
    ++size;
    return slot;
  }
  template <class U> __forceinline void push_back(const U &value) {
    T *slot = AddSlot();
    if (slot)
      new (slot) T(value);
  }
};

struct LOADED_CELL_DATA {
  char pad00[0x1f0];
  BGSEncounterZone *pEncounterZone;
};

struct CellMethods {
  const void *m00[14];
  void (*AddChange)(TESObjectCELL *, unsigned);
};

extern BGSEncounterZone *FUN_1403b3420(const TESObjectCELL *self);
extern BGSLocation *FUN_1403af4d0(TESObjectCELL *self);
extern bool FUN_1403bc4e0(unsigned auiCurrentTime, unsigned auiLastSeenTime,
                          bool abCleared);
extern void FUN_1403c4720(TESObjectCELL *self);
extern void FUN_1403b32d0(TESObjectCELL *self, unsigned aiTime, bool abForce);

struct RefInitFunctor;
extern void FUN_1403c92a0(const RefInitFunctor *self, TESObjectREFR *apRef);
struct RefInitFunctor {
  unsigned uiCurrentTime;
  RefInitFunctor(unsigned auiCurrentTime) : uiCurrentTime(auiCurrentTime) {}
  void operator()(TESObjectREFR *apRef) const { FUN_1403c92a0(this, apRef); }
};

class TESObjectCELL : public TESForm {
public:
  char pad20[0x48 - 0x20];
  ExtraDataList *spExtraList;
  char pad50[0x70 - 0x50];
  BSTArrayHeapAllocator ReferencesAAlloc;
  BSTArrayBase ReferencesABase;
  char pad84[0xc0 - 0x84];
  BSSpinLock kSpinLock;
  void *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  BGSEncounterZone *GetEncounterZone() const {
    return pLoadedData ? pLoadedData->pEncounterZone : FUN_1403b3420(this);
  }
  TESObjectREFR *GetReference(int i) const {
    return static_cast<TESObjectREFR **>(ReferencesAAlloc.data)[i];
  }
  void AddChange(unsigned aiFlags) {
    (*reinterpret_cast<const CellMethods *const *>(this))->AddChange(this, aiFlags);
  }
  void HandleExpiredReferences();
};

static inline bool IsAshPileOf(const ObjectRefHandle &ahRef,
                               ExtraDataList *apExtraList) {
  return apExtraList->GetAshPileRef() == ahRef;
}
static inline bool HasChange(TESObjectREFR *apRef, unsigned aiFlag) {
  return FUN_140cdcf40(DAT_145a73360, apRef, aiFlag);
}
static inline bool IsLeveledBase(const TESForm *apBase) {
  switch (apBase->GetFormType()) {
  case 0x1f:
  case 0x2a:
  case 0x2d:
    return true;
  }
  return false;
}

// src: PC_PDB_2019 0x1403bbb30
void TESObjectCELL::HandleExpiredReferences() {
  unsigned uiCurrentTime = FUN_140d1db40(DAT_1458d0ac0);
  BSTObjectArena<NiPointer<Actor>, BSTObjectArenaScrapAlloc, 64>
      editordeadresetA;
  bool bSaving = (DAT_145a73360->uiFlags >> 1) & 1;
  RefInitFunctor dorefinit(uiCurrentTime);
  bool bNeverAttached = false;
  unsigned uiDetachTime = FUN_14008f990(spExtraList);
  if (uiDetachTime != 0 && !bSaving) {
    BGSEncounterZone *pZone = GetEncounterZone();
    if (pZone && pZone->uiAttachTime < uiCurrentTime)
      FUN_140372cb0(pZone, uiCurrentTime);
    bool bCellReset;
    bool bZoneReset;
    if (uiDetachTime == 0xffffffff || (pZone && pZone->uiDetachTime == 0xffffffff)) {
      bZoneReset = true;
      bNeverAttached = true;
      bCellReset = true;
    } else {
      BGSLocation *pLocation = FUN_1403af4d0(this);
      bCellReset = FUN_1403bc4e0(uiCurrentTime, uiDetachTime,
                                 pLocation ? pLocation->bCleared : false);
      if (pZone) {
        if (FUN_140372e30(pZone))
          bZoneReset = FUN_140372d10(pZone, this);
        else
          bZoneReset = false;
      } else
        bZoneReset = bCellReset;
    }
    FUN_1403c4720(this);
    for (int i = ReferencesABase.size - 1; i >= 0; --i) {
      TESObjectREFR *pRef = GetReference(i);
      NiPointer<TESObjectREFR> spRef(pRef);
      if (pRef) {
        if (bNeverAttached && FUN_14011b060(DAT_1458cf080, pRef->iFormID)) {
          if (!FUN_1403f5d50(pRef) && !FUN_1403f5d70(pRef) &&
              !FUN_1403f7930(pRef) && !FUN_1403f5de0(pRef))
            pRef->SetDelete(true);
        } else if (!HasChange(pRef, 0x20) && !HasChange(pRef, 0x80) &&
                   (IsLeveledBase(pRef->pBaseObject) ||
                    FUN_140023f30(pRef->spExtraList, 0x90))) {
          dorefinit(pRef);
        } else {
          bool bSendReset = false;
          Actor *pActor = pRef->cFormType == 0x41
                              ? static_cast<Actor *>(pRef)
                              : 0;
          Hazard *pHazard = FUN_14040ee80(pRef);
          if (pHazard)
            FUN_140fbc0c0(pHazard);
          if (pActor) {
            if (FUN_140d74d60(pActor, uiCurrentTime, true) ||
                (bNeverAttached && uiCurrentTime != pActor->uiDeathTime)) {
              FUN_1403fd7c0(pActor, false);
              FUN_140d74ed0(pActor, false);
              if (FUN_14040ec60(pActor))
                bSendReset = true;
            } else if (pActor->IsDead(false) &&
                       uiCurrentTime - pActor->uiDeathTime > DAT_1436e9b40) {
              if (!FUN_1403f3ae0(pActor))
                FUN_140d75180(pActor);
              else
                editordeadresetA.push_back(pActor);
            }
          } else {
            if (FUN_14040bbf0(*pRef)) {
              NiPointer<TESObjectREFR> spashpileactor(
                  pRef->spExtraList->GetAshPileRef());
              if (!spashpileactor ||
                  ((spashpileactor->IsDeleted() ||
                    !IsAshPileOf(pRef->GetHandle(),
                                 spashpileactor->spExtraList)) &&
                   !FUN_140098a70(spashpileactor->spExtraList) &&
                   !FUN_1403f5de0(spashpileactor)))
                FUN_14040ee00(pRef);
            }
            if (bCellReset && ((pRef->iFormFlags >> 24) & 1)) {
              BGSDestructibleObjectForm *pDestructible =
                  FUN_14013a360(pRef->pBaseObject);
              if (pDestructible)
                FUN_14013c160(pDestructible, pRef);
              if (FUN_140095970(pRef->spExtraList))
                FUN_1401540f0(pRef, true);
            }
            BGSEncounterZone *pRefZone = FUN_14047f420(pRef);
            if (pRefZone && pRefZone == DAT_1459d6470)
              pRefZone = 0;
            if (pRefZone != pZone) {
              if (pRefZone && !FUN_140372e30(pRefZone))
                continue;
            } else if (!bZoneReset)
              continue;
            if (FUN_14040ec60(pRef)) {
              FUN_140cde490(DAT_145a73360, pRef);
              FUN_140095c80(pRef->spExtraList);
              FUN_140095e90(pRef->spExtraList);
              FUN_140143720(pRef, FUN_1403f6b30(pRef), true);
              Projectile *pProjectile = pRef->AsProjectile();
              if (pProjectile)
                FUN_140fcd540(pProjectile);
              switch (pRef->pBaseObject->GetFormType()) {
              case 0x1f:
                pRef->ClearActorCause();
                if (pRef->pLoadedData)
                  FUN_140480020(pRef);
                break;
              case 0x20:
                if (!FUN_14047fc20(pRef))
                  FUN_140480020(pRef);
                break;
              case 0x28:
              case 0x29:
                FUN_1401540d0(pRef, false);
                break;
              case 0x37:
                FUN_140480020(pRef);
                break;
              default:
                if (!FUN_1403f4da0(pRef) ||
                    (pRef->GetFlagB() &&
                     !FUN_1403f51d0(pRef))) {
                  pRef->SetDelete(false);
                  FUN_1400949f0(pRef->spExtraList);
                  FUN_14040ef00(pRef);
                  FUN_140480260(pRef);
                }
                break;
              }
              bSendReset = true;
            }
          }
          if (bSendReset) {
            FUN_140437140(GetSmartPointer(pRef->GetHandle()));
          }
        }
      }
    }
    kSpinLock.Unlock();
    if (FUN_1400f73a0(DAT_145aa4288, this, true)) {
      FUN_14008f9c0(spExtraList, 0);
      AddChange(0x70000000);
    } else {
      FUN_1403b32d0(this, FUN_140d1db40(DAT_1458d0ac0), false);
    }
  } else {
    FUN_1403c4720(this);
    for (int i = ReferencesABase.size - 1; i >= 0; --i) {
      TESObjectREFR *pRef = GetReference(i);
      NiPointer<TESObjectREFR> spRef(pRef);
      if (pRef) {
        if (!bSaving || (!HasChange(pRef, 0x20) && !HasChange(pRef, 0x80)))
          dorefinit(pRef);
      }
    }
    kSpinLock.Unlock();
  }
  for (BSTObjectArena<NiPointer<Actor>, BSTObjectArenaScrapAlloc,
                      64>::Iterator it = editordeadresetA.begin(),
                                    last = editordeadresetA.end();
       it.value != last.value; it.advance()) {
    Actor *pActor = it.value->ptr;
    NiPointer<Actor> spActor(pActor);
    FUN_140cde4b0(DAT_145a73360, *pActor);
  }
  FUN_1403d48b0(&editordeadresetA);
}
}   // namespace f4m_1403bbb30

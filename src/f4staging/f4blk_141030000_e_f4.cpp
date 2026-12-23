// src/f4staging/f4blk_141030000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "Actor.h"
#include "MemoryManager.h"

// @f4 0x14103e680
namespace f4m_14103e680 {
extern float DAT_145ac7a08;

struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_14103e680
{
    explicit BSAutoWriteLock_14103e680(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_14103e680() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct AITimer
{
    float fLastUpdate;      // 0x1a8
    float fInterval;        // 0x1ac
};

class CombatInventory
{
public:
    void Update();

protected:
    void UpdateInventory();
    void UpdateItemScores();
    void DetermineEquipment();
    void VerifyEquippedItems();

    char pad000[0x1a8];
    AITimer UpdateTimer;            // 0x1a8
    char pad1b0[0x1e8 - 0x1b0];
    short Flags;                    // 0x1e8
    char pad1ea[2];
    BSReadWriteLock Lock;           // 0x1ec
};

// src: PC_PDB_2019 0x14103e680
void CombatInventory::Update()
{
    BSAutoWriteLock_14103e680 guard(&Lock);
    if (Flags & 1)
    {
        UpdateInventory();
        Flags &= ~1;
        UpdateTimer.fInterval = -1.0f;
    }
    if (DAT_145ac7a08 - UpdateTimer.fLastUpdate >= UpdateTimer.fInterval)
    {
        UpdateItemScores();
        VerifyEquippedItems();
        DetermineEquipment();
        UpdateTimer.fLastUpdate = DAT_145ac7a08;
        UpdateTimer.fInterval = 1.0f;
    }
}
}   // namespace f4m_14103e680

// @f4 0x14103e860
namespace f4m_14103e860 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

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
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() throw();
  virtual float GetActorValue(const ActorValueInfo *) const;
  virtual float GetPermanentActorValue(const ActorValueInfo *) const;
  virtual float GetBaseActorValue(const ActorValueInfo *) const;
  float GetBaseActorValueNoThrow(const ActorValueInfo *apInfo) const throw() {
    return GetBaseActorValue(apInfo);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  ActorValueOwner avOwner;   // 58
};
enum WEAPON_STATE { kSheathed, kWantToDraw, kDrawing, kDrawn };
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0x60];
  unsigned : 17;
  unsigned lifeState : 4;    // 130
  unsigned : 11;
  unsigned reanimating : 1;  // 134
  unsigned weaponState : 3;
  bool CanEquip() const throw();
  int GetWeaponState() const throw() { return weaponState; }
  bool GetWeaponMagicDrawn() const throw() { return GetWeaponState() >= 3; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float DAT_145ac7a08;

class CombatController;
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  virtual void Method01();
  virtual void Method02();
  virtual void Method03();
  virtual void Method04();
  virtual void Method05();
  virtual void Method06();
  virtual void Method07();
  virtual void Method08();
  virtual void Method09();
  virtual void Method10();
  virtual bool CheckShouldEquip(CombatController *apCombatController) const;
  bool CheckShouldEquipNoThrow(CombatController *apCombatController) const throw() {
    return CheckShouldEquip(apCombatController);
  }
  float GetMinEquipTime() const throw();
  char pad08[0x24 - 0x8];
  int iFlags;               // 24
  char pad28[0x8];
  unsigned short usEquipSlots;   // 30
  unsigned GetType() const throw() { return (iFlags >> 4) & 0xf; }
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};

struct CombatEquippedItem {
  CombatInventoryItem *pItem;
  float fEquipTime;
};

template <class T> struct EquippedArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class CombatInventory {
public:
  CombatController *pCombatController;
  char pad08[0x190 - 0x8];
  EquippedArray<CombatEquippedItem> EquippedItemArray;   // 190
  char pad1a8[0x1e0 - 0x1a8];
  unsigned uiItemRestrictions;   // 1e0
  bool CanEquip(unsigned auiSlot, CombatInventoryItem *apItem);

protected:
  bool CheckMinimumRange(const CombatInventoryItem *apItem) const throw();
};

// src: PC_PDB_2019 0x14103e860
bool CombatInventory::CanEquip(unsigned auiSlot, CombatInventoryItem *apItem) {
  ActorRef spattacker(pCombatController->Attacker());
  bool bcanEquip = spattacker.actor->CanEquip();
  if (bcanEquip) {
    unsigned short usSlots = apItem ? apItem->usEquipSlots : 1 << auiSlot;

    for (unsigned i = 0; i < EquippedItemArray.size; ++i) {
      CombatEquippedItem *pequippedItems = static_cast<CombatEquippedItem *>(EquippedItemArray.data);

      if (pequippedItems[i].pItem == apItem)
        break;
      if (pequippedItems[i].pItem->usEquipSlots & usSlots) {
        if (spattacker.actor->GetWeaponMagicDrawn()) {
          if (DAT_145ac7a08 - pequippedItems[i].fEquipTime < pequippedItems[i].pItem->GetMinEquipTime() ||
              pequippedItems[i].pItem->CheckShouldEquipNoThrow(pCombatController)) {
            if ((uiItemRestrictions & (1 << pequippedItems[i].pItem->GetType())) <= 0 &&
                CheckMinimumRange(pequippedItems[i].pItem)) {
              bcanEquip = false;
              break;
            }
          }
        }
      }
    }
  }
  return bcanEquip;
}
}   // namespace f4m_14103e860

// @f4 0x14103ec10
namespace f4m_14103ec10 {
class TESForm;
class BGSEquipSlot;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;   // 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }
    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;                    // 0x0
    TBO_InstanceData* spInstanceData;    // 0x8
};

class CombatInventoryItemSlot {
public:
    struct Slots {
        unsigned short usSlots;     // 0x0
        unsigned short usUnk02;     // 0x2
    };

    unsigned int GetSlotCount() const;
    bool CanEquip(unsigned short ausAvailableSlots) const
    {
        return kSlots.usUnk02 ? (kSlots.usUnk02 & ausAvailableSlots) == kSlots.usUnk02
                              : ((kSlots.usSlots & ausAvailableSlots) || GetSlotCount() == 1);
    }

    const BGSEquipSlot* pSlot;   // 0x0
    Slots kSlots;                // 0x8
};

class CombatInventoryItem {
public:
    void* pVtable;                   // 0x0
    unsigned int uiRefCount;         // 0x8
    unsigned int uiPad0C;            // 0xc
    BGSObjectInstance Item;          // 0x10
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    CombatInventoryItemSlot Slot;    // 0x28

    BGSObjectInstance GetItem() const { return Item; }
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& arArray, const T& arItem, uint32_t auiStart)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = arArray.size;
    for (uint32_t i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arItem == ArrayAt(arArray, i))
            uiIndex = i;
    }
    return uiIndex;
}

class CombatInventory {
public:
    bool IsItemValid(const CombatInventoryItem* apItem) const;

    void* pCombatController;                                                    // 0x0
    BSTArray<void*, BSTArrayHeapAllocator> InventoryArray[7];                   // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;        // 0xb0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;               // 0xc8
    const void* pEquipSlotArray;                                                // 0xe0
    uint64_t ItemDataMap[6];                                                    // 0xe8 (CombatInventoryItemDataMap, 0x30)
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;   // 0x118
    uint64_t DesiredEquipment[6];                                               // 0x130 (CombatEquipment, 0x30)
    uint64_t CurrentEquipment[6];                                               // 0x160 (CombatEquipment, 0x30)
    BSTArray<void*, BSTArrayHeapAllocator> EquippedItemArray;                   // 0x190
    uint64_t UpdateTimer;                                                       // 0x1a8 (AITimer)
    float fMaxRange;                                                            // 0x1b0
    float fOptimalMinRange;                                                     // 0x1b4
    float fOptimalMaxRange;                                                     // 0x1b8
    float fActorExtents;                                                        // 0x1bc
    float fActorCollisionExtents;                                               // 0x1c0
    float fEffectiveDistanceMin;                                                // 0x1c4
    float fEffectiveDistanceMax;                                                // 0x1c8
    float fMaximumOffensiveRange;                                               // 0x1cc
    float fMaximumOptimalOffensiveRange;                                        // 0x1d0
    float fMinimumRange;                                                        // 0x1d4
    float fOptimalRangeMult;                                                    // 0x1d8
    float fDetectionRange;                                                      // 0x1dc
    unsigned int uiItemRestrictions;                                            // 0x1e0
    unsigned short usAvailableEquipSlots;                                       // 0x1e4
    unsigned short usDefaultEquipmentSlots;                                     // 0x1e6
};

// src: PC_PDB_2019 0x14103ec10
bool CombatInventory::IsItemValid(const CombatInventoryItem* apItem) const
{
    return !(apItem->fScore <= 0.0f) && apItem->Slot.CanEquip(usAvailableEquipSlots)
        && (!(apItem->Slot.kSlots.usSlots & usDefaultEquipmentSlots)
            || Find(DefaultEquipmentArray, apItem->GetItem(), 0) != 0xFFFFFFFF);
}
}   // namespace f4m_14103ec10

// @f4 0x14103efd0
namespace f4m_14103efd0 {
class TESForm;

void FUN_141b109b0(BSReadWriteLock* apLock);   // LockForWrite
void FUN_141b10930(BSReadWriteLock* apLock);   // LockForRead
void FUN_141b10bf0(BSReadWriteLock* apLock);   // UnlockRead
void FUN_141b10c00(BSReadWriteLock* apLock);   // UnlockWrite

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }

    BSReadWriteLock* pLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// The table of live handles.
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                                 NiPointer<T>& arSmartPointer)
{
    unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge
            || static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11 != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern ActorHandle DAT_1438cce04;   // the empty handle

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class CombatController
{
public:
    unsigned char unk000[0x68];
    ActorHandle hAttacker;      // 0x68
    unsigned char unk06c[0x10c];
    Actor* pCachedAttacker;     // 0x178
};

struct CachedActor
{
    CachedActor(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    ActorHandle hActor;
};

struct ActorPointer
{
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

inline ActorPointer GetAttacker(const CombatController* apController)
{
    CachedActor kAttacker(apController->pCachedAttacker, apController->hAttacker);
    ActorPointer kResult;
    if (kAttacker.hActor.iBits) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kAttacker.hActor, kResult.spActor);
        kResult.pActor = kResult.spActor;
    } else {
        kResult.pActor = kAttacker.pActor;
    }
    return kResult;
}

class CombatInventoryItem
{
public:
    enum CATEGORY
    {
    };

    unsigned char unk00[0x10];
    BGSObjectInstance kInstance;   // 0x10
    unsigned char unk20[0x4];
    unsigned int uiFlags;          // 0x24: the low 4 bits of the second byte are the item type
    unsigned char unk28[0x10];
    TESForm* pAmmo;                // 0x38: for ranged items

    BGSObjectInstance GetObjectInstance() const { return kInstance; }
    TESForm* GetAmmo() const { if ((uiFlags & 0xf0) == 0x20) return pAmmo; return 0; }
};

class CombatUtilities
{
public:
    static float CalculateItemDPS(Actor* apActor, const BGSObjectInstance& arObjInstance, TESForm* apAmmo, Actor* apTarget);
};

class CombatInventory
{
public:
    float CalculateMaximumDPS(Actor* apTarget) const;
    CombatInventoryItem* FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;   // 0x0
    unsigned char unk008[0x1e4];
    mutable BSReadWriteLock Lock;          // 0x1ec
};

// src: PC_PDB_2019 0x14103efd0
float CombatInventory::CalculateMaximumDPS(Actor* apTarget) const
{
    BSAutoReadLock lock(Lock);
    CombatInventoryItem* pItem = FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY(0));
    return pItem ? CombatUtilities::CalculateItemDPS(GetAttacker(pCombatController), pItem->GetObjectInstance(), pItem->GetAmmo(), apTarget) : 0.0f;
}
}   // namespace f4m_14103efd0

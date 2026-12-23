// src/f4staging/f4blk_141030000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14103e0a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14103e0a0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatController;
class CombatInventoryItem;
class TESForm;
struct EquipSlotData;
struct BGSObjectInstance {
  TESForm *pObject;
  void *pInstanceData;
};
template <class T> class NiPointer {
public:
  T *pObject;
};
struct CombatEquippedItem {
  CombatInventoryItem *pItem;
  void *pSlot;
};

extern float DAT_145ac7a08;
struct AITimer {
  float fStartTime;
  float fTargetTime;
  AITimer(float afTargetTime)
      : fStartTime(DAT_145ac7a08), fTargetTime(afTargetTime) {}
};

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() throw();
};

struct CombatEquipment {
  BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> ItemArray;
  float fEquipmentScore;
  float fEquipmentMaxRange;
  float fEquipmentOptimalRange;
  float fEquipmentMinimumRange;
  unsigned short usUsedSlots;
  CombatEquipment() throw();
};

extern const unsigned char DAT_1437b88ac[];
struct CombatInventoryItemDataMap {
  unsigned char pad00[0xc];
  unsigned _capacity;
  unsigned _freeIdx;
  unsigned _freeCount;
  const void *_sentinel;
  void *pad20;
  void *_entries;
  CombatInventoryItemDataMap()
      : _capacity(0), _freeIdx(0), _freeCount(0), _sentinel(DAT_1437b88ac),
        _entries(0) {}
};

class CombatInventory {
public:
  CombatController *pCombatController;
  BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
      InventoryArray[7];
  BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;
  BSTArray<TESForm *, BSTArrayHeapAllocator> SecondaryItemArray;
  const BSTArray<EquipSlotData, BSTArrayHeapAllocator> *pEquipSlotArray;
  CombatInventoryItemDataMap ItemDataMap;
  BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;
  CombatEquipment DesiredEquipment;
  CombatEquipment CurrentEquipment;
  BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;
  AITimer UpdateTimer;
  float fMaxRange;
  float fOptimalMinRange;
  float fOptimalMaxRange;
  float fActorExtents;
  float fActorCollisionExtents;
  float fEffectiveDistanceMin;
  float fEffectiveDistanceMax;
  float fMaximumOffensiveRange;
  float fMaximumOptimalOffensiveRange;
  float fMinimumRange;
  float fOptimalRangeMult;
  float fDetectionRange;
  unsigned uiItemRestrictions;
  unsigned short usAvailableEquipSlots;
  unsigned short usDefaultEquipmentSlots;
  short Flags;
  BSReadWriteLock Lock;
  CombatInventory(CombatController *apCombatController);
};

// src: PC_PDB_2019 0x14103e0a0
CombatInventory::CombatInventory(CombatController *apCombatController)
    : pCombatController(apCombatController), pEquipSlotArray(0),
      UpdateTimer(1.0f), fMaxRange(0.0f), fOptimalMinRange(0.0f),
      fOptimalMaxRange(0.0f), fActorExtents(0.0f),
      fEffectiveDistanceMin(0.0f), fEffectiveDistanceMax(0.0f),
      fMaximumOffensiveRange(0.0f), fMaximumOptimalOffensiveRange(0.0f),
      fMinimumRange(0.0f), fOptimalRangeMult(0.0f), uiItemRestrictions(0),
      usAvailableEquipSlots(0), usDefaultEquipmentSlots(0), Flags(0),
      Lock(BSReadWriteLock()) {}
}   // namespace f4m_14103e0a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140a90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"

// @f4 0x140a92050
namespace f4m_140a92050 {
// src: PC_PDB_2019 0x140a92050

class TESObjectREFR;

struct BSHandleRefObjectStub {
	virtual void v00();
	virtual void DeleteThis();
	unsigned int uiRefCount;
};

struct SmartPtr_14000ac90 {
	TESObjectREFR* p;
	SmartPtr_14000ac90(TESObjectREFR* a) throw() : p(a) {}
	~SmartPtr_14000ac90() throw() {
		BSHandleRefObjectStub* r = (BSHandleRefObjectStub*)((char*)p + 0x20);
		if ((_InterlockedDecrement((long*)&r->uiRefCount) & 0x3ff) == 0)
			r->DeleteThis();
	}
	operator TESObjectREFR*() const { return p; }
};

bool FUN_14000ac90(const unsigned int* apHandle, TESObjectREFR*& arPtr) throw();

struct REFR_LOCK {
	uint8_t pad00[0x10];
	uint8_t flags;
};
struct ExtraLock {
	uint8_t pad00[0x18];
	REFR_LOCK* pLock;
};
const ExtraLock* FUN_140480070(const TESObjectREFR* apRef) throw();
REFR_LOCK* FUN_14047fee0(const TESObjectREFR* apRef) throw();

void FUN_141b10d00(void* apBase) throw();
void FUN_141b10fc0(void* apBase) throw();
void FUN_141b114b0(void* apAlloc) throw();

struct TableId;
void TableId_Lookup(TableId* apId) throw();

class BSFixedStringCS {
public:
	void* pData;
	~BSFixedStringCS() throw();
};

class BSTSmallArrayHeapAllocatorCore {
public:
	void Deallocate() throw();
};

struct ScrapAlloc {
	void* heap;
	void* data;
	uint32_t capacity;
	ScrapAlloc() throw() : heap(0), data(0), capacity(0) {}
};

struct ArrBasePod {
	uint32_t size;
};

struct ArrBase {
	uint32_t size;
	ArrBase() throw() { FUN_141b10d00(this); }
	~ArrBase() throw() { FUN_141b10fc0(this); }
};

class InventoryUserUIInterfaceEntry;

struct EntryPtrArray {
	ScrapAlloc alloc;
	ArrBase base;
	~EntryPtrArray() throw() {
		if (alloc.data) {
			FUN_141b114b0(&alloc);
			base.size = 0;
		}
	}
	const InventoryUserUIInterfaceEntry*& operator[](uint32_t i) { return ((const InventoryUserUIInterfaceEntry**)alloc.data)[i]; }
};

struct ShortSmallArray {
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	union { void* heap; char buf[8]; };
	ArrBasePod base;
	void* QData() { return bLocal ? (void*)buf : heap; }
};

bool FUN_140a97480(const ShortSmallArray* apSrc, ShortSmallArray& arDst) throw();

struct InventoryHandle {
	uint64_t id;
};
void FUN_1401a3480(InventoryHandle* apThis, const InventoryHandle* apOther) throw();

class InventoryUserUIInterfaceEntry {
public:
	InventoryHandle handle;
	ShortSmallArray stackA;
	InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& rhs) throw() {
		FUN_1401a3480(&handle, &rhs.handle);
		stackA.uiCapacity = 0;
		stackA.bLocal = 1;
		FUN_141b10d00(&stackA.base);
		FUN_140a97480(&rhs.stackA, stackA);
	}
	~InventoryUserUIInterfaceEntry() throw() {
		if (stackA.QData()) {
			((BSTSmallArrayHeapAllocatorCore*)&stackA)->Deallocate();
			stackA.base.size = 0;
		}
		FUN_141b10fc0(&stackA.base);
		TableId_Lookup((TableId*)&handle);
	}
};

template <int A, int B> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
	unsigned int h;
	BSPointerHandle(unsigned int a) throw() : h(a) {}
	BSPointerHandle(const BSPointerHandle& r) throw() : h(r.h) {}
};

class InventoryItemDisplayData {
public:
	BSFixedStringCS name;
	uint8_t pad08[0x10];
	InventoryItemDisplayData(const char* apText) throw();
	InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, const InventoryUserUIInterfaceEntry& arEntry) throw();
};

template <int N> class BSTSmallArrayHeapAllocator {};
template <class T, class A> class BSTArray {
public:
	unsigned int Add(T&& arItem) throw();
};
template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

struct AddEntryFunctor {
	EntryPtrArray* pEntries;
};
void FUN_140a985c0(void* apInterface, AddEntryFunctor& arFunctor) throw();

extern const char DAT_142d18c4c[];

template <class T> inline void ClampIdx(T& arVal, T aMin, T aMax) {
	if (arVal > aMax)
		arVal = aMax;
	else if (arVal < aMin)
		arVal = aMin;
}

class HUDQuickContainerDataModel {
public:
	void PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA);

	uint8_t pad000[0x1b0];
	uint8_t InvInterface[0x58];
	unsigned int ContainerHandle;
	uint8_t pad20c[0x270 - 0x20c];
	int TopItemIndex;
	int SelectedItemIndex;
	int TotalItemCount;
};

void HUDQuickContainerDataModel::PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA)
{
	unsigned int uiHandle = ContainerHandle;
	TESObjectREFR* pRef = 0;
	FUN_14000ac90(&uiHandle, pRef);
	if (!pRef)
		return;
	SmartPtr_14000ac90 spcontainer(pRef);

	const REFR_LOCK* pLock = FUN_140480070(spcontainer.p) ? FUN_140480070(spcontainer.p)->pLock : FUN_14047fee0(spcontainer.p);
	if (pLock && (pLock->flags & 1)) {
		arDataA.Add(InventoryItemDisplayData("$LockedContainer"));
	} else {
		EntryPtrArray entriesA;
		AddEntryFunctor addEntryFunctor;
		addEntryFunctor.pEntries = &entriesA;
		FUN_140a985c0(InvInterface, addEntryFunctor);

		TotalItemCount = entriesA.base.size;
		if (TotalItemCount > 5) {
			ClampIdx(TopItemIndex, 0, TotalItemCount - 5);
		} else {
			TopItemIndex = 0;
		}

		int iCount = 4 + (TopItemIndex + 4 >= TotalItemCount - 1);
		if (TotalItemCount < iCount)
			iCount = TotalItemCount;
		ClampIdx(SelectedItemIndex, 0, TotalItemCount - 1);

		for (int i = 0; i < iCount; i++) {
			const InventoryUserUIInterfaceEntry* rentry = entriesA[TopItemIndex + i];
			InventoryUserUIInterfaceEntry entry(*rentry);
			arDataA.Add(InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(ContainerHandle), entry));
		}

		if (TopItemIndex + 4 < TotalItemCount - 1)
			arDataA.Add(InventoryItemDisplayData(DAT_142d18c4c));
	}
}
}   // namespace f4m_140a92050

// @f4 0x140a92300
namespace f4m_140a92300 {
// src: reasoned name. An object with a list at +0x100.
struct ListOwner100 {
    char unk000[0x100];
    void* list;  // 100
};

// src: reasoned name. What the walk is given: the owner and where to record a find.
struct OwnerFindContext {
    ListOwner100* owner;  // 00
    bool* found;          // 08
};

void FUN_140a98470(void* list, OwnerFindContext* context);  // the walk

// src: reasoned name (the first parameter is unused). Whether the walk over the owner's list finds a match.
bool FUN_140a92300(void* unused, ListOwner100* owner)
{
    bool found = false;
    OwnerFindContext context = {owner, &found};
    FUN_140a98470(owner->list, &context);
    return found;
}
}   // namespace f4m_140a92300

// @f4 0x140a92510
namespace f4m_140a92510 {
// src: PC_PDB_2019 0x140a92510 (HUDQuickContainerDataModel::OnTransfer, Game/Interface/HUD/HUDQuickContainerDataModel.cpp):
// opens the full container menu for the container the quick-container HUD shows, in the mode that fits its kind.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    NiPointer& operator=(NiPointer&& arOther) { T* p = arOther.m_pObject; arOther.m_pObject = 0; m_pObject = p; return *this; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ac90(const unsigned int& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut) throw();

// Reasoned: keeps the reference behind a handle alive while it is used.
struct REFRLock
{
    REFRLock(const unsigned int& arHandle) throw()
    {
        NiPointer<TESObjectREFR> spLookup;
        FUN_14000ac90(arHandle, spLookup);
        spRef = static_cast<NiPointer<TESObjectREFR>&&>(spLookup);
    }

    NiPointer<TESObjectREFR> spRef;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool ActivatePickRef();
};

extern PlayerCharacter* DAT_145aa4388;   // the player singleton

// src: PC_PDB_2019 (ContainerMenuMode)
enum ContainerMenuMode
{
    CMM_LOOT = 0,
    CMM_TEAMMATE = 1,
    CMM_POWER_ARMOR = 3,
    CMM_TURRET = 4,
    CMM_WORKSHOP = 6,
    CMM_CREATURE = 8
};

// src: PC_PDB_2019 (ContainerMenu)
class ContainerMenu
{
public:
    static void OpenContainerMenu(TESObjectREFR& arRef, ContainerMenuMode aeMode, bool abPickpocket);
};

// src: PC_PDB_2019 (HUDQuickContainerDataModel, reduced: the quick-container state's handle and kind)
class HUDQuickContainerDataModel
{
public:
    void OnTransfer() throw();

private:
    void BeforeOpeningAnotherMenu();

    char unk00[0xd4];
    unsigned int hInventoryRef;    // d4
    char unkd8[0xf4 - 0xd8];
    int iContainerType;            // f4
};

void HUDQuickContainerDataModel::OnTransfer() throw()
{
    REFRLock spinventoryRef(hInventoryRef);
    TESObjectREFR* pinventoryRef = spinventoryRef.spRef;
    if (pinventoryRef) {
        BeforeOpeningAnotherMenu();
        switch (iContainerType) {
        case 0:
            DAT_145aa4388->ActivatePickRef();
            break;
        case 1:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_POWER_ARMOR, false);
            break;
        case 3:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_LOOT, false);
            break;
        case 4:
        case 5:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_WORKSHOP, false);
            break;
        case 6:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_TEAMMATE, false);
            break;
        case 2:
        case 7:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, iContainerType == 7 ? CMM_CREATURE : CMM_TURRET, false);
            break;
        }
    }
}
}   // namespace f4m_140a92510

// @f4 0x140a92d60
namespace f4m_140a92d60 {
class TESObject;
class TESBoundObject;
class TESObjectREFR;
class BSTSmallArrayHeapAllocatorCore;
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore*);

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        unsigned *heap;
        unsigned buffer[Bytes / sizeof(unsigned)];
    };
    void Deallocate() { FUN_141b11be0(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        FUN_141b10d00(&base);
    }
    void Clear() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? alloc.buffer : alloc.heap) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

enum REMOVE_TYPE {};
extern const char DAT_142d18c50[];
class ExtraDataList {
public:
  mutable long uiRefCount;
  ~ExtraDataList();
  float GetHealthPerc() const throw();
};
class TESObject {
public:
  struct VTable {
    void* precedingMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject*, TESObjectREFR*);
  };
  VTable* methods;
};
class TESBoundObject : public TESObject {};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSInventoryItem {
public:
  struct Stack {
    char stackData[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
  };
  static BGSInventoryItem& GetScratchItem();
  template<class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* stack = spStackData; result == BSContainer::Continue && stack; stack = stack->spNextStack)
      result = visit(*stack);
    return result;
  }
  TESBoundObject* pObject;
  Stack* spStackData;
};
class BSReadWriteLock { public: void LockForRead(); void UnlockRead(); };
class ReadLock {
public:
  BSReadWriteLock* lock;
  ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
  ~ReadLock() { if (lock) lock->UnlockRead(); }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
      BGSInventoryItem* p;
      Iterator(BGSInventoryItem* pos) : p(pos) {}
      BGSInventoryItem& operator*() const { return *p; }
      Iterator& operator++() { ++p; return *this; }
      bool operator!=(const Iterator& rhs) const { return p != rhs.p; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESContainer;
class ObjectRefHandle {
public:
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle& h) : value(h.value) {}
};
class TESObjectREFR {
public:
  TESContainer* GetContainer() const;
  template<class Visitor> void ForEachInventoryItem(Visitor&, bool) const;
  struct VTable {
    void* precedingMethods[109];
    ObjectRefHandle* (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
  };
  VTable* methods;
  char referenceState[0xf8 - 8];
  BGSInventoryList* pInventoryList;
  void DisableInputForPlayer(const char*, unsigned);
};
class PlayerCharacter : public TESObjectREFR {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    bool state[2];
  };
  void AddPlayerRemoveItemEvent(TESObject*, TESObjectREFR*, TESObjectREFR*, REMOVE_TYPE);
};
extern void FUN_140ec2130(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
extern void FUN_140ec2180(PlayerCharacter::ScopedInventoryChangeMessageContext*);
extern PlayerCharacter* DAT_145aa4388;
extern float DAT_14372a848;
namespace PowerArmor { bool IsPowerArmorBattery(const TESBoundObject*) throw(); }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
public:
  T* pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
    if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() { if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject; }
};
namespace PowerArmor {
  void HandleItemTransfer(TESObjectREFR&, TESBoundObject&, bool, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>) throw(); // Q14: the transfer consumes its temporary without unwind cleanup.
}
class HUDQuickContainerDataModel {
  void TransferBestPowerArmorBattery(TESObjectREFR& arContainer);
};
struct HealthiestBatteryCollector {
  TESBoundObject* battery;
  unsigned bestIndex;
  const BGSInventoryItem* current;
  float health;
  unsigned stackIndex;
  HealthiestBatteryCollector() : battery(0), bestIndex(0), current(0), health(0.0f), stackIndex(0) {}
  BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
    current = &item;
    stackIndex = 0;
    item.ForEachStack(*this);
    if (health >= DAT_14372a848) return BSContainer::Stop;
    return BSContainer::Continue;
  }
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
    TESBoundObject* object = current->pObject;
    if (PowerArmor::IsPowerArmorBattery(object)) {
      float charge = stack.spExtra->GetHealthPerc();
      if (!(charge >= 0.0f))
        charge = DAT_14372a848;
      if (charge > health) {
        battery = current->pObject;
        bestIndex = stackIndex;
        health = charge;
      }
    }
    ++stackIndex;
    if (DAT_14372a848 > health) return BSContainer::Continue;
    return BSContainer::Stop;
  }
};
template<class Visitor> __forceinline void VisitInventory(BGSInventoryList& inventory, Visitor& collectBatteries) {
    ReadLock guard(inventory.RWLock);
    for (auto first = inventory.DataA.begin(), end = inventory.DataA.end(); first != end; ++first) {
      if (collectBatteries(*first) != BSContainer::Continue) break;
    }
}
struct ContainerBatteryVisitor {
  BGSInventoryItem& scratch;
  HealthiestBatteryCollector& visitor;
};
class TESContainer {
public:
  template<class Visitor> BSContainer::ForEachResult ForEachContainerObject(Visitor&);
};
template<class Visitor> __forceinline void TESObjectREFR::ForEachInventoryItem(Visitor& visitor, bool skipOriginal) const {
  if (pInventoryList) {
    VisitInventory(*pInventoryList, visitor);
  } else if (!skipOriginal) {
    TESContainer* container = GetContainer();
    if (container) {
      ContainerBatteryVisitor apply = { BGSInventoryItem::GetScratchItem(), visitor };
      container->ForEachContainerObject(apply);
    }
  }
}
// src: PC_PDB_2019 0x140a92d60
void HUDQuickContainerDataModel::TransferBestPowerArmorBattery(TESObjectREFR& arContainer) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
  FUN_140ec2130(&scopedMessageContext, true, false);
  HealthiestBatteryCollector collectBatteries;
  DAT_145aa4388->ForEachInventoryItem(collectBatteries, true);
  if (collectBatteries.battery) {
    PlayerCharacter* player = DAT_145aa4388;
    player->AddPlayerRemoveItemEvent(collectBatteries.battery, player, &arContainer, static_cast<REMOVE_TYPE>(6));
    unsigned index = collectBatteries.bestIndex;
    RemoveItemData data(collectBatteries.battery, 1, 4, &arContainer);
    if (index != ~0u) data.stackData.push(index);
    {
      ObjectRefHandle handle;
      player = DAT_145aa4388;
      player->methods->RemoveItem(player, &handle, data);
    }
    collectBatteries.battery->methods->HandleRemoveItemFromContainer(collectBatteries.battery, DAT_145aa4388);
    PowerArmor::HandleItemTransfer(arContainer, *collectBatteries.battery, false, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>());
    DAT_145aa4388->DisableInputForPlayer(DAT_142d18c50, 0x924);
    data.stackData.Clear();
  }
  FUN_140ec2180(&scopedMessageContext);
}
}   // namespace f4m_140a92d60

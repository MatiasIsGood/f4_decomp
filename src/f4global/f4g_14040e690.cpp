#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
struct BGSSaveLoadGame {
  char saveLoadState[0x360];
  unsigned flags;
  bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
};
extern BGSSaveLoadGame *DAT_145a73360;
class BSReadWriteLock {
public:
  unsigned uiWriterThread, uiLock;
  void LockForRead() throw();
  void UnlockRead() throw();
};
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &l) throw() : lock(&l) { l.LockForRead(); }
  ~ReadGuard() throw() {
    if (lock)
      lock->UnlockRead();
  }
};
class HasQuestObjectFunctor {
public:
  bool hasQuestObject;
  HasQuestObjectFunctor() throw() : hasQuestObject(false) {}
};
struct InventoryArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern int FUN_14041d550(InventoryArray *, HasQuestObjectFunctor &) throw();
class ExtraDataList;
class TESContainer : public BaseFormComponent {};
class TESBoundObject : public TESForm {};
inline bool IsBoundForm(TESForm *form) throw() { return form->IsBoundObject(); }
extern BaseFormComponent *FUN_140154b60(TESForm *, unsigned) throw();
class BGSInventoryList {
public:
  char eventSource[0x58];
  InventoryArray DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
  void FUN_1401ac290() throw();
  void BuildFromContainer(const TESContainer &) throw();
  void AddItem(TESBoundObject *, unsigned, ExtraDataList *,
               unsigned short) throw();
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void reset() throw() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() throw() : value(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw()
      : value(other.value) {}
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    DropHandle;
class HandleManager;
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
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  explicit BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
typedef BSSimpleList<DropHandle> DroppedList;
class DroppedItems : public DroppedList {
public:
  void RemoveFront() throw();
};
class ExtraDataList {
public:
  char extraData[0x28];
  ExtraDataList() throw();
  DroppedItems *FUN_14008cc40() throw();
  void FUN_14008cb10(DropHandle) throw();
  bool HasQuestObjectAlias() const throw();
  unsigned GetExtraInvestedGold() const throw();
};
extern bool FUN_1400b3420(DroppedList *) throw();
extern void FUN_1400b4c40(DroppedList *, void *, void *) throw();
extern void *FUN_1400030d0(size_t) throw();
extern TESForm *FUN_140152c90(unsigned) throw();
class NiAVObject;
struct OBJ_REFR {
  float Angle[4], Location[4];
  TESBoundObject *pObjectReference;
  char alignment[8];
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceBases[0x88];
  void *pParentCell;
  OBJ_REFR data;
  void *pLoadedData;
  BGSInventoryList *pInventoryList;
  BSTSmartPointer<ExtraDataList> spExtraList;
  struct Methods {
    void *formAndReferenceMethods[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
    void *modelAndInventoryMethods[31];
    void (*DestroyInventoryList)(TESObjectREFR *);
  };
  Methods *methods() const { return *reinterpret_cast<Methods *const *>(this); }
  TESContainer *GetContainer() const throw() {
    return data.pObjectReference ? static_cast<TESContainer *>(FUN_140154b60(
                                       data.pObjectReference, 'TNCC'))
                                 : 0;
  }
  void RemoveNonAliasInventoryItems() throw();
  bool InitInventoryIfRequired(bool) throw();
  void MarkDroppedForDeletion() throw() {
    SetDelete(true);
    SetAltered(true);
    methods()->Set3D(this, 0, true);
  }
  void ClearInventoryList() throw() { methods()->DestroyInventoryList(this); }
  bool MakeInventoryChanges() throw();
  virtual void ResetInventory(bool) throw();
};
class Actor : public TESObjectREFR {
public:
  void ClearProcessItems() throw();
};
inline void DroppedItems::RemoveFront() throw() {
  DroppedList *&next = this->m_pkNext;
  DroppedList *removed = next;
  if (next) {
    this->m_pkNext = removed->m_pkNext;
    this->m_item = removed->m_item;
    removed->m_pkNext = 0;
    FUN_1400b4c40(removed, 0, 0);
    MemoryManager::Instance().Deallocate(removed, false);
  } else {
    this->m_item.value = 0;
  }
}
// src: PC_PDB_2019 0x14040e690
void TESObjectREFR::ResetInventory(bool abLeveledOnly) throw() {
  MemoryContext context(0x5f);
  if (!DAT_145a73360->IsLoading()) {
    HasQuestObjectFunctor functor;
    BGSInventoryList *inventory = pInventoryList;
    if (inventory) {
      {
        ReadGuard guard(inventory->RWLock);
        FUN_14041d550(&inventory->DataA, functor);
      }
      if (functor.hasQuestObject)
        abLeveledOnly = true;
    }
  }
  if (!GetContainer())
    return;
  if (!DAT_145a73360->IsLoading()) {
    if (abLeveledOnly) {
      if (pInventoryList)
        pInventoryList->FUN_1401ac290();
    } else {
      RemoveNonAliasInventoryItems();
      if (pInventoryList && pInventoryList->DataA.size) {
        TESContainer *container = GetContainer();
        if (container)
          pInventoryList->BuildFromContainer(*container);
      }
    }
  }
  Actor *actor = cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
  if (actor)
    actor->ClearProcessItems();
  if (DAT_145a73360->IsLoading() ||
      (pInventoryList && !pInventoryList->DataA.size))
    ClearInventoryList();
  InitInventoryIfRequired(!abLeveledOnly);
  DroppedItems *list = spExtraList->FUN_14008cc40();
  while (list && !FUN_1400b3420(list)) {
    BSPointerHandleSmartPointer<TESObjectREFR> spdropref(list->m_item);
    TESObjectREFR *const &drop = spdropref.ptr;
    if (drop) {
      drop->spExtraList->FUN_14008cb10(DropHandle());
      if (!drop->spExtraList->HasQuestObjectAlias()) {
        drop->MarkDroppedForDeletion();
      }
    }
    list->RemoveFront();
  }
  unsigned gold = spExtraList->GetExtraInvestedGold();
  if (gold) {
    TESForm *form = FUN_140152c90(15);
    if (form && IsBoundForm(form) && MakeInventoryChanges()) {
      void *memory = FUN_1400030d0(sizeof(ExtraDataList));
      ExtraDataList *extra = memory ? new (memory) ExtraDataList : 0;
      pInventoryList->AddItem(static_cast<TESBoundObject *>(form), gold, extra,
                              0);
    }
  }
}

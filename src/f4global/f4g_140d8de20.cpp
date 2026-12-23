#include "AIProcess.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
  static BGSInventoryItem &GetScratchItem();
  struct Stack {
    char refData[16];
    Stack *spNext;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *spStackData;
};
class BGSInventoryList {
public:
  char events[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    struct Iterator {
      BGSInventoryItem *p;
      explicit Iterator(BGSInventoryItem *item) : p(item) {}
      BGSInventoryItem &operator*() const { return *p; }
      BGSInventoryItem *operator->() const { return p; }
      Iterator &operator++() {
        ++p;
        return *this;
      }
      bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    };
    Iterator begin() {
      return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data));
    }
    Iterator end() {
      return Iterator(empty() ? 0
                              : static_cast<BGSInventoryItem *>(data) + size);
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
enum PACK_TARG_TYPE : int {
  TargetReference,
  TargetObject,
  TargetType,
  TargetAlias
};
enum PACKAGE_OBJECT_TYPE : int;
class PackageTarget {
public:
  PACK_TARG_TYPE GetTargType() const;
  PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};
class TESPackage : public TESForm {
public:
  char packageData[0x40 - sizeof(TESForm)];
  PackageTarget *pPackTarg;
};
class TESContainer;
namespace BSContainer {
enum ForEachResult : int { Continue = 1 };
}
struct GetObjectbyPackObjTypeFunctor {
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem);
  int type;
  TESBoundObject *object;
  unsigned count;
};
struct FindItem {
  TESBoundObject *object;
  unsigned refID;
  bool found;
};
template <class Visitor> struct InventoryVisitor {
  BGSInventoryItem &scratch;
  Visitor &visitor;
};
extern ActorPackage *FUN_140e72d30(AIProcess *);
// The original reference handle returns through a hidden second argument.
extern Handle *FUN_14008b620(const ExtraDataList *, Handle *);
extern unsigned DAT_1438cce04;
extern TESContainer *FUN_1404011f0(const TESObjectREFR *);

// Both container calls pass the scratch item and visitor together by reference.
extern void FUN_140dd6600(TESContainer *,
                          InventoryVisitor<GetObjectbyPackObjTypeFunctor> &);
extern void FUN_140dd6770(TESContainer *, InventoryVisitor<FindItem> &);
// The result is a form pointer used as the receiver of IsBoundObject.
extern TESBoundObject *FUN_140729530(const PackageTarget *);

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern bool FUN_14000ab60(Handle &, RefPointer &);
class TargetPointer : public RefPointer {
public:
  TargetPointer(Handle handle) { FUN_14000ac90(handle, *this); }
};
// The shared Actor layout omits this method. The first argument is the actor.
// src: PC_PDB_2019 0x140d8de20
TESBoundObject *GetObjectBeingEscorted(Actor *actor, unsigned *apuiRefID) {
  TESBoundObject *result = 0;
  unsigned refID = 0;
  if (actor->pCurrentProcess &&
      actor->pCurrentProcess->CurrentPackage.pPackage) {
    PackageTarget *target =
        actor->pCurrentProcess->CurrentPackage.pPackage->pPackTarg;
    if (target) {
      switch (target->GetTargType()) {
      case TargetReference:
      case TargetAlias: {
        // The lookup releases its temporary before reading the borrowed
        // reference.
        if (TESObjectREFR *ref =
                TargetPointer(FUN_140e72d30(actor->pCurrentProcess)->hTarget)) {
          result = ref->data.pObjectReference;
          refID = ref->iFormID;
        }
        break;
      }
      case TargetObject:
        if (FUN_140729530(target) && FUN_140729530(target)->IsBoundObject())
          result = FUN_140729530(target);
        break;
      case TargetType:
        if (actor->pInventoryList) {
          GetObjectbyPackObjTypeFunctor func = {target->GetTargObjectType(), 0,
                                                0};
          BGSInventoryList *inventory = actor->pInventoryList;
          if (inventory) {
            ReadGuard guard(inventory->RWLock);
            for (auto it = inventory->DataA.begin(),
                      last = inventory->DataA.end();
                 it != last; ++it)
              if (func(*it) != BSContainer::Continue)
                break;

          } else if (TESContainer *container = FUN_1404011f0(actor)) {
            InventoryVisitor<GetObjectbyPackObjTypeFunctor> visitor = {
                BGSInventoryItem::GetScratchItem(), func};
            FUN_140dd6600(container, visitor);
          }
          result = func.object;
        }
        break;
      }
      if (result) {
        FindItem findIt = {result, refID, false};
        BGSInventoryList *inventory = actor->pInventoryList;
        if (inventory) {
          ReadGuard guard(inventory->RWLock);
          for (auto it = inventory->DataA.begin(),
                    last = inventory->DataA.end();
               it != last; ++it) {
            if (it->pObject == findIt.object) {
              if (!findIt.refID)
                findIt.found = true;
              else {
                BGSInventoryItem::Stack *stack = it->spStackData;
                do {
                  if (!stack)
                    break;
                  Handle handle;
                  FUN_14008b620(stack->spExtra, &handle);
                  if (handle.iBits != DAT_1438cce04) {
                    RefPointer ref;
                    FUN_14000ab60(handle, ref);
                    if (ref && ref->iFormID == findIt.refID)
                      findIt.found = true;
                  }
                  stack = stack->spNext;
                } while (!findIt.found);
              }
            }
            if (findIt.found)
              break;
          }

        } else if (TESContainer *container = FUN_1404011f0(actor)) {
          InventoryVisitor<FindItem> visitor = {
              BGSInventoryItem::GetScratchItem(), findIt};
          FUN_140dd6770(container, visitor);
        }
        if (findIt.found) {
          if (apuiRefID)
            *apuiRefID = refID;
        } else
          result = 0;
      }
    }
  }
  return result;
}

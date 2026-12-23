#include "BSTArray.h"
#include "f4_common.h"
#include <intrin.h>

class TESBoundObject;

// The process heap.
class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
};
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline void *AllocateFromHeap(unsigned __int64 aSize) throw() {
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  }
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980)
      ->Allocate(aSize, 0, false);
}

// A reference count for objects held by BSTSmartPointer.
struct BSIntrusiveRefCounted {
  volatile long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}

  BSTSmartPointer &operator=(T *apPointer) throw() {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer) {
        _InterlockedIncrement(&apPointer->uiRefCount);
      }
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          pOld->Destroy();
        }
      }
    }
    return *this;
  }

  T *get() const { return pPointer; }
  operator T *() const { return pPointer; }
  T *operator->() const { return pPointer; }

  T *pPointer;
};

struct InventoryExtraData;
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &arCompare) const throw();
  char GetQuickkeyIndex() const throw();
  void SetFavorite(char acQuickkeyIndex) throw();
};

// A handle to a reference.
struct ObjectRefHandle {
  ObjectRefHandle() : uiHandle(0) {}
  ObjectRefHandle(const ObjectRefHandle &aRhs) : uiHandle(aRhs.uiHandle) {}

  bool operator==(const ObjectRefHandle &aRhs) const {
    return uiHandle == aRhs.uiHandle;
  }

  unsigned int uiHandle;
};

class BGSInventoryItem {
public:
  // A count of identical objects that share one extra data list.
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(InventoryExtraData *, unsigned, unsigned short) throw();
    Stack(const Stack &arOther) throw();
    virtual ~Stack();

    void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
    void operator delete(void *) throw();
    void Destroy() throw() { delete this; }

    BSTSmartPointer<Stack> spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };

  class StackDataWriteFunctor {
  public:
    StackDataWriteFunctor()
        : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    void WriteData(TESBoundObject &arBaseObj, Stack &arStack) throw();

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  class ModCountFunctor : public StackDataWriteFunctor {
  public:
    ModCountFunctor(int aiCountDelta) : iCountDelta(aiCountDelta) {}
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack);

    int iCountDelta;
  };

  unsigned int SumStackCounts() const throw();

  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

extern bool FUN_1401a5900(const BGSInventoryItem::Stack *self,
                          const BGSInventoryItem::Stack &arCompStack) throw();

namespace BGSInventoryListEvent {
struct Event {
  Event(unsigned short ausChangeType, ObjectRefHandle ahOwner,
        TESBoundObject *apObjAffected, unsigned int auiCount,
        unsigned int auiStackID)
      : usChangeType(ausChangeType), hOwner(ahOwner),
        pObjAffected(apObjAffected), uiCount(auiCount), uiStackID(auiStackID) {}

  unsigned short usChangeType;
  ObjectRefHandle hOwner;
  TESBoundObject *pObjAffected;
  unsigned int uiCount;
  unsigned int uiStackID;
};
} // namespace BGSInventoryListEvent

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();

  char eventSourceState[0x58];
};

class BSReadWriteLock {
public:
  bool IsWritingThread() throw();
  void LockForWrite() throw();
  void UnlockWrite() throw();

  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) {
    pLock->LockForWrite();
  }
  ~BSAutoWriteLock() throw() {
    if (pLock) {
      pLock->UnlockWrite();
    }
  }

  BSReadWriteLock *pLock;
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *) throw();
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *) throw();
extern CRITICAL_SECTION DAT_1458d49b0;

class BSCriticalSectionLock {
public:
  explicit BSCriticalSectionLock(CRITICAL_SECTION &arSection) throw()
      : pSection(&arSection) {
    EnterCriticalSection(pSection);
  }
  ~BSCriticalSectionLock() throw() { LeaveCriticalSection(pSection); }

  CRITICAL_SECTION *pSection;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

extern unsigned int FUN_1401ae9b0(void *self, TESBoundObject *aP0,
                                  BGSInventoryItem::Stack aP1) throw();

extern ObjectRefHandle DAT_145aa4390;
extern float DAT_1458d4a60;

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
  void AddItem(TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
               unsigned int *apOldCount, unsigned int *apNewCount) throw();
  void AddItem_PostLock(TESBoundObject *apObject,
                        const BGSInventoryItem::Stack &arStack,
                        unsigned int *apOldCount,
                        unsigned int *apNewCount) throw();
  void SetCachedWeightDirty() throw();
  void AddItem(TESBoundObject *, unsigned, ExtraDataList *, unsigned short);

  BSTArray<BGSInventoryItem> DataA;
  float fCachedWeight;
  ObjectRefHandle hOwner;
  BSReadWriteLock RWLock;
};

__forceinline void BGSInventoryList::SetCachedWeightDirty() throw() {
  if (hOwner == DAT_145aa4390) {
    if (fCachedWeight != -1.0f) {
      DAT_1458d4a60 = fCachedWeight;
    }
  }
  fCachedWeight = -1.0f;
}

__forceinline void BGSInventoryList::AddItem_PostLock(
    TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
    unsigned int *apOldCount, unsigned int *apNewCount) throw() {
  bool bDone = false;
  char cQuickkey = -2;
  if (apOldCount) {
    *apOldCount = 0;
  }
  if (apNewCount) {
    *apNewCount = 0;
  }
  for (unsigned int i = 0; !bDone && i < DataA.size; ++i) {
    if (apObject == DataA[i].pObject) {
      BGSInventoryItem::Stack *pStack = 0;
      unsigned int uiStackID = 0;
      do {
        pStack =
            pStack ? pStack->spNextStack.get() : DataA[i].spStackData.get();
        if (FUN_1401a5900(pStack, arStack)) {
          if (apOldCount) {
            *apOldCount = pStack->uiCount;
          }
          BGSInventoryItem::ModCountFunctor functor(arStack.uiCount);
          functor.WriteData(*apObject, *pStack);
          if (apNewCount) {
            *apNewCount = pStack->uiCount;
          }
          bDone = true;
          Notify(BGSInventoryListEvent::Event(1, hOwner, apObject,
                                              pStack->uiCount, uiStackID));
        } else if (cQuickkey == -2 &&
                   !pStack->spExtra->CompareListForUI(*arStack.spExtra)) {
          cQuickkey = pStack->spExtra->GetQuickkeyIndex();
        }
        ++uiStackID;
      } while (!bDone && pStack->spNextStack);
      if (!bDone) {
        BSCriticalSectionLock lock(DAT_1458d49b0);
        pStack->spNextStack = new BGSInventoryItem::Stack(arStack);
        if (pStack->spNextStack && cQuickkey != -2) {
          pStack->spNextStack->spExtra->SetFavorite(cQuickkey);
        }
        if (apNewCount) {
          *apNewCount = arStack.uiCount;
        }
        bDone = true;
        Notify(BGSInventoryListEvent::Event(0, hOwner, apObject, 0, uiStackID));
      }
    }
  }
  if (!bDone) {
    BSCriticalSectionLock lock(DAT_1458d49b0);
    const unsigned int uiIndex = FUN_1401ae9b0(&DataA, apObject, arStack);
    if (apNewCount && uiIndex < DataA.size) {
      *apNewCount = DataA[uiIndex].SumStackCounts();
    }
    Notify(BGSInventoryListEvent::Event(2, hOwner, apObject, 0, 0));
  }
  SetCachedWeightDirty();
}

__forceinline void BGSInventoryList::AddItem(
    TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
    unsigned int *apOldCount, unsigned int *apNewCount) throw() {
  if (RWLock.IsWritingThread()) {
    AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
  } else {
    BSAutoWriteLock lock(RWLock);
    AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
  }
}

// src: PC_PDB_2019 0x1401ab460
void BGSInventoryList::AddItem(TESBoundObject *apObj, unsigned auiCount,
                               ExtraDataList *apExtra,
                               unsigned short ausFlags) {
  BGSInventoryItem::Stack newItemData(
      reinterpret_cast<InventoryExtraData *>(apExtra), auiCount, ausFlags);
  AddItem(apObj, newItemData, 0, 0);
}

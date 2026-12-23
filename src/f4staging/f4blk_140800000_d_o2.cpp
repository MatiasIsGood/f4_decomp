// src/f4staging/f4blk_140800000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14080dc60
namespace f4m_14080dc60 {
class AIProcess;
class Actor;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


extern void FUN_140e79d20(AIProcess *self) throw();
extern void FUN_14080f970(void *self, Actor &arActor) throw();
extern void FUN_141b11be0(void *self) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x142 - 0x10c];
  bool bInScene;
  char pad143[0x150 - 0x143];
};

template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};

struct HandleSmallArray {
  unsigned capacity;
  unsigned pad4;
  void *data;
  unsigned size;
  void Clear() throw() {
    void *items = (capacity & 0x80000000u) ? static_cast<void *>(&data) : data;
    if (items) {
      FUN_141b11be0(this);
      size = 0;
    }
  }
};

class BGSSynchronizedAnimationInstance {
public:
  void Revert();
  void RevertActorForSyncAnim(Actor &arActor) throw();

  void *vtable;
  void *refCount;
  SceneArray<CharacterData> CurSceneCharactersA;
  HandleSmallArray AllSceneCharactersA;
  char pad[0xa0 - 0x40];
  unsigned uiCurrentNumCharactersInScene;
};

// src: PC_PDB_2019 0x14080dc60
void BGSSynchronizedAnimationInstance::Revert() {
  CharacterData *current = CurSceneCharactersA.begin();
  CharacterData *end = CurSceneCharactersA.end();
  for (; current != end; ++current) {
    if (current->bInScene) {
      NiPointer<TESObjectREFR> spRef;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(current->hRef, spRef);
      if (spRef) {
        Actor *pActor = spRef->formType == 0x41 ? static_cast<Actor *>(spRef.m_pObject) : 0;
        if (pActor) {
          if (pActor->currentProcess)
            FUN_140e79d20(pActor->currentProcess);
          RevertActorForSyncAnim(*pActor);
        }
      }
    }
  }
  if (uiCurrentNumCharactersInScene) {
    unsigned long long n = uiCurrentNumCharactersInScene;
    do {
      if (uiCurrentNumCharactersInScene)
        --uiCurrentNumCharactersInScene;
      --n;
    } while (n);
  }
  AllSceneCharactersA.Clear();
}
}   // namespace f4m_14080dc60

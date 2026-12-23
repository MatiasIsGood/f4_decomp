// src/f4staging/f4blk_1408a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1408a2b00
namespace f4m_1408a2b00 {
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator {
    iterator() : pItem(0) {}
    iterator(T *apItem) : pItem(apItem) {}
    // Q14: the user assignment with a self test (and begin()/end() assigning into a default iterator) keeps the loop iterator in memory as the game does.
    iterator &operator=(const iterator &aRhs) {
      if (this != &aRhs)
        pItem = aRhs.pItem;
      return *this;
    }
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    T *pItem;
  };
  T *QData() { return static_cast<T *>(data); }
  iterator begin() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData());
    return it;
  }
  iterator end() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData() + size);
    return it;
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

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
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char pad030[0x43c - 0x30];
  unsigned int uiFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle, NiPointer<T> &out) {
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
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};

class CombatViewController : public NiRefObject {
public:
  virtual void FUN_vfunc2();
  virtual void FUN_vfunc3();
  virtual void FUN_vfunc4();
  virtual void Update();
  char pad010[0x28 - 0x10];
  int iPriority;
  unsigned uiFlags;
  bool IsEnabled() const { return (uiFlags & 1) != 0; }
  bool IsUnblocked() const { return (~(uiFlags >> 1) & 1) != 0; }
};

class CombatController {
public:
  void UpdateViewControllers();

  char pad000[0x68];
  ActorHandle hAttacker;
  char pad06c[0xc0 - 0x6c];
  BSTArray<CombatViewController *, BSTArrayHeapAllocator> ViewControllerArray;
  CombatViewController *pActiveViewController;
  char pad0e0[0x178 - 0xe0];
  Actor *spCachedAttacker;
};

// src: PC_PDB_2019 0x1408a2b00
void CombatController::UpdateViewControllers() {
  for (int i = ViewControllerArray.size - 1; i >= 0; --i) {
    CombatViewController *pController = ViewControllerArray[i];
    if (pController->IsUnblocked())
      pController->Update();
  }
  CombatViewController *pBest = 0;
  int iBestPriority = 0;
  BSTArray<CombatViewController *, BSTArrayHeapAllocator>::iterator it = ViewControllerArray.begin();
  const BSTArray<CombatViewController *, BSTArrayHeapAllocator>::iterator itEnd = ViewControllerArray.end();
  for (; it != itEnd; ++it) {
    CombatViewController *pController = *it;
    if (pController->IsUnblocked() && pController->IsEnabled() && pController->iPriority > iBestPriority) {
      iBestPriority = pController->iPriority;
      pBest = pController;
    }
  }
  pActiveViewController = pBest;
  if (pBest && pBest->iPriority >= 3) {
    Actor *pAttacker;
    {
      ActorRef spAttacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
      pAttacker = spAttacker.actor;
    }
    pAttacker->uiFlags |= 0x20000;
  }
}
}   // namespace f4m_1408a2b00

// src/f4staging/f4blk_1424f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1424f1860
namespace f4m_1424f1860 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T *GetData() const { return static_cast<const T *>(data); }
  const T &operator[](unsigned int aiIndex) const { return GetData()[aiIndex]; }
};

class MovementArbiter {
public:
  virtual ~MovementArbiter();
  virtual void *GetArbiterType();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void DetachAgent(class BSTSmartPointerMovementAgent &arAgent);
  long refCount;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void *CanDetach(void *apArbiterType);
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void Kill0();
  virtual void Kill1();
  virtual void Kill2();
  long refCount;
};

class BSTSmartPointerMovementAgent {
public:
  MovementAgent *pObject;
  explicit BSTSmartPointerMovementAgent(MovementAgent *apObject) : pObject(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  ~BSTSmartPointerMovementAgent() {
    MovementAgent *pagent = pObject;
    if (pagent && _InterlockedDecrement(&pagent->refCount) == 0)
      delete pagent;
  }
  operator MovementAgent *() const { return pObject; }
  MovementAgent *operator->() const { return pObject; }
};

// @f4-second-body 0x1424f3200
unsigned int FUN_1424f3200(const BSTTuple<unsigned int, unsigned int> &arTuple) {
  return arTuple.first;
}

class MovementControllerAI {
public:
  class ActiveAgentSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementAgent *Get() const { return reinterpret_cast<MovementAgent *>(taggedPointer & ~uintptr_t(1)); }
    MovementAgent *operator->() const { return Get(); }
    void ClearFlag() { taggedPointer &= ~uintptr_t(1); }
  };
  class ActiveArbiterSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementArbiter *Get() const { return reinterpret_cast<MovementArbiter *>(taggedPointer & ~uintptr_t(1)); }
  };

  struct SmallArbiterArray {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
      void *heap;
      ActiveArbiterSmartPtr local[2];
    };
    unsigned int size;
    const ActiveArbiterSmartPtr &operator[](unsigned int aiIndex) const {
      const ActiveArbiterSmartPtr *pitems = uiUsingInternalBuffer ? local : static_cast<const ActiveArbiterSmartPtr *>(heap);
      return pitems[aiIndex];
    }
  };

  struct KillAgentFunctor {
    struct DetachAgentFromArbiter {
      BSTSmartPointerMovementAgent spAgent;
      explicit DetachAgentFromArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}
      BSContainer::ForEachResult operator()(MovementArbiter *apArbiter) {
        if (spAgent->CanDetach(apArbiter->GetArbiterType()))
          apArbiter->DetachAgent(spAgent);
        return BSContainer::kContinue;
      }
    };
    MovementControllerAI &rMovementController;
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &rArbitersActiveInDescription;
    BSContainer::ForEachResult operator()(ActiveAgentSmartPtr &arAgent);
  };

  // src: PC_PDB_2019 0x1424f0130
  template <class MappingFunctorT, class ModifyFunctorT, class MappingElemT>
  bool ForEachArbiterMapping(
      MappingFunctorT &arMappingFunctor,
      ModifyFunctorT &arModifyFunctor,
      const BSScrapArray<MappingElemT> &arMappingArray) {
    for (unsigned int i = 0; i < arMappingArray.size; ++i) {
      unsigned int uiIndex = arMappingFunctor(arMappingArray.GetData()[i]);
      if (arModifyFunctor(spArbitersA[uiIndex].Get()) == BSContainer::kStop)
        return false;
    }
    return true;
  }

  void *vtbl;
  char pad8[0x10 - 8];
  SmallArbiterArray spArbitersA;
};

// src: PC_PDB_2019 0x1424f1860
BSContainer::ForEachResult MovementControllerAI::KillAgentFunctor::operator()(ActiveAgentSmartPtr &arAgent) {
  DetachAgentFromArbiter detachAgent(arAgent.Get());
  rMovementController.ForEachArbiterMapping(FUN_1424f3200, detachAgent, rArbitersActiveInDescription);
  arAgent.ClearFlag();
  arAgent->Kill0();
  arAgent->Kill1();
  arAgent->Kill2();
  return BSContainer::kContinue;
}
}   // namespace f4m_1424f1860

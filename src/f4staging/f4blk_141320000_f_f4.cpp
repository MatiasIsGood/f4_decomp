// src/f4staging/f4blk_141320000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14132fea0
namespace f4m_14132fea0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned auiContext) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

extern const void *DAT_142d90808;

namespace BSScript {

class IObjectHandlePolicy;

class IVirtualMachine {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
  virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
  virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
  virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
  virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
  virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
  virtual void v50();
  virtual IObjectHandlePolicy &GetObjectHandlePolicy();
};

} // namespace BSScript

namespace GameScript {

class LOSEventHandler;

// std::function stand-in (Q14): the lambda's _Func_impl vtable is named by a hashed lambda type, so the
// function object is built by hand in the shape of VS2012's _Do_alloc small-buffer path
class FunctionImpl {
public:
  virtual void Copy();
  virtual void Move();
  virtual void DoCall();
  virtual void TargetType();
  virtual void DeleteThis(bool abDeallocate);
};

struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};

struct LOSLambda {
  LOSEventHandler *pthis;
};

struct LOSLambdaImpl {
  __forceinline LOSLambdaImpl(const LOSLambda &arLambda, BSTThreadScrapSTLAllocator aAllocator = BSTThreadScrapSTLAllocator())
      : methods(&DAT_142d90808), pthis(arLambda.pthis) {}
  const void *methods;
  LOSEventHandler *pthis;
};

class LOSCallback {
public:
  __forceinline LOSCallback(const LOSLambda &arLambda) {
    void *pspace = storage;
    LOSLambdaImpl *pwrapper = ::new (pspace) LOSLambdaImpl(arLambda);
    pimpl = reinterpret_cast<FunctionImpl *>(pwrapper);
  }
  __forceinline ~LOSCallback() {
    if (pimpl)
      pimpl->DeleteThis(pimpl != reinterpret_cast<FunctionImpl *>(storage));
  }
  void *storage[3];
  FunctionImpl *pimpl;
};

namespace Internal {

class LOSEventData {
public:
  virtual ~LOSEventData();
  virtual bool Process(bool &arbDone, BSScript::IObjectHandlePolicy &arPolicy, const LOSCallback &arCallback);
  volatile long refCount;
};

} // namespace Internal

struct LOSEventPointer {
  Internal::LOSEventData *ptr;
  __forceinline LOSEventPointer(const LOSEventPointer &arRhs) : ptr(arRhs.ptr) { Attach(arRhs.ptr); }
  __forceinline ~LOSEventPointer() { Release(ptr); }
  static __forceinline void Attach(Internal::LOSEventData *apData) {
    if (apData)
      _InterlockedIncrement(&apData->refCount);
  }
  static __forceinline void Release(Internal::LOSEventData *apData) {
    if (apData && _InterlockedDecrement(&apData->refCount) == 0)
      delete apData;
  }
};

struct LOSEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  LOSEventPointer &operator[](unsigned auiIndex) { return static_cast<LOSEventPointer *>(data)[auiIndex]; }
  __forceinline void RemoveFast(unsigned auiIndex) {
    unsigned uiTail = size - auiIndex - 1;
    unsigned uiCount = uiTail < 1 ? uiTail : 1;
    (*this)[auiIndex].~LOSEventPointer();
    MoveItems(data, auiIndex, size - uiCount, uiCount, sizeof(LOSEventPointer));
    --size;
  }
};

class LOSEventHandler {
public:
  virtual ~LOSEventHandler();
  void *singleton;
  BSScript::IVirtualMachine *pVM;
  BSSpinLock LOSLock;
  LOSEventArray LOSEventA;
  unsigned uiNextLOSEventToCheck;

  void Update(unsigned &aruiTotalLOSCount);
};

// src: PC_PDB_2019 0x14132fea0
void LOSEventHandler::Update(unsigned &aruiTotalLOSCount) {
  MemoryContext context(18);
  BSAutoLock<BSSpinLock> lock(LOSLock);
  aruiTotalLOSCount = LOSEventA.size;
  if (LOSEventA.size) {
    if (uiNextLOSEventToCheck >= LOSEventA.size)
      uiNextLOSEventToCheck = 0;
    unsigned uiStart = uiNextLOSEventToCheck;
    bool bdone = false;
    do {
      if (bdone)
        break;
      LOSEventPointer spevent(LOSEventA[uiNextLOSEventToCheck]);
      bool bremove = true;
      if (spevent.ptr) {
        LOSLambda lambda = {this};
        bremove = spevent.ptr->Process(bdone, pVM->GetObjectHandlePolicy(), LOSCallback(lambda));
      }
      if (bremove) {
        LOSEventA.RemoveFast(uiNextLOSEventToCheck);
        if (uiNextLOSEventToCheck >= LOSEventA.size)
          uiNextLOSEventToCheck = 0;
        if (uiStart >= LOSEventA.size)
          uiStart = LOSEventA.size - 1;
      } else {
        uiNextLOSEventToCheck = ++uiNextLOSEventToCheck % LOSEventA.size;
        bdone = bdone || uiNextLOSEventToCheck == uiStart;
      }
    } while (LOSEventA.size > 0);
  }
}

} // namespace GameScript
}   // namespace f4m_14132fea0

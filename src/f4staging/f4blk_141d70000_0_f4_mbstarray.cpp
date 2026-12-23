// src/f4staging/f4blk_141d70000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d70240
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("ReleaseDefaultShape")
#pragma push_macro("SetMemorySystemInstance")
#pragma push_macro("TheadLocalColObjDeferredReleaseA")
#pragma push_macro("backfaceCollisionModifier")
#pragma push_macro("bipedOrientationController")
#pragma push_macro("clothJobs")
#pragma push_macro("collisionFilter")
#pragma push_macro("multithreadedSystem")
#pragma push_macro("pPersistentStreamAlloc")
#pragma push_macro("pStepLocalAlloc")
#pragma push_macro("pmemSysS")
#pragma push_macro("shapeCodec")
#pragma push_macro("spBodyQualityLibrary")
#pragma push_macro("threadMemoryContext")
#pragma push_macro("windListenerCount")
#pragma push_macro("windListeners")
namespace f4m_141d70240 {
#define BSTARRAY_SPECIAL_MEMBERS

class bhkWorld {
public:
  static void QuitSystem();
};
class bhkNPCollisionObject : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      for (unsigned i = 0, count = size; i < count; ++i, ++items)
        items->~T();
      this->Deallocate();
      size = 0;
    }
  }
  __forceinline ~BSTArray() { Clear(); }
};
class WindListener : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class bhkMultithreadedSystem {
public:
  ~bhkMultithreadedSystem();
};
class hknpBackfaceCollisionModifier {
public:
  virtual ~hknpBackfaceCollisionModifier();
};
class hknpBSShapeCodec {
public:
  virtual ~hknpBSShapeCodec();
};
class bhkBipedOrientationController {
public:
  virtual ~bhkBipedOrientationController();
};
class bhkCollisionFilter {
public:
  virtual ~bhkCollisionFilter();
};
class hkMemorySystem {
public:
  virtual ~hkMemorySystem();
  virtual void mainInit();
  virtual hkResult mainQuit(int flags);
};
struct ClothJob {
  char jobHeader[0x20];
  hkReferencedObject *cloth;
  char jobData[0x18];
};

#define windListeners DAT_146542cb8
#define windListenerCount DAT_146542bec
#define TheadLocalColObjDeferredReleaseA DAT_146542c70
#define spBodyQualityLibrary DAT_146542c68
#define backfaceCollisionModifier DAT_1459d6e00
#define shapeCodec DAT_1465434b8
#define bipedOrientationController DAT_1465434b0
#define multithreadedSystem DAT_1459db6b0
#define collisionFilter DAT_1458e0ad8
#define clothJobs DAT_143851fa0
#define pPersistentStreamAlloc DAT_146542bf8
#define pStepLocalAlloc DAT_146542bf0
#define pmemSysS DAT_146542c48
#define threadMemoryContext DAT_146a8c9c0

extern BSTArray<hkRefPtr<WindListener>> windListeners;
extern unsigned windListenerCount;
extern BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>
    TheadLocalColObjDeferredReleaseA;
extern hkRefPtr<hknpBodyQualityLibrary> spBodyQualityLibrary;
extern hknpBackfaceCollisionModifier *backfaceCollisionModifier;
extern hknpBSShapeCodec *shapeCodec;
extern bhkBipedOrientationController *bipedOrientationController;
extern bhkMultithreadedSystem *multithreadedSystem;
extern bhkCollisionFilter *collisionFilter;
extern hkArray<ClothJob> clothJobs;
extern hkBlockStreamAllocator *pPersistentStreamAlloc, *pStepLocalAlloc;
extern hkMemorySystem *pmemSysS;
extern __declspec(thread) unsigned threadMemoryContext;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(threadMemoryContext) {
    threadMemoryContext = next;
  }
  ~MemoryContext() { threadMemoryContext = previous; }
};
template <class T> void DestroySingleton(T *&instance) {
  if (instance) {
    instance->~T();
    instance = 0;
  }
}
namespace BSConnectPoint {
void UnregisterLoaders();
}
class bhkCharacterControllerCinfo {
public:
  static void ReleaseDefaultManager();
};
#define ReleaseDefaultShape FUN_141d97c40
extern void ReleaseDefaultShape();
namespace bhkCollisionQuery {
void KillSDM();
}
class bhkCharacterController {
public:
  static void KillSDM();
};
extern void FUN_141dc92b0();
namespace hkBaseSystem {
hkResult quit();
}
#define SetMemorySystemInstance FUN_141a7ead0
extern void SetMemorySystemInstance(hkMemorySystem *system);

// src: PC_PDB_2019 0x141d70240
void bhkWorld::QuitSystem() {
  MemoryContext context(0x33);
  windListeners.Clear();
  windListenerCount = 0;
  TheadLocalColObjDeferredReleaseA.Clear();
  spBodyQualityLibrary = 0;
  BSConnectPoint::UnregisterLoaders();
  bhkCharacterControllerCinfo::ReleaseDefaultManager();
  ReleaseDefaultShape();
  DestroySingleton(backfaceCollisionModifier);
  DestroySingleton(shapeCodec);
  bhkCollisionQuery::KillSDM();
  bhkCharacterController::KillSDM();
  FUN_141dc92b0();
  DestroySingleton(bipedOrientationController);
  DestroySingleton(multithreadedSystem);
  DestroySingleton(collisionFilter);
  clothJobs.clearAndDeallocate();
  if (pPersistentStreamAlloc)
    pPersistentStreamAlloc->removeReference();
  if (pStepLocalAlloc)
    pStepLocalAlloc->removeReference();
  hkBaseSystem::quit();
  pmemSysS->mainQuit(3);
  pmemSysS->~hkMemorySystem();
  pmemSysS = 0;
  SetMemorySystemInstance(0);
}
}   // namespace f4m_141d70240
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("ReleaseDefaultShape")
#pragma pop_macro("SetMemorySystemInstance")
#pragma pop_macro("TheadLocalColObjDeferredReleaseA")
#pragma pop_macro("backfaceCollisionModifier")
#pragma pop_macro("bipedOrientationController")
#pragma pop_macro("clothJobs")
#pragma pop_macro("collisionFilter")
#pragma pop_macro("multithreadedSystem")
#pragma pop_macro("pPersistentStreamAlloc")
#pragma pop_macro("pStepLocalAlloc")
#pragma pop_macro("pmemSysS")
#pragma pop_macro("shapeCodec")
#pragma pop_macro("spBodyQualityLibrary")
#pragma pop_macro("threadMemoryContext")
#pragma pop_macro("windListenerCount")
#pragma pop_macro("windListeners")

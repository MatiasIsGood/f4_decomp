// src/f4staging/f4blk_140e90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e92c00
namespace f4m_140e92c00 {
// Thread-local marker manipulated by the destructor.  // src: PDB 1.10.155
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

// NiCullingProcess::~NiCullingProcess  // src: PDB 1.10.155
extern void FUN_141bc4a40(void* arThis);

// A refcounted render object: slot 1 of its vtable destroys it.  // src: PDB 1.10.155
struct NiRefCounted {
    virtual void firstVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // +8
};

// Smart pointer holding one refcounted object.  // src: PDB 1.10.155
struct NiPointer {
    NiRefCounted* m_pObject;  // +0

    ~NiPointer() {
        NiRefCounted* old = m_pObject;
        if (old != nullptr) {
            long remaining = _InterlockedDecrement(&old->m_uiRefCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }

    void reset() {
        NiRefCounted* old = m_pObject;
        if (old != nullptr) {
            m_pObject = nullptr;
            long remaining = _InterlockedDecrement(&old->m_uiRefCount);
            if (remaining == 0)
                old->DeleteThis();
        }
    }
};

// Saves and restores the thread-local tag around a scope.  // src: PDB 1.10.155
struct AllocationTagScope {
    int saved;

    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) {
        DAT_146a8c9c0 = tag;
    }

    ~AllocationTagScope() {
        DAT_146a8c9c0 = saved;
    }
};

// Base of the culler: owns the vtable and one pointer of state.  // src: PDB 1.10.155
struct MobIterOperator {
    virtual ~MobIterOperator() {}
    char mState[8];  // +8
};

// The embedded culler; its destructor lives in another unit.  // src: PDB 1.10.155
struct CullerGuard {
    char mData[0x120];  // +0

    ~CullerGuard() {
        FUN_141bc4a40(this);
    }
};

struct HighActorCuller : MobIterOperator {
    CullerGuard mCuller;  // +0x10
    NiPointer spMBNode;   // +0x130
    NiPointer spMB;       // +0x138
    NiPointer spMBSphere; // +0x140

    ~HighActorCuller();
};

// HighActorCuller::~HighActorCuller  // src: PDB 1.10.155
HighActorCuller::~HighActorCuller()
{
    AllocationTagScope scope(109);
    spMBSphere.reset();
    spMB.reset();
    spMBNode.reset();
}
}   // namespace f4m_140e92c00

// @f4 0x140e92d30
namespace f4m_140e92d30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned int, bool);
extern __declspec(thread) unsigned DAT_146a8c9c0;

inline MemoryManager *getMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return &DAT_1438cc980;
}
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 0, false);
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(T *next) {
    T *old = m_pObject;
    if (old != next) {
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (old)
        old->DecRefCount();
    }
  }
};
class BSMultiBoundShape : public NiRefObject {
  int kCullResult;
};
class BSMultiBoundSphere : public BSMultiBoundShape {
public:
  BSMultiBoundSphere();
  float Center[3], Radius;
};
class BSMultiBound : public NiRefObject {
public:
  BSMultiBound();
  unsigned long long cullingData;
  NiPointer<BSMultiBoundShape> spShape;
};
class BSMultiBoundNode : public NiRefObject {
public:
  BSMultiBoundNode();
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 16, true);
  }
  char sceneNodeData[304];
  NiPointer<BSMultiBound> spMultiBound;
  int CullingMode;
  float fLastAccumTime;
};
class NiFrustum {
  float planes[6];
  bool orthographic;
};
class NiCamera {
public:
  char sceneAndTransform[352];
  NiFrustum m_kViewFrustum;
};
class NiCullingProcess {
public:
  void SetFrustum(const NiFrustum &);
  char processState[24];
  const NiCamera *m_pkCamera;
  char planesAndFlags[256];
};
class BSFadeNodeCuller : public NiCullingProcess {};
class HighActorCuller {
public:
  char iteratorState[16];
  BSFadeNodeCuller Culler;
  NiPointer<BSMultiBoundNode> spMBNode;
  NiPointer<BSMultiBound> spMB;
  NiPointer<BSMultiBoundSphere> spMBSphere;
  void Init(NiCamera *apCamera);
};

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140e92d30
void HighActorCuller::Init(NiCamera *apCamera) {
  MemoryContext context(109);
  Culler.m_pkCamera = apCamera;
  Culler.SetFrustum(apCamera->m_kViewFrustum);
  spMBSphere = new BSMultiBoundSphere;
  spMB = new BSMultiBound;
  spMBNode = new BSMultiBoundNode;
  spMB.m_pObject->spShape = spMBSphere.m_pObject;
  spMBNode.m_pObject->spMultiBound = spMB.m_pObject;
}
}   // namespace f4m_140e92d30

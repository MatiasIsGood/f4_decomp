// src/f4staging/f4blk_142880000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14288aba0
namespace f4m_14288aba0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned int, bool);
extern void FUN_141b10fd0(void *self);
extern void FUN_141b10d00(void *self);
extern unsigned char *FUN_141bae200(unsigned char *self, unsigned char value);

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
  NiPointer() : m_pObject(0) {}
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
struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};
struct NiFrustum {
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
class NiAVObject;
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  BSTArray() {
    FUN_141b10fd0(static_cast<A *>(this));
    FUN_141b10d00(&this->size);
  }
};
enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char pad[0x590 - 16];
};
class NiAVObject {};
class NiCamera : public NiRefObject {
public:
  NiCamera();
  char pad[0x160 - 16];
  NiFrustum m_kViewFrustum;
  char pad2[0x1a0 - 0x160 - sizeof(NiFrustum)];
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(getMemoryManager(), size, 16, true);
  }
};
class BSCubeMapCamera : public NiCamera {
public:
  BSCubeMapCamera();
  virtual ~BSCubeMapCamera();
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> spCubeMapSceneA;
  NiPointer<BSShaderAccumulator> spAccumulator;
  NiPointer<BSShaderAccumulator> spAccumulatorBackground;
  NiPointer<NiCamera> spCameraBackground;
  NiColorA kSilhouetteColor;
};

// src: PC_PDB_2019 0x14288aba0
BSCubeMapCamera::BSCubeMapCamera() {
  NiFrustum kfrustum;
  FUN_141bae200(reinterpret_cast<unsigned char *>(&kfrustum), 0);
  kfrustum.m_bOrtho = false;
  float t = tanf(0.7853982f);
  kfrustum.m_fLeft = -t;
  kfrustum.m_fRight = t;
  kfrustum.m_fTop = t;
  kfrustum.m_fBottom = -t;
  kfrustum.m_fNear = 1.0f;
  kfrustum.m_fFar = 2048.0f;
  m_kViewFrustum = kfrustum;
  spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
  spAccumulatorBackground = new BSShaderAccumulator(BCM_DEFAULT);
  spCameraBackground = new NiCamera;
}
}   // namespace f4m_14288aba0

// src/f4staging/f4blk_1412b0000_6_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1412b6090
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412b6090 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *ptr;
  static void Release(T *old) {
    if (old)
      old->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        rhs->IncRefCount();
      ptr = rhs;
      Release(old);
    }
    return *this;
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  ~BSTArray() {
    T *items = static_cast<T *>(data);
    if (items) {
      if (size) {
        size_t n = size;
        do {
          items->~T();
          ++items;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
class BSLight : public NiRefObject {};
class NiNode;
class MenuLight {
public:
  float Color[3];
  NiPoint3 Location;
  float fRadius, fDimmerValue;
  NiPointer<BSLight> spLight;
  MenuLight *pNext;
  NiNode *pNode;
  bool bAttachedToNode;
  void ClearLights();
  void DeleteChildren() {
    if (pNext)
      pNext->DeleteChildren();
    delete pNext;
    pNext = 0;
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class BSCullingProcess {
public:
  struct Methods {
    void *cullingMethods[24];
    void (*Destroy)(BSCullingProcess *, unsigned);
  } *methods;
};
class BSShaderAccumulator : public NiRefObject {};
class NiCamera : public NiRefObject {};
class ImageSpaceModifierInstance : public NiRefObject {};
class ShadowSceneNode : public NiRefObject {};
class UI3DSceneManager;
extern UI3DSceneManager *DAT_145aa4730;
template <class T> class BSTSingletonSDM {
public:
  ~BSTSingletonSDM() { DAT_145aa4730 = 0; }
};
enum INTERFACE_LIGHT_SCHEME { kNone, kSchemeCount = 8 };
class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager> {
public:
  unsigned char singletonStorage;
  BSCullingProcess *p3dInterfaceCullingProcess;
  NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
  NiPointer<NiCamera> spUICamera;
  BSSpinLock ScenegraphLock;
  ShadowSceneNode *pShadowNode;
  NiNode *pSchemeParentNodesA[8];
  BSTArray<MenuLight *> LightingSchemes;
  INTERFACE_LIGHT_SCHEME eLightScheme;
  BSTArray<INTERFACE_LIGHT_SCHEME> LightSchemeStackA;
  BSTArray<NiPointer<ImageSpaceModifierInstance>> ImageSpaceMods;
  ~UI3DSceneManager() throw();
};
// src: PC_PDB_2019 0x1412b6090
UI3DSceneManager::~UI3DSceneManager() throw() {
  if (eLightScheme != kNone && LightingSchemes[eLightScheme])
    LightingSchemes[eLightScheme]->ClearLights();
  for (unsigned scheme = 0; scheme < kSchemeCount; ++scheme) {
    if (LightingSchemes[scheme])
      LightingSchemes[scheme]->DeleteChildren();
    delete LightingSchemes[scheme];
    LightingSchemes[scheme] = 0;
  }
  spUICamera = 0;
  delete pShadowNode;
  pShadowNode = 0;
  sp3dInterfaceAccum = 0;
  if (p3dInterfaceCullingProcess)
    p3dInterfaceCullingProcess->methods->Destroy(p3dInterfaceCullingProcess, 1);
}
}   // namespace f4m_1412b6090
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

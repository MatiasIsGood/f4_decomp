// src/f4staging/f4blk_140bf0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x140bf7630
namespace f4m_140bf7630 {
class NiAVObject : public NiRefObject {
public:
  virtual void *GetRTTI() const;
  virtual const NiAVObject *IsNode() const;
  virtual NiAVObject *IsNode();
  virtual NiAVObject *IsSwitchNode();
  virtual NiAVObject *IsFadeNode();
  char sceneData[0x60 - sizeof(NiRefObject)];
  NiPoint3 translation;
  void SetTranslate(float x, float y, float z) {
    translation.x = x;
    translation.y = y;
    translation.z = z;
  }
};
class NiNode : public NiAVObject {
  char nodeData[0x140 - sizeof(NiAVObject)];

public:
  NiNode(unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
};
template <class T> struct NiPointer {
  T *p;
  NiPointer() : p(0) {}
  ~NiPointer() {
    if (p)
      p->DecRefCount();
  }
  void Set(T *next) {
    T *old = p;
    if (old != next) {
      if (next)
        next->IncRefCount();
      p = next;
      if (old)
        old->DecRefCount();
    }
  }
};
class SimpleAnimationGraphManagerHolder {
  char graphData[16];

protected:
  SimpleAnimationGraphManagerHolder();
  virtual ~SimpleAnimationGraphManagerHolder();
};
class BSIntrusiveRefCounted {
public:
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder,
                             public BSIntrusiveRefCounted {
  NiPointer<NiNode> spdbGlass, spDisplay3DRoot;

public:
  virtual ~WorkshopMenuGeometry();
  WorkshopMenuGeometry();
};
class NiColor {
public:
  float r, g, b;
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct ModelArgs {
  ModelArgs() throw()
      : iLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(true), bLoadTextures(true) {}
  int iLODFadeMult;
  unsigned uiLoadLevel;
  unsigned char bPrepareAfterLoad : 1;
  unsigned char bFaceGenModel : 1;
  unsigned char bUseErrorMarker : 1;
  unsigned char bPerformProcess : 1;
  unsigned char bCreateFadeNode : 1;
  unsigned char bLoadTextures : 1;
};
namespace Interface3D {
class Renderer {
public:
  char screens[0x53];
  bool bPostAA, bUseFullPremultAlpha;
  char viewInfo[3];
  bool UseLongRangeCamera;
  char targets[0x1c0 - 0x59];
  int iCustomRenderTarget, iCustomSwapTarget;
};
} // namespace Interface3D
extern Interface3D::Renderer *FUN_140ae59b0(class BSFixedString const &astrName,
                                            int aeDepth, float aFOV,
                                            bool aAlwaysRenderWhenEnabled);
extern void FUN_140ae5eb0(void *self, int aeMode);
extern void FUN_140ae63d0(void *self, int aeSize);
extern void FUN_140ae6420(void *self, int aeMode, char const *apScreenGeomName,
                          char const *apScreenMaterialName);
extern void FUN_140ae6470(void *self, int aeEffect);
extern void FUN_140ae6670(void *self, float fXYPlaneAngle, float fZAngle,
                          class NiColor aDiffuse, float afDimmerVal);
extern void FUN_140ae6350(void *self, char const *apMaskedGeomName,
                          char const *apMaskedMaterialName);
extern void FUN_140ae6480(void *self, class NiAVObject *ap3D);
extern int FUN_141c8e0c0(char const *apNameText, void *arResult, void *arArgs);
extern void FUN_140ae5ec0(void *self, class NiAVObject *apRoot3D);
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData &arData);
extern bool FUN_1408218e0(SimpleAnimationGraphManagerHolder *self,
                          class NiAVObject &ar3DForInfo, int aePriority);
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern BSFixedString DAT_145a69168;
extern float DAT_1437836b0, DAT_1437835f0, DAT_143783608, DAT_143783668,
    DAT_143783698;

extern float DAT_143783620, DAT_143783638, DAT_143783650;
extern unsigned DAT_146541f68, DAT_146541f6c;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned n) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = n;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140bf7630
WorkshopMenuGeometry::WorkshopMenuGeometry() {
  MemoryContext context(66);
  spDisplay3DRoot.Set(new NiNode(0));
  Interface3D::Renderer *renderer =
      FUN_140ae59b0(DAT_145a69168, 1, DAT_1437836b0, false);
  if (renderer) {
    FUN_140ae5eb0(renderer, 0);
    FUN_140ae63d0(renderer, 1);
    FUN_140ae6420(renderer, 2, 0, "Materials\\Interface\\HUDGlass.BGEM");
    FUN_140ae6470(renderer, 0);
    renderer->UseLongRangeCamera = true;
    renderer->bPostAA = true;
    renderer->bUseFullPremultAlpha = true;
    FUN_140ae6670(renderer, DAT_1437835f0, DAT_143783608,
                  NiColor(DAT_143783620, DAT_143783638, DAT_143783650),
                  DAT_143783668);
    FUN_140ae6350(renderer, 0, "Materials\\Interface\\ModMenuShadow.BGEM");
    renderer->iCustomRenderTarget = 37;
    renderer->iCustomSwapTarget = -1;
    FUN_140ae6480(renderer, spDisplay3DRoot.p);
    ModelArgs dbArgs;
    float ratio = static_cast<float>(DAT_146541f68) / DAT_146541f6c;
    if (!(fabsf(1.6f - ratio) > 0.0001f))
      FUN_141c8e0c0("Interface/WorkshopMenu/WorkshopMenuGlass16x10.nif",
                    &spdbGlass, &dbArgs);
    else
      FUN_141c8e0c0("Interface/WorkshopMenu/WorkshopMenuGlass.nif", &spdbGlass,
                    &dbArgs);
    FUN_140ae5ec0(renderer, spdbGlass.p->IsFadeNode());
    spdbGlass.p->SetTranslate(0, DAT_143783698, 0);
    NiUpdateData updateData;
    FUN_141ba3be0(spdbGlass.p, updateData);
    if (spdbGlass.p)
      FUN_1408218e0(this, *spdbGlass.p, 3);
  }
}
}   // namespace f4m_140bf7630

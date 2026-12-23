// src/f4staging/f4blk_1407a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407a8330
namespace f4m_1407a8330 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = n; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiUpdateData {
public:
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class BSGeometrySegmentData {
public:
  void EnableAllSegments();
};
class NiShadeProperty;
class BSGeometry;
class BSShaderProperty;
class BSFadeNode;
class NiNode;

struct NiAVObjectMethods {
  const void *m00[4];
  NiNode *(*IsNode)(void *);
  const void *m05[2];
  BSFadeNode *(*IsFadeNode)(void *);
  const void *m08[5];
  BSGeometry *(*IsGeometry)(void *);
  const void *m0e[45];
  BSGeometrySegmentData *(*GetSegmentData)(void *);
};

class NiAVObject {
public:
  NiAVObjectMethods *methods;
  NiNode *IsNode() { return methods->IsNode(this); }
  BSFadeNode *IsFadeNode() { return methods->IsFadeNode(this); }
  BSGeometry *IsGeometry() { return methods->IsGeometry(this); }
  void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
  char pad08[0x128 - 0x08];
  NiAVObject **m_pBase;
  char pad130[4];
  unsigned short m_usSize;
  unsigned short GetArrayCount() const { return m_usSize; }
  NiAVObject *GetAt(unsigned i) const { return m_pBase[i]; }
};

class BSFadeNode : public NiNode {
public:
  char pad138[0x148 - 0x138];
  unsigned uiPrepared;
};

struct BSShaderPropertyMethods {
  const void *m00[42];
  void (*SetupGeometry)(BSShaderProperty *, BSGeometry *);
  const void *m2b[13];
  NiShadeProperty *(*Clone)(BSShaderProperty *, BSGeometry *, void *, bool);
};
class BSShaderProperty {
public:
  BSShaderPropertyMethods *methods;
  void SetFlag(unsigned aiFlag, bool abSetFlag);
};

class BSGeometry : public NiAVObject {
public:
  char pad08[0x138 - 0x08];
  BSShaderProperty *pShaderProperty;
  BSGeometrySegmentData *GetSegmentData() {
    return methods->GetSegmentData(this);
  }
  void AttachProperty(NiShadeProperty *apProp);
};

class BGSTerrainNode {
public:
  char pad00[0x40];
  unsigned uiLODLevel;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

class BGSDistantObjectBlock {
public:
  BGSTerrainNode *pNode;
  NiPointer<NiNode> spNode;
  char pInstanceGroups[0x18];
  bool bDoneLoading;
  bool bAttached;
  bool bPrepared;

  void UpdateToggles();

private:
  void Prepare();
};

// src: PC_PDB_2019 0x1407a8330
void BGSDistantObjectBlock::Prepare() {
  MemoryContext context(0x54);
  if (!bPrepared && spNode) {
    for (unsigned i = 0; i < spNode->GetArrayCount(); ++i) {
      BSFadeNode *pFade =
          i < spNode->GetArrayCount() ? spNode->GetAt(i)->IsFadeNode() : 0;
      pFade->uiPrepared = 1;
      BSGeometry *pGeom =
          i < spNode->GetArrayCount()
              ? spNode->GetAt(i)->IsNode()->GetAt(0)->IsGeometry()
              : 0;
      if (!pGeom)
        return;
      pGeom->GetSegmentData()->EnableAllSegments();
      BSShaderProperty *pShader = pGeom->pShaderProperty;
      NiShadeProperty *pClone = pShader->methods->Clone(pShader, pGeom, 0, true);
      if (pClone) {
        pShader = reinterpret_cast<BSShaderProperty *>(pClone);
        pGeom->AttachProperty(pClone);
      }
      if ((pNode->uiLODLevel & 0x7f800000) == 0x800000)
        pShader->SetFlag(9, true);
      pShader->methods->SetupGeometry(pShader, pGeom);
      NiUpdateData upd;
      pGeom->Update(upd);
      UpdateToggles();
    }
    NiUpdateData foo;
    spNode->Update(foo);
    bPrepared = true;
  }
}
}   // namespace f4m_1407a8330

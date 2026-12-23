// src/f4staging/f4blk_140bd0000_b_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140bdbab0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140bdbab0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiCamera {
public:
  bool WindowPointToRay(long lWx, long lWy, NiPoint3 &kOrigin, NiPoint3 &kDir,
                        float afWindowWidth, float afWindowHeight) const;
  bool WorldPtToScreenPt3(const NiPoint3 &kPt, float &fBx, float &fBy, float &fBz,
                          float fZeroTolerance) const;
};
class CursorMoveEvent {
public:
  char input[0x38];
  int iCursorPosX, iCursorPosY;
};

class NiAVObject : public NiRefObject {
public:
  char objectState[0x20];
  NiTransform m_kLocal, m_kWorld;
};
class BGSBodyPart;

namespace VATSMenuPrivate {
struct PartInfo {
  const BGSBodyPart *pPart;
  NiPointer<NiAVObject> spPartObj;
  char selectionData[0x28];
};

struct PartStorage {
  unsigned capacity;
  union {
    PartInfo *heap;
    char buffer[16 * sizeof(PartInfo)];
  };
  PartInfo *data() {
    return (capacity & 0x80000000u) ? reinterpret_cast<PartInfo *>(buffer) : heap;
  }
};
struct PartArray : PartStorage, BSTArrayBase {
  PartInfo &operator[](unsigned i) { return data()[i]; }
};

class VatsMenuObj {
  void MousePickLimb(const CursorMoveEvent *apEvent);
public:
  void SelectPart(unsigned int auiPartIndex);
private:
  char state[0x310];
  PartArray TargetBodyPartsA;
  char selection[0x1234 - 0x6a0];
  unsigned uiSelectedPartIndex, eStateIndex;
};
}

struct SceneView {
  char scene[0x140];
  NiCamera *camera;
};
extern SceneView *DAT_145aa4358;
extern unsigned DAT_146541f68, DAT_146541f6c;
extern int DAT_146541f70, DAT_146541f74;
extern SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch;
extern SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision;
extern float DAT_1458df584, DAT_1458df588, DAT_1436db8d0, DAT_1436db8e8;

// src: PC_PDB_2019 0x140bdbab0
void VATSMenuPrivate::VatsMenuObj::MousePickLimb(const CursorMoveEvent *apEvent) {
  if (!apEvent)
    return;
  if (eStateIndex != 3 || TargetBodyPartsA.size <= 0)
    return;
  int x = apEvent->iCursorPosX, y = apEvent->iCursorPosY;
  int width = DAT_146541f70, height = DAT_146541f74;
  NiCamera *camera = DAT_145aa4358->camera;
  NiPoint3 dir, origin;
  camera->WindowPointToRay(x, y, origin, dir,
                           static_cast<float>(DAT_146541f68),
                           static_cast<float>(DAT_146541f6c));
  float best = -FLT_MAX;
  unsigned selected = ~0u;
  for (unsigned i = 0; i < TargetBodyPartsA.size; ++i) {
    const int topEdge = static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u);
    NiAVObject *node = TargetBodyPartsA[i].spPartObj;
    if (!node)
      continue;
    NiPoint3 worldTrans = node->m_kWorld.m_Translate;
    if (y < topEdge) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenY > 1.0f) {
        selected = i;
        break;
      }
    } else if (y >= height - static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenY < 0.0f) {
        selected = i;
        break;
      }
    } else if (x < static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenX < 0.0f) {
        selected = i;
        break;
      }
    } else if (x >= width - static_cast<int>(uVATSMouseLimbPickEdgeSwitch.uValue.u)) {
      float screenX, screenY, screenZ;
      camera->WorldPtToScreenPt3(worldTrans, screenX, screenY, screenZ, 0.00001f);
      if (screenX > 1.0f) {
        selected = i;
        break;
      }
    } else {
      worldTrans -= origin;
      worldTrans.Unitize();
      float alignment = dir.Dot(worldTrans);
      if (alignment > fVATSMouseLimbPickMinimumPrecision.Float() && alignment > best) {
        best = alignment;
        selected = i;
      }
    }
  }
  if (selected != ~0u && selected != uiSelectedPartIndex) {
    SelectPart(selected);
    DAT_1458df584 = DAT_1436db8d0;
    DAT_1458df588 = DAT_1436db8e8;
  }
}
}   // namespace f4m_140bdbab0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

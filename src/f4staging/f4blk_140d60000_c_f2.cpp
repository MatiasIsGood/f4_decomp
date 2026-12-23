// src/f4staging/f4blk_140d60000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140d6c5b0
namespace f4m_140d6c5b0 {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;
class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
class NiParticles;
class NiRTTI;
struct NiBound {
  NiPoint3 center;
  float radius;
};
struct SceneMethods {
  void *referenceMethods[2];
  NiRTTI *(*GetRTTI)(NiAVObject *);
  void *asConstNode;
  NiNode *(*IsNode)(NiAVObject *);
  void *asSwitchNode;
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
  void *asMultiBoundNode;
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *geometryMethods[8];
  NiParticles *(*IsParticlesGeom)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char transformState[0xb0 - 8];
  NiBound m_kWorldBound;
  char previousTransform[0x108 - 0xc0];
  unsigned __int64 m_uFlags;
  bool Test(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void Set(unsigned bit, bool value) {
    if (value)
      m_uFlags |= 1ULL << bit;
    else
      m_uFlags &= ~(1ULL << bit);
  }
};
class BSShaderProperty {
public:
  class ForEachVisitor {
  public:
    virtual ~ForEachVisitor();
  };
  struct Methods {
    void *propertyMethods[53];
    int (*ForEachTexture)(BSShaderProperty *, ForEachVisitor &);
  } *methods;
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x138 - 0x110];
  BSShaderProperty *shaderProperty;
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
  char fadeState[0x180 - 0x110];
  struct Bounds {
    NiBound *data;
    unsigned capacity;
    unsigned allocatorState;
    unsigned size;
  } MergedGeomBounds;
};
class BSPortalGraph {
public:
  unsigned GetAlwaysRenderArrayCount() const;
  NiAVObject *GetAlwaysRenderAt(unsigned) const;
};
class ShadowSceneNode {
public:
  char sceneState[0x238];
  BSPortalGraph *pBSPortalGraph;
};
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[139];
    NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  } *methods;
};
extern ShadowSceneNode *DAT_146721b70;
extern PlayerCharacter *DAT_145aa4388;
extern NiRTTI DAT_146098dd0, DAT_145fff0b8;
extern bool DAT_145ac65ba, DAT_145ac65dc, DAT_145ac665c;
extern unsigned DAT_145ac6658;
extern __int64 DAT_145ac6648, DAT_145ac6650;
extern unsigned GetDesiredDegradeLevel(const NiPoint3 &, float);
class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};
class TextureUpdateStage {
public:
  virtual ~TextureUpdateStage();
  virtual BSVisitControl Run() = 0;
};
class ProcessObjects : public TextureUpdateStage,
                       public BSShaderProperty::ForEachVisitor {
protected:
  NiAVObject *pPlayer3d, *pPlayer3d1stPerson;
  unsigned uiWantState;
  bool bDegradeAll, bForceUpgrade, bNoUpgrade, bCalculateWantState;
  unsigned AdditionalDegrade;
  BSVisitControl UpdateRec(NiAVObject *object);
};
struct ObjectVisitor {
  BSVisitControl &control;
  ProcessObjects *stage;
};
extern void FUN_140d6ac50(BSFadeNode *, const ObjectVisitor &);
extern void FUN_140d6ab80(NiNode *, const ObjectVisitor &);
class ProcessObjects4 : public ProcessObjects {
  virtual BSVisitControl Run();
};
inline BSVisitControl ProcessObjects::UpdateRec(NiAVObject *object) {
  BSVisitControl control = BSVisit::Continue;
  if (object && object->Test(43) != DAT_145ac65ba) {
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = true;
    bNoUpgrade = !bForceUpgrade && DAT_145ac65dc;
    if (BSGeometry *geom = object->methods->IsGeometry(object)) {
      if (BSShaderProperty *prop = geom->shaderProperty) {
        unsigned saved = uiWantState;
        if (bForceUpgrade || geom->methods->IsParticlesGeom(geom))
          uiWantState = 0;
        else if (bDegradeAll)
          uiWantState = 2;
        if (bCalculateWantState) {
          const NiBound &b = geom->m_kWorldBound;
          uiWantState = GetDesiredDegradeLevel(b.center, b.radius);
        }
        prop->methods->ForEachTexture(prop, *this);
        uiWantState = saved;
      }
    } else {
      if (BSFadeNode *fade = object->methods->IsFadeNode(object)) {
        if (fade->m_kWorldBound.radius != 0) {
          bool calculate = bCalculateWantState;
          unsigned saved = uiWantState;
          if (calculate && fade->MergedGeomBounds.size > 0u) {
            bCalculateWantState = false;
            const NiBound &first = fade->MergedGeomBounds.data[0];
            unsigned lowest =
                GetDesiredDegradeLevel(first.center, first.radius);
            uiWantState = lowest;
            for (unsigned j = 1; j < fade->MergedGeomBounds.size; ++j) {
              const NiBound &bound = fade->MergedGeomBounds.data[j];
              unsigned want =
                  GetDesiredDegradeLevel(bound.center, bound.radius);
              if (want < lowest)
                uiWantState = lowest = want;
            }
          }
          if (fade == DAT_145aa4388->methods->Get3D(DAT_145aa4388, true))
            AdditionalDegrade = 100;
          else if (fade->Test(50))
            AdditionalDegrade = 1;
          ObjectVisitor visit = {control, this};
          FUN_140d6ac50(fade, visit);
          bCalculateWantState = calculate;
          uiWantState = saved;
          AdditionalDegrade = 0;
        }
      } else if (NiNode *node = object->methods->IsNode(object)) {
        if (node->m_kWorldBound.radius != 0 ||
            node->methods->GetRTTI(node) == &DAT_146098dd0 ||
            node->methods->GetRTTI(node) == &DAT_145fff0b8) {
          ObjectVisitor visit = {control, this};
          FUN_140d6ab80(node, visit);
        }
      }
      if (control == BSVisit::Stop)
        return BSVisit::Stop;
    }
    object->Set(43, DAT_145ac65ba);
    if (!DAT_145ac665c && ++DAT_145ac6658 >= 25) {
      DAT_145ac6658 = 0;
      DAT_145ac665c =
          BSPrecisionTimer::GetTimer() - DAT_145ac6648 > DAT_145ac6650;
    }
    if (DAT_145ac665c)
      control = BSVisit::Stop;
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = false;
  }
  return control;
}
// src: PC_PDB_2019 0x140d6c5b0
BSVisitControl ProcessObjects4::Run() {
  BSVisitControl result = BSVisit::Continue;
  BSPortalGraph *graph = DAT_146721b70->pBSPortalGraph;
  if (graph) {
    for (unsigned i = 0;
         i < graph->GetAlwaysRenderArrayCount() && result != BSVisit::Stop;
         ++i) {
      NiAVObject *object = graph->GetAlwaysRenderAt(i);
      result = UpdateRec(object);
    }
  }
  return result;
}
}   // namespace f4m_140d6c5b0

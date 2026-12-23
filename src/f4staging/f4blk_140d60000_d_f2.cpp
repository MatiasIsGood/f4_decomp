// src/f4staging/f4blk_140d60000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140d6d450
namespace f4m_140d6d450 {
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
extern bool DAT_145ac65ba, DAT_145ac65dc;
extern unsigned GetDesiredDegradeLevel(const NiPoint3 &, float);
class TextureUpdateStage {
public:
  virtual ~TextureUpdateStage();
  virtual BSVisitControl Run() = 0;
protected:
  static bool CheckStop(unsigned);
};
class ProcessObjects : public TextureUpdateStage,
                       public BSShaderProperty::ForEachVisitor {
protected:
  NiAVObject *pPlayer3d, *pPlayer3d1stPerson;
  unsigned uiWantState;
  bool bDegradeAll, bForceUpgrade, bNoUpgrade, bCalculateWantState;
  unsigned AdditionalDegrade;
public:
  BSVisitControl UpdateRec(NiAVObject *object);
};
struct ObjectVisitor {
  BSVisitControl &control;
  ProcessObjects *stage;
};
extern void FUN_140d6ac50(BSFadeNode *, const ObjectVisitor &);
extern void FUN_140d6ab80(NiNode *, const ObjectVisitor &);
// src: PC_PDB_2019 0x140d6d450
BSVisitControl ProcessObjects::UpdateRec(NiAVObject *object) {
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
    if (CheckStop(25))
      control = BSVisit::Stop;
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = false;
  }
  return control;
}
}   // namespace f4m_140d6d450

// @f4 0x140d6d730
namespace f4m_140d6d730 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual NiNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};



class NiTexture;

class NiProperty : public NiObjectNET
{
};

class BSShaderProperty : public NiProperty
{
public:
    class ForEachVisitor
    {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture) = 0;
    };

    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual int ForEachTexture(ForEachVisitor* apVisitor); // name is a guess: calls the visitor on each texture
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<NiProperty> properties[2]; // second entry is the shader property
};

namespace BSVisit
{
    enum BSVisitControl { Continue, Stop };
}

extern const NiRTTI DAT_146098dd0;

class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor
{
public:
    virtual ~ProcessObjects();
};

class ProcessObjectsLocal : public ProcessObjects
{
public:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);
    virtual int operator()(NiTexture* apTexture);
};

// src: PC_PDB_2019 0x140d6d730
BSVisit::BSVisitControl ProcessObjectsLocal::UpdateRec(NiAVObject* apObject)
{
    if (apObject) {
        BSGeometry* geom = apObject->IsGeometry();
        if (geom) {
            BSShaderProperty* shader = static_cast<BSShaderProperty*>(geom->properties[1].m_pObject);
            if (shader)
                shader->ForEachTexture(this);
        } else {
            NiNode* node = apObject->IsNode();
            if (node && (node->m_kWorldBound.m_fRadius != 0.0f || node->GetRTTI() == &DAT_146098dd0)) {
                struct Visitor {
                    ProcessObjectsLocal* self;
                    BSContainer::ForEachResult operator()(NiAVObject* c) const { self->UpdateRec(c); return BSContainer::Continue; }
                };
                Visitor v = { this };
                node->ForEachChild(v);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_140d6d730

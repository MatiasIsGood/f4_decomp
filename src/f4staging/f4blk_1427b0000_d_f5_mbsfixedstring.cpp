// src/f4staging/f4blk_1427b0000_d_f5_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x1427bd9e0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1427bd9e0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class NiTimeController;
class NiExtraDataContainer;
class BSGeometry;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
};

inline bool operator==(const NiPoint2 &l, const NiPoint2 &r) {
  return l.x == r.x && l.y == r.y;
}
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
  virtual ~BSShaderMaterial();
  NiPoint2 kTexCoordOffset[2], kTexCoordScale[2];
};

class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  NiTimeController *m_spControllers;
  NiExtraDataContainer *pExtra;
};

class NiProperty : public NiObjectNET {};

class NiShadeProperty : public NiProperty {};

class BSShaderProperty : public NiShadeProperty {
public:
  void SetTexCoordOffset(const NiPoint2 &);
  void SetTexCoordScale(const NiPoint2 &);
  void SetMaterial(BSShaderMaterial *, bool);
  float fAlpha;
  int iLastRenderPassState;
  char passLists[40];
  BSShaderMaterial *pMaterial;
  char renderState[16];
};

class BSLightingShaderProperty : public BSShaderProperty {
public:
  void LoadTextureSet(const char *);
  void MakeValidForRendering(BSGeometry *);
};

class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
  char lightingState[120];
  void SetTextureFile(const BSFixedString &);
  BSFixedString TextureFilename;
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
  char skyState[40];
  void SetTextureFile(const BSFixedString &);
  BSFixedString TextureFilename;
  char blendAndLayer[8];
  int SkyObjectType;
};

class NiAVObject : public NiObjectNET {
public:
  char sceneState[248];
};

class NiGeometry : public NiAVObject {
public:
  // Each slot holds one pointer. The assignment below updates both reference counts.
  NiProperty *spProperties[2];
};

class BSGeometry : public NiAVObject {
public:
  void AttachProperty(NiShadeProperty *);
};
struct BSShaderTextureSet {
  struct Interface {
    void *inherited[41];
    const char *(*GetTextureFilename)(BSShaderTextureSet *, unsigned);
  } *functions;
};

class BSEffectShaderProperty : public BSShaderProperty {};

class BSWaterShaderProperty : public BSShaderProperty {};

class BSShaderData : public BSIntrusiveRefCounted {
public:
  BSShaderProperty *GetShaderProperty();
  void SetupShaderFlags(BSShaderProperty *, NiAVObject *, bool, bool);
  void SetupDataLightingShader(BSLightingShaderProperty *);
  void SetupTexturesLightingShader(BSLightingShaderProperty *);
  void SetupEffectShaderProperty(BSEffectShaderProperty *);
  void SetupWaterShaderFlags(BSWaterShaderProperty *);
  char lightingState[108];
  BSFixedString materialPath;
  char shaderSettings[268];
  int iSkyTYpe;
  char textureParams[36];
  NiPoint2 UVoffset, UVScale;
  char textureData[20];
  // Only the pointer inside the texture handle is read.
  BSShaderTextureSet *spTextureSet;
  void AddShaderProperty(NiAVObject *apTarget, bool abLoadTextures);
};

extern const NiRTTI DAT_146721908, DAT_146722d90, DAT_1467218f8, DAT_146732b18, DAT_146723080;
extern const NiPoint2 DAT_145c08fd8;
extern void FUN_141b97810(NiObjectNET *, BSFixedString &&);

inline void BSGrassShaderProperty::SetTextureFile(const BSFixedString &aFilename) {
  TextureFilename = aFilename;
}

inline void BSSkyShaderProperty::SetTextureFile(const BSFixedString &aFilename) {
  TextureFilename = aFilename;
}

inline void BSShaderProperty::SetTexCoordOffset(const NiPoint2 &aOffset) {
  if (pMaterial->kTexCoordOffset[0] == DAT_145c08fd8 && pMaterial->kTexCoordOffset[1] == DAT_145c08fd8 &&
      !(aOffset == DAT_145c08fd8))
    iLastRenderPassState = 0x7fffffff;
  pMaterial->kTexCoordOffset[0] = aOffset;
  pMaterial->kTexCoordOffset[1] = aOffset;
}

inline void BSShaderProperty::SetTexCoordScale(const NiPoint2 &aScale) {
  pMaterial->kTexCoordScale[0] = aScale;
  pMaterial->kTexCoordScale[1] = aScale;
}

inline bool NiIsExactKindOf(const NiRTTI *type, const NiObject *object) {
  return object && object->GetRTTI() == type;
}

// src: PC_PDB_2019 0x1427bd9e0
void BSShaderData::AddShaderProperty(NiAVObject *apTarget, bool abLoadTextures) {
  BSShaderProperty *prop = GetShaderProperty();
  if (!prop)
    return;
  prop->SetMaterial(prop->pMaterial, true);
  SetupShaderFlags(prop, apTarget, true, false);
  if (materialPath.QLength())
    FUN_141b97810(prop, static_cast<BSFixedString &&>(materialPath));

  BSLightingShaderProperty *lighting =
      (prop->GetRTTI() == &DAT_146721908 || prop->GetRTTI() == &DAT_146722d90)
          ? static_cast<BSLightingShaderProperty *>(prop)
          : 0;
  if (lighting) {
    SetupDataLightingShader(lighting);
    SetupTexturesLightingShader(lighting);
    if (abLoadTextures)
      lighting->LoadTextureSet(0);
  }

  BSEffectShaderProperty *effect =
      prop->GetRTTI() == &DAT_1467218f8 ? static_cast<BSEffectShaderProperty *>(prop) : 0;
  if (effect)
    SetupEffectShaderProperty(effect);

  BSGrassShaderProperty *grass =
      NiIsExactKindOf(&DAT_146722d90, prop) ? static_cast<BSGrassShaderProperty *>(prop) : 0;
  if (grass && spTextureSet) {
    grass->SetTextureFile(BSFixedString(spTextureSet->functions->GetTextureFilename(spTextureSet, 0)));
  }

  BSSkyShaderProperty *sky =
      prop->GetRTTI() == &DAT_146732b18 ? static_cast<BSSkyShaderProperty *>(prop) : 0;
  if (sky) {
    if (spTextureSet) {
      sky->SetTextureFile(BSFixedString(spTextureSet->functions->GetTextureFilename(spTextureSet, 0)));
    }
    sky->SkyObjectType = iSkyTYpe;
  }

  BSWaterShaderProperty *water =
      prop->GetRTTI() == &DAT_146723080 ? static_cast<BSWaterShaderProperty *>(prop) : 0;
  if (water)
    SetupWaterShaderFlags(water);

  prop->SetTexCoordOffset(UVoffset);
  prop->SetTexCoordScale(UVScale);

  if (apTarget->IsGeometry())
    static_cast<BSGeometry *>(apTarget)->AttachProperty(prop);
  else {
    NiProperty *&slot = static_cast<NiGeometry *>(apTarget)->spProperties[1];
    if (slot != prop) {
      NiProperty *old = slot;
      prop->IncRefCount();
      slot = prop;
      if (old)
        old->DecRefCount();
    }
  }

  if (lighting && abLoadTextures && apTarget->IsGeometry())
    lighting->MakeValidForRendering(static_cast<BSGeometry *>(apTarget));
}
}   // namespace f4m_1427bd9e0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

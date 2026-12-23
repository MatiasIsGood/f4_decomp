// src/f4staging/f4blk_140670000_9_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"

// @f4 0x1406792d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1406792d0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // src: PC_PDB_2019 0x140106ae0
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            T* pNew = arOther.m_pObject; // Q14: Keep the source pointer load on the assignment path.
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual void UnknownVirtual0B();
    virtual void UnknownVirtual0C();
    virtual void UnknownVirtual0D();
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
};

class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};
class BSShaderMaterial;
class BSFadeNode;
class BSEffectShaderData;
class BSRenderPass;

class BSShaderProperty : public NiShadeProperty
{
public:
    enum TextureTypeEnum : int {};

    class RenderPassArray
    {
    public:
        BSRenderPass* uiUnknown00; // meaning unknown
    };

    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSTextureSet : public NiObject
{
public:
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename);
};

// The base fields are established by BSShaderMaterial construction and copying.
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
    unsigned int uiUnknown10; // meaning unknown
    unsigned int uiUnknown14; // meaning unknown
    unsigned int uiUnknown18; // meaning unknown
    unsigned int uiUnknown1C; // meaning unknown
    unsigned int uiUnknown20; // meaning unknown
    unsigned int uiUnknown24; // meaning unknown
    unsigned int uiUnknown28; // meaning unknown
    unsigned int uiUnknown2C; // meaning unknown
    unsigned int uiUnknown30; // meaning unknown
};

class NiColor
{
public:
    float r;
    float g;
    float b;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    NiColor kSpecularColor;

    // The constructor and CopyMembers establish the texture-pointer fields.
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    unsigned int eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;

    // CopyMembers and SaveBinary establish the remaining material values.
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
};

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    NiPointer<NiTexture> spUnknownC0; // meaning unknown
};

class BSLightingShaderProperty : public BSShaderProperty {};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString kUnknown08; // meaning unknown
};

class BGSTextureSet
{
public:
    enum TexType : int {};

    TESTexture* GetTESTexture(TexType aeType);
};

class TES
{
public:
    void CreateTextureImage(const char*, NiPointer<NiTexture>&, bool, bool, bool);
};

extern TES* tes;
extern NiTexture* DAT_146542000;
extern NiTexture* DAT_146541ff8;
extern NiTexture* DAT_146541fa8;

class BSFaceGenManager
{
public:
    void OverrideHeadPartTextures(BGSTextureSet* apTexSet, BSLightingShaderProperty* apLightingShaderProp,
                                  unsigned int auiWhich, bool abForceDefault);
};

// src: PC_PDB_2019 0x1406792d0
void BSFaceGenManager::OverrideHeadPartTextures(BGSTextureSet* apTexSet, BSLightingShaderProperty* apLightingShaderProp,
                                                unsigned int auiWhich, bool abForceDefault)
{
    BSLightingShaderMaterialBase* pMaterial = static_cast<BSLightingShaderMaterialBase*>(apLightingShaderProp->pMaterial);
    NiPointer<NiTexture> sptex;

    for (unsigned int uiIndex = 0; uiIndex < 8; ++uiIndex)
    {
        if (auiWhich != static_cast<unsigned int>(-1) && auiWhich != uiIndex)
            continue;

        bool bTextureCreated = false;
        TESTexture* pSource = apTexSet->GetTESTexture(static_cast<BGSTextureSet::TexType>(uiIndex));
        if (pSource)
        {
            const BSFixedString& rName = pSource->kUnknown08;
            if (rName.QLength())
            {
                BSFixedString texname(rName.QString());
                tes->CreateTextureImage(texname.QString(), sptex, true, true, false);
                if (sptex)
                {
                    bTextureCreated = true;
                    sptex->m_kName = texname;

                    switch (uiIndex)
                    {
                    case 0:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(0), pFilename);
                        pMaterial->spDiffuseTexture = sptex;
                        break;
                    }
                    case 1:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(1), pFilename);
                        pMaterial->spNormalTexture = sptex;
                        break;
                    }
                    case 5:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(5), pFilename);
                        static_cast<BSLightingShaderMaterialEnvmap*>(pMaterial)->spUnknownC0 = sptex;
                        break;
                    }
                    case 7:
                    {
                        BSTextureSet* pTextureSet = pMaterial->spTextureSet; // Q14: Load the texture set before the string call.
                        const char* pFilename = rName.QString(); // Q14: Resolve the filename before loading the virtual dispatch pointer.
                        pTextureSet->SetTextureFilename(static_cast<BSShaderProperty::TextureTypeEnum>(7), pFilename);
                        pMaterial->spSmoothnessSpecMaskTexture = sptex;
                        break;
                    }
                    }
                }
            }
        }

        if (!bTextureCreated && abForceDefault)
        {
            switch (uiIndex)
            {
            case 0:
                if (!pMaterial->spDiffuseTexture)
                    pMaterial->spDiffuseTexture = DAT_146542000;
                break;
            case 1:
                if (!pMaterial->spNormalTexture)
                    pMaterial->spNormalTexture = DAT_146541ff8;
                break;
            case 7:
                if (!pMaterial->spSmoothnessSpecMaskTexture)
                    pMaterial->spSmoothnessSpecMaskTexture = DAT_146541fa8;
                break;
            }
        }
    }
}
}   // namespace f4m_1406792d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

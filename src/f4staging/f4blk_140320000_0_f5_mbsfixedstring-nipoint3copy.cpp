// src/f4staging/f4blk_140320000_0_f5_mbsfixedstring-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140320a60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140320a60 {
// src: PC_PDB_2019 0x140320a60 TESObjectLIGH::GenDynamic (TheGame/TESLight.obj, Shared/TESForms/Objects/TESLight.cpp)
// src: FNV_DECOMP fallout_shared/teslight.cpp:817 TESObjectLIGH::GenDynamic (structure of the shared steps)
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BGSKeyword;
class NiNode;
class NiRTTI;
class TESObjectCELL;

// src: PC_PDB_2019 (the thread's memory context)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files this thread's allocations under one memory context for the scope.
struct MemoryContextScope {
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

// src: PC_PDB_2019 NiPointer<T> (T* m_pObject)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 class NiColor
struct NiColor {
    NiColor operator-() const {
        NiColor kNeg = { -r, -g, -b };
        return kNeg;
    }

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 class NiObject (virtual order from NiObject's vftable)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    virtual NiNode* IsNode();                // slot 3
    virtual void* IsSwitchNode();            // slot 4
    virtual void* IsFadeNode();              // slot 5
    virtual void* IsMultiBoundNode();        // slot 6 (+0x30)
    virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16();
    virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20(); virtual void Unk21();
    virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26();
    virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31();
    virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36();
    virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43();
};

class NiTimeController : public NiObject {
public:
    virtual bool Unk44();   // slot 44 (+0x160)

    unsigned char pad10[0x40 - 0x10];
    NiPointer<NiTimeController> m_spNext;   // 0x40
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;                         // 0x10
    NiPointer<NiTimeController> m_spControllers;   // 0x18
    void* pExtra;                                  // 0x20
};

class NiAVObject : public NiObjectNET {
public:
    static void* operator new(size_t stSize);
    virtual void Unk44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45 (+0x168)

    NiNode* m_pkParent;                 // 0x28
    bool GetFlag(unsigned int auiBit) const { return (m_uFlags >> auiBit) & 1; }

    unsigned char pad30[0x108 - 0x30];
    uint64_t m_uFlags;                  // 0x108
    unsigned char pad110[0x120 - 0x110];
};

class NiNode : public NiAVObject {
public:
    virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

// src: PC_PDB_2019 class NiLight (0x170)
class NiLight : public NiAVObject {
public:
    NiColor m_kAmb;    // 0x120
    NiColor m_kDiff;   // 0x12c
    NiColor m_kSpec;   // 0x138
    float m_fDimmer;   // 0x144
    unsigned char pad148[0x170 - 0x148];
};

// src: PC_PDB_2019 class NiPointLight (0x190)
class NiPointLight : public NiLight {
public:
    NiPointLight();

    float m_fAtten0;   // 0x170
    float m_fAtten1;   // 0x174
    float m_fAtten2;   // 0x178
    float fAnimOffset[3];
    unsigned char pad188[0x190 - 0x188];
};

class BSLight : public NiRefObject {
};

class NiTexture : public NiObject {
public:
    BSFixedString m_kName;   // 0x10
    unsigned int uiFlags;    // 0x18
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    NiPoint3 GetRadii() const { return Radii; }

    unsigned int eType;   // 0x08
    NiPoint3 Radii;       // 0x0c
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40();
    virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45();
    virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57();
    virtual const char* GetFormEditorID() const;   // slot 58 (+0x1d0)

    void SetFireOff(bool abOff);
    bool GetFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }

    void* pSourceFiles;               // 0x08
    unsigned int iFormFlags;          // 0x10
    unsigned int iFormID;             // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;          // 0x1a
};

class TESObjectCELL : public TESForm {
};

class ExtraDataList;
class TESObjectREFR;

class ExtraDataList {
public:
    BSSimpleList<TESObjectREFR*>* GetLitWaterRefs();
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abCheckForLinkedChains) const;
    BGSPrimitive* GetPrimitive() const;
};

struct REFR_LIGHT {
    NiPointer<NiLight> spLight;     // 0x00
    NiPointer<BSLight> spBSLight;   // 0x08
    float fWantDimmer;              // 0x10
};

class TESObjectREFR : public TESForm {
public:
    virtual void Unk59(); virtual void Unk60();
    virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64(); virtual void Unk65();
    virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69(); virtual void Unk70();
    virtual void Unk71(); virtual void Unk72(); virtual void Unk73(); virtual void Unk74(); virtual void Unk75();
    virtual void Unk76(); virtual void Unk77(); virtual void Unk78(); virtual void Unk79(); virtual void Unk80();
    virtual void Unk81(); virtual void Unk82(); virtual void Unk83(); virtual void Unk84(); virtual void Unk85();
    virtual void Unk86(); virtual void Unk87(); virtual void Unk88(); virtual void Unk89(); virtual void Unk90();
    virtual void Unk91(); virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95();
    virtual void Unk96(); virtual void Unk97(); virtual void Unk98(); virtual void Unk99(); virtual void Unk100();
    virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104(); virtual void Unk105();
    virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109(); virtual void Unk110();
    virtual void Unk111(); virtual void Unk112(); virtual void Unk113(); virtual void Unk114(); virtual void Unk115();
    virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119(); virtual void Unk120();
    virtual void Unk121(); virtual void Unk122(); virtual void Unk123(); virtual void Unk124(); virtual void Unk125();
    virtual void Unk126(); virtual void Unk127(); virtual void Unk128(); virtual void Unk129(); virtual void Unk130();
    virtual void Unk131(); virtual void Unk132(); virtual void Unk133(); virtual void Unk134(); virtual void Unk135();
    virtual void Unk136(); virtual void Unk137(); virtual void Unk138(); virtual void Unk139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    bool GetLight(REFR_LIGHT& arLight) const;
    float GetRelevantWaterHeight() const;
    float GetRadius() const;
    bool GetNeverFades() const;
    float GetFOV() const;
    float GetLightSpotNearClip() const;
    float GetShadowDepthBias() const;
    float GetFade(float afBaseFade) const;
    void SetLight(NiLight* apLight, BSLight* apBSLight);
    static bool HasAddonNodes(NiNode* apNode);
    static bool RemoveMasterParticleAddonNodes(NiNode* apNode);

    unsigned char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;      // 0xb8
    NiPoint3 Angle;                  // 0xc0 (OBJ_REFR)
    float fAnglePad;
    NiPoint3 Location;               // 0xd0
    float fLocationPad;
    TESForm* pObjectReference;       // 0xe0
    unsigned char pade8[0x100 - 0xe8];
    ExtraDataList* spExtraList;      // 0x100
};

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);

    unsigned char pad00[0x58];
    TESObjectCELL* pInteriorCell;   // 0x58
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortcut, bool abSearchExtra);
};

namespace Workshop {
    bool IsPowered(TESObjectREFR& arRef);
}

class TaskQueueInterface {
public:
    void QueueNodeAttach(NiAVObject* __restrict apChild, NiNode* __restrict apParent, bool abFirstAvail, bool abAlways);
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abBackground, NiPointer<NiTexture>& arTexture, bool abNormalMap,
                           bool abCubeMap, bool abAllowDegrade);
};

class BSLensFlareRenderData {
public:
    float FadeDistRadiusScale;
};

class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
};

class BGSGodRays : public TESForm {
public:
    unsigned char pad20[0x44 - 0x20];
    float fIntensity;   // 0x44
};

struct TESTexture {
    void* pVtable;
    BSFixedString TextureName;   // 0x08
};

class ShadowSceneNode {
public:
    // src: PC_PDB_2019 struct ShadowSceneNode::LIGHT_CREATE_PARAMS (0xb0)
    struct LIGHT_CREATE_PARAMS {
        LIGHT_CREATE_PARAMS()
            : bDynamic(false), bShadowLight(false), bPortalStrict(false), bAffectLand(true), bAffectWater(true), bLODFade(true),
              fFOV(1.0f), fFalloff(1.0f), fNearPlane(5.0f), fShadowBias(0.05f), fRadius(128.0f), pRestrictedScene(0),
              bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false), bIgnoreRim(false), bAmbientOnly(false),
              bVolumetric(false), fVolumetricIntensity(0.0f), bIsGodrayEmitter(false), fGodrayIntensity(1.0f),
              fGodrayNearClipDistance(-1.0f), uiGodrayGridResolution(1), pLensFlare(0), kShape(2), pGoboTexture(0) {}

        bool bDynamic;
        bool bShadowLight;
        bool bPortalStrict;
        bool bAffectLand;
        bool bAffectWater;
        bool bLODFade;
        float fFOV;
        float fFalloff;
        float fNearPlane;
        float fShadowBias;
        float fRadius;
        NiAVObject* pRestrictedScene;
        bool bSpecular;
        bool bAttenuationOnly;
        bool bIgnoreRoughness;
        bool bIgnoreRim;
        bool bAmbientOnly;
        bool bVolumetric;
        float fVolumetricIntensity;
        bool bIsGodrayEmitter;
        float fGodrayIntensity;
        float fGodrayNearClipDistance;
        unsigned int uiGodrayGridResolution;
        BSLensFlareRenderData* pLensFlare;
        int kShape;
        NiTexture* pGoboTexture;
        NiPoint3 kPrimitiveCenter;
        NiPoint3 kPrimitiveHalfExtents;
        NiMatrix3 kPrimitiveRot;
    };

    BSLight* AddLight(NiLight* apLight, const LIGHT_CREATE_PARAMS& arParams);
};

// src: PC_PDB_2019 struct OBJ_LIGH (0x38)
struct OBJ_LIGH {
    int time;
    unsigned int radius;
    unsigned int color;
    unsigned int flags;
    float fFallOffExponent;
    float fFOV;
    float fNearDistance;
    float fFlickerPeriodRecip;
    float fFlickerIntensityAmplitude;
    float fFlickerMovementAmplitude;
    float fAttenConstant;
    float fAttenScalar;
    float fAttenExponent;
    float GodrayNearClipDistance;
};

class TESObjectLIGH : public TESForm {
public:
    NiLight* GenDynamic(TESObjectREFR* apRequester, NiAVObject* apModel, bool abForceDynamic, bool abUseLightRadius,
                        bool abAffectRequesterOnly, NiPointer<BSLight>* apBSLightOut, float afShadowDepthBias,
                        bool abForceShadowsOff);
    static NiNode* GetLightAttachNode(NiAVObject* apModel);
    static void StopParticlesRecursive(NiNode* apNode);
    // src: Skyrim TESV.map (TESObjectLIGH::GetSpotShadow, GetHemiShadow, GetOmniShadow in TESLight.obj)
    bool GetSpotShadow() const { return (data.flags >> 10) & 1; }
    bool GetHemiShadow() const { return (data.flags >> 11) & 1; }
    bool GetOmniShadow() const { return (data.flags >> 12) & 1; }
    bool GetNonShadowSpotlight() const { return (data.flags >> 14) & 1; }

    unsigned char pad20[0x148 - 0x20];
    OBJ_LIGH data;                    // 0x148
    float fFade;                      // 0x180
    void* pSound;                     // 0x188
    TESTexture kGoboTexture;          // 0x190
    NiColor EmittanceColor;           // 0x1a0
    BGSLensFlare* pLensFlare;         // 0x1b0
    BGSGodRays* pGodRays;             // 0x1b8
};

// An empty list head: no next node and no item.
template <class T>
inline bool IsEmpty(const BSSimpleList<T>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

NiLight* FindLight(NiNode* apNode);
int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);
// src: PDB 1.10.155 NiObjectNET::SetName
void FUN_141b97820(NiObjectNET* apObject, const BSFixedString& arName);

extern TES* DAT_145aa4288;                    // TES::Singleton
extern BSFixedString DAT_1458d4f98;
extern TaskQueueInterface* DAT_145ac64f0;     // TaskQueueInterface singleton
extern NiColor DAT_145c0a048;
extern NiRTTI DAT_145c0a860;
extern BGSKeyword* DAT_1458e3788;
extern ShadowSceneNode* DAT_146721b70;        // BSShaderManager::State::Singleton (first shadow scene node)
extern float DAT_146722310;
extern float DAT_146722314;
extern float DAT_1436e3a74;

NiLight* TESObjectLIGH::GenDynamic(TESObjectREFR* apRequester, NiAVObject* apModel, bool abForceDynamic, bool abUseLightRadius,
                                   bool abAffectRequesterOnly, NiPointer<BSLight>* apBSLightOut, float afShadowDepthBias,
                                   bool abForceShadowsOff)
{
    MemoryContextScope context(100);
    if (!apModel)
        return 0;

    if (apRequester) {
        if (!DAT_145aa4288->IsCellLoaded(apRequester->pParentCell, true))
            return 0;
        if (apRequester->pParentCell && apRequester->pParentCell->GetFormFlag(13) && DAT_145aa4288->pInteriorCell)
            return 0;

        REFR_LIGHT lightData;
        if (apRequester->GetLight(lightData))
            return lightData.spLight;

        TESForm* pBase = apRequester->pObjectReference;
        if (apRequester->GetFormFlag(7) || (data.flags & 0x20) ||
            (apRequester->pParentCell && apRequester->GetRelevantWaterHeight() > apRequester->Location.z)) {
            if (pBase->cFormType == 0x22 && TESObjectREFR::HasAddonNodes(static_cast<NiNode*>(apModel)))
                apRequester->SetFireOff(true);
            if (apRequester->GetFormFlag(7)) {
                NiAVObject* pObject = BSUtilities::GetObjectByName(apModel, DAT_1458d4f98, true, true);
                if (pObject)
                    pObject->SetAppCulled(true);
                StopParticlesRecursive(static_cast<NiNode*>(apModel));
                TESObjectREFR::RemoveMasterParticleAddonNodes(static_cast<NiNode*>(apModel));
            }
            TESObjectREFR* pActor = apRequester->cFormType == 0x41 ? apRequester : 0;
            if (!pActor && ((data.flags & 0x20) || apRequester->GetFormFlag(7)) && !Workshop::IsPowered(*apRequester))
                return 0;
        }
    }

    NiPointLight* pLight = 0;
    NiColor tint;
    tint.r = (unsigned char)(data.color & 0xff) / 255.0f;
    tint.g = (unsigned char)((data.color >> 8) & 0xff) / 255.0f;
    tint.b = (unsigned char)((data.color >> 16) & 0xff) / 255.0f;
    if (data.flags & 4)
        tint = -tint;

    NiNode* pAttachNode = GetLightAttachNode(apModel);
    if (pAttachNode) {
        pLight = static_cast<NiPointLight*>(FindLight(pAttachNode));
        if (!pLight) {
            char name[260];
            FormatTextBuffer(name, sizeof(name), "%s PtLight", GetFormEditorID());
            pLight = new NiPointLight;
            FUN_141b97820(pLight, BSFixedString(name));
            NiAVObject* pRoot = pAttachNode;
            while (pRoot->m_pkParent) {
                if (pRoot->GetFlag(14) && pRoot->IsMultiBoundNode())
                    break;
                pRoot = pRoot->m_pkParent;
            }
            if (pRoot->m_pkParent)
                DAT_145ac64f0->QueueNodeAttach(pLight, pAttachNode, true, false);
            else
                pAttachNode->AttachChild(pLight, true);
        }

        pLight->m_kAmb = DAT_145c0a048;
        pLight->m_kSpec = DAT_145c0a048;
        float radius = (float)data.radius;
        if (apRequester && !abUseLightRadius)
            radius = apRequester->GetRadius();
        if (radius <= 0.0f)
            radius = 0.1f;
        NiColor temp = { radius, radius, radius };
        pLight->m_kSpec = temp;
        pLight->m_kDiff = tint;

        for (NiTimeController* pController = apModel->m_spControllers; pController; pController = pController->m_spNext) {
            if (pController->Unk44() || pController->GetRTTI() == &DAT_145c0a860) {
                data.flags |= 1;
                break;
            }
        }

        BSLight* pBSLight = 0;
        if (!(apRequester && apRequester->spExtraList->GetLitWaterRefs()) ||
            (apRequester && apRequester->spExtraList->GetLitWaterRefs() &&
             IsEmpty(apRequester->spExtraList->GetLitWaterRefs()))) {
            ShadowSceneNode::LIGHT_CREATE_PARAMS params;
            params.bDynamic = abForceDynamic || (data.flags & 1);
            params.bPortalStrict = (data.flags >> 13) & 1;
            params.bAffectLand = !(apRequester && apRequester->GetFormFlag(17));
            params.bAffectWater = !(apRequester && apRequester->GetFormFlag(8));
            params.bLODFade = !(apRequester && apRequester->GetNeverFades());
            params.fRadius = radius;
            params.bVolumetric = false;
            params.fVolumetricIntensity = 0.0f;
            params.bSpecular = !((data.flags >> 15) & 1);
            params.bAttenuationOnly = (data.flags >> 16) & 1;
            params.bIgnoreRoughness = (data.flags >> 18) & 1;
            params.bIgnoreRim = (data.flags >> 19) & 1;
            params.bAmbientOnly = (data.flags >> 20) & 1;
            params.bIsGodrayEmitter = pGodRays != 0;
            float fGodrayIntensity = 0.0f;
            if (pGodRays)
                fGodrayIntensity = pGodRays->fIntensity;
            params.fGodrayIntensity = fGodrayIntensity;
            params.fGodrayNearClipDistance = data.GodrayNearClipDistance;
            params.uiGodrayGridResolution = 16;
            params.pLensFlare = pLensFlare;
            if (abAffectRequesterOnly)
                params.pRestrictedScene = apRequester ? apRequester->Get3D() : 0;

            bool bSpotShadow = GetSpotShadow() && !abForceShadowsOff;
            bool bHemiShadow = GetHemiShadow() && !abForceShadowsOff;
            bool bOmniShadow = GetOmniShadow() && !abForceShadowsOff;
            bool bSpotlight = GetNonShadowSpotlight() || (GetSpotShadow() && abForceShadowsOff);
            if (bSpotShadow || bHemiShadow || bOmniShadow) {
                params.bShadowLight = true;
                params.fFalloff = data.fFallOffExponent;
                if (bSpotShadow)
                    params.fFOV = (apRequester ? apRequester->GetFOV() : data.fFOV) * DAT_1436e3a74;
                else if (bHemiShadow)
                    params.fFOV = DAT_146722310;
                else
                    params.fFOV = DAT_146722314;
                params.fNearPlane = apRequester ? apRequester->GetLightSpotNearClip() : data.fNearDistance;
                params.bDynamic = true;
                params.pRestrictedScene = 0;
                params.fShadowBias = apRequester ? apRequester->GetShadowDepthBias() : afShadowDepthBias;
            } else if (bSpotlight) {
                params.fFOV = (apRequester ? apRequester->GetFOV() : data.fFOV) * DAT_1436e3a74;
                params.fFalloff = data.fFallOffExponent;
            }

            NiPointer<NiTexture> spgobotex;
            if (kGoboTexture.TextureName.QLength())
                BSShaderManager::GetTexture(kGoboTexture.TextureName.QString(), false, spgobotex, false, false, false);
            if (spgobotex)
                spgobotex->uiFlags &= ~0x40;
            params.pGoboTexture = spgobotex;

            if (bHemiShadow) {
                params.kShape = 3;
            } else if (bSpotShadow || bSpotlight) {
                params.kShape = 6;
            } else if (apRequester) {
                TESObjectREFR* pLinked = apRequester->spExtraList->GetLinkedRef(DAT_1458e3788, true);
                if (pLinked) {
                    BGSPrimitive* pPrimitive = pLinked->spExtraList->GetPrimitive();
                    if (pPrimitive) {
                        params.kShape = 5;
                        params.kPrimitiveHalfExtents = pPrimitive->GetRadii();
                        params.kPrimitiveCenter = pLinked->Location;
                        params.kPrimitiveRot.FromEulerAnglesZXY(pLinked->Angle.z, pLinked->Angle.x, pLinked->Angle.y);
                    }
                }
            }

            pBSLight = DAT_146721b70->AddLight(pLight, params);
            if (apBSLightOut)
                *apBSLightOut = pBSLight;
        }

        pLight->m_fAtten0 = data.fAttenConstant;
        pLight->m_fAtten1 = data.fAttenScalar;
        pLight->m_fAtten2 = data.fAttenExponent;
        pLight->m_fDimmer = apRequester ? apRequester->GetFade(fFade) : fFade;
        if (apRequester && !abAffectRequesterOnly)
            apRequester->SetLight(pLight, pBSLight);
    }
    return pLight;
}
}   // namespace f4m_140320a60
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_142850000_7_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x142857480
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142857480 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142857480

class NiColor {
public:
    float r;
    float g;
    float b;
};

class NiColorA : public NiColor {
public:
    float a;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const NiPoint3& arPoint) {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
};

struct NiMatrix3Row {
    NiPoint3 v;
    float w;
};

struct NiMatrix3 {
    NiMatrix3Row entry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiTimeController;
class NiExtraData;
class NiNode;

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiCamera : public NiAVObject {
};

namespace BSGraphics {
    class RenderTargetManager {
    public:
        void SetCurrentViewportDefault();
        void FUN_141d31b90(const NiPoint3A& arA, const NiPoint3A& arB, const NiPoint3A& arC, const NiPoint3A& arD);
    };
}

class ImageSpaceEffect {
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    void ActivateFullResolution();
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum {
        kEffect_SAOCS = 71
    };

    void UpdateDynamicGeometry();

    void* pVTable;
    uint64_t uiRenderTargetCount;
    uint64_t uiEffectFlags;
    ImageSpaceEffect** ppEffects;
};

namespace BSPreCulledObjects {
    bool QEnabled();
}

namespace NVGodrays {
    struct PostprocessSettings;
    void ApplyLighting(NiCamera* apCamera, PostprocessSettings* apSettings, NiColor* apColor);
}

class SkyLightingColors {
public:
    NiColor aColors[25];
    NiColor kFogLightColor;
};

class SkyData {
public:
    void* apSkyNodes[23];
    SkyLightingColors* pLightingColors;
};

class ShadowSceneNode {
public:
    void* apSceneSlots[65];
    SkyData* pSky;
    uint64_t uiRenderFlags0;
    uint64_t uiRenderFlags1;
    uint32_t uiRenderFlags2;
    bool bRenderToggle224;
    bool bShadowRenderActive;
};

class BSShaderAccumulator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetActiveShadowSceneNodeFlag(bool abFlag);

    void* apAccumState[32];
    uint8_t bFlag : 1;
};

class RenderCallbackArg;

namespace DrawWorld {
    void DoUmbraQuery();
    void LightUpdate();
    void MainAccum();
    void MainRenderSetup();
    void OpaqueWireframe();
    void DeferredPrePass();
    void UpdateMotionBlur();
    void DeferredDecals();
    void ImagespaceSAO();
    void NvidiaHBAO();
    void DeferredLightsImpl();
    void DeferredComposite();
    void Forward();
    void Refraction();
    void Render_PreUI();
}

extern bool DAT_1438c938c;
extern bool DAT_146721f58;
extern bool DAT_1467232cc;
extern bool DAT_1467232cd;
extern bool DAT_1438c938b;
extern bool DAT_14384f650;
extern bool DAT_1438c9930;
extern BSShaderAccumulator* DAT_146723200;
extern ShadowSceneNode* DAT_146721b70;
extern RenderCallbackArg* DAT_1467232d0;
extern void (*DAT_146723280)(RenderCallbackArg* apArg);
extern void (*DAT_1467232c0)();
extern void (*DAT_146723290)(NiCamera* apCamera);
extern NiCamera* DAT_146723238;
extern float DAT_146723330;
extern float DAT_146723334;
extern float DAT_146723338;
extern float DAT_146723320;
extern float DAT_146723324;
extern float DAT_146723328;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern ImageSpaceManager* DAT_1467220e8;
extern NVGodrays::PostprocessSettings DAT_1467232c8;

void DrawWorld::Render_PreUI() {
    DAT_1438c938c = DAT_146721f58 ? false : DAT_1438c938c;
    DAT_1467232cc = false;

    bool bFlag = DAT_146723200->bFlag;
    if (DAT_1438c938b) {
        ShadowSceneNode* pState = DAT_146721b70;
        bool bOld = pState->bShadowRenderActive;
        pState->bShadowRenderActive = true;
        DAT_146723280(DAT_1467232d0);
        pState->bShadowRenderActive = bOld;
    }
    DoUmbraQuery();
    DAT_14384fd30.FUN_141d31b90(
        NiPoint3A(DAT_146723238->m_kWorld.m_Translate),
        NiPoint3A(DAT_146723320, DAT_146723324, DAT_146723328),
        NiPoint3A(DAT_146723238->m_kWorld.m_Rotate.entry[0].v),
        NiPoint3A(DAT_146723330, DAT_146723334, DAT_146723338));
    DAT_1467220e8->UpdateDynamicGeometry();
    if (!BSPreCulledObjects::QEnabled()) {
        LightUpdate();
    }
    MainAccum();
    DAT_1467232c0();
    MainRenderSetup();
    OpaqueWireframe();
    DeferredPrePass();
    UpdateMotionBlur();
    DeferredDecals();
    ImagespaceSAO();
    if (DAT_14384f650) {
        DAT_1438c9930 = false;
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            DAT_1467220e8->ppEffects[ImageSpaceManager::kEffect_SAOCS])->ActivateFullResolution();
        NvidiaHBAO();
    }
    DeferredLightsImpl();
    DeferredComposite();
    Forward();
    Refraction();
    if (DAT_1467232cd && DAT_1467232cc) {
        DAT_14384fd30.SetCurrentViewportDefault();
        NiColorA fogLightColor;
        static_cast<NiColor&>(fogLightColor) = DAT_146721b70->pSky->pLightingColors->kFogLightColor;
        NVGodrays::ApplyLighting(DAT_146723238, &DAT_1467232c8, &fogLightColor);
        DAT_14384fd30.SetCurrentViewportDefault();
    }
    DAT_146723290(DAT_146723238);
    DAT_146723200->SetActiveShadowSceneNodeFlag(bFlag);
}
}   // namespace f4m_142857480
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

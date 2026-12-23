// src/f4staging/f4blk_140ae0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140ae9020
namespace f4m_140ae9020 {
class NiVisibleArray;
class NiAccumulator;
class NiDirectionalLight;
class BSGeometry;

class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r, g, b;
};

class NiColorA {
public:
    float r, g, b, a;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved0A();
    virtual void Reserved0B();
    virtual void Reserved0C();
    virtual void Reserved0D();
    virtual void Reserved0E();
    virtual void Reserved0F();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved1A();
    virtual void Reserved1B();
    virtual void Reserved1C();
    virtual void Reserved1D();
    virtual void Reserved1E();
    virtual void Reserved1F();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved2A();
    virtual void Reserved2B();
    virtual void Reserved2C();
    virtual void Reserved2D();
    virtual void Reserved2E();
    virtual void Reserved2F();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
    virtual void Reserved3B();
    virtual void Reserved3C();
    virtual void DetachChild(NiAVObject *apChild);

    char pad08[0x98];
    NiPoint3 worldTranslate;
};

class NiCamera : public NiAVObject {
};

class ShadowSceneNode : public NiAVObject {
};

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pParent(0), uiFlags(0) {}
    float fTime;
    void *pCamera;
    void *pParent;
    unsigned uiFlags;
};

class BSShaderAccumulator {
public:
    char pad000[0xb1];
    bool bRenderDecals;
    char pad0b2[0x558 - 0xb2];
    ShadowSceneNode *pActiveShadowSceneNode;
    unsigned eRenderMode;
    char pad564[0x570 - 0x564];
    NiPoint3 EyePosition;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();

    bool bUseVirtualAppend;
    NiVisibleArray *pVisibleSet;
    NiCamera *pCamera;
    char pad020[0x158 - 0x20];
    unsigned eCullMode;
    char pad15c[0x1a0 - 0x15c];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual bool IsActive();

    bool bIsActive;
};

class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    void SetOption(bool abValue) {
        bOption = abValue;
        bIsActive = bEnabled || bOption;
    }
    char pad010[0x120 - 0x10];
    bool bEnabled;
    bool bOption;
};

struct ImageSpaceEffects {
    char pad000[0x228];
    ImageSpaceEffect *pEffectA;
    ImageSpaceEffect *pEffectB;
    ImageSpaceEffectOption *pEffectC;
};

class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageSpaceEffects *pEffects;
};

struct RenderPassState {
    void SetTarget(void *apTarget) {
        if (pTarget != apTarget) {
            uiDirty |= 0x40;
            pTarget = apTarget;
        }
    }
    char pad000[0x14];
    unsigned uiDirty;
    char pad018[0x410 - 0x18];
    void *pTarget;
};

struct RenderPassContext {
    char pad0000[0x1b70];
    RenderPassState state;
};

struct RenderTargetData {
    unsigned uiWidth;
    char pad04[0x1c];
};

struct RenderTargetManager {
    RenderTargetData RenderTargetDataA[100];
    char padc80[0xf88 - 0xc80];
    float fWidthRatio;
};

class BSDistantObjectInstanceRenderer {
public:
    char pad00[0x70];
    bool bEnabled;
};

struct GraphicsState;
struct GraphicsRenderer;

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

extern void FUN_1427d6190(int aiIndex, ShadowSceneNode *apSSN);
extern void FUN_141d21650(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter);
extern void FUN_141d215c0(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
extern void FUN_141ccdf70(BSCullingProcess *self, NiAccumulator *apAccumulator);
extern void FUN_141c91e10(const Setting &arSetting);
extern void FUN_1427d67b0(NiColor (*aOutColorsA)[2], bool abOriginalSettings);
extern void FUN_1427d64e0(const NiColor (*aColorsA)[2], const NiColor &arSpecular, float afScale);
extern void FUN_1428101e0(ShadowSceneNode *self, BSCullingProcess *apCullingProcess);
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);
extern void FUN_142811360(ShadowSceneNode *self, NiDirectionalLight *apLight);
extern void FUN_141d125e0(GraphicsRenderer *self);
extern void FUN_14281ade0(NiCamera *apCamera, NiAVObject *apScene, BSCullingProcess &aCuller, bool abFadeNodeOnVisible);
extern void FUN_141d31940(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void FUN_141d318b0(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31b20(RenderTargetManager *self);
extern void FUN_141d31ac0(RenderTargetManager *self);
extern BSDistantObjectInstanceRenderer &FUN_1401e09a0();
extern void FUN_141d0b760(GraphicsRenderer *self);
extern void FUN_14281b3c0(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, BSCullingProcess &aCuller, ShadowSceneNode *apSSN, int auiOutputTarget, int auiDepthBuffer, bool aRenderAlphaMask, bool aCameraJitter);
extern void FUN_14281b340(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter);
extern void FUN_14282ead0(BSShaderAccumulator *self, int aiGroup, bool abValue);
extern void FUN_1428201d0(NiAVObject *apRoot);

extern GraphicsState DAT_146541ef0;
extern GraphicsRenderer DAT_1461e0900;
extern RenderTargetManager DAT_14384fd30;
extern ImageSpaceManager *DAT_1467220e8;
extern SettingT<INISettingCollection> DAT_14384f648;
extern __declspec(thread) RenderPassContext *DAT_146a8cb20;
extern RenderPassContext *DAT_1461ddc68;
extern bool DAT_146721f55;
extern bool DAT_146723be0;
extern __declspec(align(16)) NiColorA DAT_146721cb0;
extern NiColor DAT_145c0a048;
extern float DAT_146721cdc;
extern bool DAT_146721bc8;
extern NiCamera *DAT_146721ae0;
extern unsigned char DAT_146721c19;
extern float DAT_146721bcc;
extern bool DAT_146721bc6;
extern unsigned DAT_1438ca508;

inline RenderPassState &CurrentPassState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

namespace Interface3D {
class Renderer {
public:
    struct LightParams;

    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    char CachedQuadsLock[8];
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    const char *strName;
    const char *strScreenGeomName;
    const char *strScreenMaterialName;
    const char *strMaskedGeomName;
    const char *strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
};
}

extern void FUN_140ae9fb0(Interface3D::Renderer *self, void *LightList, ShadowSceneNode *apSSN, bool &arNeedsSetup);

// src: PC_PDB_2019 0x140ae9020
void Interface3D::Renderer::DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter) {
    FUN_1427d6190(4, apSSN);
    FUN_141d21650(&DAT_146541ef0, apCamera, aCameraJitter);
    FUN_141d215c0(&DAT_146541ef0, apCamera, aCameraJitter, 0.0f, 1.0f);

    BSCullingProcess culler(0);
    culler.eCullMode = 0;
    FUN_141ccdf70(&culler, reinterpret_cast<NiAccumulator *>(spAccum.pObject));
    culler.pCamera = apCamera;
    spAccum->pActiveShadowSceneNode = apSSN;
    spAccum->EyePosition = apCamera->worldTranslate;
    spAccum->eRenderMode = abUseForwardRenderer ? 0 : 0x18;
    spAccum->bRenderDecals = !abUseForwardRenderer;

    DAT_146721f55 = bUseFullPremultAlpha ? true : DAT_146721f55;
    bool bOldState = DAT_146723be0;
    DAT_146723be0 = false;

    bool bOldSetting = DAT_14384f648.uValue.b;
    bool bOldEffectA = DAT_1467220e8->pEffects->pEffectA->IsActive();
    bool bOldEffectB = DAT_1467220e8->pEffects->pEffectB->IsActive();
    bool bOldOption = DAT_1467220e8->pEffects->pEffectC->bOption;
    if (!EnableAO) {
        DAT_1467220e8->pEffects->pEffectB->bIsActive = false;
        DAT_14384f648.uValue.b = false;
        FUN_141c91e10(DAT_14384f648);
        DAT_1467220e8->pEffects->pEffectA->bIsActive = false;
        DAT_1467220e8->pEffects->pEffectC->SetOption(false);
    }

    NiColor diramb[3][2];
    NiColor dirambold[3][2];
    NiColorA ambspecold = DAT_146721cb0;
    FUN_1427d67b0(dirambold, true);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j)
            diramb[i][j] = DAT_145c0a048;
    }
    FUN_1427d64e0(diramb, DAT_145c0a048, 0.0f);

    float fBlend = 0.0f;
    if (eMenuBlend != 0)
        fBlend = 1.0f;
    DAT_146721cdc = fBlend;
    DAT_146721bc8 = bUsePremultAlpha;
    DAT_146721bcc = OpacityAlpha;
    DAT_146721ae0 = apCamera;
    DAT_146721c19 = 4;

    apSSN->AttachChild(apCamera, true);
    apSSN->AttachChild(apRoot, true);
    if (apSSN == spScreenSSN)
        FUN_140ae9fb0(this, MainLightsA, spScreenSSN, NeedsLightSetup);
    if (apSSN == spOffscreenSSN)
        FUN_140ae9fb0(this, OffscreenLightsA, spOffscreenSSN, NeedsLightSetupOffscreen);
    FUN_1428101e0(apSSN, &culler);

    NiUpdateData upd;
    FUN_141ba3be0(apSSN, upd);
    if (pDirectionalLight)
        FUN_142811360(apSSN, pDirectionalLight);
    if (!abUseForwardRenderer)
        FUN_141d125e0(&DAT_1461e0900);
    FUN_14281ade0(apCamera, apSSN, culler, true);

    if (!abUseForwardRenderer) {
        FUN_141d31940(&DAT_14384fd30, 1, bClearDepthStencil ? 1 : 3, 0, false);
        FUN_141d318b0(&DAT_14384fd30, 0, 0x1a, 0);
        FUN_141d318b0(&DAT_14384fd30, 1, 0x1b, 0);
        FUN_141d318b0(&DAT_14384fd30, 2, 0x1d, 0);
        FUN_141d318b0(&DAT_14384fd30, 3, 0x1e, 0);
        if (DAT_146721bc6)
            FUN_141d318b0(&DAT_14384fd30, 4, 0x1f, 0);
        FUN_141d318b0(&DAT_14384fd30, 5, 0x20, 3);
        if (apRoot == pElementRequiringFullVieport)
            FUN_141d31b20(&DAT_14384fd30);
        else
            FUN_141d31ac0(&DAT_14384fd30);

        bool bDistantEnabled = FUN_1401e09a0().bEnabled;
        if (bDistantEnabled)
            FUN_1401e09a0().bEnabled = false;
        FUN_141d0b760(&DAT_1461e0900);
        CurrentPassState().SetTarget(0);
        FUN_14281b3c0(apCamera, spAccum, culler, apSSN, auiTarget, 1, postfx == 3, aCameraJitter);
        if (bDistantEnabled)
            FUN_1401e09a0().bEnabled = true;

        FUN_141d318b0(&DAT_14384fd30, 0, auiTarget, 3);
        FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
        FUN_141d318b0(&DAT_14384fd30, 2, -1, 3);
        FUN_141d318b0(&DAT_14384fd30, 3, -1, 3);
        if (DAT_146721bc6)
            FUN_141d318b0(&DAT_14384fd30, 4, -1, 3);
        FUN_141d318b0(&DAT_14384fd30, 5, -1, 0);
    } else {
        unsigned uiWidth = static_cast<unsigned>(static_cast<float>(DAT_14384fd30.RenderTargetDataA[static_cast<int>(auiTarget)].uiWidth) * DAT_14384fd30.fWidthRatio);
        FUN_141d31940(&DAT_14384fd30, uiWidth == DAT_1438ca508 ? 3 : 1, bClearDepthStencil ? 5 : 3, 0, false);
        if (apRoot == pElementRequiringFullVieport)
            FUN_141d31b20(&DAT_14384fd30);
        else
            FUN_141d31ac0(&DAT_14384fd30);
        FUN_14281b340(apCamera, spAccum, aCameraJitter);
    }
    if (omsize == 0)
        FUN_141d31940(&DAT_14384fd30, 3, 3, 0, false);

    apSSN->DetachChild(apCamera);
    apSSN->DetachChild(apRoot);
    if (pDirectionalLight)
        FUN_142811360(apSSN, 0);
    FUN_14282ead0(spAccum, 5, false);
    FUN_1428201d0(apRoot);

    DAT_146721f55 = false;
    FUN_1427d64e0(dirambold, NiColor(ambspecold.r, ambspecold.g, ambspecold.b), ambspecold.a);
    if (!EnableAO) {
        DAT_1467220e8->pEffects->pEffectB->bIsActive = bOldEffectB;
        DAT_14384f648.uValue.b = bOldSetting;
        FUN_141c91e10(DAT_14384f648);
        DAT_1467220e8->pEffects->pEffectA->bIsActive = bOldEffectA;
        DAT_1467220e8->pEffects->pEffectC->SetOption(bOldOption);
    }
    DAT_146721c19 = 0;
    DAT_146723be0 = bOldState;
}
}   // namespace f4m_140ae9020

// @f4 0x140ae99b0
namespace f4m_140ae99b0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae99b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class NiProperty;

// A material; its unique code is 0 until it has been registered.  src: PC_PDB_2019 BSShaderMaterial
class BSShaderMaterial {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiUniqueCode;
};

// The shader of a geometry.  src: PC_PDB_2019 BSShaderProperty
class BSShaderProperty {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abModifyFlags);
    void SetFlag(uint32_t auiFlag, bool abValue);
    void ClearRenderPasses();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* pMaterial;
};

// A renderable leaf of the scene graph.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168(bool abValue);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

// A counted reference to a geometry.  src: PC_PDB_2019 NiPointer
class Unknown140ae99b0Ptr {
public:
    Unknown140ae99b0Ptr(BSGeometry* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    Unknown140ae99b0Ptr(const Unknown140ae99b0Ptr& other) : m_pObject(other.m_pObject)
    {
        BSGeometry* held = other.m_pObject;
        if (held) {
            held->IncRefCount();
        }
        m_pObject = held;
    }
    ~Unknown140ae99b0Ptr()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    bool operator==(const Unknown140ae99b0Ptr& other) const { return m_pObject == other.m_pObject; }

    BSGeometry* m_pObject;
};

// A BSTArray of geometry references on the heap allocator.
class Unknown140ae99b0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const Unknown140ae99b0Ptr& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown140ae99b0Ptr*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const Unknown140ae99b0Ptr& item)
    {
        Unknown140ae99b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140ae99b0Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown140ae99b0Ptr*>(data) + index) Unknown140ae99b0Ptr(item);
        }
    }

    void AddUnique(const Unknown140ae99b0Ptr& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

namespace Interface3D {

// One 3D menu renderer.  src: PC_PDB_2019 Interface3D::Renderer
class Renderer {
private:
    void SetupDisplay(BSGeometry* apDisplay);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t omsize;
    uint32_t screenmode;
    uint64_t unk70;
    uint64_t spWorldAttachedElementRoot;
    uint64_t spScreenAttachedElementRoot;
    uint64_t spOffscreenElement;
    Unknown140ae99b0Array spDisplayGeometryA;
};

// src: PC_PDB_2019 0x140ae99b0
// Adds the display geometry to the display list once, gives its shader a registered material, sets the shader flags
// for the offscreen menu size and rebuilds its render passes.
void Renderer::SetupDisplay(BSGeometry* apDisplay)
{
    spDisplayGeometryA.AddUnique(Unknown140ae99b0Ptr(apDisplay));
    BSShaderProperty* pShader = apDisplay->spShaderProperty;
    if (!pShader->pMaterial->uiUniqueCode) {
        pShader->SetMaterial(pShader->pMaterial, true);
    }
    if (!omsize) {
        pShader->SetFlag(60, true);
        pShader->SetFlag(55, false);
    } else {
        pShader->SetFlag(60, false);
        pShader->SetFlag(55, true);
    }
    apDisplay->Unk168(false);
    pShader->ClearRenderPasses();
}

}
}   // namespace f4m_140ae99b0

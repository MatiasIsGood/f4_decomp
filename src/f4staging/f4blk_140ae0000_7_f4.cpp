// src/f4staging/f4blk_140ae0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ae7310
namespace f4m_140ae7310 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
void FUN_142b57d10();

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pkExtra;
};

class NiProperty : public NiObjectNET {
};

class BSShaderProperty : public NiProperty {
public:
    void SetFlag(uint32_t auiFlag, bool abSet);
};

class NiNode;

class NiTransform {
public:
    float m_Rotate[3][4];
    float m_Translate[3];
    float m_fScale;
};

class NiBound {
public:
    float m_kCenter[3];
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    void* unk110;
    void* unk118;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

namespace Interface3D {
class Renderer {
public:
    void SetUpDisplayAndMask(BSGeometry* apGeometry);

private:
    void SetupDisplay(BSGeometry* apGeometry);

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
};
}

static __forceinline const BSFixedString& GetMaterialName(BSGeometry* apGeometry)
{
    NiProperty* pProperty = apGeometry->spProperties[1];
    if (pProperty)
        return pProperty->GetName();
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for it
    // or its guard yet
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

static __forceinline bool StartsWith(const char* apString, const char* apPrefix, const BSFixedString& arPrefix)
{
    return !strncmp(apString, apPrefix, arPrefix.QLength());
}

// src: PC_PDB_2019 0x140ae7310
void Interface3D::Renderer::SetUpDisplayAndMask(BSGeometry* apGeometry)
{
    const BSFixedString& rGeomName = apGeometry->GetName();
    const BSFixedString& rMaterialName = GetMaterialName(apGeometry);
    bool bHasGeomName = rGeomName.QLength() != 0;
    bool bHasMaterialName = rMaterialName.QLength() != 0;
    if (bHasGeomName || bHasMaterialName) {
        bool bMasked = false;
        if (strMaskedGeomName.QLength() || strMaskedMaterialName.QLength()) {
            bMasked = true;
            if (strMaskedGeomName.QLength())
                bMasked &= bHasGeomName && StartsWith(rGeomName.QString(), strMaskedGeomName.QString(), strMaskedGeomName);
            if (bMasked && strMaskedMaterialName.QLength())
                bMasked &= bHasMaterialName && rMaterialName == strMaskedMaterialName;
        }
        if (bMasked) {
            static_cast<BSShaderProperty*>(static_cast<NiProperty*>(apGeometry->spProperties[1]))->SetFlag(11, true);
        } else {
            bool bScreen = false;
            if (strScreenGeomName.QLength() || strScreenMaterialName.QLength()) {
                bScreen = true;
                if (strScreenGeomName.QLength())
                    bScreen &= bHasGeomName && StartsWith(rGeomName.QString(), strScreenGeomName.QString(), strScreenGeomName);
                if (bScreen && strScreenMaterialName.QLength())
                    bScreen &= bHasMaterialName && rMaterialName == strScreenMaterialName;
            }
            if (bScreen)
                SetupDisplay(apGeometry);
        }
    }
}
}   // namespace f4m_140ae7310

// @f4 0x140ae75a0
namespace f4m_140ae75a0 {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString &);
    BSFixedString(const char *);
    ~BSFixedString();
    const char *data;
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
template<class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    T *operator->() const { return ptr; }
    void operator=(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && !_InterlockedDecrement(&old->refCount)) old->DeleteThis();
        }
    }
};
struct NiColorA {
    float r,g,b,a;
    NiColorA(float red, float green, float blue, float alpha) : r(red),g(green),b(blue),a(alpha) {}
};
class NiObjectNET : public NiRefObject {
public:
    void FUN_141b97820(BSFixedString &&amName);
    void SetName(const char *name) { FUN_141b97820(BSFixedString(name)); }
};
class NiAVObject : public NiObjectNET {};
class NiCamera : public NiAVObject {};
class NiDirectionalLight;
enum BATCHRENDERER_CREATION_MODE { InterfaceMode = 99 };
class BSShaderAccumulator : public NiRefObject {
public:
    char batching[0x590-sizeof(NiRefObject)];
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE);
};
class ShadowSceneNode;
extern void FUN_1427d6190(int aiIndex, ShadowSceneNode *apSSN);
class ShadowSceneNode : public NiAVObject {
public:
    char sceneData[0x224-sizeof(NiAVObject)];
    unsigned char index;
    char renderFlags[3];
    bool interfaceNode;
    char remainder[0x330-0x229];
    ShadowSceneNode(unsigned, unsigned);
    void SetIndex(unsigned char i) { index = i; FUN_1427d6190(i, this); }
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
class BSTAlignedHeapArrayAllocatorBase {
    void *data;
    unsigned capacity;
public:
    BSTAlignedHeapArrayAllocatorBase();
};
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    HeapArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
struct FXArray {
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
    FXArray() { FUN_141b10d00(&base); }
};
struct BSReadWriteLock {
    unsigned writerThread;
    volatile unsigned state;
    BSReadWriteLock();
};
struct OldScreenEffectControl {
    float settings[28];
    OldScreenEffectControl();
};
class MemoryManager {
public:
    void *Allocate(size_t size, unsigned alignment, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
static inline void *Allocate(size_t size, unsigned alignment) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, alignment, alignment != 0);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1438504b0, DAT_1438504b4, DAT_14384fd30, DAT_14384fd34;
extern float DAT_1438c7bd8, DAT_14377c720, DAT_14377c708, DAT_14377c750, DAT_14377c738;
namespace Interface3D {
class Renderer {
    FXArray ColorFXInfosA;
    FXArray BackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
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
    HeapArray spDisplayGeometryA;
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    OldScreenEffectControl pipfx;
    OldScreenEffectControl vatsfx;
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    HeapArray MainLightsA;
    HeapArray OffscreenLightsA;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;


    void Reset();
    NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
    Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled);
};

// src: PC_PDB_2019 0x140ae75a0
Renderer::Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled)
    : CachedQuadsLock(BSReadWriteLock()), ClearColor(0,0,0,0), OpacityAlpha(1.0f), _Offscreen3DEnabled(true),
      AlwaysRenderWhenEnabled(aAlwaysRenderWhenEnabled), eDepth(0), strName(astrName), pDirectionalLight(0) {
    bEnabled = false;
    Reset();
    DAT_146a8c9c0 = 66;
    void *memory = Allocate(sizeof(BSShaderAccumulator), 0);
    spAccum = memory ? new (memory) BSShaderAccumulator(InterfaceMode) : 0;
    float aspect = static_cast<float>(DAT_1438504b0) / DAT_1438504b4;
    float nativeAspect = static_cast<float>(DAT_14384fd30) / DAT_14384fd34;
    spCamera_PipboyAspect = SetupCamera(aFOV > 0.0f ? aFOV : DAT_1438c7bd8, aspect, DAT_14377c708, DAT_14377c720);
    spCamera_PipboyAspect->SetName("UI Camera (Pipboy)");
    spCamera_NativeAspect = SetupCamera(aFOV > 0.0f ? aFOV : DAT_1438c7bd8, nativeAspect, DAT_14377c708, DAT_14377c720);
    spCamera_NativeAspect->SetName("UI Camera (Native)");
    spCamera_NativeAspect_LongRange = SetupCamera(aFOV > 0.0f ? aFOV : DAT_1438c7bd8, nativeAspect, DAT_14377c738, DAT_14377c750);
    spCamera_NativeAspect_LongRange->SetName("UI Camera (Native/Far)");
    bHighlightOffscreen = false;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spScreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spScreenSSN->SetName("Interface3D Root");
    spScreenSSN->SetIndex(4);
    spScreenSSN->interfaceNode = true;
    memory = Allocate(sizeof(ShadowSceneNode), 16);
    spOffscreenSSN = memory ? new (memory) ShadowSceneNode(8,8) : 0;
    spOffscreenSSN->SetName("Interface3D Root Offscreen");
    spOffscreenSSN->SetIndex(4);
    spOffscreenSSN->interfaceNode = true;
}
}
}   // namespace f4m_140ae75a0

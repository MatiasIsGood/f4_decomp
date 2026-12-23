// src/f4staging/f4blk_141d20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d22770
namespace f4m_141d22770 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xb8];
    Object2* mb8;
    Object2* mc0;
    Object2* mc8;
    Object2* md0;
    Object2* md8;
    Object2* me0;
    Object2* me8;
    Object2* mf0;
    Object2* mf8;
    Object2* m100;
    Object2* m108;
    Object2* m110;
    Object2* m118;
    Object2* m120;
    uint8_t pad128[0x8];
    Object2* m130;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

static inline void ReleasePtr(Object2*& ptr)
{
    if (ptr != 0)
    {
        Object2* value = ptr;
        ptr = 0;
        long r = _InterlockedDecrement((long*)&value->m8);
        if (r == 0)
        {
            value->vf1();
        }
    }
}

void FUN_141d22770(Object* apArg1)
{
    ReleasePtr(apArg1->mb8);
    ReleasePtr(apArg1->md0);
    ReleasePtr(apArg1->md8);
    ReleasePtr(apArg1->mc8);
    ReleasePtr(apArg1->me0);
    ReleasePtr(apArg1->me8);
    ReleasePtr(apArg1->mf0);
    ReleasePtr(apArg1->mc0);
    ReleasePtr(apArg1->mf8);
    ReleasePtr(apArg1->m100);
    ReleasePtr(apArg1->m108);
    ReleasePtr(apArg1->m130);
    ReleasePtr(apArg1->m118);
    ReleasePtr(apArg1->m110);
    ReleasePtr(apArg1->m120);
}
}   // namespace f4m_141d22770

// @f4 0x141d22a10
namespace f4m_141d22a10 {
namespace BSGraphics
{
    struct FogStateType
    {
        uint32_t uiField00;
        uint32_t uiField04;
        uint32_t uiField08;
        uint32_t uiField0C;
        uint32_t uiField10;
        uint32_t uiField14;
        uint32_t uiField18;
        uint32_t uiField1C;
        uint32_t uiField20;
        uint32_t uiField24;
        uint32_t uiField28;
        uint32_t uiField2C;
        uint32_t uiField30;
        uint32_t uiField34;
        uint32_t uiField38;
        uint32_t uiField3C;
        uint32_t uiField40;
        uint32_t uiField44;
        uint32_t uiField48;
        uint32_t uiField4C;
        uint32_t uiField50;
        uint32_t uiField54;
        uint32_t uiField58;
        uint32_t uiField5C;
    };

    struct ViewportRect
    {
        float fLeft;
        float fRight;
        float fTop;
        float fBottom;
    };

    class State
    {
    public:
        uint32_t iCurrentFrame;
        float fOffsetX;
        float fOffsetY;
        uint32_t iCurrentFrameOffset;
        uint32_t iPreviousFrameOffset;
        FogStateType FogState;
        uint32_t uiMultiSample;
        uint32_t uiBackBufferWidth;
        uint32_t uiBackBufferHeight;
        uint32_t uiScreenWidth;
        uint32_t uiScreenHeight;
        ViewportRect kFrameBufferViewport;
        uint32_t uiFrameCount;
        uint32_t uiFrameID;
        bool bInsideFrame;
        bool bLetterbox;
        bool bAllowDepthBufferAsTexture;
        bool bShadows;
        bool bCompiledShaderThisFrame;
        uint32_t TaaState;
        uint32_t TaaDisableCounter;

        static float Halton(float afBase, float afIndex)
        {
            float fResult = 0.0f;
            float fInvBase = 1.0f / afBase;
            float fFraction = fInvBase;
            while (afIndex > 0.0f)
            {
                fResult += fmodf(afIndex, afBase) * fFraction;
                afIndex = floorf(afIndex * fInvBase);
                fFraction *= fInvBase;
            }
            return fResult;
        }

        void UpdateTemporalData();
    };
}

// src: PC_PDB_2019 0x141d22a10
void BSGraphics::State::UpdateTemporalData()
{
    if (TaaState == 0 || TaaDisableCounter > 0)
    {
        fOffsetX = 0.0f;
        fOffsetY = 0.0f;
        return;
    }

    iCurrentFrame = (iCurrentFrame + 1) & 7;

    float fHaltonX = Halton(2.0f, static_cast<float>(iCurrentFrame + 1));
    fOffsetX = (fHaltonX * 2.0f - 1.0f) / static_cast<float>(uiBackBufferWidth);

    float fHaltonY = Halton(3.0f, static_cast<float>(iCurrentFrame + 1));
    fOffsetY = (fHaltonY * 2.0f - 1.0f) / static_cast<float>(uiBackBufferHeight);

    iCurrentFrameOffset = iCurrentFrame & 1;
    iPreviousFrameOffset = (iCurrentFrameOffset != 0) ? 1u : 0u;
}
}   // namespace f4m_141d22a10

// @f4 0x141d22f20
namespace f4m_141d22f20 {
template <class T>
struct NiRect;

namespace BSGraphics {

struct __declspec(align(16)) Matrix4 {
    __m128 row[4];
};

struct __declspec(align(16)) ViewData {
    float viewPort[4];
    float depthMin;
    float depthMax;
    float pad18[2];
    __m128 viewUp;
    __m128 viewRight;
    __m128 viewForward;
    Matrix4 viewMat;
    Matrix4 projMat;
    Matrix4 viewProjMat;
    Matrix4 viewProjUnjittered;
    Matrix4 currentViewProjUnjittered;
    Matrix4 previousViewProjMat;
    Matrix4 previousViewProjUnjittered;
};

struct __declspec(align(16)) CameraStateData {
    ViewData viewData;
    NiPoint3 posAdjust;
    NiPoint3 currentPosAdjust;
    NiPoint3 previousPosAdjust;
};

struct RendererShadowState {
    uint8_t pad0[0x6b0];
    NiPoint3 posAdjust;
    float pad6bc;
    NiPoint3 previousPosAdjust;
    float pad6cc;
    ViewData viewData;
};

struct Context {
    uint8_t pad0[0x1b70];
    RendererShadowState shadowState;
};

struct Renderer {
    // src: reasoned name (copies CameraStateData matrices and posAdjust into BSGraphics::Context shadow state, applies viewport/depth range, and commits state)
    void SetCameraState(const CameraStateData* cameraState, const NiRect<float>* viewport, float depthMin, float depthMax);
};

} // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern BSGraphics::Context* DAT_1461ddc68;
extern uint8_t DAT_1461e0900[];

extern void FUN_141d21ab0(BSGraphics::Renderer* renderer, const NiRect<float>* viewport, float depthMin, float depthMax);
extern void FUN_141d11160(void* state);

static __forceinline BSGraphics::RendererShadowState* GetCurrentShadowState() {
    BSGraphics::Context* ctx = DAT_146a8cb20;
    return ctx ? &ctx->shadowState : &DAT_1461ddc68->shadowState;
}

void BSGraphics::Renderer::SetCameraState(
    const CameraStateData* cameraState,
    const NiRect<float>* viewport,
    float depthMin,
    float depthMax) {
    RendererShadowState* shadow = GetCurrentShadowState();
    shadow->viewData.viewMat = cameraState->viewData.viewMat;
    shadow->viewData.projMat = cameraState->viewData.projMat;
    shadow->viewData.viewProjMat = cameraState->viewData.viewProjMat;
    shadow->viewData.viewUp = cameraState->viewData.viewUp;
    shadow->viewData.viewRight = cameraState->viewData.viewRight;
    shadow->viewData.viewForward = cameraState->viewData.viewForward;
    shadow->viewData.previousViewProjMat = cameraState->viewData.previousViewProjMat;
    shadow->viewData.viewProjUnjittered = cameraState->viewData.viewProjUnjittered;

    RendererShadowState* shadowPrev = GetCurrentShadowState();
    shadowPrev->previousPosAdjust.x = cameraState->previousPosAdjust.x;
    shadowPrev->previousPosAdjust.y = cameraState->previousPosAdjust.y;
    shadowPrev->previousPosAdjust.z = cameraState->previousPosAdjust.z;

    RendererShadowState* shadowPos = GetCurrentShadowState();
    shadowPos->posAdjust.x = cameraState->posAdjust.x;
    shadowPos->posAdjust.y = cameraState->posAdjust.y;
    shadowPos->posAdjust.z = cameraState->posAdjust.z;

    FUN_141d21ab0(this, viewport, depthMin, depthMax);
    FUN_141d11160(DAT_1461e0900);
}
}   // namespace f4m_141d22f20

// src/f4staging/f4blk_141d10000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <emmintrin.h>
#include "NiPoint3A.h"
#include "NiPoint4.h"

// @f4 0x141d11160
namespace f4m_141d11160 {
typedef __m128 XMVECTOR;
namespace DirectX {
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixInverse(XMVECTOR *pDeterminant, const XMMATRIX &M);
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &M) {
    XMVECTOR vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], 0x44);
    XMVECTOR vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], 0xee);
    XMVECTOR vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], 0x44);
    XMVECTOR vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], 0xee);
    XMMATRIX mResult;
    mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, 0x88);
    mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, 0xdd);
    mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, 0x88);
    mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, 0xdd);
    return mResult;
}
}
using namespace DirectX;

struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, D3D11_MAP MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
};

struct NiColor {
    float r, g, b;
    NiColor& operator=(const NiColor& c) {
        r = c.r;
        g = c.g;
        b = c.b;
        return *this;
    }
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
};

namespace BSGraphics {
struct ViewData {
    char viewParameters[0x50];
    XMMATRIX kViewMat;
    XMMATRIX kProjMat;
    XMMATRIX kViewProjMat;
    XMMATRIX kViewProjUnjittered;
    XMMATRIX kCurrentViewProjUnjittered;
    XMMATRIX kPreviousViewProjUnjittered;
    XMMATRIX kInv1stPersonProjMat;
};
struct RendererShadowState {
    char pipelineState[0x6b0];
    NiPoint3A PosAdjust;
    NiPoint3A PreviousPosAdjust;
    ViewData CameraData;
};
struct Context {
    char shaderBuffers[0x1b38];
    ID3D11Buffer *PerFrameConstantBuffer;
    char computeAndInstanceBuffers[0x30];
    RendererShadowState ShadowState;
};
struct FogStateType {
    // The range vectors start four bytes past a 16-byte boundary in State.
    NiPoint4::NiPoint4Struct RangeData;
    NiColor NearLowColor;
    float Power;
    NiColor NearHighColor;
    float Clamp;
    NiColor FarLowColor;
    float HighDensityScale;
    NiColor FarHighColor;
    float fpadding;
    NiPoint4::NiPoint4Struct HighLowRangeData;

    FogStateType(const FogStateType& fog) {
        RangeData.x = fog.RangeData.x;
        RangeData.y = fog.RangeData.y;
        RangeData.z = fog.RangeData.z;
        RangeData.w = fog.RangeData.w;
        NearLowColor = fog.NearLowColor;
        Power = fog.Power;
        NearHighColor = fog.NearHighColor;
        Clamp = fog.Clamp;
        FarLowColor = fog.FarLowColor;
        HighDensityScale = fog.HighDensityScale;
        FarHighColor = fog.FarHighColor;
        fpadding = fog.fpadding;
        HighLowRangeData.x = fog.HighLowRangeData.x;
        HighLowRangeData.y = fog.HighLowRangeData.y;
        HighLowRangeData.z = fog.HighLowRangeData.z;
        HighLowRangeData.w = fog.HighLowRangeData.w;
    }
};
struct State {
    unsigned iCurrentFrame;
    float fOffsetX, fOffsetY;
    unsigned iCurrentFrameOffset, iPreviousFrameOffset;
    FogStateType FogState;
    char screenParameters[0xa0 - 0x74];
    bool bInsideFrame;
};
struct Renderer {
    void SetPerFrameConstants();
};
}

struct ShadowSceneNode {
    char sceneData[0x2f8];
    float fWorldWetnessLevel;
    float fWorldRainLevel;
};

extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern __declspec(thread) BSGraphics::Context *DAT_146a8cb20;
extern BSGraphics::Context *DAT_1461ddc68;
extern BSGraphics::State DAT_146541ef0;
extern ShadowSceneNode *DAT_146721b70;
extern float DAT_1438c4d60, DAT_1438c4d78, DAT_1438c4d90, DAT_1438c4da8, DAT_1438c4dc0, DAT_1438c4dd8;

static inline BSGraphics::RendererShadowState &GetShadowState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->ShadowState : DAT_1461ddc68->ShadowState;
}
static inline NiColor GammaColor(const NiColor &akColor) {
    return NiColor(powf(akColor.r, 2.2f), powf(akColor.g, 2.2f), powf(akColor.b, 2.2f));
}

// src: PC_PDB_2019 0x141d11160
void BSGraphics::Renderer::SetPerFrameConstants() {
    if (!DAT_146541ef0.bInsideFrame)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    DAT_146a8cb18->Map(DAT_146a8cb20->PerFrameConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    char *pCur = static_cast<char *>(mappedData.pData);
    RendererShadowState &kState = GetShadowState();

    XMMATRIX mtranspose = XMMatrixTranspose(kState.CameraData.kViewMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtranspose = XMMatrixTranspose(kState.CameraData.kProjMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtranspose = XMMatrixTranspose(kState.CameraData.kViewProjMat);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    XMMATRIX mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kViewMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kViewProjMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    mtransposeinv = XMMatrixTranspose(XMMatrixInverse(0, kState.CameraData.kProjMat));
    memcpy_s(pCur, sizeof(XMMATRIX), &mtransposeinv, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    memcpy_s(pCur, sizeof(XMMATRIX), &kState.CameraData.kInv1stPersonProjMat, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    float HairLightingShift[4] = { DAT_1438c4d60, DAT_1438c4d78, DAT_1438c4da8, DAT_1438c4dc0 };
    memcpy_s(pCur, sizeof(HairLightingShift), HairLightingShift, sizeof(HairLightingShift));
    pCur += sizeof(NiPoint4);
    float HairLightingParams[4] = { DAT_1438c4d90, DAT_1438c4dd8, 0.0f, 0.0f };
    memcpy_s(pCur, sizeof(HairLightingParams), HairLightingParams, sizeof(HairLightingParams));
    pCur += sizeof(NiPoint4);

    ShadowSceneNode *pScene = DAT_146721b70;
    float *weather = reinterpret_cast<float *>(pCur);
    weather[0] = pScene ? pScene->fWorldWetnessLevel : 0.0f;
    weather[1] = pScene ? pScene->fWorldRainLevel : 0.0f;
    pCur += sizeof(NiPoint4);

    mtranspose = XMMatrixTranspose(kState.CameraData.kPreviousViewProjUnjittered);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);
    memcpy_s(pCur, sizeof(NiPoint3), &GetShadowState().PosAdjust, sizeof(NiPoint3));
    pCur += sizeof(NiPoint4);
    memcpy_s(pCur, sizeof(NiPoint3), &GetShadowState().PreviousPosAdjust, sizeof(NiPoint3));
    pCur += sizeof(NiPoint4);
    mtranspose = XMMatrixTranspose(kState.CameraData.kViewProjUnjittered);
    memcpy_s(pCur, sizeof(XMMATRIX), &mtranspose, sizeof(XMMATRIX));
    pCur += sizeof(XMMATRIX);

    const FogStateType &fog = DAT_146541ef0.FogState;
    FogStateType fst(fog);
    float fNear = fog.RangeData.x;
    float fFar = fog.RangeData.y;
    float fHighNear = fog.HighLowRangeData.x - fog.HighLowRangeData.y;
    float fHighFar = fog.HighLowRangeData.x + fog.HighLowRangeData.y;
    float fHeightNear = fog.HighLowRangeData.z - fog.HighLowRangeData.w;
    float fHeightFar = fog.HighLowRangeData.z + fog.HighLowRangeData.w;

    if (fNear == 0.0f && fFar == 0.0f) {
        fNear = 100000000.0f;
        fFar = 1000000000.0f;
    }
    if (fHighFar == 0.0f && fHighNear == 0.0f) {
        fHighNear = 100000000.0f;
        fHighFar = 1000000000.0f;
    }
    if (fHeightFar == 0.0f && fHeightNear == 0.0f) {
        fHeightNear = 100000000.0f;
        fHeightFar = 1000000000.0f;
    }

    fst.RangeData.x = 1.0f / (fFar - fNear);
    fst.RangeData.y = 1.0f / (fHighFar - fHighNear);
    fst.RangeData.z = fst.RangeData.x * fNear;
    fst.RangeData.w = fst.RangeData.y * fHighNear;
    fst.NearHighColor = GammaColor(fst.NearHighColor);
    fst.NearLowColor = GammaColor(fst.NearLowColor);
    fst.FarHighColor = GammaColor(fst.FarHighColor);
    fst.FarLowColor = GammaColor(fst.FarLowColor);
    fst.HighLowRangeData.x = 1.0f / (fHighFar - fHighNear);
    fst.HighLowRangeData.y = 1.0f / (fHeightFar - fHeightNear);
    fst.HighLowRangeData.z = fHighNear / (fHighFar - fHighNear);
    fst.HighLowRangeData.w = fst.HighLowRangeData.y * fHeightNear;
    memcpy_s(pCur, sizeof(fst), &fst, sizeof(fst));

    DAT_146a8cb18->Unmap(DAT_146a8cb20->PerFrameConstantBuffer, 0);
}
}   // namespace f4m_141d11160

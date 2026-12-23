// src/f4staging/f4blk_1428c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428c31a0
namespace f4m_1428c31a0 {
class BSLight;
class BSShader {};
class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometryStencil(BSLight *apLight);
};
struct ConstantGroup { void *buffer; };
struct DeviceContext;
struct ContextMethods {
    void *deviceMethods[7];
    void (*VSSetConstantBuffers)(DeviceContext *, unsigned, unsigned, void **);
    void *shaderMethods[7];
    void (*Unmap)(DeviceContext *, void *, unsigned);
};
struct DeviceContext { ContextMethods *methods; };
struct ShadowState {
    unsigned dirty;
    unsigned resourceState[4];
    unsigned dirtyTextures;
    char targets[0xb0-0x18];
    unsigned cullMode;
    char rasterState[8];
    unsigned depthMode;
    char depthState[8];
    unsigned alphaMode;
    unsigned blendState;
    unsigned writeMode;
    char resourceBindings[0x3e0-0xd4];
    void *textures[4];
    char otherBindings[0x630-0x400];
    void *geometryConstantBuffer;
    void clearTexture(unsigned slot) {
        if (textures[slot]) {
            dirtyTextures |= 1u << slot;
            textures[slot] = 0;
        }
    }
};
struct RendererState { char deviceData[0x1b70]; ShadowState shadow; };
extern RendererState *DAT_1461ddc68;
extern __declspec(thread) RendererState *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern char DAT_1461e0900;
extern void *DAT_146732e10;
static inline ShadowState &shadowState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->shadow : DAT_1461ddc68->shadow;
}
extern unsigned FUN_1428dbfb0(unsigned);
extern unsigned FUN_1428dbfc0(unsigned);
extern bool FUN_142891db0(BSShader *,unsigned,unsigned,unsigned,unsigned);
extern ConstantGroup *FUN_142803d20(void *, void *, int);
extern void FUN_1428c3490(BSDFLightShader *, BSLight *, ConstantGroup *);
extern void FUN_141d1ebb0();
// src: PC_PDB_2019 0x1428c31a0
bool BSDFLightShader::SetupPointLightGeometryStencil(BSLight *apLight) {
    unsigned vs = FUN_1428dbfb0(260);
    unsigned ps = FUN_1428dbfc0(260);
    bool success = FUN_142891db0(this, vs, 0, 0, ps);
    if (success) {
        ShadowState &raster = shadowState();
        if (raster.cullMode != 1) {
            raster.dirty |= 4;
            raster.cullMode = 1;
        }
        ShadowState &depth = shadowState();
        if (depth.depthMode) {
            depth.dirty |= 8;
            depth.depthMode = 0;
        }
        ShadowState &write = shadowState();
        if (write.writeMode) {
            write.dirty |= 16;
            write.writeMode = 0;
        }
        ShadowState &blend = shadowState();
        if (blend.alphaMode) {
            blend.dirty |= 16;
            blend.alphaMode = 0;
        }
        ConstantGroup *group = FUN_142803d20(&DAT_1461e0900,DAT_146732e10,2);
        FUN_1428c3490(this, apLight, group);
        FUN_141d1ebb0();
        if (group->buffer)
            DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
        FUN_141d1ebb0();
        ShadowState &bindings = shadowState();
        if (group->buffer != bindings.geometryConstantBuffer) {
            DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1, &group->buffer);
            bindings.geometryConstantBuffer = group->buffer;
        }
        shadowState().clearTexture(0);
        shadowState().clearTexture(2);
        shadowState().clearTexture(1);
        shadowState().clearTexture(3);
    }
    return success;
}
}   // namespace f4m_1428c31a0

// @f4 0x1428c37a0
namespace f4m_1428c37a0 {
extern "C" float powf(float, float);

typedef __m128 XMVECTOR;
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
struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
struct XMFLOAT4 {
    float x, y, z, w;
    __forceinline XMFLOAT4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

__forceinline XMMATRIX XMLoadFloat4x4A(const XMFLOAT4X4A *pSource) {
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&pSource->m[0][0]);
    M.r[1] = _mm_load_ps(&pSource->m[1][0]);
    M.r[2] = _mm_load_ps(&pSource->m[2][0]);
    M.r[3] = _mm_load_ps(&pSource->m[3][0]);
    return M;
}
__forceinline XMVECTOR XMVectorInsertW(XMVECTOR v, XMVECTOR w) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0x27);
    result = _mm_move_ss(result, w);
    return _mm_shuffle_ps(result, result, 0x27);
}
__forceinline XMVECTOR XMVector3Transform(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(v, v, 0x00);
    XMVECTOR y = _mm_shuffle_ps(v, v, 0x55);
    XMVECTOR z = _mm_shuffle_ps(v, v, 0xaa);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    z = _mm_add_ps(z, m.r[3]);
    y = _mm_add_ps(y, x);
    return _mm_add_ps(y, z);
}
__forceinline XMVECTOR XMVector3TransformCoord(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0xaa);
    result = _mm_mul_ps(result, m.r[2]);
    result = _mm_add_ps(result, m.r[3]);
    XMVECTOR temp = _mm_shuffle_ps(v, v, 0x55);
    temp = _mm_mul_ps(temp, m.r[1]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(v, v, 0x00);
    temp = _mm_mul_ps(temp, m.r[0]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(result, result, 0xff);
    return _mm_div_ps(result, temp);
}
__forceinline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}

class NiColor {
public:
    float r, g, b;
    NiColor() {}
    NiColor(float fR, float fG, float fB) {
        r = fR;
        g = fG;
        b = fB;
    }
    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
};

struct __declspec(align(16)) NiTransform {
    XMVECTOR rotate[3];
    float translate[3];
    float scale;
};
// Private stand-in for NiLight/NiPointLight: only the members this function reads, at their listing offsets.
struct NiLight {
    char objectData[0x70];
    NiTransform kWorld;
    char lightData[0x12c - 0xb0];
    NiColor kDiffuse;
    // The PDB has NiColor m_kSpec here; the listing reads only its first float, as the light radius.
    float fRadius;
    char specular[0x144 - 0x13c];
    float fDimmer;
    char lightState[0x170 - 0x148];
    float kAttenuation[3];
};
struct NiTexture {
    char textureData[0x38];
    void *pRendererTexture;
};
// Private stand-in for BSLight: the vtable is padded so GetProjection lands on slot 4 (call [rax+0x20]).
class BSLight {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A &aProjection) const;
    char refData[0x8];
    float fLODDimmer;
    char lightData[0xa0 - 0x14];
    float fSpotParam[2];
    char boundsData[0xb8 - 0xa8];
    NiLight *spLight;
    char listData[0x158 - 0xc0];
    NiTexture *spGoboTexture;
    char flags[0x17d - 0x160];
    bool bStencilVolume;
    char flags2[0x180 - 0x17e];
    int kShape;
};

struct RendererState {
    unsigned int uiDirty;
    char stateData[0x14];
    unsigned int uiSamplerDirty;
    char renderState[0xa8 - 0x1c];
    unsigned int eDepthStencilMode;
    unsigned int eStencilRef;
    unsigned int eCullMode;
    char rasterState[8];
    unsigned int eDepthMode;
    char depthState[8];
    unsigned int eAlphaMode;
    unsigned int eBlendState;
    unsigned int eWriteMode;
    char resourceState[0x360 - 0xd4];
    unsigned int eAddressMode[16];
    unsigned int eFilterMode[16];
    char bindings[0x630 - 0x3e0];
    void *pVertexConstantBuffer;
    char bindings2[0x648 - 0x638];
    void *pPixelConstantBuffer;
    char cameraData[0x6b0 - 0x650];
    XMVECTOR kPosAdjust;
    char cameraState[0x720 - 0x6c0];
    XMMATRIX kViewMat;
    __forceinline void SetTextureMode(unsigned int auiStage, unsigned int aeAddress, unsigned int aeFilter) {
        if (aeAddress != eAddressMode[auiStage]) {
            eAddressMode[auiStage] = aeAddress;
            uiSamplerDirty |= 1u << auiStage;
        }
        if (aeFilter != eFilterMode[auiStage]) {
            eFilterMode[auiStage] = aeFilter;
            uiSamplerDirty |= 1u << auiStage;
        }
    }

};
struct Renderer {
    char deviceData[0x1b70];
    RendererState kState;
};
struct ConstantLayout {
    unsigned char ucOffsets[0x80];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
};
struct Device;
struct DeviceMethods {
    void *baseMethods[7];
    void (*VSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
    void *shaderMethods[7];
    void (*Unmap)(Device *, void *, unsigned int);
    void (*PSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
};
struct Device {
    DeviceMethods *pMethods;
};
struct RenderTargetManager;
struct RendererShadowState;

extern __declspec(thread) Renderer *DAT_146a8cb20;
extern __declspec(thread) Device *DAT_146a8cb18;
extern Renderer *DAT_1461ddc68;
extern RendererShadowState DAT_1461e0900;
extern RenderTargetManager DAT_14384fd30;
extern float DAT_143850cb8, DAT_143850cbc;
extern ConstantLayout *DAT_146732e10, *DAT_146732e28;
extern float DAT_146722240[];

class BSShader {
protected:
    bool BeginTechnique(unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
    char shaderData[0x118];
};
class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState);
    unsigned int uiCurrentTechniqueID;
};

// The PDB gives GetShaderVersion no parameter; the listing loads the technique into ecx before the call.
extern unsigned int FUN_1428dbfb0(unsigned int auiTechnique);
extern unsigned int FUN_1428dbfc0(unsigned int auiID);
extern ConstantGroup *FUN_142803d20(RendererShadowState *self, ConstantLayout *apShader, int aeLevel);
extern void FUN_1428c3490(BSDFLightShader *self, BSLight *apLight, ConstantGroup *apVertexGroup);
extern ConstantGroup *FUN_142803c80(RendererShadowState *self, ConstantLayout *apShader, int aeLevel);
extern unsigned int FUN_141d31570(RenderTargetManager *self);
extern unsigned int FUN_141d315e0(RenderTargetManager *self);
extern XMMATRIX FUN_14064bb00(const XMMATRIX &M1, const XMMATRIX &M2);
extern void FUN_140aec4b0(RendererShadowState *self, unsigned int auiStage, void *apTexture);
extern void FUN_141d1ebb0();
extern void FUN_141d31e50(RenderTargetManager *self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern void FUN_141d32090(RenderTargetManager *self, unsigned int aStage, int aDepthTarget, int aMode);
// Not in the PDB map; declared from the call sites (index in ecx, technique in edx).
extern unsigned int FUN_1428dbae0(unsigned int auiIndex, unsigned int auiTechnique);

__forceinline RendererState &CurrentState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->kState : DAT_1461ddc68->kState;
}
__forceinline void SetState(unsigned int RendererState::*apField, unsigned int aeValue, unsigned int auiDirty) {
    RendererState &kstate = CurrentState();
    if (kstate.*apField != aeValue) {
        kstate.*apField = aeValue;
        kstate.uiDirty |= auiDirty;
    }

}
__forceinline float *PixelConstant(ConstantGroup *apGroup, unsigned int auiIndex, unsigned int auiTechnique) {
    FUN_1428dbae0(auiIndex, auiTechnique);
    unsigned char ucOffset = DAT_146732e28->ucOffsets[0x58 + auiIndex];
    return ucOffset != 255 ? apGroup->pData + ucOffset : DAT_146722240;
}
__forceinline bool PixelConstantUsed(unsigned int auiIndex) {
    return DAT_146732e28->ucOffsets[0x58 + auiIndex] != 255;
}
__forceinline XMMATRIX &AsMatrix(float *p) {
    return *reinterpret_cast<XMMATRIX *>(p);
}
__forceinline XMVECTOR &AsVector(float *p) {
    return *reinterpret_cast<XMVECTOR *>(p);
}

// src: PC_PDB_2019 0x1428c37a0
bool BSDFLightShader::SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState) {
    uiCurrentTechniqueID = auiTechnique;
    unsigned int uiVertexShader = FUN_1428dbfb0(auiTechnique);
    unsigned int uiPixelShader = FUN_1428dbfc0(auiTechnique);
    bool bResult = BeginTechnique(uiVertexShader, 0, 0, uiPixelShader);
    if (bResult) {
        if (abSetupState) {
            if (apLight->bStencilVolume) {
                SetState(&RendererState::eCullMode, 2, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            } else {
                SetState(&RendererState::eCullMode, 0, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eDepthStencilMode, 5, 4);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            }
        }
        ConstantGroup *pVertexGroup = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 2);
        if (!apLight->bStencilVolume)
            FUN_1428c3490(this, apLight, pVertexGroup);
        NiLight *pLight = apLight->spLight;
        ConstantGroup *pPixelGroup = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 2);
        float *pPosition = PixelConstant(pPixelGroup, 1, auiTechnique);
        float *pColor = PixelConstant(pPixelGroup, 2, auiTechnique);
        XMVECTOR kPosAdjust = CurrentState().kPosAdjust;
        XMVECTOR kPos = _mm_sub_ps(_mm_load_ps(pLight->kWorld.translate), kPosAdjust);
        // Not PDB locals (kPosAdjust, kPos, vRadius, kview): the listing loads the radius at +0x3c2, before the
        // subtract, and keeps the view rows in xmm12-xmm15 for the whole function.
        XMVECTOR vRadius = _mm_set_ss(pLight->fRadius);
        XMMATRIX kview = CurrentState().kViewMat;
        AsVector(pPosition) = XMVectorInsertW(XMVector3TransformCoord(kPos, kview), vRadius);
        // Not a PDB local: the by-value copy is what brings the rbp frame of the listing (lea rbp at +0x0d).
        NiColor kDiffuse = pLight->kDiffuse;
        float fFade = apLight->fLODDimmer;
        float fDimmer = pLight->fDimmer;
        NiColor kcolor;
        kcolor = NiColor(powf(kDiffuse.r, 2.2f), powf(kDiffuse.g, 2.2f), powf(kDiffuse.b, 2.2f));
        kcolor = kcolor * fFade;
        kcolor = kcolor * fDimmer;
        pColor[0] = kcolor.r;
        pColor[1] = kcolor.g;
        pColor[3] = 0.0f;
        pColor[2] = kcolor.b;
        float *pInvSize = PixelConstant(pPixelGroup, 0, auiTechnique);
        float fWidthRatio = DAT_143850cb8;
        float fWidth = (float)FUN_141d31570(&DAT_14384fd30) * fWidthRatio;
        float fHeightRatio = DAT_143850cbc;
        float fHeight = (float)FUN_141d315e0(&DAT_14384fd30) * fHeightRatio;
        pInvSize[0] = 1.0f / fWidth;
        pInvSize[1] = 1.0f / fHeight;
        if (PixelConstantUsed(15)) {
            float fWidthRatio = DAT_143850cb8;
            float fHeightRatio = DAT_143850cbc;
            float *pRatio = PixelConstant(pPixelGroup, 15, auiTechnique);
            *reinterpret_cast<XMFLOAT4 *>(pRatio) = XMFLOAT4(fWidthRatio, fHeightRatio, 0.0f, 0.0f);
        }
        float *pAttenuation = PixelConstant(pPixelGroup, 3, auiTechnique);
        pAttenuation[0] = pLight->kAttenuation[0];
        pAttenuation[1] = pLight->kAttenuation[1];
        pAttenuation[2] = pLight->kAttenuation[2];
        if (apLight->kShape == 6) {
            float *pSpotDirection = PixelConstant(pPixelGroup, 5, auiTechnique);
            XMVECTOR kDirection = XMVector3TransformCoord(pLight->kWorld.rotate[0], kview);
            AsVector(pSpotDirection) = XMVectorInsertW(kDirection, _mm_load_ss(&apLight->fSpotParam[1]));
            float *pSpotParam = PixelConstant(pPixelGroup, 13, auiTechnique);
            pSpotParam[0] = apLight->fSpotParam[0];
        }
        NiTexture *pGoboTexture = apLight->spGoboTexture;
        if (pGoboTexture && (auiTechnique & 0x1000)) {
            float *pGoboProjection = PixelConstant(pPixelGroup, 9, auiTechnique);
            XMMATRIX kinvview = XMMatrixTranspose(kview);
            XMFLOAT4X4A kxfer;
            apLight->GetProjection(0, kxfer);
            // Not a PDB local: the rows stay in xmm2-xmm4 (+0x7a9) and are stored to klightproj after the shuffles.
            XMMATRIX kxfermat = XMLoadFloat4x4A(&kxfer);
            kxfermat.r[3] = XMVector3Transform(kPosAdjust, kxfermat);
            XMMATRIX klightproj = kxfermat;
            AsMatrix(pGoboProjection) = FUN_14064bb00(kinvview, klightproj);
            FUN_140aec4b0(&DAT_1461e0900, 7, pGoboTexture->pRendererTexture);
            CurrentState().SetTextureMode(7, 0, 1);
        }
        FUN_141d1ebb0();
        if (pVertexGroup->pBuffer)
            DAT_146a8cb18->pMethods->Unmap(DAT_146a8cb18, pVertexGroup->pBuffer, 0);
        if (pPixelGroup->pBuffer)
            DAT_146a8cb18->pMethods->Unmap(DAT_146a8cb18, pPixelGroup->pBuffer, 0);
        FUN_141d1ebb0();
        RendererState &kbindings = CurrentState();
        if (pVertexGroup->pBuffer != kbindings.pVertexConstantBuffer) {
            DAT_146a8cb18->pMethods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1, &pVertexGroup->pBuffer);
            kbindings.pVertexConstantBuffer = pVertexGroup->pBuffer;
        }
        if (pPixelGroup->pBuffer != kbindings.pPixelConstantBuffer) {
            DAT_146a8cb18->pMethods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1, &pPixelGroup->pBuffer);
            kbindings.pPixelConstantBuffer = pPixelGroup->pBuffer;
        }
        if (abSetupState) {
            FUN_141d31e50(&DAT_14384fd30, 0, 0x1a, false);
            FUN_141d31e50(&DAT_14384fd30, 2, 0x1e, false);
            FUN_141d31e50(&DAT_14384fd30, 1, 0x1b, false);
            FUN_141d32090(&DAT_14384fd30, 3, 1, 0);
            CurrentState().SetTextureMode(0, 0, 0);
            CurrentState().SetTextureMode(2, 0, 0);
            CurrentState().SetTextureMode(1, 0, 0);
            CurrentState().SetTextureMode(3, 0, 0);
        }
    }
    return bResult;
}
}   // namespace f4m_1428c37a0

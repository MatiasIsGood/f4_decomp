// src/f4staging/f4blk_142880000_9_f2_mnipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <d3d11.h>
#include <math.h>

// @f4 0x142889440
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142889440 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Gamebryo colour and point types.
class NiColor {
public:
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    float r, g, b;
};

class NiColorA {
public:
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

// Fog parameters of the current scene (layout as used here).
class BSFogProperty {
public:
    char pad00[0x30];
    NiColor kNearColor;   // 30
    NiColor kFarColor;    // 3C
    float fStartDistance; // 48
    float fEndDistance;   // 4C
    char pad50[0x7c - 0x50];
    float fPower;         // 7C
    float fMax;           // 80
};

// The scene's directional (sun) light (layout as used here).
class NiDirectionalLight {
public:
    char pad000[0x120];
    NiColor kDiffuse;     // 120
    NiColor kAmbient;     // 12C
    char pad138[0x170 - 0x138];
    NiPoint3 kWorldDir;   // 170
};

class BSShaderManager {
public:
    static BSFogProperty* GetFogProperty(int iFogType);
};

namespace BSGraphics {
    enum ConstantGroupLevel {
        CONSTANT_GROUP_LEVEL_TECHNIQUE = 0
    };

    // A shader's constant buffer and its mapped data.
    class ConstantGroup {
    public:
        ID3D11Buffer* m_Buffer;  // 00
        float* m_Data;           // 08
    };

    class VertexShader {
    public:
        char pad00[0x58];
        unsigned char m_ConstantOffsets[0x20];  // 58
    };

    class PixelShader {
    public:
        char pad00[0x58];
        unsigned char m_ConstantOffsets[0x20];  // 58
    };

    class Texture {
    public:
        ID3D11ShaderResourceView* m_pResourceView;  // 00
        char pad08[0x3c - 0x08];
        unsigned char m_ucAddressMode;              // 3C
    };

    // The renderer's cached pipeline state (layout as used here).
    struct RendererShadowState {
        char pad000[0x14];
        unsigned int m_PSTextureUpdateMask;         // 014
        unsigned int m_PSSamplerUpdateMask;         // 018
        char pad01c[0x360 - 0x1c];
        unsigned int m_PSTextureFilterMode[0x20];   // 360
        ID3D11ShaderResourceView* m_PSTexture[0x10];  // 3E0
        unsigned int m_PSTextureAddressMode[0x20];  // 460
        char pad4e0[0x620 - 0x4e0];
        ID3D11Buffer* m_VSConstantBuffer;           // 620
        char pad628[0x638 - 0x628];
        ID3D11Buffer* m_PSConstantBuffer;           // 638
    };

    struct RenderContext {
        char pad0000[0x1b70];
        RendererShadowState kShadowState;
    };

    void CheckCurrentThread();

    namespace Utility {
        void CopyNiColorAToFloat(float* pDest, const NiColorA& kSrc);
        void CopyNiColorToFloat(float* pDest, const NiColor& kSrc);
    }

    class Renderer {
    public:
        ConstantGroup* GetShaderConstantGroup(VertexShader* pShader, ConstantGroupLevel eLevel);
        ConstantGroup* GetShaderConstantGroup(PixelShader* pShader, ConstantGroupLevel eLevel);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;  // this thread's render context
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;        // this thread's device context
extern BSGraphics::RenderContext* DAT_1461ddc68;                     // the default render context
extern BSGraphics::Renderer DAT_1461e0900;                           // the renderer
extern BSGraphics::VertexShader* DAT_146732e10;                      // the current vertex shader
extern BSGraphics::PixelShader* DAT_146732e28;                       // the current pixel shader
extern float DAT_146722200[4];                                       // scratch for absent vertex constants
extern float DAT_146722240[4];                                       // scratch for absent pixel constants
extern NiColorA DAT_143848cb0;                                       // (0, 0, 0, 1)
extern unsigned char DAT_146721c19;                                  // fog type in use

struct SunLightHolder {
    char pad00[0xb8];
    NiDirectionalLight* pLight;  // B8
};

struct SceneLightState {
    char pad000[0x1f8];
    SunLightHolder* pSun;  // 1F8
};

extern SceneLightState* DAT_146721b70;

struct PassTextureHolder {
    char pad00[0x38];
    BSGraphics::Texture* pTexture;  // 38
};

extern PassTextureHolder* DAT_146732cd0;

namespace BSGraphics {
    __forceinline RendererShadowState& GetShadowState()
    {
        RenderContext* context = DAT_146a8cb20;
        if (context) {
            return context->kShadowState;
        }
        return DAT_1461ddc68->kShadowState;
    }

    __forceinline float* VSConstant(ConstantGroup* pGroup, unsigned int uiIndex)
    {
        unsigned char ucOffset = DAT_146732e10->m_ConstantOffsets[uiIndex];
        if (ucOffset != 0xff) {
            return &pGroup->m_Data[ucOffset];
        }
        return DAT_146722200;
    }

    __forceinline float* PSConstant(ConstantGroup* pGroup, unsigned int uiIndex)
    {
        unsigned char ucOffset = DAT_146732e28->m_ConstantOffsets[uiIndex];
        if (ucOffset != 0xff) {
            return &pGroup->m_Data[ucOffset];
        }
        return DAT_146722240;
    }

    __forceinline void SetPSTexture(unsigned int uiSlot, Texture* pTexture)
    {
        ID3D11ShaderResourceView* pView = pTexture ? pTexture->m_pResourceView : 0;
        RendererShadowState& kState = GetShadowState();
        if (kState.m_PSTexture[uiSlot] != pView) {
            kState.m_PSTextureUpdateMask |= 1 << uiSlot;
            kState.m_PSTexture[uiSlot] = pView;
            if (pTexture) {
                unsigned int uiMode = pTexture->m_ucAddressMode;
                if (kState.m_PSTextureAddressMode[uiSlot] != uiMode) {
                    kState.m_PSTextureAddressMode[uiSlot] = uiMode;
                    kState.m_PSSamplerUpdateMask |= 1 << uiSlot;
                }
            }
        }
    }

    __forceinline void SetPSTextureFilterMode(unsigned int uiSlot, unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.m_PSTextureFilterMode[uiSlot] != uiMode) {
            kState.m_PSSamplerUpdateMask |= 1 << uiSlot;
            kState.m_PSTextureFilterMode[uiSlot] = uiMode;
        }
    }

    __forceinline void UnmapConstantGroup(ConstantGroup* pGroup)
    {
        CheckCurrentThread();
        if (pGroup->m_Buffer) {
            DAT_146a8cb18->Unmap(pGroup->m_Buffer, 0);
        }
    }

    __forceinline void FlushConstantGroupVSPS(ConstantGroup* pVSGroup, ConstantGroup* pPSGroup)
    {
        UnmapConstantGroup(pVSGroup);
        UnmapConstantGroup(pPSGroup);
        CheckCurrentThread();
        RendererShadowState& kState = GetShadowState();
        if (pVSGroup->m_Buffer != kState.m_VSConstantBuffer) {
            DAT_146a8cb18->VSSetConstantBuffers(0, 1, &pVSGroup->m_Buffer);
            kState.m_VSConstantBuffer = pVSGroup->m_Buffer;
        }
        if (pPSGroup->m_Buffer != kState.m_PSConstantBuffer) {
            DAT_146a8cb18->PSSetConstantBuffers(0, 1, &pPSGroup->m_Buffer);
            kState.m_PSConstantBuffer = pPSGroup->m_Buffer;
        }
    }
}

class BSShader {
public:
    virtual ~BSShader();

protected:
    bool BeginTechnique(unsigned int uiVertexShaderID, unsigned int uiArg2, unsigned int uiArg3,
                        unsigned int uiPixelShaderID);

    char pad08[0x118 - 0x08];
};

namespace BSDistantTreeShaderMacros {
    unsigned int FUN_1428dfb80(unsigned int uiTechnique);
    unsigned int FUN_1428dfb90(unsigned int uiTechnique);
}

class BSDistantTreeShader : public BSShader {
public:
    virtual bool SetupTechnique(unsigned int auiCurrentPass);

    unsigned int uiCurrentTechnique;  // 118
    unsigned int uiNumInstances;      // 11C
};

// src: PC_PDB_2019 0x142889440
bool BSDistantTreeShader::SetupTechnique(unsigned int auiCurrentPass)
{
    unsigned int uiVertexShader = BSDistantTreeShaderMacros::FUN_1428dfb80(auiCurrentPass);
    unsigned int uiPixelShader = BSDistantTreeShaderMacros::FUN_1428dfb90(auiCurrentPass);
    bool bResult = BeginTechnique(uiVertexShader, 0, 0, uiPixelShader);
    if (bResult) {
    uiCurrentTechnique = auiCurrentPass;
    BSFogProperty* pFog = BSShaderManager::GetFogProperty(DAT_146721c19);
    BSGraphics::ConstantGroup* pVSGroup =
        DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);
    BSGraphics::ConstantGroup* pPSGroup =
        DAT_1461e0900.GetShaderConstantGroup(DAT_146732e28, BSGraphics::CONSTANT_GROUP_LEVEL_TECHNIQUE);

    float* pFogNearColor = BSGraphics::VSConstant(pVSGroup, 0x13);
    float* pFogFarColor = BSGraphics::VSConstant(pVSGroup, 0x14);
    float* pFogParam = BSGraphics::VSConstant(pVSGroup, 0x12);
    if (pFog) {
        float fEnd = pFog->fEndDistance;
        float fStart = pFog->fStartDistance;
        float fPower = pFog->fPower;
        float fMax = pFog->fMax;
        if (fEnd == 0.0f && fStart == 0.0f) {
            BSGraphics::Utility::CopyNiColorAToFloat(pFogParam, NiColorA(500000.0f, 0.0f, fPower, 0.0f));
            BSGraphics::Utility::CopyNiColorAToFloat(pFogNearColor, DAT_143848cb0);
            BSGraphics::Utility::CopyNiColorAToFloat(pFogFarColor, DAT_143848cb0);
        } else {
            float fInvRange = 1.0f / (fEnd - fStart);
            BSGraphics::Utility::CopyNiColorAToFloat(pFogParam, NiColorA(fInvRange * fStart, fInvRange, fPower, fMax));
            BSGraphics::Utility::CopyNiColorToFloat(pFogNearColor, NiColor(pFog->kNearColor.r, pFog->kNearColor.g, pFog->kNearColor.b));
            { const NiColor& kF = pFog->kFarColor; BSGraphics::Utility::CopyNiColorAToFloat(pFogFarColor, NiColorA(kF.r, kF.g, kF.b, 1.0f)); }
        }
    }

    NiDirectionalLight* pLight = DAT_146721b70->pSun->pLight;
    float* pDiffuse = BSGraphics::PSConstant(pPSGroup, 1);
    float* pAmbient = BSGraphics::PSConstant(pPSGroup, 0);
    float* pLightDir = BSGraphics::VSConstant(pVSGroup, 0x15);
    if (pLight) {
        NiPoint3 kDir = pLight->kWorldDir;
        kDir.Unitize();
        { NiColor kD = pLight->kDiffuse; BSGraphics::Utility::CopyNiColorToFloat(pDiffuse, NiColor(kD.r, kD.g, kD.b)); }
        { NiColor kA = pLight->kAmbient; BSGraphics::Utility::CopyNiColorAToFloat(pAmbient, NiColorA(kA.r, kA.g, kA.b, 1.0f)); }
        BSGraphics::Utility::CopyNiColorAToFloat(pLightDir, NiColorA(-kDir.x, -kDir.y, -kDir.z, 1.0f));
    }

    PassTextureHolder* pHolder = DAT_146732cd0;
    BSGraphics::SetPSTexture(0, pHolder ? pHolder->pTexture : 0);
    BSGraphics::SetPSTextureFilterMode(0, 0);
    BSGraphics::FlushConstantGroupVSPS(pVSGroup, pPSGroup);
    }
    return bResult;
}
}   // namespace f4m_142889440
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

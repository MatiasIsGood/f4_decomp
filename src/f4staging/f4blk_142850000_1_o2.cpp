// src/f4staging/f4blk_142850000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x142851180
namespace f4m_142851180 {
// mov byte ptr [rip -> DAT_14672327d], 1. // src: reasoned name

extern "C" { extern unsigned char DAT_14672327d; }
void FUN_142851180(void* self, void* a2, void* a3, void* a4)
{
    DAT_14672327d = 1;
}
}   // namespace f4m_142851180

// @f4 0x142851190
namespace f4m_142851190 {
extern uint8_t DAT_14672327d;
extern uint8_t DAT_14384fd30;
extern uint8_t DAT_1461e0900;
void FUN_141d318b0(void*,int,int,int);
void FUN_141d0b760(void* target);
void FUN_141d31ac0(void* target);
void FUN_141d0b770(void* target, float xmm1, float xmm2, float xmm3, float stack);
void FUN_141d0b8b0(void* target);

void FUN_142851190()
{
    if (DAT_14672327d == 0)
        return;

    FUN_141d318b0(&DAT_14384fd30, 0, 0x20, 3);
    FUN_141d318b0(&DAT_14384fd30, 5, -1, 3);
    FUN_141d0b760(&DAT_1461e0900);
    FUN_141d31ac0(&DAT_14384fd30);
    FUN_141d0b770(&DAT_1461e0900, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_141d0b8b0(&DAT_1461e0900);
    DAT_14672327d = 0;
}
}   // namespace f4m_142851190

// @f4 0x142851220
namespace f4m_142851220 {
extern uint8_t DAT_14384fd30[];
extern uint32_t FUN_141d33110(void* apMgr, int32_t aiIndex);
extern uint32_t FUN_141d33130(void* apMgr, int32_t aiIndex);

struct Matrix4 {
    __m128 r0, r1, r2, r3;
};

struct RenderSubContext {
    uint8_t pad00[0x760];
    Matrix4 kProj; // 0x760
};

struct RenderContext {
    uint8_t pad00[0x1B70];
    RenderSubContext kSub; // 0x1B70
};

extern __declspec(thread) void* DAT_146a8cb18;
extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

struct RenderTargetEntry {
    uint8_t pad00[0x10];
    void* pRTV;         // 0x10
    void* pSRV;         // 0x18
    uint8_t pad20[0x10];
};

struct RendererData {
    uint8_t pad00[0xA68];
    RenderTargetEntry kRenderTargets[100]; // 0xA68
    uint8_t pad1D28[0x1DE0 - (0xA68 + 100 * 0x30)];
    struct {
        void* pSRV;
        uint8_t pad08[0x90];
    } kDepthTargets[16]; // 0x1DE0
};

extern RendererData DAT_1461e0900;
extern bool DAT_1438c9930;
extern uint8_t DAT_14384f660[];

struct GFSDK_SSAO_Matrix {
    GFSDK_SSAO_Matrix() {
        memset(Data, 0, sizeof(Data));
    }
    float Data[16];
};

struct GFSDK_SSAO_InputViewport {
    GFSDK_SSAO_InputViewport()
        : Enable(0), TopLeftX(0), TopLeftY(0), Width(0), Height(0), MinDepth(0.0f), MaxDepth(1.0f) {}
    uint32_t Enable;
    uint32_t TopLeftX;
    uint32_t TopLeftY;
    uint32_t Width;
    uint32_t Height;
    float MinDepth;
    float MaxDepth;
};

struct GFSDK_SSAO_InputDepthData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11()
        : DepthTextureType(0)
        , ProjectionMatrixLayout(0)
        , MetersToViewSpaceUnits(1.0f)
        , pFullResDepthTextureSRV(0)
    {}
    uint32_t DepthTextureType;            // 0x00
    GFSDK_SSAO_Matrix ProjectionMatrix;   // 0x04
    uint32_t ProjectionMatrixLayout;      // 0x44
    float MetersToViewSpaceUnits;         // 0x48
    GFSDK_SSAO_InputViewport Viewport;    // 0x4C
    void* pFullResDepthTextureSRV;        // 0x68
};

struct GFSDK_SSAO_InputNormalData_D3D11 {
    GFSDK_SSAO_InputNormalData_D3D11()
        : Enable(0)
        , WorldToViewMatrixLayout(0)
        , DecodeScale(1.0f)
        , DecodeBias(0.0f)
        , pFullResNormalTextureSRV(0)
    {}
    uint32_t Enable;                      // 0x00
    GFSDK_SSAO_Matrix WorldToViewMatrix;  // 0x04
    uint32_t WorldToViewMatrixLayout;     // 0x44
    float DecodeScale;                    // 0x48
    float DecodeBias;                     // 0x4C
    void* pFullResNormalTextureSRV;       // 0x50
};

struct GFSDK_SSAO_InputData_D3D11 {
    GFSDK_SSAO_InputDepthData_D3D11 DepthData;   // 0x00
    GFSDK_SSAO_InputNormalData_D3D11 NormalData; // 0x70
};

class GFSDK_SSAO_Context_D3D11 {
public:
    virtual ~GFSDK_SSAO_Context_D3D11();
    virtual int RenderAO(
        void* apDeviceContext,
        const GFSDK_SSAO_InputData_D3D11* apInputData,
        const void* apParameters,
        void* apOutputRTV,
        uint32_t auiRenderMask);
};

extern GFSDK_SSAO_Context_D3D11* DAT_1461ddc58;

class DrawWorld {
public:
    static void NvidiaHBAO();
};

void DrawWorld::NvidiaHBAO() {
    uint32_t uiAORT = FUN_141d33110(DAT_14384fd30, 0x25);
    uint32_t uiDepthRT = FUN_141d33130(DAT_14384fd30, 1);
    uint32_t uiNormalRT = FUN_141d33110(DAT_14384fd30, 0x1B);

    RenderContext* pCtx = DAT_146a8cb20;
    RenderSubContext* pSub;
    if (pCtx) {
        pSub = &pCtx->kSub;
    } else {
        pSub = &DAT_1461ddc68->kSub;
    }
    Matrix4 kProj = pSub->kProj;

    GFSDK_SSAO_InputData_D3D11 kInput;
    kInput.NormalData.WorldToViewMatrixLayout = 0;
    kInput.DepthData.DepthTextureType = 0;
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[0], kProj.r0);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[4], kProj.r1);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[8], kProj.r2);
    _mm_storeu_ps(&kInput.DepthData.ProjectionMatrix.Data[12], kProj.r3);
    kInput.DepthData.ProjectionMatrixLayout = 0;
    kInput.DepthData.MetersToViewSpaceUnits = 69.99124908447266f;
    kInput.DepthData.pFullResDepthTextureSRV = DAT_1461e0900.kDepthTargets[uiDepthRT].pSRV;

    Matrix4 kId;
    kId.r0 = _mm_set_ps(0.0f, 0.0f, 0.0f, 1.0f);
    kId.r1 = _mm_set_ps(0.0f, 0.0f, 1.0f, 0.0f);
    kId.r2 = _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f);
    kId.r3 = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    memcpy(kInput.NormalData.WorldToViewMatrix.Data, &kId, sizeof(Matrix4));
    kInput.NormalData.DecodeScale = 1.0f;
    kInput.NormalData.DecodeBias = 0.0f;
    kInput.NormalData.Enable = !DAT_1438c9930;
    kInput.NormalData.pFullResNormalTextureSRV = DAT_1461e0900.kRenderTargets[uiNormalRT].pSRV;

    DAT_1461ddc58->RenderAO(
        DAT_146a8cb18,
        &kInput,
        DAT_14384f660,
        DAT_1461e0900.kRenderTargets[uiAORT].pRTV,
        3);
}
}   // namespace f4m_142851220

// @f4 0x142851430
namespace f4m_142851430 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_142851430;
struct Object2_142851430;
struct Object3_142851430;

struct Object_142851430
{
    uint8_t pad0[0x18];
    Object2_142851430* m18; // +0x18
};

struct Object2_142851430
{
    uint8_t pad0[0x228];
    Object3_142851430* m228; // +0x228
};

struct Object3_142851430
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8();
};

extern Object_142851430* DAT_1467220e8;
extern unsigned char DAT_14384fd30[];
void FUN_141d318b0(void*, int, int, int);
void FUN_141d31940(void*, int, int, int, unsigned char);
void FUN_141d31ac0(void*);
void FUN_1427da0d0(void*, int, int, int, __int64);

namespace DrawWorld
{
// src: PC_PDB_2019 0x142851430
void ImagespaceAO()
{
    if (DAT_1467220e8->m18->m228->vf8() != 0)
    {
        FUN_141d318b0(DAT_14384fd30, 0, -1, 3);
        FUN_141d318b0(DAT_14384fd30, 3 - 2, -1, 3);
        FUN_141d318b0(DAT_14384fd30, 3 - 1, -1, 3);
        FUN_141d318b0(DAT_14384fd30, 3, -1, 3);
        FUN_141d318b0(DAT_14384fd30, 3 + 1, -1, 3);
        FUN_141d318b0(DAT_14384fd30, 3 + 2, -1, 3);
        FUN_141d31940(DAT_14384fd30, 0, 0 + 3, 0, 0);
        FUN_141d31ac0(DAT_14384fd30);
        FUN_1427da0d0(DAT_1467220e8, 0x25 + 0x20, 0, 0x25, 0);
    }
}
}
}   // namespace f4m_142851430

// @f4 0x142851540
namespace f4m_142851540 {
struct RenderPass;

struct RenderPassVtbl
{
	char unk00[0x40];
	bool (*IsEnabled)(RenderPass* self);
};

struct RenderPass
{
	RenderPassVtbl* vtbl;
};

struct RenderContext
{
	char unk000[0x230];
	RenderPass* pass230;
	RenderPass* pass238;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* context;
};

extern RenderManager* DAT_1467220e8;
extern char DAT_14384fd30;

void FUN_141d318b0(void* state, int slot, int value, int mode);
void FUN_141d31940(void* state, int a, int b, int c, bool d);
void FUN_141d31ac0(void* state);
void FUN_1427da0d0(RenderManager* manager, int a, int b, int c, void* d);

void FUN_142851540()
{
	RenderPass* pass = DAT_1467220e8->context->pass230;
	if (pass->vtbl->IsEnabled(pass))
	{
		FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 2, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 3, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 4, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 5, -1, 3);
		FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
		FUN_141d31ac0(&DAT_14384fd30);
		FUN_1427da0d0(DAT_1467220e8, 0x46, 0, 0x25, 0);
	}
	pass = DAT_1467220e8->context->pass238;
	if (pass->vtbl->IsEnabled(pass))
	{
		FUN_141d318b0(&DAT_14384fd30, 0, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 1, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 2, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 3, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 4, -1, 3);
		FUN_141d318b0(&DAT_14384fd30, 5, -1, 3);
		FUN_141d31940(&DAT_14384fd30, 0, 3, 0, false);
		FUN_141d31ac0(&DAT_14384fd30);
		FUN_1427da0d0(DAT_1467220e8, 0x47, 0, 0x25, 0);
	}
}
}   // namespace f4m_142851540

// @f4 0x142851760
namespace f4m_142851760 {
struct C { uint8_t unknown0[0x48]; uint32_t f48; };
void FUN_1428c31a0(void* a, void* b);
void FUN_14287ede0(C* c);
void FUN_1428c37a0(void* a, void* b, uint32_t v, bool flag);
// Swaps the pair into the target, applies the update, and releases it.
void FUN_142851760(void* a, void* b, C* c)
{
    FUN_1428c31a0(b, a);
    FUN_14287ede0(c);
    FUN_1428c37a0(b, a, c->f48, true);
    FUN_14287ede0(c);
}
}   // namespace f4m_142851760

// @f4 0x1428517c0
namespace f4m_1428517c0 {
struct Object_1428517c0 {
    char pad00[0x48];
    uint32_t id;  // 48
};
void FUN_1428c37a0(void* b, void* a, uint32_t id);
void FUN_14287ede0(Object_1428517c0* object);

// Runs FUN_1428c37a0 with the object's id, then FUN_14287ede0 on the object.
void FUN_1428517c0(void* a, void* b, Object_1428517c0* object)
{
    FUN_1428c37a0(b, a, object->id);
    FUN_14287ede0(object);
}
}   // namespace f4m_1428517c0

// @f4 0x1428517f0
namespace f4m_1428517f0 {
namespace BSDeferredDecal
{
    class BSDFDecal
    {
    public:
        char pad00[0x10];
        uint64_t hTextureHandles[10];       // 0x10
        char pad60[0xc4 - 0x60];
        uint16_t uiStencilRef;              // 0xc4
        uint8_t ucSubTex;                   // 0xc6
        uint8_t maxParralaxOcclusionSteps;  // 0xc7
        bool bMultiplicative;               // 0xc8
        bool bUseGBufferNormals;            // 0xc9
        bool bIsFirstInstance;              // 0xca
        bool bIntersectFrustrum;            // 0xcb
    };
}

namespace DrawWorld
{
    int DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight);
}

// src: PC_PDB_2019 0x1428517f0
int DrawWorld::DecalSortCompare(BSDeferredDecal::BSDFDecal* arLeft, BSDeferredDecal::BSDFDecal* arRight)
{
    if (arRight->hTextureHandles[4] == 0)
    {
        if (arLeft->hTextureHandles[4] != 0)
            return 1;
    }
    else if (arLeft->hTextureHandles[4] == 0)
    {
        return -1;
    }

    for (uint32_t i = 0; i < 10; ++i)
    {
        if (arRight->hTextureHandles[i] != arLeft->hTextureHandles[i])
            return arRight->hTextureHandles[i] > arLeft->hTextureHandles[i] ? 1 : -1;
    }

    if (arRight->uiStencilRef != arLeft->uiStencilRef)
        return arLeft->uiStencilRef - arRight->uiStencilRef;

    if (arRight->bMultiplicative != arLeft->bMultiplicative)
        return arRight->bMultiplicative ? 1 : -1;
    if (arRight->bUseGBufferNormals != arLeft->bUseGBufferNormals)
        return arRight->bUseGBufferNormals ? 1 : -1;
    if (arRight->bIntersectFrustrum != arLeft->bIntersectFrustrum)
        return arRight->bIntersectFrustrum ? 1 : -1;
    return 0;
}
}   // namespace f4m_1428517f0

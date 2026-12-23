// src/f4staging/f4blk_142850000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <DirectXMath.h>

// @f4 0x142850310
namespace f4m_142850310 {
extern bool DAT_1438c938c;
bool FUN_141ccb850();

// True only when the base check passes and the global switch is on.
bool FUN_142850310()
{
    return FUN_141ccb850() && DAT_1438c938c;
}
}   // namespace f4m_142850310

// @f4 0x142850340
namespace f4m_142850340 {
extern bool DAT_1438c938c;
extern void* DAT_146721b70[];
extern char DAT_1467233c0[];
bool FUN_141ccb850();
void FUN_1428ca7d0(void* target, void* data);

// When FUN_141ccb850 holds and the flag at 0x1438c938c is set, runs FUN_1428ca7d0 on the manager's +0x208 member.
void FUN_142850340()
{
    if (FUN_141ccb850() && DAT_1438c938c) {
        FUN_1428ca7d0(*reinterpret_cast<void**>(static_cast<char*>(DAT_146721b70[0]) + 0x208), DAT_1467233c0);
    }
}
}   // namespace f4m_142850340

// @f4 0x142850380
namespace f4m_142850380 {
uint64_t FUN_141ccb850();
uint64_t FUN_1428ca7d0(uint64_t, uint64_t);
class DispatchInterface142850380_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint8_t DAT_1438c938c;
extern uint64_t DAT_146721b70;
extern unsigned char DAT_1467233c0[];
extern uint64_t DAT_146723240;

void FUN_142850380()
{
    const uint64_t callResult1 = FUN_141ccb850();
    if (static_cast<uint8_t>(callResult1) == 0) {
        const uint64_t callResult2 = FUN_141ccb850();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value3 = DAT_1438c938c;
        if (value3 == 0) {
            return;
        }
        const uint64_t value4 = DAT_146721b70;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x208);
        FUN_1428ca7d0(value5, reinterpret_cast<uintptr_t>(DAT_1467233c0));
        return;
    }
    const uint8_t value2 = DAT_1438c938c;
    if (value2 == 0) {
        const uint64_t callResult2 = FUN_141ccb850();
        if (static_cast<uint8_t>(callResult2) == 0) {
            return;
        }
        const uint8_t value4 = DAT_1438c938c;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = DAT_146721b70;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x208);
        FUN_1428ca7d0(value6, reinterpret_cast<uintptr_t>(DAT_1467233c0));
        return;
    }
    const uint64_t value3 = DAT_146721b70;
    const uint64_t value4 = DAT_146723240;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x208);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface142850380_2e*>(value5)->Invoke(value4);
    const uint64_t callResult3 = FUN_141ccb850();
    if (static_cast<uint8_t>(callResult3) == 0) {
        return;
    }
    const uint8_t value9 = DAT_1438c938c;
    if (value9 == 0) {
        return;
    }
    const uint64_t value10 = DAT_146721b70;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + 0x208);
    FUN_1428ca7d0(value11, reinterpret_cast<uintptr_t>(DAT_1467233c0));
    return;
}
}   // namespace f4m_142850380

// @f4 0x1428503f0
namespace f4m_1428503f0 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiFrustum;

// src: PC_PDB_2019 (class name)
struct NiRect {
    NiRect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}

    float left;
    float right;
    float top;
    float bottom;
};

// src: PC_PDB_2019 (class name)
class NiCamera {
public:
    void SetViewFrustum(const NiFrustum& frustum);

    uint8_t unk000[0x70];
    NiPoint3 kWorldRow0;          // m_kWorld.m_Rotate, first row
    uint8_t unk07C[0xa0 - 0x7c];
    NiPoint3 kWorldTranslate;     // m_kWorld.m_Translate
    uint8_t unk0AC[0x160 - 0xac];
    uint8_t kViewFrustum[0x184 - 0x160];
    NiRect kPort;
};

namespace BSGraphics {
    enum SetRenderTargetMode {
    };

    // src: PC_PDB_2019 (class name)
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
        void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
        void SetCurrentViewportDefault();
    };

    // src: PC_PDB_2019 (class name)
    class State {
    public:
        void CacheCameraData(const NiCamera* camera, bool current);
        void UpdateAllPreviousFrameCameraData();
        void SetCameraData(const NiCamera* camera, bool current, float a, float b);
    };

    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        void Flush();
    };
}

class NiAccumulator;

// src: PC_PDB_2019 (class name)
class BSGeometryListCullingProcess {
public:
    void RegisterCollectedGeometry(NiAccumulator* accumulator) const;
};

// src: PC_PDB_2019 (class name)
class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int stage);
};

namespace DrawWorld {
    void Move1stPersonToOrigin();
    void AccumulateSunShadowLight();
    void MainRenderSetup();
}

// The accumulator's layout: only the fields this unit writes.  Reasoned layout.
class BSShaderAccumulator {
public:
    uint8_t unk000[0x10];
    void* pRenderPass;
    uint8_t unk018[0x560 - 0x18];
    int iRenderMode;
};

struct DrawWorldSettings {
    uint8_t unk000[0x227];
    bool bFlag227;
};

extern char DAT_14384fd30[];     // BSGraphics::RenderTargetManager singleton storage
extern char DAT_146541ef0[];     // BSGraphics::State singleton storage
extern char DAT_1461e0900[];     // BSGraphics::Renderer singleton storage
extern bool DAT_146721bc6;
extern bool DAT_1438c9388;
extern unsigned int DAT_14672326c;
extern bool DAT_146541f91;
extern NiCamera* DAT_1467232f8;
extern const float DAT_142c48d60;
extern DrawWorldSettings* DAT_1467231b0;
extern BSShaderAccumulator* DAT_146723350;
extern BSShaderAccumulator* DAT_146723358;
extern void* DAT_146723240;
extern BSGeometryListCullingProcess* DAT_1467232d0;
extern BSGeometryListCullingProcess* DAT_1467232d8;
extern bool DAT_146723278;
extern NiCamera* DAT_146723238;
extern float DAT_146723300;
extern float DAT_146723304;
extern float DAT_146723308;
extern float DAT_146723310;
extern float DAT_146723314;
extern float DAT_146723318;
extern float DAT_146723320;
extern float DAT_146723324;
extern float DAT_146723328;
extern float DAT_146723330;
extern float DAT_146723334;
extern float DAT_146723338;
extern float DAT_1467231bc;
extern float DAT_1438c937c;
extern NiCamera* DAT_146721ae0;

// src: PC_PDB_2019 0x1428503f0
void DrawWorld::MainRenderSetup()
{
    BSGraphics::RenderTargetManager* targets = reinterpret_cast<BSGraphics::RenderTargetManager*>(DAT_14384fd30);
    targets->SetCurrentRenderTarget(0, 0x1a, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(1, 0x1b, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(2, 0x1d, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentRenderTarget(3, 0x1e, static_cast<BSGraphics::SetRenderTargetMode>(0));
    if (DAT_146721bc6) {
        targets->SetCurrentRenderTarget(4, 0x1f, static_cast<BSGraphics::SetRenderTargetMode>(3));
    }
    targets->SetCurrentRenderTarget(5, 0x20, static_cast<BSGraphics::SetRenderTargetMode>(3));
    targets->SetCurrentDepthStencilTarget(1, static_cast<BSGraphics::SetRenderTargetMode>(0), 0, true);
    targets->SetCurrentViewportDefault();
    if (DAT_1438c9388) {
        Move1stPersonToOrigin();
    } else {
        BSThreadStagesManager::SetThreadStage(DAT_14672326c);
    }
    if (DAT_146541f91) {
        DAT_1467232f8->kPort = NiRect(0.0f, DAT_142c48d60, DAT_142c48d60, 0.0f);
    }
    if (DAT_1467231b0->bFlag227) {
        DAT_146723350->iRenderMode = 13;
        DAT_146723358->iRenderMode = 13;
    }
    DAT_146723350->pRenderPass = DAT_146723240;
    DAT_1467232d0->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DAT_146723350));
    DAT_1467232d8->RegisterCollectedGeometry(reinterpret_cast<NiAccumulator*>(DAT_146723350));
    AccumulateSunShadowLight();
    if (DAT_146723278) {
        DAT_1467232f8->SetViewFrustum(*reinterpret_cast<const NiFrustum*>(DAT_146723238->kViewFrustum));
    }
    BSGraphics::State* state = reinterpret_cast<BSGraphics::State*>(DAT_146541ef0);
    state->CacheCameraData(DAT_1467232f8, true);
    state->CacheCameraData(DAT_146723238, true);
    state->CacheCameraData(DAT_146723238, false);
    state->UpdateAllPreviousFrameCameraData();
    NiCamera* camera = DAT_146723238;
    DAT_146723330 = DAT_146723310;
    DAT_146723334 = DAT_146723314;
    DAT_146723338 = DAT_146723318;
    DAT_146723320 = DAT_146723300;
    DAT_146723324 = DAT_146723304;
    DAT_146723328 = DAT_146723308;
    NiPoint3 row = camera->kWorldRow0;
    DAT_146723310 = row.x;
    DAT_146723314 = row.y;
    DAT_146723318 = row.z;
    DAT_146723300 = camera->kWorldTranslate.x;
    DAT_146723304 = camera->kWorldTranslate.y;
    DAT_146723308 = camera->kWorldTranslate.z;
    state->SetCameraData(camera, true, DAT_1467231bc, DAT_1438c937c);
    DAT_146721ae0 = DAT_146723238;
    reinterpret_cast<BSGraphics::Renderer*>(DAT_1461e0900)->Flush();
}
}   // namespace f4m_1428503f0

// @f4 0x142850700
namespace f4m_142850700 {
// Renderer shadow state: the per-thread copy the draw code keeps of what is bound.
struct ShadowState
{
    uint32_t stateFlags;          // 000
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t textureFlags;        // 014
    uint8_t unk018[0xA8];
    uint32_t depthMode;           // 0C0
    uint8_t unk0C4[0x31C];
    void* textures[16];           // 3E0
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;            // 1B70
};

struct RenderSettings
{
    uint8_t unk000[0x227];
    uint8_t enabled;              // 227
};

struct RenderTarget
{
    uint8_t unk000[0x560];
    uint32_t format;              // 560
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

extern RenderSettings* DAT_1467231b0;
extern float DAT_1467231b8;
extern float DAT_1467231bc;
extern RenderTarget* DAT_146723350;
extern RenderTarget* DAT_146723358;
extern void* DAT_1467232f8;
extern void* DAT_146723238;
extern void* DAT_1467232d0;
extern void* DAT_1467232d8;
extern void* DAT_146721ae0;
extern uint8_t DAT_146721bc6;
extern const float DAT_1438c9378;
extern const float DAT_1438c937c;
extern uint8_t DAT_146541ef0;
extern uint8_t DAT_14384fd30;
extern uint8_t DAT_1467236a0;

void FUN_14282e190(RenderTarget* target);
void FUN_14282e300(RenderTarget* target);
void FUN_14282ead0(RenderTarget* target, int index, int value);
void FUN_14282ef70(RenderTarget* target, int index, bool value, int mask);
void FUN_14282f080(RenderTarget* target, bool value);
void FUN_14282f110(RenderTarget* target, int index, int value);
void FUN_141d215c0(void* owner, void* camera, bool apply, float a, float b);
void FUN_141d318b0(void* owner, int slot, int mode, int extra);
void FUN_141d31940(void* owner, int slot, int mode, int extra, bool flag);
void FUN_141d31ac0(void* owner);
void FUN_142977ee0(void* target, RenderTarget* source);
void FUN_141ccd520(void* owner, RenderTarget* target);

static inline ShadowState* GetState()
{
    RenderContext* rc = DAT_146a8cb20;
    return rc ? &rc->state : &DAT_1461ddc68->state;
}

static inline void SetDepthMode(uint32_t mode)
{
    ShadowState* s = GetState();
    if (s->depthMode != mode)
    {
        s->stateFlags |= 8;
        s->depthMode = mode;
    }
}

static inline void SetTexture(uint32_t slot, void* texture)
{
    ShadowState* s = GetState();
    if (s->textures[slot] != texture)
    {
        s->textures[slot] = texture;
        s->textureFlags |= 1 << slot;
    }
}

void FUN_142850700()
{
    if (!DAT_1467231b0->enabled)
        return;

    FUN_14282e190(DAT_146723350);
    SetDepthMode(6);
    FUN_14282ef70(DAT_146723350, 4, false, -1);
    FUN_14282f110(DAT_146723350, 9, 0);
    FUN_14282ead0(DAT_146723350, 0, 0);
    FUN_14282ead0(DAT_146723350, 1, 0);
    FUN_14282ead0(DAT_146723350, 8, 0);
    FUN_14282ef70(DAT_146723350, 7, true, -1);
    FUN_14282ead0(DAT_146723350, 0xE, 0);
    FUN_14282f080(DAT_146723350, true);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);
    FUN_141d215c0(&DAT_146541ef0, DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
    DAT_146721ae0 = DAT_1467232f8;

    FUN_14282e190(DAT_146723358);
    SetDepthMode(6);
    FUN_14282ef70(DAT_146723350, 4, false, -1);
    FUN_14282f110(DAT_146723358, 9, 0);
    FUN_14282e300(DAT_146723358);
    FUN_14282ead0(DAT_146723358, 8, 0);
    FUN_14282f080(DAT_146723358, true);
    FUN_14282ead0(DAT_146723350, 6, 0);
    FUN_14282ead0(DAT_146723350, 5, 0);
    FUN_14282ead0(DAT_146723358, 6, 0);
    FUN_14282ead0(DAT_146723358, 5, 0);
    for (uint32_t i = 0; i < 16; ++i)
        SetTexture(i, 0);

    FUN_141d318b0(&DAT_14384fd30, 0, 0x1A, 0);
    FUN_141d318b0(&DAT_14384fd30, 1, 0x1B, 0);
    FUN_141d318b0(&DAT_14384fd30, 2, 0x1D, 0);
    FUN_141d318b0(&DAT_14384fd30, 3, 0x1E, 0);
    if (DAT_146721bc6)
        FUN_141d318b0(&DAT_14384fd30, 4, 0x1F, 0);
    FUN_141d318b0(&DAT_14384fd30, 5, 0x20, 0);
    FUN_141d31940(&DAT_14384fd30, 1, 3, 0, false);
    FUN_141d31ac0(&DAT_14384fd30);
    FUN_141d215c0(&DAT_146541ef0, DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    DAT_146721ae0 = DAT_146723238;

    DAT_146723350->format = 0x18;
    FUN_142977ee0(DAT_1467232d0, DAT_146723350);
    FUN_142977ee0(DAT_1467232d8, DAT_146723350);
    DAT_146723358->format = 0x18;
    FUN_141ccd520(&DAT_1467236a0, DAT_146723358);
}
}   // namespace f4m_142850700

// @f4 0x142850c40
namespace f4m_142850c40 {
uint64_t FUN_14282e190(uint64_t);
uint64_t FUN_14282f110(uint64_t, uint32_t, uint32_t);
uint64_t FUN_1401e09a0();
uint64_t FUN_1428306c0(uint64_t);
uint64_t FUN_14282e300(uint64_t);

extern uint64_t DAT_146723238;
extern uint64_t DAT_146723350;
extern uint64_t DAT_146721ae0;

uint64_t FUN_142850c40()
{
    const uint64_t value1 = DAT_146723238;
    const uint64_t value2 = DAT_146723350;
    DAT_146721ae0 = value1;
    FUN_14282e190(value2);
    const uint64_t value5 = DAT_146723350;
    FUN_14282f110(value5, 0, 0);
    const uint64_t callResult3 = FUN_1401e09a0();
    FUN_1428306c0(callResult3);
    const uint64_t value9 = DAT_146723350;
    FUN_14282f110(value9, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1), 0);
    const uint64_t value11 = DAT_146723350;
    return FUN_14282e300(value11);
}
}   // namespace f4m_142850c40

// @f4 0x142850cb0
namespace f4m_142850cb0 {
class NiCamera;

class BSBatchRenderer
{
public:
    static void EndPass();
};

class BSShaderAccumulator
{
public:
    void ResetSunOcclusion();
    void RenderOpaqueDecals();
    void RenderBatches(int renderFlags, bool renderAlpha, int groupMask);
    void RenderBlendedDecals();
    void RenderGeometryGroup(unsigned int group, bool renderAlpha);
};

class BSDistantObjectInstanceRenderer
{
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    void Render();
};

namespace BSGraphics
{
class State
{
public:
    void SetCameraData(const NiCamera* camera, bool useWorldOffset, float widthScale, float heightScale);
};

class Renderer
{
public:
    void DoZPrePass(NiCamera* firstPersonCamera, NiCamera* worldCamera, float firstPersonWidthScale,
        float firstPersonHeightScale, float worldWidthScale, float worldHeightScale);
};

enum RasterStateFillMode
{
    kSolid,
    kWireframe
};

enum ColorWriteMode
{
    kColorWritesOff,
    kColorWritesOn
};

struct RendererShadowState
{
    enum DirtyFlag
    {
        kRasterState = 1 << 3,
        kBlendState = 1 << 4
    };

    unsigned int dirtyFlags;
    char unknownStates[0xb4];
    RasterStateFillMode fillMode;
    int cullMode;
    int depthBiasMode;
    char unknownBlendStates[0xc];
    ColorWriteMode colorWriteMode;
    char unknownCameraStates[0x68c];
    DirectX::XMMATRIX cameraMatrix;
    char otherCameraMatrices[0x100];
    DirectX::XMMATRIX inverseCameraMatrixTranspose;
};

struct RendererContext
{
    char contextData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

inline RendererShadowState& GetShadowState()
{
    if (DAT_146a8cb20)
        return DAT_146a8cb20->shadowState;
    return DAT_1461ddc68->shadowState;
}

inline void SetFillMode(RasterStateFillMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.fillMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.fillMode = mode;
    }
}

inline void SetColorWriteMode(ColorWriteMode mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.colorWriteMode != mode) {
        state.dirtyFlags |= RendererShadowState::kBlendState;
        state.colorWriteMode = mode;
    }
}

inline void SetDepthBiasMode(int mode)
{
    RendererShadowState& state = GetShadowState();
    if (state.depthBiasMode != mode) {
        state.dirtyFlags |= RendererShadowState::kRasterState;
        state.depthBiasMode = mode;
    }
}
}

namespace DrawWorld
{
struct RenderOptions
{
    char options[0x226];
    bool wireframe;
};

extern const float DAT_1438c9378;
extern const float DAT_1438c937c;
struct RenderProfileMarker;

extern const RenderOptions* DAT_1467231b0;
extern NiCamera* DAT_1467232f8;
extern NiCamera* DAT_146723238;
extern NiCamera* DAT_146721ae0;
extern float DAT_1467231b8;
extern float DAT_1467231bc;
extern BSGraphics::State DAT_146541ef0;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSShaderAccumulator* DAT_146723350;
extern BSShaderAccumulator* DAT_146723358;
extern const RenderProfileMarker DAT_14384fd30;

void FUN_141d328d0(const RenderProfileMarker* marker, unsigned int channel);
void FUN_141d328c0(const RenderProfileMarker* marker, unsigned int channel);

// src: Shared symbol map.
void DeferredPrePass()
{
    using namespace BSGraphics;

    const int prepassFlags = 4;
    const int allGroups = -1;
    const unsigned int profileChannel = 1;

    if (DAT_1467231b0->wireframe)
        SetFillMode(kWireframe);
    SetColorWriteMode(kColorWritesOn);

    DAT_146541ef0.SetCameraData(DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    BSBatchRenderer::EndPass();

    SetColorWriteMode(kColorWritesOff);
    DAT_1461e0900.DoZPrePass(
        DAT_1467232f8, DAT_146723238, DAT_1467231b8, DAT_1438c9378, DAT_1467231bc, DAT_1438c937c);
    SetColorWriteMode(kColorWritesOn);

    FUN_141d328d0(&DAT_14384fd30, profileChannel);
    DAT_146723350->ResetSunOcclusion();

    DAT_146541ef0.SetCameraData(DAT_1467232f8, true, DAT_1467231b8, DAT_1438c9378);
    {
        DirectX::XMVECTOR determinant;
        GetShadowState().inverseCameraMatrixTranspose =
            DirectX::XMMatrixTranspose(DirectX::XMMatrixInverse(&determinant, GetShadowState().cameraMatrix));
    }
    DAT_146723358->RenderOpaqueDecals();
    DAT_146723358->RenderBatches(prepassFlags, false, allGroups);
    DAT_146723358->RenderBlendedDecals();

    DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    DAT_146723350->RenderBatches(prepassFlags, false, allGroups);
    DAT_146721ae0 = DAT_146723238;
    DAT_146723350->RenderOpaqueDecals();
    DAT_146723350->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    DAT_146723350->RenderGeometryGroup(1, false);
    DAT_146723350->RenderBlendedDecals();
    FUN_141d328c0(&DAT_14384fd30, profileChannel);

    SetFillMode(kSolid);
    SetColorWriteMode(kColorWritesOn);
    SetDepthBiasMode(0);
    DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
}
}
}   // namespace f4m_142850cb0

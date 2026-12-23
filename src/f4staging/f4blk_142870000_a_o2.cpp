// src/f4staging/f4blk_142870000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14287a450
namespace f4m_14287a450 {
// src: PC_PDB_2019 0x14287a450
// NVGodrays::EndAccumulation
// Original source file: BSShader/NVGodrays.cpp
//
// Hands the frame accumulated on this thread to the Godrays library: the library context the shader
// system created at startup, and the D3D11 device context the thread submits with. Submitting is the
// last thing the function does, so it is reached as a tail call.

struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;

enum GFSDK_GodraysLib_Status
{
	GFSDK_GodraysLib_Status_OK = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_EndAccumulation(
	GFSDK_GodraysLib_Ctx* ctx, ID3D11DeviceContext* pDeviceContext);

// The godrays library context, created once at startup.
extern GFSDK_GodraysLib_Ctx* DAT_146732978;

// The per-thread godrays state: the accumulation working area, and the device context this thread
// renders with.
extern __declspec(thread) char DAT_146a8c000[0xb18];
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

class NVGodrays
{
public:
	static void EndAccumulation();
};

void NVGodrays::EndAccumulation()
{
	GFSDK_GodraysLib_EndAccumulation(DAT_146732978, DAT_146a8cb18);
}
}   // namespace f4m_14287a450

// @f4 0x14287a9e0
namespace f4m_14287a9e0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14287a9e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287a9e0

// @f4 0x14287aa70
namespace f4m_14287aa70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14287aa70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287aa70

// @f4 0x14287aa90
namespace f4m_14287aa90 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14287aa90(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287aa90

// @f4 0x14287abf0
namespace f4m_14287abf0 {
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

class BSSkyShader;

extern const void* DAT_1430990c8[];
extern const void* DAT_143099138[];
extern NiColorA DAT_143848cb0;
extern NiColorA DAT_1467329d8;
extern NiColorA DAT_1467329e8;
extern NiColorA DAT_1467329f8;
extern BSSkyShader* DAT_1467329c0;

class BSSkyShader
{
public:
    const void* const* vtable;
    uint64_t unk08;
    const void* const* vtable10;
    uint32_t unk18;

    BSSkyShader* FUN_14287abf0();
    void FUN_142890c10(const char* name);
};

// Builds the sky shader on top of the base shader and resets the shared colours.
BSSkyShader* BSSkyShader::FUN_14287abf0()
{
    FUN_142890c10("Sky");
    unk18 = 7;
    vtable = DAT_1430990c8;
    vtable10 = DAT_143099138;
    DAT_1467329d8 = DAT_143848cb0;
    DAT_1467329e8 = DAT_143848cb0;
    DAT_1467329f8 = DAT_143848cb0;
    DAT_1467329c0 = this;
    return this;
}
}   // namespace f4m_14287abf0

// @f4 0x14287acd0
namespace f4m_14287acd0 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSSkyShader {
    void FUN_14287acd0(uint32_t technique);
};

void FUN_142892020(BSSkyShader* shader);

void BSSkyShader::FUN_14287acd0(uint32_t technique)
{
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    StateOf(DAT_146a8cb20).SetDepthMode(1);
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.ModeC0() != 0) {
            state.Dirty() |= 8;
            state.ModeC0() = 0;
        }
    }
    FUN_142892020(this);
}
}   // namespace f4m_14287acd0

// @f4 0x14287add0
namespace f4m_14287add0 {
struct SlotMask {
    unsigned value;
    void set(unsigned slot) { value |= 1u << slot; }
};
struct SkyRenderState {
    unsigned dirty;
    unsigned otherDirtyFlags[4];
    SlotMask viewsDirty, samplersDirty;
    unsigned char fixedState[0xa8 - 0x1c];
    unsigned depthMode, stencilMode, stencilState, stencilReference, rasterState, cullMode;
    unsigned depthBias, rasterOptions, blendMode, blendOptions, writeMode;
    unsigned char pipelineState[0x360 - 0xd4];
    unsigned addressMode[16], filterMode[16];
    void* views[16];
    unsigned minimumLod[16];
};
struct SkyRenderer {
    unsigned char contextData[0x1b70];
    SkyRenderState state;
};
struct SkyResource {
    void* view;
    unsigned char descriptor[0x34];
    unsigned char minimumLod;
};
struct SkyTexture {
    unsigned char textureInfo[0x38];
    SkyResource* resource;
};
extern SkyTexture* DAT_146541ff0;
extern SkyRenderer* DAT_1461ddc68;
extern __declspec(thread) SkyRenderer* DAT_146a8cb20;

inline SkyRenderState& currentState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

inline void setDepthMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthMode != mode) {
        state.dirty |= 4;
        state.depthMode = mode;
    }
}

inline void setDepthBias(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.depthBias != mode) {
        state.dirty |= 8;
        state.depthBias = mode;
    }
}

inline void setBlendMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.blendMode != mode) {
        state.blendMode = mode;
        state.dirty |= 16;
    }
}

inline void setWriteMode(unsigned mode) {
    SkyRenderState& state = currentState();
    if (state.writeMode != mode) {
        state.writeMode = mode;
        state.dirty |= 16;
    }
}

struct BSSkyShader {
    unsigned char shaderData[0x118];
    unsigned technique;
    bool SetupTechnique(unsigned mode);
};
unsigned FUN_1428def90(unsigned);
unsigned FUN_1428defa0(unsigned);
bool FUN_142891db0(BSSkyShader*, unsigned, unsigned, unsigned, unsigned);

// src: RTTI BSSkyShader, shader setup in virtual slot 2.
bool BSSkyShader::SetupTechnique(unsigned mode) {
    unsigned vertex = FUN_1428def90(mode);
    unsigned pixel = FUN_1428defa0(mode);
    bool success = FUN_142891db0(this, vertex, 0, 0, pixel);
    if (success) {
        technique = mode;
        setDepthMode(1);
        switch (mode) {
        case 0:
            setWriteMode(0);
            break;
        case 8:
            setDepthMode(0);
            setBlendMode(2);
            break;
        case 2:
            setWriteMode(0);
            setDepthMode(3);
            setDepthBias(5);
            break;
        case 3:
            setBlendMode(2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            setBlendMode(1);
            setDepthBias(4);
            break;
        case 1:
            setBlendMode(0);
            break;
        }
        SkyResource* resource = DAT_146541ff0 ? DAT_146541ff0->resource : 0;
        void* view = resource ? resource->view : 0;
        SkyRenderState& textureState = currentState();
        if (textureState.views[2] != view) {
            textureState.viewsDirty.set(2);
            textureState.views[2] = view;
            if (resource && textureState.minimumLod[2] != resource->minimumLod) {
                textureState.minimumLod[2] = resource->minimumLod;
                textureState.samplersDirty.set(2);
            }
        }
        SkyRenderState& sampler = currentState();
        if (sampler.addressMode[2] != 3) {
            sampler.samplersDirty.set(2);
            sampler.addressMode[2] = 3;
        }
        if (sampler.filterMode[2] != 0) {
            sampler.samplersDirty.set(2);
            sampler.filterMode[2] = 0;
        }
    }
    return success;
}
}   // namespace f4m_14287add0

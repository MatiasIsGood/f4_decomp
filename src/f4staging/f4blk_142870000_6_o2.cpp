// src/f4staging/f4blk_142870000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428760f0
namespace f4m_1428760f0 {
void NiFree(void* memory);
void* FUN_141b3d6c0(size_t bytes);      // NiAlloc

// Gamebryo NiTPrimitiveArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray() {}

    void FUN_1428760f0(uint16_t newMaxSize)
    {
        if (newMaxSize == maxSize)
            return;
        if (newMaxSize < size)
        {
            for (uint16_t i = newMaxSize; i < size; i++)
            {
                if (base[i] != T(0))
                {
                    base[i] = T(0);
                    --usedSize;
                }
            }
            size = newMaxSize;
        }
        T* saved = base;
        maxSize = newMaxSize;
        if (maxSize > 0)
        {
            base = (T*)FUN_141b3d6c0(maxSize * sizeof(T));
            for (uint16_t i = 0; i < size; i++)
                base[i] = saved[i];
            for (uint16_t i = size; i < maxSize; i++)
                base[i] = T(0);
        }
        else
        {
            base = 0;
        }
        NiFree(saved);
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

// src: RTTI (class name)
template class NiTPrimitiveArray<uint8_t>;
}   // namespace f4m_1428760f0

// @f4 0x142876370
namespace f4m_142876370 {
uint64_t FUN_142890d10(uint64_t);
class DispatchInterface142876370_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_143098da8[];
extern unsigned char DAT_143098e18[];
extern uint64_t DAT_146732948;

uint64_t FUN_142876370(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143098da8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_143098e18);
    DAT_146732948 = 0;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
    if (value4 == 0) {
        return FUN_142890d10(arg1);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        return FUN_142890d10(arg1);
    }
    reinterpret_cast<DispatchInterface142876370_3e*>(value4)->Invoke();
    return FUN_142890d10(arg1);
}
}   // namespace f4m_142876370

// @f4 0x1428763d0
namespace f4m_1428763d0 {
struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned vertexSamplersDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
    unsigned char pipelineBindings[0x3e0 - 0xd4];
    void* vertexViews[16];

    void clearVertexView(unsigned slot) {
        if (vertexViews[slot]) {
            vertexViewsDirty |= 1u << slot;
            vertexViews[slot] = 0;
        }
    }
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

struct BSDFCompositeShader {
    void RestoreTechnique(unsigned currentPass);
};
extern void FUN_142892020(BSDFCompositeShader*);

// src: RTTI BSDFCompositeShader, BSShader virtual slot 3
void BSDFCompositeShader::RestoreTechnique(unsigned) {
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.vertexViews[7]) {
            state.vertexViewsDirty |= 1u << 7;
            state.dirty |= 1;
            state.vertexViews[7] = 0;
            state.useTexture = false;
        }
    }
    CurrentPassState().clearVertexView(0);
    CurrentPassState().clearVertexView(1);
    CurrentPassState().clearVertexView(2);
    CurrentPassState().clearVertexView(3);
    CurrentPassState().clearVertexView(5);
    CurrentPassState().clearVertexView(7);
    CurrentPassState().clearVertexView(8);
    CurrentPassState().clearVertexView(10);
    CurrentPassState().clearVertexView(13);
    CurrentPassState().clearVertexView(14);
    FUN_142892020(this);
}
}   // namespace f4m_1428763d0

// @f4 0x1428766f0
#pragma push_macro("CURRENT_STAGE")
namespace f4m_1428766f0 {
struct GpuBuffer;
struct TextureStage;
struct TextureView;
struct RendererState;
struct RendererData;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct RenderContext {
    TextureStage* GetStage() { return &RenderField<TextureStage>(this, 0x1b70); }
};

struct TextureBinding {
    TextureView* view;

    uint8_t GetFormat()
    {
        const size_t formatOffset = 0x3c;
        return RenderField<uint8_t>(this, formatOffset);
    }
};

struct TextureStage {
    void SetState(size_t offset, uint32_t value, uint32_t mask)
    {
        uint32_t& current = RenderField<uint32_t>(this, offset);
        if (value != current) {
            current = value;
            RenderField<uint32_t>(this, 0) |= mask;
        }
    }

    void MarkState(size_t offset, uint32_t value, uint32_t mask)
    {
        uint32_t& current = RenderField<uint32_t>(this, offset);
        if (value != current) {
            RenderField<uint32_t>(this, 0) |= mask;
            current = value;
        }
    }

    void SetDepthMode(uint32_t mode) { SetState(0xd0, mode, 0x10); }
    void MarkStencilMode(uint32_t mode) { MarkState(0xc8, mode, 0x10); }
    void SetCullMode(uint32_t mode) { SetState(0xa8, mode, 4); }
    void SetStencilMode(uint32_t mode) { SetState(0xc8, mode, 0x10); }

    void BindTexture(uint32_t slot, TextureBinding* binding, TextureView* view)
    {
        const size_t viewOffset = 0x3e0;
        const size_t formatOffset = 0x460;
        const size_t dirtyViewsOffset = 0x14;
        const size_t dirtySamplersOffset = 0x18;
        TextureView*& currentView = RenderField<TextureView*>(this, viewOffset + slot * sizeof(view));
        const uint32_t slotMask = 1u << slot;
        if (currentView != view) {
            RenderField<uint32_t>(this, dirtyViewsOffset) |= slotMask;
            currentView = view;
            if (binding) {
                const uint32_t format = binding->GetFormat();
                uint32_t& currentFormat = RenderField<uint32_t>(this, formatOffset + slot * sizeof(format));
                if (currentFormat != format) {
                    currentFormat = format;
                    RenderField<uint32_t>(this, dirtySamplersOffset) |= slotMask;
                }
            }
        }
    }

    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        const size_t addressModesOffset = 0x360;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, addressModesOffset + slot * sizeof(mode));
        if (mode != current) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (mode != current) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    void SetSampler(uint32_t slot, uint32_t address, uint32_t filter)
    {
        SetAddressMode(slot, address);
        SetFilterMode(slot, filter);
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

// Picks the thread's render state when the thread has one, else the shared one.
#define CURRENT_STAGE(s) TextureStage* s; if (DAT_146a8cb20) s = DAT_146a8cb20->GetStage(); else s = DAT_1461ddc68->GetStage();

struct ShaderBufferLayout {
    uint8_t GetParameterIndex(uint32_t parameter) const
    {
        const size_t parameterOffset = 0x58;
        return *(reinterpret_cast<const uint8_t*>(this) + parameterOffset + parameter);
    }
};

struct ShaderBufferSlot {
    GpuBuffer* buffer;
    float* constants;
};

struct GraphicsDevice {
    const void* methods;

    void Unmap(GpuBuffer* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t);
        static_cast<const Method*>(methods)[15](this, buffer, 0);
    }

    void BindPixelConstantBuffer(uint32_t slot, GpuBuffer* const* buffer)
    {
        typedef void (*Method)(GraphicsDevice*, uint32_t, uint32_t, GpuBuffer* const*);
        static_cast<const Method*>(methods)[16](this, slot, 1, buffer);
    }
};

struct BSDFCompositeShader {
    bool FUN_1428766f0(uint32_t technique);
};

extern __declspec(thread) GraphicsDevice* DAT_146a8cb18;
extern ShaderBufferLayout* DAT_146732e28;
extern RendererState DAT_14384fd30;
extern RendererData DAT_1461e0900;
extern uint8_t DAT_146721bc6;
extern uint8_t DAT_146721bc7;
extern uint8_t DAT_1438c9930;
extern float DAT_1438c9d88;
extern float DAT_1438c9db8;
extern float DAT_1438c9dd0;
extern float DAT_1438c9de8;
extern float DAT_1438c9e00;
extern float DAT_1438c9e30;
extern float DAT_1438c9da0;
extern float DAT_1438c9e18;
extern float DAT_1438c9e60;
extern float DAT_1438c9e78;
extern float DAT_1438c9e90;

uint32_t FUN_1428deb50(uint32_t technique);
uint32_t FUN_1428deb60(uint32_t technique);
bool FUN_142891db0(BSDFCompositeShader* owner, uint32_t vertexShader, uint32_t a, uint32_t b, uint32_t pixelShader);
void FUN_141d31e50(RendererState* state, uint32_t slot, uint32_t value, uint32_t flags);
void FUN_141d31ff0(RendererState* state, uint32_t slot, uint32_t value);
void FUN_141d20e30(RendererData* renderer, uint32_t slot, uint32_t a, uint32_t b);
ShaderBufferSlot* FUN_142803c80(RendererData* renderer, const ShaderBufferLayout* layout, uint32_t bank);
TextureBinding* FUN_14289cc80();
bool FUN_14284d180();
void FUN_141d1ebb0();

// src: RTTI (BSDFCompositeShader, virtual slot 2): sets up the shaders and render state for a technique
bool BSDFCompositeShader::FUN_1428766f0(uint32_t technique)
{
    uint32_t vertexShader = FUN_1428deb50(technique);
    uint32_t pixelShader = FUN_1428deb60(technique);
    bool ok = FUN_142891db0(this, vertexShader, 0, 0, pixelShader);
    if (ok) {

        RenderField<uint32_t>(this, 0x118) = technique;
        RenderField<uint32_t>(this, 0x11c) = technique & 7;

        if (technique & 0x100000) {
            CURRENT_STAGE(s);
            s->SetDepthMode(2);
        } else {
            CURRENT_STAGE(s);
            s->SetDepthMode(1);
        }
        if (technique & 0x10) {
            CURRENT_STAGE(s);
            s->SetCullMode(1);
        } else {
            CURRENT_STAGE(s);
            s->SetCullMode(6);
        }
        if (!(technique & 8) && !(technique & 0x20)) {
            if (technique & 0x800) {
                {
                    CURRENT_STAGE(s);
                    s->MarkStencilMode(0);
                }
                CURRENT_STAGE(s);
                s->SetDepthMode(2);
            } else {
                CURRENT_STAGE(s);
                s->SetStencilMode(1);
            }
        } else {
            CURRENT_STAGE(s);
            s->SetStencilMode(0);
        }

        FUN_141d31e50(&DAT_14384fd30, 0, 0x1a, 0);
        FUN_141d31e50(&DAT_14384fd30, 1, 0x1b, 0);
        FUN_141d31e50(&DAT_14384fd30, 2, 0x1d, 0);
        FUN_141d31e50(&DAT_14384fd30, 3, 0x1e, 0);
        if (DAT_146721bc6) {
            FUN_141d31e50(&DAT_14384fd30, 4, 0x1f, 0);
            CURRENT_STAGE(s);
            s->SetSampler(4, 0, 0);
        }
        FUN_141d31e50(&DAT_14384fd30, 5, 0x21, 0);
        uint32_t fog = pixelShader & 0x10000;
        if (fog && !(pixelShader & 0x800))
            FUN_141d31e50(&DAT_14384fd30, 0xb, 0x23, 0);
        if (DAT_146721bc7) {
            FUN_141d31e50(&DAT_14384fd30, 6, 0x22, 0);
            {
                CURRENT_STAGE(s);
                s->SetSampler(6, 0, 0);
            }
            if (fog && !(pixelShader & 0x800)) {
                FUN_141d31e50(&DAT_14384fd30, 0xc, 0x24, 0);
                FUN_141d20e30(&DAT_1461e0900, 0xc, 0, 0);
            }
        }

        ShaderBufferSlot* slot = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
        if ((technique & 0x800) || (technique & 0x100)) {
            FUN_141d31e50(&DAT_14384fd30, 0xa, 2, 0);
            {
                CURRENT_STAGE(s);
                s->SetSampler(10, 0, 0);
            }
            if (fog)
                FUN_141d31e50(&DAT_14384fd30, 0xb, 0x23, 0);
        }
        FUN_141d31ff0(&DAT_14384fd30, 7, 1);
        {
            CURRENT_STAGE(s);
            s->SetSampler(7, 0, 0);
        }

        if (RenderField<uint32_t>(this, 0x118) & 0x800) {
            uint8_t index = DAT_146732e28->GetParameterIndex(9);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = DAT_1438c9d88;
                values[1] = DAT_1438c9db8;
                values[2] = DAT_1438c9dd0;
                values[3] = DAT_1438c9de8;
            }
            index = DAT_146732e28->GetParameterIndex(10);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = DAT_1438c9e00;
                values[1] = DAT_1438c9e30;
                values[2] = DAT_1438c9da0;
                values[3] = DAT_1438c9e18;
            }
        }
        if (RenderField<uint32_t>(this, 0x118) & 0x100) {
            uint8_t index = DAT_146732e28->GetParameterIndex(7);
            if (index != UINT8_MAX) {
                float* values = slot->constants + index;
                values[0] = DAT_1438c9e60;
                values[1] = DAT_1438c9e78;
                values[2] = DAT_1438c9e90;
            }
        }

        {
            CURRENT_STAGE(s);
            s->SetSampler(0, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(1, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(2, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(3, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(5, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetSampler(7, 0, 0);
        }
        {
            CURRENT_STAGE(s);
            s->SetFilterMode(9, 3);
        }

        if (technique & 0x20) {
            TextureBinding* texture = FUN_14289cc80();
            TextureView* view = texture ? texture->view : 0;
            {
                CURRENT_STAGE(s);
                s->BindTexture(8, texture, view);
            }
            {
                CURRENT_STAGE(s);
                s->SetAddressMode(8, 0);
            }
            {
                CURRENT_STAGE(s);
                s->SetFilterMode(8, 3);
            }
            if (RenderField<uint32_t>(this, 0x118) & 0x800) {
                FUN_141d31e50(&DAT_14384fd30, 0xe, 7, 0);
                CURRENT_STAGE(s);
                s->SetSampler(14, 0, 2);
            }
        }
        if (technique & 0x200) {
            uint32_t mode = (!DAT_1438c9930 || FUN_14284d180()) ? 0x25 : 0x27;
            FUN_141d31e50(&DAT_14384fd30, 9, mode, 0);
            CURRENT_STAGE(s);
            s->SetSampler(9, 0, 1);
        }

        FUN_141d1ebb0();
        if (slot->buffer)
            DAT_146a8cb18->Unmap(slot->buffer);

        FUN_141d1ebb0();
        const uint32_t constantBufferSlot = 0;
        CURRENT_STAGE(s);
        GpuBuffer*& binding = s->GetPixelConstantBuffer(constantBufferSlot);
        if (slot->buffer != binding) {
            DAT_146a8cb18->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
            binding = slot->buffer;
        }
    }
    return ok;
}
}   // namespace f4m_1428766f0
#pragma pop_macro("CURRENT_STAGE")

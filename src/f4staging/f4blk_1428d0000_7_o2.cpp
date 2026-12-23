// src/f4staging/f4blk_1428d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1428d7370
namespace f4m_1428d7370 {
struct GpuBuffer;
struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

struct TextureStage {
    void SetDepthStencilMode(uint32_t mode, uint32_t stencilRef)
    {
        const size_t modeOffset = 0xac;
        const size_t refOffset = 0xb4;
        uint32_t& currentMode = RenderField<uint32_t>(this, modeOffset);
        uint32_t& currentRef = RenderField<uint32_t>(this, refOffset);
        if (currentMode != mode || currentRef != stencilRef) {
            RenderField<uint32_t>(this, 0) |= 4;
            currentMode = mode;
            currentRef = stencilRef;
        }
    }

    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        const size_t filterModesOffset = 0x3a0;
        const size_t dirtySamplersOffset = 0x18;
        uint32_t& current = RenderField<uint32_t>(this, filterModesOffset + slot * sizeof(mode));
        if (current != mode) {
            RenderField<uint32_t>(this, dirtySamplersOffset) |= 1u << slot;
            current = mode;
        }
    }

    GpuBuffer*& GetPixelConstantBuffer(uint32_t slot)
    {
        const size_t buffersOffset = 0x638;
        return RenderField<GpuBuffer*>(this, buffersOffset + slot * sizeof(GpuBuffer*));
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline TextureStage& GetTextureStage()
{
    const size_t textureStageOffset = 0x1b70;
    RenderContext* current = DAT_146a8cb20;
    if (current)
        return RenderField<TextureStage>(current, textureStageOffset);
    return RenderField<TextureStage>(DAT_1461ddc68, textureStageOffset);
}

struct BSImagespaceShaderHUDGlassCopy {
    void FUN_1428d7370(uint32_t technique);
};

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

    float* GetParameter(uint8_t index, float* fallback)
    {
        return index != UINT8_MAX ? constants + index : fallback;
    }
};

struct ImageResource;

struct ShaderImages {
    ImageResource* dimensionsSource;
    ImageResource* sourceImage;
};

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

struct MappedResource {
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct GraphicsDevice {
    const void* methods;

    void Map(GpuBuffer* buffer, MappedResource& mapped)
    {
        typedef int32_t (*Method)(GraphicsDevice*, GpuBuffer*, uint32_t, uint32_t, uint32_t, MappedResource*);
        const uint32_t writeDiscard = 4;
        static_cast<const Method*>(methods)[14](this, buffer, 0, writeDiscard, 0, &mapped);
    }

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

extern __declspec(thread) GraphicsDevice* DAT_146a8cb18;
extern ShaderBufferLayout* DAT_146732e28;
extern Float4 DAT_146722240;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
struct ShaderPassState;
extern ShaderPassState DAT_14384fd30;
extern float DAT_146721be0;
extern float DAT_146721bcc;
extern uint32_t DAT_146721bd4;
void FUN_141d31940(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c, bool d);
void FUN_141d31e50(ShaderPassState* state, uint32_t a, uint32_t b, uint32_t c);

ShaderBufferSlot* FUN_141d09a70(RenderContext* context, const ShaderBufferLayout* layout, int32_t bank);
void FUN_141d1ebb0();

void BSImagespaceShaderHUDGlassCopy::FUN_1428d7370(uint32_t)
{
    ShaderBufferLayout* layout = DAT_146732e28;
    FUN_141d1ebb0();
    ShaderBufferSlot* slot = FUN_141d09a70(DAT_146a8cb20, layout, 2);
    if (slot->buffer) {
        MappedResource mapped;
        DAT_146a8cb18->Map(slot->buffer, mapped);
        slot->constants = static_cast<float*>(mapped.data);
    }

    float* fallback = &DAT_146722240.x;
    const Float4& tint = RenderField<Float4>(this, 0x240);
    float* color = slot->GetParameter(DAT_146732e28->GetParameterIndex(0), fallback);
    color[0] = DAT_146721be0;
    color[2] = DAT_146721be0;
    color[1] = DAT_146721be0;
    color[3] = DAT_146721bcc;
    color[0] *= tint.x;
    color[1] *= tint.y;
    color[2] *= tint.z;
    color[3] *= tint.w;
    FUN_141d31940(&DAT_14384fd30, 1, 2, 0, false);
    GetTextureStage().SetDepthStencilMode(0x1e, 0);

    FUN_141d1ebb0();
    if (slot->buffer)
        DAT_146a8cb18->Unmap(slot->buffer);

    FUN_141d1ebb0();
    const uint32_t constantBufferSlot = 2;
    GpuBuffer*& binding = GetTextureStage().GetPixelConstantBuffer(constantBufferSlot);
    if (slot->buffer != binding) {
        DAT_146a8cb18->BindPixelConstantBuffer(constantBufferSlot, &slot->buffer);
        binding = slot->buffer;
    }
    GetTextureStage().SetFilterMode(0, 1);
    FUN_141d31e50(&DAT_14384fd30, 0, DAT_146721bd4, 0);
}
}   // namespace f4m_1428d7370

// @f4 0x1428d75e0
namespace f4m_1428d75e0 {
// Render state block of a renderer thread context (+0x1b70).
struct RenderStateBlock {
    uint32_t dirtyFlags;
    uint8_t unk04[0xa8];
    uint32_t depthBiasMode;
    uint32_t unkB0;
    uint32_t depthBiasLevel;

    void SetDepthBias(uint32_t mode, uint32_t level) {
        if (depthBiasMode != mode || depthBiasLevel != level) {
            depthBiasMode = mode;
            depthBiasLevel = level;
            dirtyFlags |= 4;
        }
    }
};

struct RendererThreadContext;

extern __declspec(thread) RendererThreadContext* DAT_146a8cb20;
extern RendererThreadContext* DAT_1461ddc68;

inline RenderStateBlock* GetRenderStateBlock() {
    RendererThreadContext* context = DAT_146a8cb20;
    if (context)
        return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(context) + 0x1b70);
    return reinterpret_cast<RenderStateBlock*>(reinterpret_cast<uint8_t*>(DAT_1461ddc68) + 0x1b70);
}

struct BSGraphicsRenderer {
    void FUN_141d31940(int32_t mode, uint32_t function, uint32_t reference, bool enable);
};

extern BSGraphicsRenderer DAT_14384fd30;

class BSImagespaceShaderHUDGlassCopy {
public:
    void FUN_1428c8920();
    void FUN_1428d75e0();
};

// src: RTTI
void BSImagespaceShaderHUDGlassCopy::FUN_1428d75e0() {
    FUN_1428c8920();
    DAT_14384fd30.FUN_141d31940(0, 3, 0, false);
    GetRenderStateBlock()->SetDepthBias(0, 0);
}
}   // namespace f4m_1428d75e0

// @f4 0x1428d7660
namespace f4m_1428d7660 {
struct BSTriShape;
struct ImageSpaceEffectParam;

struct Shader_1428d7660 { uint64_t unk00; };
struct GeometryProvider_1428d7660
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    void* defaultGeometry;
};
struct RenderState_1428d7660
{
    uint32_t flags;
    uint32_t unk04, unk08, unk0c, unk10;
    uint32_t flags14;
    uint8_t unk18[0xa4];
    uint32_t mode;
    uint8_t unkc0[0x320];
    void* pointer3e0;
};
struct GlobalState_1428d7660 { uint8_t unk00[0x1b70]; };
struct RenderPass_1428d7660 { uint64_t unk00[12]; };
union TlsSlot_1428d7660 { void* address; GlobalState_1428d7660** pointer; };

extern uint32_t _tls_index;
extern "C" __declspec(thread) GlobalState_1428d7660* DAT_146a8cb20;
extern GeometryProvider_1428d7660* DAT_1467220e8;
extern uint8_t DAT_1461e0900;
extern GlobalState_1428d7660* DAT_1461ddc68;

extern "C" void FUN_141d0a870(void*, const char*);
extern "C" void FUN_141d0a880(void*);
extern "C" void FUN_14287d2e0(void*, void*, void*, void*, uint32_t, uint8_t, void**);
extern "C" bool FUN_14287f770(void*, uint32_t, bool);
extern "C" void FUN_14287fbb0();
extern "C" void FUN_14287d350(void*);

static inline RenderState_1428d7660* getRenderState_1428d7660(GlobalState_1428d7660* state)
{
    return state ? (RenderState_1428d7660*)((char*)state + 0x1b70)
                 : (RenderState_1428d7660*)((char*)DAT_1461ddc68 + 0x1b70);
}

// src: PC_PDB_2019 0x1428d7660
void FUN_1428d7660(Shader_1428d7660* self, void* apGeometry, void* formal)
{
    void* geometry = apGeometry;
    if (!geometry)
        geometry = DAT_1467220e8->defaultGeometry;

    FUN_141d0a870(&DAT_1461e0900, "BSImagespaceShaderHUDGlassCopy");

    RenderPass_1428d7660 pass;
    FUN_14287d2e0(&pass, (void*)((char*)self - 0x118), 0, geometry, 0, 0, 0);

    GlobalState_1428d7660* base = DAT_146a8cb20;
    RenderState_1428d7660* state = getRenderState_1428d7660(base);
    if (state->mode != 0) { state->flags |= 8; state->mode = 0; }

    FUN_14287f770(&pass, 0, false);

    base = DAT_146a8cb20;
    state = getRenderState_1428d7660(base);
    if (state->mode != 1) { state->flags |= 8; state->mode = 1; }

    base = DAT_146a8cb20;
    state = getRenderState_1428d7660(base);
    if (state->pointer3e0 != 0) { state->flags14 |= 1; state->pointer3e0 = 0; }

    FUN_14287fbb0();
    FUN_141d0a880(&DAT_1461e0900);
    FUN_14287d350(&pass);
}
}   // namespace f4m_1428d7660

// @f4 0x1428d77c0
namespace f4m_1428d77c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1428d77c0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428d77c0

// @f4 0x1428d7850
namespace f4m_1428d7850 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428d7850(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428d7850

// @f4 0x1428d7870
namespace f4m_1428d7870 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428d7870(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428d7870

// @f4 0x1428d7900
namespace f4m_1428d7900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428d6810(void*, int);

void* FUN_1428d7900(void* apArg1, int apArg2)
{
    FUN_1428d6810(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428d7900

// @f4 0x1428d7960
namespace f4m_1428d7960 {
struct XMHALF4  // src: reasoned
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

extern const __m128 DAT_14309e210;  // XMTwo {2.0f, 2.0f, 2.0f, 2.0f}
extern const __m128 DAT_142cebca0;  // g_XMNegativeOne {-1.0f, -1.0f, -1.0f, -1.0f}
extern const __m128 DAT_14309e220;  // {0.5f, 0.5f, 0.5f, 0.5f}

short FUN_1403aa990(float value);  // DirectX::PackedVector::XMConvertFloatToHalf

void FUN_1428d7960(XMHALF4* dest, const __m128* src)  // src: PDB 1.10.155
{
    __m128 transformed = _mm_mul_ps(
        _mm_add_ps(_mm_mul_ps(*src, DAT_14309e210), DAT_142cebca0),
        DAT_14309e220);

    dest->x = FUN_1403aa990(transformed.m128_f32[0]);
    dest->y = FUN_1403aa990(transformed.m128_f32[1]);
    dest->z = FUN_1403aa990(transformed.m128_f32[2]);
    dest->w = FUN_1403aa990(transformed.m128_f32[3]);
}
}   // namespace f4m_1428d7960

// @f4 0x1428d79f0
namespace f4m_1428d79f0 {
// src: PC_PDB_2019 0x1428d79f0
extern "C" void FUN_1428ce0b0(void* self);       // ImageSpaceEffect ctor
extern "C" void FUN_142805d00(void* arr, uint32_t count); // NiTArray::SetSize
extern uint8_t DAT_14309e2c8[];                  // ??_7ImageSpaceEffectVLSLight@@6B@

struct Obj
{
    uint64_t         vptr;    // 0x00
    volatile uint8_t f08;     // 0x08
    char             pad[0x37]; // 0x09 .. 0x3f
    char             array[0x70]; // 0x40 .. 0xaf
    volatile uint64_t fB0;    // 0xb0
    uint64_t fB8;    // 0xb8
};

Obj* FUN_1428d79f0(Obj* self)
{
    uint64_t* tail = &self->fB8;
    FUN_1428ce0b0(self);
    self->vptr = (uint64_t)DAT_14309e2c8;
    uint64_t z = 0;
    self->fB0 = z;
    *tail = z;
    FUN_142805d00(self->array, 10);
    self->f08 = 1;
    return self;
}
}   // namespace f4m_1428d79f0

// @f4 0x1428d7a40
namespace f4m_1428d7a40 {
uint64_t FUN_1428ce190(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1428d7a40_75 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1428d7a40_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_14309e2c8[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[40];
    uint64_t field30;
    uint8_t unknown38[2];
    uint16_t field3a;
    uint16_t field3c;
    uint8_t unknown3e[114];
    uint64_t fieldb0;
};

uint64_t FUN_1428d7a40(ObservedLayout1* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(DAT_14309e2c8);
    const uint64_t value191 = typed1->field30;
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value191 + 0x38);
    if (!(value231 == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<DispatchInterface1428d7a40_28*>(value231)->Invoke(1);
        const uint16_t value471 = typed1->field3a;
        if (!(static_cast<uint16_t>(7) < value471)) {
            typed1->field3a = static_cast<uint16_t>(8);
        } else {
            const uint64_t value641 = typed1->field30;
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
            if (!(value681 == 0)) {
                typed1->field3c = (typed1->field3c + static_cast<uint16_t>(0xffff));
            }
        }
        const uint64_t value841 = typed1->field30;
        *reinterpret_cast<uint64_t*>(value841 + 0x38) = 0;
    }
    const uint64_t value961 = typed1->fieldb0;
    if (!(value961 == 0)) {
        const uint32_t atomicValue1081 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value961)->value));
        if (!(atomicValue1081 != 0)) {
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value961);
            reinterpret_cast<DispatchInterface1428d7a40_75*>(value961)->Invoke();
        }
    }
    return FUN_1428ce190(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace f4m_1428d7a40

// @f4 0x1428d7ad0
namespace f4m_1428d7ad0 {
struct EngineHeap;
extern EngineHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(EngineHeap*,unsigned*);
extern void* FUN_141b0efd0(EngineHeap*,size_t,unsigned,bool);
struct LightPass;
extern LightPass* FUN_14282c200(void*);
inline LightPass* createLightPass() {
    if (DAT_1438cce00!=2) FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    void* memory=FUN_141b0efd0(&DAT_1438cc980,0x90,0,false);
    return memory ? FUN_14282c200(memory) : 0;
}
struct EffectBase { char effectState[0x118]; };
struct ShaderInterface { void* methods; };
struct LightShader : EffectBase, ShaderInterface {
    char shaderState[0xd0];
    unsigned stages;
    char parameters[0x14];
    unsigned textures;
};
struct ShaderBank {
    char precedingShaders[0x538];
    ShaderInterface *first,*second,*other,*finalShader;
};
struct ImageSpaceContext { char renderState[0x18]; ShaderBank* shaders; };
struct ImageSpaceEffectVLSLight {
    char effectState[0x30];
    LightPass** passes;
    unsigned short capacity, size, used;
    void setAt(unsigned short index,LightPass* pass) {
        if(index>=size) {
            size=index+1;
            if(pass) ++used;
        } else if(pass) {
            if(!passes[index]) ++used;
        } else if(passes[index]) --used;
        passes[index]=pass;
    }
};
extern void FUN_1428ce7e0(ImageSpaceEffectVLSLight*,unsigned);
extern void FUN_1401e0c80(LightPass*,unsigned,unsigned);
extern void FUN_1428ce830(ImageSpaceEffectVLSLight*,unsigned,ShaderInterface*,LightPass*,unsigned);
extern void FUN_1428cedd0(ImageSpaceEffectVLSLight*,unsigned,unsigned,unsigned);
void FUN_1428d7ad0(ImageSpaceEffectVLSLight* effect,ImageSpaceContext* context) {
    FUN_1428ce7e0(effect,9);
    LightPass* pass=createLightPass();
    LightShader* shader=static_cast<LightShader*>(context->shaders->first);
    FUN_1401e0c80(pass,shader->stages-1,shader->textures);
    FUN_1428ce830(effect,7,shader,pass,0);
    effect->setAt(7,pass);
    FUN_1428cedd0(effect,7,0,1);

    pass=createLightPass();
    shader=static_cast<LightShader*>(context->shaders->second);
    FUN_1401e0c80(pass,shader->stages-1,shader->textures);
    FUN_1428ce830(effect,8,shader,pass,0);
    effect->setAt(8,pass);
    FUN_1428cedd0(effect,8,0,1);

    pass=createLightPass();
    shader=static_cast<LightShader*>(context->shaders->finalShader);
    FUN_1401e0c80(pass,shader->stages-1,shader->textures);
    FUN_1428ce830(effect,0,shader,pass,0);
    effect->setAt(0,pass);
    FUN_1428cedd0(effect,0,0,1);
}
}   // namespace f4m_1428d7ad0

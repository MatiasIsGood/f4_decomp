// src/f4staging/f4blk_1428b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1428bfc00
namespace f4m_1428bfc00 {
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
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
        }
    }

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
extern uint32_t DAT_146721ccc;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct ParticleMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
    void*& Texture() { return RenderField<void*>(this, 0x178); }
};

struct ParticlePass {
    ParticleMaterial*& Material() { return RenderField<ParticleMaterial*>(this, 0x10); }
};

struct BSParticleShader {
    uint32_t& Technique() { return RenderField<uint32_t>(this, 0x118); }
    void FUN_1428bfc00(ParticlePass* pass);
};

void BSParticleShader::FUN_1428bfc00(ParticlePass* pass)
{
    ParticleMaterial* material = pass->Material();
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(DAT_146a8cb20).SetBlendMode(3);
    if (material->Texture() != 0) {
        {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.ModeC8() != 0) {
                state.Dirty() |= 0x10;
                state.ModeC8() = 0;
            }
        }
        {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.ModeBc() != 1) {
                state.Dirty() |= 8;
                state.ModeBc() = 1;
            }
        }
    }
    switch (Technique()) {
    case 4:
    case 5:
        if (DAT_146721ccc != 0) {
            RenderStateBlock& state = StateOf(DAT_146a8cb20);
            if (state.StateAc() != 0 || state.StateB4() != 0xff) {
                state.Dirty() |= 4;
                state.StateAc() = 0;
                state.StateB4() = 0xff;
            }
        }
        break;
    }
}
}   // namespace f4m_1428bfc00

// @f4 0x1428bfd40
namespace f4m_1428bfd40 {
const char* FUN_14291ba80(uint32_t kind);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);

// Writes "Particle<name>" for the kind into the buffer.
void FUN_1428bfd40(void* self, uint32_t kind, char* buffer, uint32_t size)
{
    FUN_1400431d0(buffer, size, "Particle%s", FUN_14291ba80(kind));
}
}   // namespace f4m_1428bfd40

// @f4 0x1428bfd90
namespace f4m_1428bfd90 {
struct ID3D11Buffer;

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

    XMMATRIX& operator=(const XMMATRIX& matrix) {
        r[0] = matrix.r[0];
        r[1] = matrix.r[1];
        r[2] = matrix.r[2];
        r[3] = matrix.r[3];
        return *this;
    }
};

XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& left, const XMMATRIX& right);
}

class NiTransform {
public:
    __m128 rotation[3];
    __m128 translationAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetConstant(unsigned char offset) const { return data + offset; }

private:
    ID3D11Buffer* buffer;
    float* data;
};

struct VertexShader {
    unsigned char stateBeforeConstantOffsets[0x68];
    unsigned char worldViewProjOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeViewProjection[0xe0];
    DirectX::XMMATRIX viewProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::VertexShader* DAT_146732e10;
extern BSGraphics::RendererContext* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;
extern DirectX::XMMATRIX DAT_146722200;
extern const __m128 DAT_142c48f60;
}

class BSParticleShader {
protected:
    void GeometrySetupConstantWorldViewProj(unsigned int technique, BSGraphics::ConstantGroup* constants,
                                           const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = DAT_146a8cb20;
    return context ? context->shadowState : DAT_1461ddc68->shadowState;
}

// src: PC_PDB_2019 0x1428bfd90
void BSParticleShader::GeometrySetupConstantWorldViewProj(unsigned int technique,
                                                          BSGraphics::ConstantGroup* constants,
                                                          const NiTransform& world)
{
    const unsigned char offset = DAT_146732e10->worldViewProjOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(constants->GetConstant(offset)) : &DAT_146722200;

    if (technique - 4 > 1) {
        const __m128 translation = world.translationAndScale;
        const __m128& positionAdjust = GetShadowState().positionAdjust;
        const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
        __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
        relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
        relativeTranslation = _mm_move_ss(relativeTranslation, DAT_142c48f60);
        relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));

        DirectX::XMMATRIX worldMatrix;
        worldMatrix.r[1] = _mm_mul_ps(world.rotation[1], scale);
        worldMatrix.r[0] = _mm_mul_ps(world.rotation[0], scale);
        worldMatrix.r[3] = relativeTranslation;
        worldMatrix.r[2] = _mm_mul_ps(world.rotation[2], scale);
        *destination = DirectX::XMMatrixMultiplyTranspose(worldMatrix, GetShadowState().viewProjection);
    } else {
        const DirectX::XMMATRIX& viewProjection = GetShadowState().viewProjection;
        const __m128 low01 = _mm_shuffle_ps(viewProjection.r[0], viewProjection.r[1], 0x44);
        const __m128 high01 = _mm_shuffle_ps(viewProjection.r[0], viewProjection.r[1], 0xee);
        const __m128 low23 = _mm_shuffle_ps(viewProjection.r[2], viewProjection.r[3], 0x44);
        const __m128 high23 = _mm_shuffle_ps(viewProjection.r[2], viewProjection.r[3], 0xee);
        DirectX::XMMATRIX transpose;
        transpose.r[0] = _mm_shuffle_ps(low01, low23, 0x88);
        transpose.r[1] = _mm_shuffle_ps(low01, low23, 0xdd);
        transpose.r[2] = _mm_shuffle_ps(high01, high23, 0x88);
        transpose.r[3] = _mm_shuffle_ps(high01, high23, 0xdd);
        *destination = transpose;
    }
}
}   // namespace f4m_1428bfd90

// @f4 0x1428bff30
namespace f4m_1428bff30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSParticleShader (src: RTTI)
struct BSParticleShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSParticleShader@@6B@
extern const void* const DAT_14309c7f8[];
// src: RTTI vtable ??_7BSParticleShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309c868[];
extern void* DAT_1467331f0;
void FUN_142891bf0(void* object);
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSParticleShader vtable)
BSParticleShader* BSParticleShader_ScalarDeletingDestructor(BSParticleShader* object, uint32_t flags)
{
    object->vtable = DAT_14309c7f8;
    object->vtableBSReloadShaderI = DAT_14309c868;
    DAT_1467331f0 = 0;
    FUN_142891bf0(object);
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428bff30

// src/f4staging/f4blk_142890000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14289e500
namespace f4m_14289e500 {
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

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct LightingMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
};

struct LightingPass {
    LightingMaterial*& Material() { return RenderField<LightingMaterial*>(this, 0x10); }
    uint8_t& Mode() { return RenderField<uint8_t>(this, 0x4c); }
};

struct BSLightingShader {
    void FUN_14289e500(LightingPass* pass);
};

void BSLightingShader::FUN_14289e500(LightingPass* pass)
{
    LightingMaterial* material = pass->Material();
    if (!((material->Flags() & 0x100000000ull) > 0) && pass->Mode() != 3)
        StateOf(DAT_146a8cb20).SetBlendMode(3);
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(DAT_146a8cb20).SetBlendMode(3);
    if ((material->Flags() & 0x1000000000ull) > 0) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.ModeBc() != 1) {
            state.Dirty() |= 8;
            state.ModeBc() = 1;
        }
    }
    if (pass->Mode() == 10) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(DAT_146a8cb20).ClearViewAndSlot(14);
    StateOf(DAT_146a8cb20).ClearViewAndSlot(8);
}
}   // namespace f4m_14289e500

// @f4 0x14289e6d0
namespace f4m_14289e6d0 {
int FUN_14289e6d0(int callerValue, int value)
{
    (void)callerValue;
    return value;
}
}   // namespace f4m_14289e6d0

// @f4 0x14289e6e0
namespace f4m_14289e6e0 {
// inc dword ptr [rcx + 0x150]. // src: reasoned name

void FUN_14289e6e0(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x150));
}
}   // namespace f4m_14289e6e0

// @f4 0x14289e6f0
namespace f4m_14289e6f0 {
extern int BSsprintf(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);

class BSLightingShader
{
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x14289e6f0
void BSLightingShader::GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize)
{
    BSsprintf(apBuffer, auiBufferSize, "BSLighting");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 0x4)
        strcat_s(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Pipboy");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Menu");
    switch ((auiTechniqueID >> 8) & 0x3F)
    {
    case 0:
        break;
    case 1:
        strcat_s(apBuffer, auiBufferSize, "Envmap");
        break;
    case 2:
        strcat_s(apBuffer, auiBufferSize, "Glowmap");
        break;
    case 3:
        strcat_s(apBuffer, auiBufferSize, "Parallax");
        break;
    case 4:
        strcat_s(apBuffer, auiBufferSize, "Face");
        break;
    case 5:
        strcat_s(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        strcat_s(apBuffer, auiBufferSize, "Hair");
        break;
    case 7:
        strcat_s(apBuffer, auiBufferSize, "ParallaxOcc");
        break;
    case 8:
        strcat_s(apBuffer, auiBufferSize, "MTLand");
        break;
    case 19:
        strcat_s(apBuffer, auiBufferSize, "MTLandLODBlend");
        break;
    case 9:
        strcat_s(apBuffer, auiBufferSize, "LODLand");
        break;
    case 18:
        strcat_s(apBuffer, auiBufferSize, "LODLandNoise");
        break;
    case 11:
        strcat_s(apBuffer, auiBufferSize, "MultiLayerParallax");
        break;
    case 12:
        strcat_s(apBuffer, auiBufferSize, "Tree");
        break;
    case 13:
        strcat_s(apBuffer, auiBufferSize, "LODObj");
        break;
    case 15:
        strcat_s(apBuffer, auiBufferSize, "LODObjHD");
        break;
    case 14:
        strcat_s(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow");
        break;
    case 16:
        strcat_s(apBuffer, auiBufferSize, "Eye");
        break;
    default:
        strcat_s(apBuffer, auiBufferSize, "?");
        break;
    }
}
}   // namespace f4m_14289e6f0

// @f4 0x14289e900
namespace f4m_14289e900 {
struct ID3D11Buffer;

namespace DirectX
{
    typedef __m128 XMVECTOR;

    struct XMMATRIX
    {
        XMVECTOR r[4];

        XMMATRIX() {}
        XMMATRIX(XMVECTOR R0, XMVECTOR R1, XMVECTOR R2, XMVECTOR R3)
        {
            r[0] = R0;
            r[1] = R1;
            r[2] = R2;
            r[3] = R3;
        }
        XMMATRIX& operator=(const XMMATRIX& M)
        {
            r[0] = M.r[0];
            r[1] = M.r[1];
            r[2] = M.r[2];
            r[3] = M.r[3];
            return *this;
        }
    };

    XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2);
}

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

// Renderer shadow state; only the fields used here are named.
struct RendererShadowState
{
    uint8_t unk000[0x6b0];
    DirectX::XMVECTOR PosAdjust;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX CameraViewProj;
};

struct RendererContext
{
    uint8_t unk0000[0x1b70];
    RendererShadowState state;
};

extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

inline RendererShadowState* GetShadowState()
{
    RendererContext* context = DAT_146a8cb20;
    return context ? &context->state : &DAT_1461ddc68->state;
}

struct ShaderProgram
{
    uint8_t unk00[0x68];
    uint8_t WorldViewProjOffset;
};

extern ShaderProgram* DAT_146732e10;
extern float DAT_146722200[16];
extern const DirectX::XMVECTOR DAT_142c48f60;

inline DirectX::XMVECTOR VectorSetWOne(DirectX::XMVECTOR v)
{
    DirectX::XMVECTOR result = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, DAT_142c48f60);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

class BSLightingShader
{
public:
    static void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14289e900
void BSLightingShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld)
{
    DirectX::XMVECTOR translate = _mm_load_ps(&aWorld.m_Translate.x);
    DirectX::XMVECTOR position = _mm_sub_ps(translate, GetShadowState()->PosAdjust);
    DirectX::XMVECTOR scale = _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3));

    DirectX::XMMATRIX world(_mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[0]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[1]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[2]), scale),
                            VectorSetWOne(position));

    ShaderProgram* __restrict p = DAT_146732e10;
    uint8_t offset = p->WorldViewProjOffset;
    float* dest = offset != 0xff ? apPerGeometryVS->pData + offset : DAT_146722200;
    *(DirectX::XMMATRIX*)dest = DirectX::XMMatrixMultiplyTranspose(world, GetShadowState()->CameraViewProj);
}
}   // namespace f4m_14289e900

// @f4 0x14289ea10
namespace f4m_14289ea10 {
struct ID3D11Buffer;

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiMatrix3 {
public:
    __m128 row[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    __m128 m_TranslateScale;
};

struct CameraData {
    char pad0[0x6b0];
    __m128 cameraPos;
};

struct RendererState {
    char pad0[0x1b70];
    CameraData data;
};

struct ShaderSlot {
    char pad[0x69];
    unsigned char index;
};

class BSLightingShader {
public:
    static void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

extern ShaderSlot* DAT_146732e10;
extern float DAT_146722200[];
extern RendererState* DAT_1461ddc68;
extern __declspec(thread) RendererState* DAT_146a8cb20;
namespace DirectX {
__declspec(align(16)) struct XMVECTORF32 { union { float f[4]; __m128 v; }; };
extern const XMVECTORF32 g_XMOne;
}

inline CameraData* GetCameraData()
{
    if (DAT_146a8cb20)
        return &DAT_146a8cb20->data;
    return &DAT_1461ddc68->data;
}

// src: PC_PDB_2019 0x14289ea10
void BSLightingShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    float* dest;
    if (DAT_146732e10->index != 0xff)
        dest = apPerGeometryVS->pData + DAT_146732e10->index;
    else
        dest = DAT_146722200;
    __m128 world = aWorld.m_TranslateScale;
    CameraData* state = GetCameraData();
    __m128 s = _mm_shuffle_ps(world, world, 0xff);
    __m128 t = _mm_sub_ps(world, state->cameraPos);
    __m128 r0 = _mm_mul_ps(aWorld.m_Rotate.row[0], s);
    __m128 r2 = _mm_mul_ps(aWorld.m_Rotate.row[2], s);
    t = _mm_shuffle_ps(t, t, 0x27);
    t = _mm_move_ss(t, DirectX::g_XMOne.v);
    t = _mm_shuffle_ps(t, t, 0x27);
    __m128 r1 = _mm_mul_ps(aWorld.m_Rotate.row[1], s);
    __m128 rows[4];
    rows[0] = r0;
    rows[1] = r1;
    rows[2] = r2;
    rows[3] = t;
    _MM_TRANSPOSE4_PS(rows[0], rows[1], rows[2], rows[3]);
    _mm_store_ps(dest, rows[0]);
    _mm_store_ps(dest + 4, rows[1]);
    _mm_store_ps(dest + 8, rows[2]);
    _mm_store_ps(dest + 12, rows[3]);
}
}   // namespace f4m_14289ea10

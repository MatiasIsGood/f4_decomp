// src/f4staging/f4blk_142890000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x14289f360
namespace f4m_14289f360 {
namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: __declspec(align(16)) NiPoint4 m_pEntry[3]; };

struct AmbientMatrix
{
    __declspec(align(16)) float m[4][4];
};

struct PixelShaderLayout
{
    unsigned char pad5c[0x5c];
    unsigned char ambientOffset;
};

extern "C"
{
    extern PixelShaderLayout* DAT_146732e28;
    extern AmbientMatrix DAT_146721c30;
    extern float DAT_142c48d60;
}

class BSLightingShader
{
public:
    enum Space
    {
        SPACE_WORLD = 0,
        SPACE_MODEL = 1
    };

private:
    static void GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace);
};

// src: PC_PDB_2019 0x14289f360
void BSLightingShader::GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace)
{
    unsigned char slotByte = DAT_146732e28->ambientOffset;
    if (slotByte == 0xff)
        return;
    size_t slot = slotByte;

    float* output = apPerGeometryPS->pData;
    AmbientMatrix const* source = &DAT_146721c30;
    AmbientMatrix modelToColor;

    modelToColor.m[3][3] = DAT_142c48d60;

    if (aeSpace == SPACE_MODEL)
    {
        __m128 v0 = _mm_load_ps(&aModelToWorld.m_pEntry[0].x);
        __m128 v1 = _mm_load_ps(&aModelToWorld.m_pEntry[1].x);

        __m128 col0 = _mm_load_ps(source->m[0]);
        __m128 col1 = _mm_load_ps(source->m[1]);
        __m128 col2 = _mm_load_ps(source->m[2]);

        // r0: a0 = shuffle(v0,0)*col0
        __m128 a0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x00), col0);
        // r0: b0 = shuffle(v0,0x55)*col1
        __m128 b0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x55), col1);
        // r0: c0 = shuffle(v0,0xaa)*col2
        __m128 c0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0xaa), col2);
        // r0 result
        __m128 r0 = _mm_add_ps(_mm_add_ps(b0, a0), c0);

        // r1: a1 = shuffle(v1,0)*col0
        __m128 a1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x00), col0);
        // r1: b1 = shuffle(v1,0x55)*col1
        __m128 b1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x55), col1);
        // r1: c1 = shuffle(v1,0xaa)*col2
        __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0xaa), col2);
        __m128 r1 = _mm_add_ps(_mm_add_ps(b1, a1), c1);

        // r2
        __m128 v2 = _mm_load_ps(&aModelToWorld.m_pEntry[2].x);
        __m128 a2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x00), col0);
        __m128 b2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x55), col1);
        __m128 c2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0xaa), col2);
        __m128 r2 = _mm_add_ps(_mm_add_ps(b2, a2), c2);

        _mm_store_ss(&modelToColor.m[0][0], r0);
        _mm_store_ss(&modelToColor.m[0][1], _mm_shuffle_ps(r0, r0, 0x55));
        _mm_store_ss(&modelToColor.m[0][2], _mm_shuffle_ps(r0, r0, 0xaa));
        _mm_store_ss(&modelToColor.m[0][3], _mm_shuffle_ps(r0, r0, 0xff));

        _mm_store_ss(&modelToColor.m[1][0], r1);
        _mm_store_ss(&modelToColor.m[1][1], _mm_shuffle_ps(r1, r1, 0x55));
        _mm_store_ss(&modelToColor.m[1][2], _mm_shuffle_ps(r1, r1, 0xaa));
        _mm_store_ss(&modelToColor.m[1][3], _mm_shuffle_ps(r1, r1, 0xff));

        _mm_store_ss(&modelToColor.m[2][0], r2);
        _mm_store_ss(&modelToColor.m[2][1], _mm_shuffle_ps(r2, r2, 0x55));
        float t0 = source->m[3][0];
        _mm_store_ss(&modelToColor.m[2][2], _mm_shuffle_ps(r2, r2, 0xaa));
        float t1 = source->m[3][1];
        modelToColor.m[3][0] = t0;
        float t2 = source->m[3][2];
        modelToColor.m[3][1] = t1;
        float r2w = _mm_cvtss_f32(_mm_shuffle_ps(r2, r2, 0xff));
        modelToColor.m[2][3] = r2w;
        modelToColor.m[3][2] = t2;
        source = &modelToColor;
    }

    float* dest = output + slot;
    dest[0] = source->m[0][0];
    dest[1] = source->m[1][0];
    dest[2] = source->m[2][0];
    dest[3] = source->m[3][0];
    dest[4] = source->m[0][1];
    dest[5] = source->m[1][1];
    dest[6] = source->m[2][1];
    dest[7] = source->m[3][1];
    dest[8] = source->m[0][2];
    dest[9] = source->m[1][2];
    dest[10] = source->m[2][2];
    dest[11] = source->m[3][2];
}
}   // namespace f4m_14289f360

// @f4 0x14289f550
namespace f4m_14289f550 {
extern "C" float powf(float, float);

struct LightVector {
    float x, y, z;
    LightVector operator-(const LightVector &v) const {
        LightVector result = {x - v.x, y - v.y, z - v.z};
        return result;
    }
};
struct LightConstant {
    LightVector xyz;
    float w;
};
struct LightMatrix {
    __m128 rows[4];
    __m128 project(const LightVector &p) const {
        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y)), _mm_load_ss(&p.z));
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 h = _mm_add_ps(_mm_add_ps(_mm_add_ps(z, rows[3]), y), x);
        return _mm_div_ps(h, _mm_shuffle_ps(h, h, 0xff));
    }
    static void store(LightVector &out, __m128 h) {
        _mm_store_ss(&out.x, h);
        _mm_store_ss(&out.y, _mm_shuffle_ps(h, h, 0x55));
        _mm_store_ss(&out.z, _mm_shuffle_ps(h, h, 0xaa));
    }
};
struct PointLightShape {
    char sceneData[0xa0];
    LightVector position;
    char lightState[0x12c - 0xac];
    LightVector color;
    float radius, properties[2], intensity;
};
struct ShaderPointLight {
    char sceneState[0x10];
    float fade;
    char lightState[0xb8 - 0x14];
    PointLightShape *shape;
};
struct LightPass {
    char passData[0x30];
    ShaderPointLight **lights;
};
struct LightSlotLayout {
    char shaderData[0x58];
    unsigned char position, color;
};
extern LightSlotLayout *DAT_146732e28;
extern LightConstant DAT_146722240[];
struct LightConstantGroup {
    void *buffer;
    float *data;
    LightConstant *slot(unsigned char offset) const {
        return offset != 255 ? reinterpret_cast<LightConstant *>(data + offset) : DAT_146722240;
    }
};
struct LightShaderManager;
extern LightShaderManager DAT_1461e0900;
extern const LightVector &FUN_141c95a70(LightShaderManager *);
extern LightVector DAT_146721d00;

void FUN_14289f550(LightConstantGroup *group, const LightPass *pass, const LightMatrix &matrix,
                   int count, int, float scale, int space) {
    LightConstant *colors = group->slot(DAT_146732e28->color);
    LightConstant *positions = group->slot(DAT_146732e28->position);
    const int limit = count < 6 ? count : 6;
    colors[0].w = float(count);
    for (int i = 0; i < limit; ++i) {
        const ShaderPointLight *light = pass->lights[i + 1];
        const PointLightShape *shape = light->shape;
        LightVector linear = {powf(shape->color.x, 2.2f), powf(shape->color.y, 2.2f),
                              powf(shape->color.z, 2.2f)};
        const float intensity = shape->intensity * light->fade;
        linear.x *= intensity;
        linear.y *= intensity;
        linear.z *= intensity;
        colors[i].xyz.x = linear.x;
        colors[i].xyz.y = linear.y;
        colors[i].xyz.z = linear.z;
        LightVector p = shape->position - DAT_146721d00;
        if (space == 1) {
            __m128 projected = matrix.project(p);
            LightMatrix::store(positions[i].xyz, projected);
            positions[i].w = shape->radius / scale;
        } else {
            const LightVector &eye = FUN_141c95a70(&DAT_1461e0900);
            p.x -= eye.x;
            p.y -= eye.y;
            p.z -= eye.z;
            positions[i].xyz.x = p.x;
            positions[i].xyz.y = p.y;
            positions[i].xyz.z = p.z;
            positions[i].w = shape->radius;
        }
    }
}
}   // namespace f4m_14289f550

// @f4 0x14289fa10
namespace f4m_14289fa10 {
namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiColor
{
public:
    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    NiColor operator*(float fScalar) const
    {
        NiColor kResult(*this);
        kResult.r *= fScalar;
        kResult.g *= fScalar;
        kResult.b *= fScalar;
        return kResult;
    }

    float r;
    float g;
    float b;
};

static inline NiColor SRGBToLinear(const NiColor& akColor)
{
    NiColor kResult;
    kResult.r = powf(akColor.r, 2.2f);
    kResult.g = powf(akColor.g, 2.2f);
    kResult.b = powf(akColor.b, 2.2f);
    return kResult;
}

class BSLightingShaderMaterialBase
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NiColor kSpecularColor;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float fSmoothness;
    float fSpecularColorScale;
};

struct ConstantIndices
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint8_t unk70;
    unsigned char ucSpecularColor;
};

extern ConstantIndices* DAT_146732e28;

class BSLightingShader
{
protected:
    static void MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat);
};

// src: PC_PDB_2019 0x14289fa10
void BSLightingShader::MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat)
{
    unsigned char ucIndex = DAT_146732e28->ucSpecularColor;
    if (ucIndex != 0xff)
    {
        float* pData = apPerMaterialGroupPS->pData + ucIndex;
        NiColor kColor;
        kColor = SRGBToLinear(apShaderMat->kSpecularColor);
        *reinterpret_cast<NiColor*>(pData) = kColor * apShaderMat->fSpecularColorScale;
        pData[3] = apShaderMat->fSmoothness;
    }
}
}   // namespace f4m_14289fa10

// @f4 0x14289fb40
namespace f4m_14289fb40 {
struct ID3D11Buffer;
struct ID3D11PixelShader;

namespace BSGraphics
{
    // src: PC_PDB_2019, constant group layout
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    // src: modding community, shader metadata and constant offset table
    class PixelShader
    {
    public:
        unsigned int id;
        ID3D11PixelShader* shader;
        ConstantGroup constantGroups[3];
        uint8_t constantOffsets[64];
    };
}

// src: modding community, scene object and shader property layouts
class NiTimeController;
class NiExtraData;
class BSRenderPass;
class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* head;
    };

    float alpha;
    int lastRenderPassState;
    uint64_t flags;
    RenderPassArray renderPasses;
    RenderPassArray debugRenderPasses;
    BSFadeNode* fadeNode;
    BSEffectShaderData* effectData;
    BSShaderMaterial* material;
    unsigned int lastAccumTime;
    float lodFade;
};

// src: modding community, Gamebryo color components
class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019, lighting shader property layout
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    NiColorA kProjectedUVParams;
    NiColorA kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short usStencilRef;
};

extern BSGraphics::PixelShader* DAT_146732e28; // src: reasoned, current pixel shader
extern NiColor DAT_146722240; // src: PC_PDB_2019, tmp
extern const float DAT_142c5fdb4; // src: reasoned, emissive color exponent

class BSLightingShader
{
protected:
    static void GeometrySetupConstantEmit(
        BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty);
};

// src: PC_PDB_2019 0x14289fb40
void BSLightingShader::GeometrySetupConstantEmit(
    BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty)
{
    const unsigned int emitColorConstant = 7; // src: reasoned, emissive color constant index
    const uint8_t offset = DAT_146732e28->constantOffsets[emitColorConstant];
    NiColor* destination = offset != UINT8_MAX
        ? reinterpret_cast<NiColor*>(apPerGeometryPS->pData + offset)
        : &DAT_146722240;

    const NiColor& source = *apProperty->pEmitColor;
    // Q14: Preserve the channel as the first operand of the scalar products.
    NiColor color;
    color.g = source.g;
    const float scale = apProperty->fEmitColorScale;
    color.r = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&source.r), _mm_set_ss(scale)));
    color.g = color.g * scale;
    color.r = powf(color.r, DAT_142c5fdb4);
    color.g = powf(color.g, DAT_142c5fdb4);
    color.b = powf(source.b * scale, DAT_142c5fdb4);
    *destination = color;
}
}   // namespace f4m_14289fb40

// @f4 0x14289fd50
namespace f4m_14289fd50 {
struct ID3D11Buffer;
struct ID3D11VertexShader;

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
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

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    struct RendererShadowState
    {
        unsigned char pad00[0x6b0];
        float fPosAdjustX;
        float fPosAdjustY;
    };

    struct RenderContext
    {
        unsigned char pad00[0x1b70];
        RendererShadowState kShadowState;
    };

    namespace Utility
    {
        void CopyNiColorAToFloat(float* apDst, const NiColorA& arSrc);
    }
}

extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;
extern BSGraphics::RenderContext* DAT_1461ddc68;
extern "C" BSGraphics::VertexShader* DAT_146732e10;
extern "C" float DAT_146722200[4];
extern "C" float DAT_146721bb4;
extern "C" float DAT_146721bb8;
extern "C" float DAT_146721bbc;
extern "C" float DAT_146721bc0;
extern "C" float DAT_142c494e8;

static inline BSGraphics::RendererShadowState* GetShadowState()
{
    BSGraphics::RenderContext* ctx = DAT_146a8cb20;
    if (ctx) {
        return &ctx->kShadowState;
    }
    return &DAT_1461ddc68->kShadowState;
}

class BSLightingShader
{
protected:
    static void TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS);
};

// src: PC_PDB_2019 0x14289fd50
void BSLightingShader::TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS)
{
    NiColorA range;
    BSGraphics::RendererShadowState* pState = GetShadowState();
    range.r = DAT_146721bb4 - pState->fPosAdjustX;
    range.g = DAT_146721bb8 - pState->fPosAdjustY;
    range.b = DAT_146721bbc - DAT_142c494e8;
    range.a = DAT_146721bc0 - DAT_142c494e8;

    const unsigned char offset = DAT_146732e10->ConstantTable[8];
    BSGraphics::Utility::CopyNiColorAToFloat(
        offset != 0xff ? apPerTechniqueVS->pData + offset : DAT_146722200,
        range);
}
}   // namespace f4m_14289fd50

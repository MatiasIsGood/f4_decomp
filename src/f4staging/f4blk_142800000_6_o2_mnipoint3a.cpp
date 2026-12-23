// src/f4staging/f4blk_142800000_6_o2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x142806880
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_142806880 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const float DAT_142c5fdb4;
extern const float DAT_1438c5210;

typedef NiPoint4::NiPoint4Struct ShaderVector;

struct ShaderMatrix {
    __m128 rows[4];

    ShaderMatrix transpose() const {
        __m128 a = _mm_shuffle_ps(rows[0], rows[1], 0x44);
        __m128 b = _mm_shuffle_ps(rows[0], rows[1], 0xee);
        __m128 c = _mm_shuffle_ps(rows[2], rows[3], 0x44);
        __m128 d = _mm_shuffle_ps(rows[2], rows[3], 0xee);
        ShaderMatrix transposed = {{_mm_shuffle_ps(a, c, 0x88), _mm_shuffle_ps(a, c, 0xdd),
                                    _mm_shuffle_ps(b, d, 0x88), _mm_shuffle_ps(b, d, 0xdd)}};
        return transposed;
    }
    __m128 apply(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
        return _mm_add_ps(_mm_add_ps(w, y), _mm_add_ps(z, x));
    }
    __m128 point(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        return _mm_add_ps(_mm_add_ps(y, x), _mm_add_ps(z, rows[3]));
    }
};

struct __declspec(align(16)) StoredMatrix {
    ShaderVector rows[4];
    void storeProduct(const ShaderMatrix &left, ShaderMatrix right) {
        __m128 r0 = right.apply(left.rows[0]);
        __m128 r1 = right.apply(left.rows[1]);
        __m128 r2 = right.apply(left.rows[2]);
        __m128 r3 = right.apply(left.rows[3]);
        __m128 a = _mm_shuffle_ps(r0, r1, 0x44);
        __m128 b = _mm_shuffle_ps(r0, r1, 0xee);
        __m128 c = _mm_shuffle_ps(r2, r3, 0x44);
        __m128 d = _mm_shuffle_ps(r2, r3, 0xee);
        _mm_store_ps(&rows[0].x, _mm_shuffle_ps(a, c, 0x88));
        _mm_store_ps(&rows[1].x, _mm_shuffle_ps(a, c, 0xdd));
        _mm_store_ps(&rows[2].x, _mm_shuffle_ps(b, d, 0x88));
        _mm_store_ps(&rows[3].x, _mm_shuffle_ps(b, d, 0xdd));
    }
};

struct NiColor {
    float red, green, blue;
};
struct NiLight {
    char header[0x30];
    ShaderMatrix projection;
    ShaderVector direction, coefficients;
    char settings[0x12c - 0x90];
    NiColor m_kDiff, m_kSpec;
    float m_fDimmer;
};

struct BSShadowFrustumLight;
struct LightMethods {
    void *baseMethods[4];
    void (*getTransform)(BSShadowFrustumLight *, unsigned, ShaderMatrix *);
};

struct BSShadowLight {
    const LightMethods *methods;
    char sceneData[0x88];
    __declspec(align(16)) NiPoint3A bPointPosition;
    float fSpotParam[2];
    char geometry[0x10];
    NiLight *spLight;
    char lightData[0x1d8 - 0xc0];
    float fVolumetricLightIntensity;
    char falloff[0x200 - 0x1dc];
};
struct BSShadowFrustumLight {
    BSShadowLight base;
    float fNearClip, fFarClip;
};

class BSRenderPass;
struct BSImagespaceShaderVLSScatterAccum {
    virtual void SetupGeometry(BSRenderPass *__formal);
    char shaderState[0x238];
    BSShadowFrustumLight *pLight;
};

namespace BSGraphics {
enum ConstantGroupLevel { Geometry = 2 };
struct PixelShader {
    char header[0x58];
    unsigned char ConstantTable[32];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
    bool DataIsCpuWorkBuffer;
};
union CameraPosition {
    __m128 simd;
    ShaderVector values;
};
struct DrawState {
    char previousBindings[0x648];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    CameraPosition eye;
    char cameraMatrices[0x720 - 0x6c0];
    ShaderMatrix view;
};
struct Context {
    char renderer[0x1b70];
    DrawState state;
};
}

using BSGraphics::Context;
using BSGraphics::PixelShader;
using BSGraphics::ConstantGroup;
using BSGraphics::DrawState;

struct MappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
    void *baseMethods[14];
    long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned, MappedResource *);
    void (*Unmap)(GraphicsContext *, void *, unsigned);
    void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned, void *const *);
};
struct GraphicsContext {
    const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *DAT_146a8cb18;
extern __declspec(thread) Context *DAT_146a8cb20;
extern Context *DAT_1461ddc68;
extern PixelShader *DAT_146732e28;
extern void FUN_141d1ebb0();
extern ConstantGroup &FUN_141d09a70(Context *self, PixelShader *apShader, BSGraphics::ConstantGroupLevel aeLevel);

struct NiPlane;
extern void FUN_141baac60(NiPlane *);
struct NiPlane {
    float x, y, z, distance;
    NiPlane() {
        FUN_141baac60(this);
    }
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned m_Pad[2];
};
extern void FUN_1428040e0(const BSShadowLight *self, unsigned auiMapIndex, NiFrustumPlanes &akPlanes);

static inline DrawState &drawState() {
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const ShaderVector &value) {
    unsigned char at = DAT_146732e28->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = value.x;
        out->y = value.y;
        out->z = value.z;
        out->w = value.w;
    }
}
static inline void setConstant(ConstantGroup &group, unsigned slot, const __m128 &value) {
    unsigned char at = DAT_146732e28->ConstantTable[slot];
    if (at != 0xff) {
        ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
        out->x = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[0]));
        out->y = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[1]));
        out->z = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[2]));
        out->w = _mm_cvtss_f32(_mm_load_ss(&value.m128_f32[3]));
    }
}

// src: PC_PDB_2019 0x142806880
void BSImagespaceShaderVLSScatterAccum::SetupGeometry(BSRenderPass *__formal) {
    PixelShader *layout = DAT_146732e28;
    FUN_141d1ebb0();
    ConstantGroup &group = FUN_141d09a70(DAT_146a8cb20, layout, BSGraphics::Geometry);
    if (group.pBuffer) {
        MappedResource mapped;
        DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.pBuffer, 0, 4, 0, &mapped);
        group.pData = static_cast<float *>(mapped.data);
    }
    ShaderMatrix trans;
    this->pLight->base.methods->getTransform(this->pLight, 0, &trans);
    BSShadowFrustumLight *light = this->pLight;
    NiLight *shape = light->base.spLight;
    StoredMatrix proj;
    _mm_store_ps(&proj.rows[0].x, shape->projection.rows[0]);
    _mm_store_ps(&proj.rows[1].x, shape->projection.rows[1]);
    _mm_store_ps(&proj.rows[2].x, shape->projection.rows[2]);
    _mm_store_ps(&proj.rows[3].x, shape->projection.rows[3]);
    __m128 position = light->base.bPointPosition;
    ShaderMatrix view = drawState().view.transpose();
    ShaderMatrix pmat;
    const __m128 eye = drawState().eye.simd;
    pmat.rows[0] = _mm_load_ps(trans.rows[0].m128_f32);
    pmat.rows[1] = trans.rows[1];
    pmat.rows[2] = trans.rows[2];
    pmat.rows[3] = trans.rows[3];
    pmat.rows[3] = pmat.point(eye);
    proj.storeProduct(view, pmat);
    const ShaderVector &GlobalViewOrigin = drawState().eye.values;
    ShaderVector relative = {position.m128_f32[0] - GlobalViewOrigin.x, position.m128_f32[1] - GlobalViewOrigin.y,
                             position.m128_f32[2] - GlobalViewOrigin.z, shape->m_kSpec.red};
    ShaderVector positionType = {relative.x, relative.y, relative.z, 2.0f};
    ShaderVector coefficients = {shape->coefficients.x, shape->coefficients.y,
                                 shape->coefficients.z, light->base.fSpotParam[1]};
    ShaderVector direction = {shape->direction.x, shape->direction.y, shape->direction.z, 1.0f};
    ShaderVector projectX = {proj.rows[0].x, proj.rows[0].y, proj.rows[0].z, proj.rows[0].w};
    ShaderVector projectY = {proj.rows[1].x, proj.rows[1].y, proj.rows[1].z, proj.rows[1].w};
    ShaderMatrix transposed = pmat.transpose();
    _mm_store_ps(&proj.rows[0].x, transposed.rows[0]);
    _mm_store_ps(&proj.rows[1].x, transposed.rows[1]);
    NiFrustumPlanes planes;
    planes.m_uiActivePlanes = 63;
    planes.m_uiBasePlaneStates = 63;
    FUN_1428040e0(&this->pLight->base, 0, planes);
    ShaderVector sampling = {0.01f, DAT_1438c5210, 0.0f, 0.0f};
    light = this->pLight;
    shape = light->base.spLight;
    ShaderVector range = {32.0f, light->fFarClip, light->fNearClip, 1250000.0f};
    ShaderVector color;
    color.x = shape->m_kDiff.red;
    const float intensity = shape->m_fDimmer;
    color.x = powf(color.x, DAT_142c5fdb4);
    color.y = powf(shape->m_kDiff.green, DAT_142c5fdb4);
    color.z = powf(shape->m_kDiff.blue, DAT_142c5fdb4);
    color.w = light->base.fVolumetricLightIntensity;
    ShaderVector scaled;
    scaled.z = color.z * intensity;
    scaled.x = color.x * intensity;
    scaled.y = color.y * intensity;
    scaled.w = color.w;
    ShaderVector ones = {1.0f, 1.0f, 0.0f, 2.0f};
    ShaderVector dimensions = {512.0f, 128.0f, 0.0f, 0.0f};
    position.m128_f32[0] = color.x;
    setConstant(group, 0, relative);
    setConstant(group, 1, positionType);
    setConstant(group, 2, position);
    setConstant(group, 3, coefficients);
    setConstant(group, 4, ones);
    setConstant(group, 5, direction);
    setConstant(group, 6, range);
    setConstant(group, 7, projectX);
    setConstant(group, 8, projectY);
    setConstant(group, 9, proj.rows[2]);
    setConstant(group, 10, proj.rows[3]);
    setConstant(group, 11, sampling);
    setConstant(group, 12, proj.rows[0]);
    setConstant(group, 13, proj.rows[1]);
    setConstant(group, 14, dimensions);
    setConstant(group, 15, scaled);
    FUN_141d1ebb0();
    if (group.pBuffer)
        DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group.pBuffer, 0);
    FUN_141d1ebb0();
    DrawState &state = drawState();
    if (group.pBuffer != state.pixelConstants) {
        DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1, &group.pBuffer);
        state.pixelConstants = group.pBuffer;
    }
}
}   // namespace f4m_142806880
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

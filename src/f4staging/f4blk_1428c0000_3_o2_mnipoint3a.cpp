// src/f4staging/f4blk_1428c0000_3_o2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x1428c3490
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1428c3490 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
    XMMATRIX& operator=(const XMMATRIX& other)
    {
        r[0] = other.r[0];
        r[1] = other.r[1];
        r[2] = other.r[2];
        r[3] = other.r[3];
        return *this;
    }
};

static __forceinline __m128 TransformRow(__m128 row, const XMMATRIX& matrix)
{
    __m128 x = _mm_shuffle_ps(row, row, 0);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    x = _mm_mul_ps(x, matrix.r[0]);
    y = _mm_mul_ps(y, matrix.r[1]);
    z = _mm_mul_ps(z, matrix.r[2]);
    w = _mm_mul_ps(w, matrix.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
// @f4-second-body 0x14064bb00
XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2)
{
    __m128 row0 = TransformRow(M1.r[0], M2);
    __m128 row1 = TransformRow(M1.r[1], M2);
    __m128 row2 = TransformRow(M1.r[2], M2);
    __m128 row3 = TransformRow(M1.r[3], M2);
    __m128 low01 = _mm_shuffle_ps(row0, row1, 0x44);
    __m128 high01 = _mm_shuffle_ps(row0, row1, 0xee);
    __m128 low23 = _mm_shuffle_ps(row2, row3, 0x44);
    __m128 high23 = _mm_shuffle_ps(row2, row3, 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(low01, low23, 0x88);
    result.r[1] = _mm_shuffle_ps(low01, low23, 0xdd);
    result.r[2] = _mm_shuffle_ps(high01, high23, 0x88);
    result.r[3] = _mm_shuffle_ps(high01, high23, 0xdd);
    return result;
}
}
using DirectX::XMMATRIX;

struct NiColor
{
    float r, g, b;
};

class NiLight
{
  public:
    char sceneData[0x70];
    NiTransform m_kWorld;
    char boundAndProperties[0x138 - 0xb0];
    NiColor m_kSpec;
};

class BSLight
{
  public:
    char properties[0x60];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    // Two packed xyz triples hold the center and half extents.
    NiPoint3 fCenterAndHalfExtents[2];
    NiLight* spLight;
    char lightData[0x180 - 0xc0];
    unsigned kShape;
};
struct LightViewState
{
    char bindings[0x6b0];
    __m128 origin;
    char cameraData[0x7a0 - 0x6c0];
    XMMATRIX viewProjection;
};
struct LightRenderer
{
    char deviceData[0x1b70];
    LightViewState state;
};
struct LightShaderLayout
{
    unsigned char offsets[0x80];
};
namespace BSGraphics
{
class ConstantGroup
{
  public:
    void* pBuffer;
    float* pData;
};
}
class BSDFLightShader
{
  public:
    void SetupPointLightTransforms(BSLight* apLight, BSGraphics::ConstantGroup* apVertexGroup);
};
extern __declspec(thread) LightRenderer* DAT_146a8cb20;
extern LightRenderer* DAT_1461ddc68;
extern LightShaderLayout* DAT_146732e10;
extern XMMATRIX DAT_146722200;
extern unsigned FUN_1428db9c0(unsigned auiIndex);

static inline LightViewState& viewState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

static inline __m128 relativePosition(__m128 pos, __m128 origin)
{
    pos = _mm_sub_ps(pos, origin);
    pos = _mm_shuffle_ps(pos, pos, 0x27);
    pos = _mm_move_ss(pos, DAT_142c48f60);
    return _mm_shuffle_ps(pos, pos, 0x27);
}

static inline __m128 axis(const NiMatrix3& rotation, unsigned index)
{
    return _mm_load_ps(rotation.m_pEntry[index].m_pt);
}
static inline __m128 packedPosition(const NiTransform& transform)
{
    return _mm_load_ps(&transform.m_Translate.x);
}

static __forceinline XMMATRIX toWorld(const NiTransform& transform, const __m128& pos)
{
    const __m128& origin = viewState().origin;
    const __m128 scale = _mm_shuffle_ps(pos, pos, 0xff);
    const __m128 position = relativePosition(pos, origin);
    XMMATRIX result = {{_mm_mul_ps(axis(transform.m_Rotate, 0), scale),
                        _mm_mul_ps(axis(transform.m_Rotate, 1), scale),
                        _mm_mul_ps(axis(transform.m_Rotate, 2), scale), position}};
    return result;
}

// src: PC_PDB_2019 0x1428c3490
void BSDFLightShader::SetupPointLightTransforms(BSLight* apLight, BSGraphics::ConstantGroup* apVertexGroup)
{
    const NiLight& light = *apLight->spLight;
    FUN_1428db9c0(0);
    unsigned char slot = DAT_146732e10->offsets[0x68];
    XMMATRIX& ktoview = slot != 255 ? *reinterpret_cast<XMMATRIX*>(apVertexGroup->pData + slot) : DAT_146722200;
    const __m128 origin = viewState().origin;
    const NiTransform& transform = light.m_kWorld;
    const __m128 centerScale = packedPosition(transform);
    XMMATRIX kworld;
    if (apLight->kShape == 2)
    {
        const __m128 size = _mm_set1_ps(light.m_kSpec.r);
        kworld.r[0] = _mm_mul_ps(DAT_142c5aeb0, size);
        kworld.r[1] = _mm_mul_ps(DAT_142c5aec0, size);
        kworld.r[2] = _mm_mul_ps(DAT_142c5aed0, size);
        kworld.r[3] = relativePosition(centerScale, origin);
    }
    else if (apLight->kShape == 3)
    {
        const float radius = light.m_kSpec.r;
        NiTransform scaled = transform;
        scaled.m_fScale = radius;
        kworld = toWorld(scaled, packedPosition(scaled));
    }
    else if (apLight->kShape == 5)
    {
        const __declspec(align(16)) NiPoint3A boxCenter(apLight->fCenterAndHalfExtents[0]);
        const __declspec(align(16)) NiPoint3A boxExtents(apLight->fCenterAndHalfExtents[1]);
        const __m128 uniform = _mm_shuffle_ps(centerScale, centerScale, 0xff);
        const __m128 axisX = _mm_mul_ps(axis(apLight->kShapeRotation, 0), uniform);
        const __m128 axisY = _mm_mul_ps(axis(apLight->kShapeRotation, 1), uniform);
        const __m128 axisZ = _mm_mul_ps(axis(apLight->kShapeRotation, 2), uniform);
        const __m128 extent = _mm_load_ps(&boxExtents.x);
        kworld.r[3] = _mm_load_ps(&boxCenter.x);
        kworld.r[0] = _mm_mul_ps(axisX, _mm_shuffle_ps(extent, extent, 0));
        kworld.r[1] = _mm_mul_ps(axisY, _mm_shuffle_ps(extent, extent, 0x55));
        kworld.r[2] = _mm_mul_ps(axisZ, _mm_shuffle_ps(extent, extent, 0xaa));
        kworld.r[3] = relativePosition(kworld.r[3], origin);
    }
    else
    {
        kworld = toWorld(light.m_kWorld, packedPosition(light.m_kWorld));
    }
    ktoview = DirectX::XMMatrixMultiplyTranspose(kworld, viewState().viewProjection);
}
}   // namespace f4m_1428c3490
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

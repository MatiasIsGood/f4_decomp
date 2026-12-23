// src/f4staging/f4blk_141bc0000_7_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x141bc7100
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bc7100 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Q14: Weight X before Y in the first column and Y before X in the other two.
template <int first, int second>
static inline __m128 rotateRow(const __m128 &row, const __m128 *world) {
    NiMatrix3 weighted;
    _mm_store_ps(weighted.m_pEntry[first].m_pt,
                 _mm_mul_ps(world[first], _mm_shuffle_ps(row, row, 0x55 * first)));
    _mm_store_ps(weighted.m_pEntry[second].m_pt,
                 _mm_mul_ps(world[second], _mm_shuffle_ps(row, row, 0x55 * second)));
    _mm_store_ps(weighted.m_pEntry[2].m_pt,
                 _mm_mul_ps(world[2], _mm_shuffle_ps(row, row, 0xaa)));
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt),
                                 _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

static inline NiMatrix3 multiply(const NiMatrix3& a, const NiMatrix3& b) {
    __m128 left[3], right[3];
    NiMatrix3 result;
    left[0] = _mm_load_ps(a.m_pEntry[0].m_pt);
    left[2] = _mm_load_ps(a.m_pEntry[2].m_pt);
    left[1] = _mm_load_ps(a.m_pEntry[1].m_pt);
    right[0] = _mm_load_ps(b.m_pEntry[0].m_pt);
    right[1] = _mm_load_ps(b.m_pEntry[1].m_pt);
    right[0] = rotateRow<0, 1>(right[0], left);
    right[2] = _mm_load_ps(b.m_pEntry[2].m_pt);
    right[1] = rotateRow<1, 0>(right[1], left);
    right[2] = rotateRow<1, 0>(right[2], left);
    _mm_store_ps(result.m_pEntry[0].m_pt, right[0]);
    _mm_store_ps(result.m_pEntry[1].m_pt, right[1]);
    _mm_store_ps(result.m_pEntry[2].m_pt, right[2]);
    return result;
}

static inline NiPoint3 transposeMultiply(const NiMatrix3& a, const NiPoint3& v) {
    NiPoint3 out;
    float y = v.y;
    float x = v.x;
    float z = v.z;
    out.y = a.m_pEntry[1].m_pt[0] * x + a.m_pEntry[1].m_pt[1] * y + a.m_pEntry[1].m_pt[2] * z;
    out.z = a.m_pEntry[2].m_pt[0] * x + a.m_pEntry[2].m_pt[1] * y + a.m_pEntry[2].m_pt[2] * z;
    out.x = a.m_pEntry[0].m_pt[0] * x + a.m_pEntry[0].m_pt[1] * y + a.m_pEntry[0].m_pt[2] * z;
    return out;
}

struct NiBound {
    NiPoint3 center;
    float radius;
    void FUN_141bb1a90(int count, const NiPoint3* vertices);
};

struct NiGeometryData;
struct GeometryDataVTable {
    void* inherited[41];
    unsigned short (*activeVertices)(NiGeometryData*);
};
struct NiGeometryData {
    GeometryDataVTable* functions;
    unsigned char objectAndFlags[0x18];
    NiBound bound;
    NiPoint3* vertices;
    NiPoint3* normals;
};

struct NiGeometry {
    unsigned char objectNET[0x30];
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    unsigned char sceneAndGeometryState[0x70];
    NiGeometryData* modelData;

    void FUN_141bc7100(const NiMatrix3& rotation, const NiPoint3& translation, bool relative);
};

void NiGeometry::FUN_141bc7100(const NiMatrix3& rotation, const NiPoint3& translation,
                               bool relative) {
    unsigned short count = modelData->functions->activeVertices(modelData);
    NiPoint3* vertices = modelData->vertices;
    NiPoint3* normals = modelData->normals;
    if (relative) {
        NiMatrix3 localRotation = local.m_Rotate.TransposeTimes(multiply(rotation, local.m_Rotate));
        NiPoint3 displacement = (translation - local.m_Translate) + rotation * local.m_Translate;
        NiPoint3 offset;
        offset.y = local.m_Rotate.m_pEntry[1].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[1].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[1].v.z * displacement.z;
        offset.z = local.m_Rotate.m_pEntry[2].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[2].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[2].v.z * displacement.z;
        const float reciprocal = 1.0f / local.m_fScale;
        offset.x = local.m_Rotate.m_pEntry[0].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[0].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[0].v.z * displacement.z;
        offset = offset * reciprocal;
        if (vertices) {
            for (unsigned short i = 0; i < count; ++i) {
                vertices[i] = localRotation * vertices[i];
                vertices[i] += offset;
            }
        }
        if (normals) {
            NiMatrix3 inverse;
            localRotation.Inverse(inverse);
            for (unsigned short i = 0; i < count; ++i) {
                normals[i] = transposeMultiply(inverse, normals[i]);
            }
        }
    } else {
        if (vertices) {
            for (unsigned short i = 0; i < count; ++i) {
                vertices[i] = rotation * vertices[i];
                vertices[i] += translation;
            }
        }
        if (normals) {
            NiMatrix3 inverse;
            rotation.Inverse(inverse);
            for (unsigned short i = 0; i < count; ++i) {
                normals[i] = transposeMultiply(inverse, normals[i]);
            }
        }
    }
    modelData->bound.FUN_141bb1a90(count, vertices);
}
}   // namespace f4m_141bc7100
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

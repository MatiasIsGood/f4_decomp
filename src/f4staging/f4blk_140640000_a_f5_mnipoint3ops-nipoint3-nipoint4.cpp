// src/f4staging/f4blk_140640000_a_f5_mnipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x14064a050
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14064a050 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiCamera;
class NiFrustum;
class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiAVObject : public NiRefObject {
public:
    char sceneData[0x20];
    NiTransform m_kLocal, m_kWorld;
    struct Methods {
        void* base[52];
        void (*UpdateWorldData)(NiAVObject*, NiUpdateData*);
    };
    void Update(NiUpdateData& arData);
    void UpdateWorldData(NiUpdateData* data) {
        (*reinterpret_cast<Methods**>(this))->UpdateWorldData(this, data);
    }
};

class NiCamera : public NiAVObject {
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    NiPoint3 GetWorldDirection() const {
        const NiPoint4& row = m_kWorld.m_Rotate.m_pEntry[0];
        return NiPoint3(row.v.x, row.v.y, row.v.z);
    }
};

class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane(const NiPoint3& normal, const NiPoint3& point);
};

class BSSceneGraph {
public:
    char sceneData[0x140];
    NiPointer<NiCamera> spCamera;
};

extern BSSceneGraph* DAT_145aa4358;
extern NiPoint3 DAT_1459db948;
extern float DAT_1459db924;
extern NiFrustum* FUN_141bae200(NiFrustum*, bool);

namespace DirectX {
    struct __declspec(align(16)) XMVECTORI32 { __m128 v; };
    extern const XMVECTORI32 g_XMMask3;
}
extern const __m128 DAT_142c5af10;
extern const __m128 DAT_142c5aec0;
extern const __m128 DAT_142c4a520;

struct __declspec(align(16)) ProjectionAxis : NiPoint3A {
    static __m128 Mask(__m128 a, __m128 b) { return _mm_and_ps(a, b); }
    static __m128 Multiply(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static __m128 Subtract(__m128 a, __m128 b) { return _mm_sub_ps(a, b); }
    static __m128 NotEqual(__m128 a, __m128 b) { return _mm_cmpneq_ps(a, b); }
    template<int mask> static __m128 Swizzle(__m128 a) { return _mm_shuffle_ps(a, a, mask); }

    ProjectionAxis() { _mm_store_ps(&x, DAT_142c5af10); }
    explicit ProjectionAxis(__m128 v) { _mm_store_ps(&x, v); }
    __m128 vector() const { return _mm_load_ps(&x); }
    ProjectionAxis operator-() const {
        return ProjectionAxis(Subtract(_mm_setzero_ps(), vector()));
    }
    ProjectionAxis operator*(float scale) const {
        return ProjectionAxis(Multiply(vector(), _mm_set1_ps(scale)));
    }
    ProjectionAxis operator+(const ProjectionAxis& rhs) const {
        return ProjectionAxis(_mm_add_ps(vector(), rhs.vector()));
    }

    static ProjectionAxis UnitCross(__m128 a, __m128 b) {
        __m128 u = Swizzle<0xc9>(a);
        __m128 v = Swizzle<0xd2>(b);
        __m128 cross = Subtract(Multiply(u, v),
            Multiply(Swizzle<0xc9>(u), Swizzle<0xd2>(v)));
        cross = Mask(cross, DirectX::g_XMMask3.v);
        __m128 dot = Multiply(cross, cross);
        __m128 yz = Swizzle<0x99>(dot);
        dot = _mm_add_ss(dot, yz);
        dot = _mm_add_ss(dot, Swizzle<0x55>(yz));
        __m128 length = _mm_sqrt_ps(Swizzle<0>(dot));
        __m128 unit = _mm_div_ps(cross, length);
        unit = Mask(unit, NotEqual(_mm_setzero_ps(), length));
        return ProjectionAxis(Mask(unit, NotEqual(length, DAT_142c4a520)));
    }
};

class Precipitation {
    void ComputeProjection(NiPointer<NiCamera> aspCamera) const;
};

// src: PC_PDB_2019 0x14064a050
void Precipitation::ComputeProjection(NiPointer<NiCamera> aspCamera) const {
    __m128 up = DAT_142c5aec0;
    ProjectionAxis korthoX, korthoY, korthoZ;
    const NiPoint3& direction = DAT_1459db948;
    korthoX.x = direction.x;
    korthoX.y = direction.y;
    korthoX.z = direction.z;
    const float magnitude = fabsf(korthoX.x) + fabsf(korthoX.y) + fabsf(korthoX.z);
    if (magnitude < 0.001f)
        static_cast<NiPoint3&>(korthoX) = -NiPoint3::UNIT_Z;
    korthoZ = -ProjectionAxis::UnitCross(up, korthoX.vector());
    korthoY = -ProjectionAxis::UnitCross(korthoZ.vector(), korthoX.vector());

    NiMatrix3 kprojrot;
    _mm_store_ps(kprojrot.m_pEntry[0].m_pt, ProjectionAxis::Mask(korthoX.vector(), DirectX::g_XMMask3.v));
    _mm_store_ps(kprojrot.m_pEntry[1].m_pt, ProjectionAxis::Mask(korthoY.vector(), DirectX::g_XMMask3.v));
    _mm_store_ps(kprojrot.m_pEntry[2].m_pt, ProjectionAxis::Mask(korthoZ.vector(), DirectX::g_XMMask3.v));
    NiMatrix3& rotation = aspCamera->m_kLocal.m_Rotate;
    for (int row = 0; row < 3; ++row)
        rotation.m_pEntry[row] = kprojrot.m_pEntry[row];

    float step = DAT_1459db924 * (1.0f / 128.0f);
    NiPlane planeX(korthoX, NiPoint3::ZERO);
    NiPlane planeY(korthoY, NiPoint3::ZERO);
    NiPlane planeZ(korthoZ, NiPoint3::ZERO);
    NiPointer<NiCamera> mainCamera = DAT_145aa4358->spCamera;
    NiPoint3 look = mainCamera->GetWorldDirection();
    look *= DAT_1459db924;
    look *= 0.5f;
    NiPoint3 origin = mainCamera->m_kWorld.m_Translate + look;
    NiPoint3 offset = aspCamera->GetWorldDirection() * -DAT_1459db924 * 2.0f;
    NiPoint3 center = origin + offset;
    NiPoint3 coords(
        planeX.m_kNormal.Dot(center) - planeX.m_fConstant,
        planeY.m_kNormal.Dot(center) - planeY.m_fConstant,
        planeZ.m_kNormal.Dot(center) - planeZ.m_fConstant);
    float gridX = coords.x / step;
    float wholeX = float(int(gridX));
    float x = (gridX - wholeX >= 0.0f ? wholeX : wholeX - 1.0f) * step;
    float gridY = coords.y / step;
    float wholeY = float(int(gridY));
    float y = (gridY - wholeY >= 0.0f ? wholeY : wholeY - 1.0f) * step;
    float gridZ = coords.z / step;
    float wholeZ = float(int(gridZ));
    float z = (gridZ - wholeZ >= 0.0f ? wholeZ : wholeZ - 1.0f) * step;
    NiCamera* camera = aspCamera;
    ProjectionAxis position = korthoX * x + korthoY * y + korthoZ * z;
    __m128 v = position.vector();
    NiPoint3& pt = camera->m_kLocal.m_Translate;
    pt.x = _mm_cvtss_f32(v);
    pt.y = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
    pt.z = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0xaa));
    NiUpdateData kupdate;
    camera->UpdateWorldData(&kupdate);
    NiFrustum kfrustum;
    FUN_141bae200(&kfrustum, false);
    kfrustum.m_bOrtho = true;
    float half = DAT_1459db924 * 0.5f;
    kfrustum.m_fLeft = -half;
    kfrustum.m_fRight = half;
    kfrustum.m_fTop = half;
    kfrustum.m_fBottom = -half;
    kfrustum.m_fNear = 1.0f;
    kfrustum.m_fFar = DAT_1459db924 * 2.0f * 2.0f;
    aspCamera->SetViewFrustum(kfrustum);
    aspCamera->Update(kupdate);
}
}   // namespace f4m_14064a050
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

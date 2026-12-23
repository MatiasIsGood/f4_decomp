// src/f4staging/f4blk_141ca0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141cac420
namespace f4m_141cac420 {
// src: modding community (NiPoint3A: 16-byte aligned point, SSE operations)
struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3A(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    float Dot(const NiPoint3A& arPt) const
    {
        __m128 kProduct = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 kShuffled = _mm_shuffle_ps(kProduct, kProduct, 0x99);
        kProduct = _mm_add_ss(kProduct, kShuffled);
        kShuffled = _mm_shuffle_ps(kShuffled, kShuffled, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(kProduct, kShuffled));
    }

    float x, y, z, w;
};

// src: PC_PDB_2019 (NiPlane)
class NiPlane
{
public:
    NiPoint3 m_kNormal;             // 00
    float m_fConstant;              // 0c
};

// src: PC_PDB_2019 (NiFrustumPlanes)
class NiFrustumPlanes
{
public:
    enum
    {
        MAX_PLANES = 6
    };

    NiPlane m_akCullingPlanes[MAX_PLANES];  // 00
    unsigned int m_uiActivePlanes;          // 60
    unsigned int m_uiBasePlaneStates;       // 64
};

// src: PC_PDB_2019 (BSMultiBoundShape, reduced: vtable and NiObject header)
class BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundShape();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSMultiBoundAABB)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const;

    NiPoint3A Center;               // 20
    NiPoint3A HalfExtents;          // 30
};

// src: PC_PDB_2019 0x141cac420 (BSMain/BSMultiBoundAABB.cpp)
// True when the box is entirely on the inner side of every active culling plane.
bool BSMultiBoundAABB::CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    unsigned int uiPlaneBit = 1;
    for (int i = 0; i < NiFrustumPlanes::MAX_PLANES; ++i, uiPlaneBit <<= 1)
    {
        if (aPlanes.m_uiActivePlanes & uiPlaneBit)
        {
            const NiPlane& kPlane = aPlanes.m_akCullingPlanes[i];
            const NiPoint3& kN = kPlane.m_kNormal;
            NiPoint3 kAbs = { fabsf(kN.x), fabsf(kN.y), fabsf(kN.z) };
            float fCenter = Center.Dot(kN);
            float fExtent = HalfExtents.Dot(kAbs);
            if (fCenter - fExtent < kPlane.m_fConstant)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141cac420

// @f4 0x141cac550
namespace f4m_141cac550 {
struct P3 { float x, y, z;
    P3() {}
    P3(float a, float b, float c) : x(a), y(b), z(c) {}
    P3& operator=(const P3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct NiPlane { P3 m_kNormal; float m_fConstant; };
struct P3A { float x, y, z; uint32_t pad; };
struct AABBShape { uint8_t unk00[32]; P3A Center; P3A HalfExtents; };
static int classify(float d)
{
    if (d < 0.0f)
        return 2;
    return d > 0.0f ? 1 : 0;
}
// src: PC_PDB_2019 0x141cac550
bool FUN_141cac550(const AABBShape* self, const NiPlane& aPlane)
{
    float xp = self->Center.x + self->HalfExtents.x;
    float xm = self->Center.x - self->HalfExtents.x;
    float yp = self->Center.y + self->HalfExtents.y;
    float ym = self->Center.y - self->HalfExtents.y;
    float zp = self->Center.z + self->HalfExtents.z;
    float zm = self->Center.z - self->HalfExtents.z;
    P3 kboxpoints[8];
    kboxpoints[0] = P3( xp, yp, zp );
    kboxpoints[1] = P3( xp, yp, zm );
    kboxpoints[2] = P3( xp, ym, zp );
    kboxpoints[3] = P3( xp, ym, zm );
    kboxpoints[4] = P3( xm, yp, zp );
    kboxpoints[5] = P3( xm, yp, zm );
    kboxpoints[6] = P3( xm, ym, zp );
    kboxpoints[7] = P3( xm, ym, zm );
    int first = classify(aPlane.m_kNormal.x * kboxpoints[0].x + aPlane.m_kNormal.y * kboxpoints[0].y
                       + aPlane.m_kNormal.z * kboxpoints[0].z - aPlane.m_fConstant);
    for (int i = 0; i < 8; ++i) {
        P3* p = kboxpoints + i;
        int s = classify(aPlane.m_kNormal.x * p->x + aPlane.m_kNormal.y * p->y
                       + aPlane.m_kNormal.z * p->z - aPlane.m_fConstant);
        if (s != first)
            return true;
    }
    return false;
}
}   // namespace f4m_141cac550

// @f4 0x141cac700
namespace f4m_141cac700 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct Box
{
    Point3 axes[2];
    float axisScale[2];
    Point3 center;
    float centerW;
    Point3 halfExtent;

    bool FUN_141cac700(const Point3& point) const;
};

bool Box::FUN_141cac700(const Point3& point) const
{
    const Point3 relative = {point.x - center.x, point.y - center.y, point.z - center.z};
    const float tolerance = 0.01f;
    if (fabsf(relative.x) - halfExtent.x > tolerance ||
        fabsf(relative.y) - halfExtent.y > tolerance ||
        fabsf(relative.z) - halfExtent.z > tolerance)
        return false;
    return true;
}
}   // namespace f4m_141cac700

// @f4 0x141cac760
namespace f4m_141cac760 {
struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;
    __m128 Get() const { return _mm_load_ps(&x); }
    NiPoint3A& operator*=(float fScale) {
        __m128 v = _mm_mul_ps(Get(), _mm_set1_ps(fScale));
        _mm_store_ss(&x, v);
        _mm_store_ss(&y, _mm_shuffle_ps(v, v, 0x55));
        _mm_store_ss(&z, _mm_shuffle_ps(v, v, 0xaa));
        return *this;
    }
};

class NiMatrix3 {
public:
    __m128 entry[3];
    __m128 operator*(const NiPoint3A& p) const {
        __m128 v = p.Get();
        return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), entry[0]),
                                     _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), entry[1])),
                          _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), entry[2]));
    }
    float RowSum(int i) const { return entry[i].m128_f32[0] + entry[i].m128_f32[1] + entry[i].m128_f32[2]; }
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    __m128 TranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    __m128 operator*(const NiPoint3A& p) const {
        __m128 t = TranslateScale();
        __m128 c = p.Get();
        __m128 r = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c, c, 0x00), m_Rotate.entry[0]),
                                         _mm_mul_ps(_mm_shuffle_ps(c, c, 0x55), m_Rotate.entry[1])),
                              _mm_mul_ps(_mm_shuffle_ps(c, c, 0xaa), m_Rotate.entry[2]));
        return _mm_add_ps(_mm_mul_ps(r, _mm_shuffle_ps(t, t, 0xff)), t);
    }
};

class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    char pad08[0x20 - 8];
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47();
    virtual void SetCenter(const NiPoint3A& kCenter);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

extern const float DAT_142c4b1f0;  // -1.0f
extern const float DAT_142c48d60;  // 1.0f

// src: PC_PDB_2019 0x141cac760
bool BSMultiBoundAABB::MoveToWorld(const NiTransform& akWorld)
{
    NiPoint3A kCenter;
    _mm_store_ps(&kCenter.x, akWorld * Center);
    SetCenter(kCenter);
    HalfExtents *= akWorld.m_fScale;
    float fSum0 = akWorld.m_Rotate.RowSum(0);
    float fSum1 = akWorld.m_Rotate.RowSum(1);
    float fSum2 = akWorld.m_Rotate.RowSum(2);
    if ((fabs(fSum0 - DAT_142c4b1f0) > 0.001f && fabs(fSum0 - DAT_142c48d60) > 0.001f)
        || (fabs(fSum1 - DAT_142c4b1f0) > 0.001f && fabs(fSum1 - DAT_142c48d60) > 0.001f)
        || (fabs(fSum2 - DAT_142c4b1f0) > 0.001f && fabs(fSum2 - DAT_142c48d60) > 0.001f))
        return false;
    _mm_store_ps(&HalfExtents.x, akWorld.m_Rotate * HalfExtents);
    HalfExtents.x = fabs(HalfExtents.x);
    HalfExtents.y = fabs(HalfExtents.y);
    HalfExtents.z = fabs(HalfExtents.z);
    return true;
}
}   // namespace f4m_141cac760

// @f4 0x141cacf10
namespace f4m_141cacf10 {
struct BoundPoint
{
    float x, y, z;
    BoundPoint(const BoundPoint& p) : x(p.x), y(p.y), z(p.z) {}
};

struct BoundAxis
{
    float x, y, z, w;
    BoundAxis(const BoundAxis& a) : x(a.x), y(a.y), z(a.z), w(a.w) {}
};

struct BoundingSphere
{
    BoundPoint center;
    float radius;
};

struct BSMultiBoundOBB
{
    unsigned char shapeBase[32];
    BoundPoint center;
    float centerW;
    float halfExtent[4];
    BoundAxis axis[3];
    int FUN_141cacf10(const BoundingSphere& sphere) const;
};

int BSMultiBoundOBB::FUN_141cacf10(const BoundingSphere& sphere) const
{
    bool contained = true;
    bool overlaps = true;
    const BoundPoint& boxCenter = this->center;
    const float radius = sphere.radius;
    const BoundPoint sphereCenter = sphere.center;
    const float& extentX = this->halfExtent[0];
    {
        const BoundAxis normal = this->axis[0];
        const float projected = sphereCenter.x * normal.x + normal.y * sphereCenter.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + normal.y * boxCenter.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentX - radius) > 0.0f);
        overlaps &= !(distance - (extentX + radius) > 0.0f);
    }
    const float& extentY = this->halfExtent[1];
    if (contained || overlaps) {
        const BoundAxis normal = this->axis[1];
        const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentY - radius) > 0.0f);
        overlaps &= !(distance - (extentY + radius) > 0.0f);

        const float& extentZ = this->halfExtent[2];
        if (contained || overlaps) {
            const BoundAxis normal = this->axis[2];
            const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
            const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
            const float distance = fabsf(projected - plane);
            if (contained)
                contained &= !(distance - (extentZ - radius) > 0.0f);
            overlaps &= !(distance - (extentZ + radius) > 0.0f);
            if (contained)
                return 2;
        }
    }
    return overlaps ? 1 : 0;
}
}   // namespace f4m_141cacf10

// src/f4staging/f4blk_1410b0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1410b5890
namespace f4m_1410b5890 {
extern const __m128 DAT_142c4a520;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    bool operator==(const NiPoint3& p) const { return x == p.x && y == p.y && z == p.z; }
};

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __forceinline __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(__m128 a) { put(a); }
    __m128 get() const { return _mm_load_ps(&x); }
    void put(__m128 a) { _mm_store_ps(&x, a); }
    void Unitize()
    {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
        unit = _mm_and_ps(unit, nonzero);
        put(_mm_and_ps(unit, finite));
    }
    NiPoint3A operator*(float f) const { return _mm_mul_ps(_mm_set1_ps(f), get()); }
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A operator+(const NiPoint3& p) const { return NiPoint3A(x + p.x, y + p.y, z + p.z); }
};

inline float NiMax(float a, float b)
{
    if (a > b)
        return a;
    return b;
}
inline float NiMin(float a, float b)
{
    if (a < b)
        return a;
    return b;
}

class Actor;
class BSNavmeshInfo;

class TESObjectREFR {
public:
    void* vtbl;
    char formData[0x1a - 8];
    unsigned char formType;
    char refData[0xd0 - 0x1b];
    NiPoint3 location;
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    unsigned char GetTraversalFlags() const;
    bool FightsInWater() const;
    bool GoesOverWater() const;
    float GetFloatHeight() const;
    bool IsFlyer() const { return (*(bool (***)(const Actor*))this)[90](this); }
};
extern float FUN_140d86660(Actor const* self);
extern float FUN_140408390(TESObjectREFR const* self);

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float height;
    unsigned int triangleFlags;
    char traversalFlags;
};

class BSNavmesh {
public:
    char pad0[0x28];
    BSNavmeshTriangle* triangles;
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;
};
extern BSNavmeshInfo* FUN_1424acdf0(BSNavmesh const* self);

class BSNavmeshInfo {
public:
    char pad0[0x40];
    BSNavmesh* navmesh;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 location;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool Check() = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    float fMaxHeight;
    float fMinHeight;
    unsigned char flags;
    FindTriangleForLocationTraversableFilter(unsigned char aFlags, float a, float b);
    virtual bool Check();
};

class BSPathingLocation {
public:
    NiPoint3 Location;
    BSNavmeshInfo* pNavmeshInfo;
    char pad18[0x10];
    unsigned short sTriangle;
    char pad2a[6];

    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation(const NiPoint3&, const BSNavmeshInfo*, unsigned short);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool ResolveNavMeshInfo();
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& arRetLocation) const;
    float GetNavMeshHeightOffset();
    bool HasNavMeshData() const;
    bool IsWithinHeight(float afMaxHeight) { return GetNavMeshHeightOffset() < afMaxHeight; }
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};
extern Pathing* DAT_1458cd038;

class TES {
public:
    float GetWaterHeight(const NiPoint3& arPos);
};
extern TES* DAT_145aa4288;

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
    BSFastNavmeshEdgeLocation() {}
};

struct FindMatchingEdgeFunctorUseHandles {
};

class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    bool c0;
    bool c1;
    bool d;
    bool e;
    bool f;
    CombatPathingSearchPolicyStandard() : a(0), b(0), c0(false), c1(false), d(true), e(false), f(false) {}
    void Setup(Actor* apActor);
};

namespace CombatNavmeshUtilities {
struct CheckStraightPathLineOfSightFilter {
    CombatPathingSearchPolicyStandard policy;
    CheckStraightPathLineOfSightFilter(TESObjectREFR* apRef) { policy.Setup(apRef->AsActor()); }
};
struct CheckNavmeshLineOfSightFilter : FindMatchingEdgeFunctorUseHandles {
};
}

struct BSNavmeshRaycast {
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& s, const NiPoint3& g) : rStartLocation(s), rGoalLocation(g) {}
};
extern bool FUN_1410bc0c0(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);
extern bool FUN_1410bb800(BSNavmeshRaycast* self, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                          const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& arTraverseFunctor,
                          BSFastNavmeshEdgeLocation& arOutLocation);

static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return FUN_1410bc0c0(&r, m, f, o);
}
static inline bool Cast(BSNavmeshRaycast& r, FindMatchingEdgeFunctorUseHandles& m,
                        const CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& f, BSFastNavmeshEdgeLocation& o)
{
    return FUN_1410bb800(&r, m, f, o);
}

namespace CombatNavmeshUtilities {
template <class Filter>
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                    const Filter& arFilter, FindMatchingEdgeFunctorUseHandles& arMatcher)
{
    bool clear = false;
    if (arStart.ResolveNavMeshInfo() && arStart.HasNavMeshData()) {
        BSFastNavmeshEdgeLocation start;
        start.navmesh = arStart.pNavmeshInfo->navmesh;
        start.triangle = arStart.sTriangle;
        start.location = arStart.Location;
        BSNavmeshRaycast raycast(start, arEnd);
        start.edge = -1;
        BSFastNavmeshEdgeLocation hit;
        clear = Cast(raycast, arMatcher, arFilter, hit);
        if (hit.navmesh->triangles[hit.triangle].traversalFlags & 4) {
            hit.location.z = NiMax(hit.location.z, NiMin(arEnd.z, DAT_145aa4288->GetWaterHeight(hit.location)));
        } else if (!clear) {
            hit.navmesh->ComputeTriangleZForLocation(hit.triangle, hit.location, hit.location.z);
        }
        arIntersection = BSPathingLocation(hit.location, FUN_1424acdf0(hit.navmesh), hit.triangle);
    } else {
        arIntersection = arStart;
    }
    return clear;
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection,
                                           const CheckStraightPathLineOfSightFilter& arFilter)
{
    FindMatchingEdgeFunctorUseHandles matcher;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, arFilter, matcher);
}
__forceinline bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation& arIntersection)
{
    CheckNavmeshLineOfSightFilter filter;
    return CheckNavmeshLineOfSight(arStart, arEnd, arIntersection, filter, filter);
}
}

extern float DAT_143724410;
extern const float DAT_142c48d68;

class CombatUtilities {
public:
    static bool CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation, NiPoint3& arEndLocation,
                                             float afMinDistance);
};

// src: PC_PDB_2019 0x1410b5890
bool CombatUtilities::CheckStraightPathNavmeshFast(TESObjectREFR* apRef, const NiPoint3& arStartLocation,
                                                   NiPoint3& arEndLocation, float afMinDistance)
{
    Actor* pActor = apRef->AsActor();
    BSPathingLocation startPathingLocation((pActor && pActor->location == arStartLocation)
                                               ? DAT_1458cd038->MakePathingLocation(pActor)
                                               : DAT_1458cd038->MakePathingLocation(arStartLocation, apRef));
    NiPoint3A moveVector(arEndLocation - arStartLocation);
    moveVector.z = 0.0f;
    moveVector.Unitize();
    float fRadius = NiMax(pActor ? FUN_140d86660(pActor) : FUN_140408390(apRef), DAT_143724410);
    bool bResult = false;
    NiPoint3A extendedEndLocation = moveVector * fRadius + arEndLocation;
    FindTriangleForLocationTraversableFilter filter(pActor ? pActor->GetTraversalFlags() : 3,
                                                    (pActor && pActor->IsFlyer()) ? DAT_142c48d68 : 180.0f, 64.0f);
    BSFastNavmeshTriLocation startTriangleLocation;
    if (startPathingLocation.ResolveNavMeshInfo(filter) && startPathingLocation.GetFastNavMeshTriLocation(startTriangleLocation) &&
        startPathingLocation.IsWithinHeight(filter.fMaxHeight)) {
        if (!(startTriangleLocation.navmesh->triangles[startTriangleLocation.triangle].traversalFlags & 4) ||
            (pActor && (pActor->FightsInWater() || pActor->GoesOverWater()))) {
            float fMinDistanceSq = afMinDistance < 0.0f ? DAT_142c48d68 : (fRadius + afMinDistance) * (fRadius + afMinDistance);
            BSPathingLocation intersection;
            CombatNavmeshUtilities::CheckStraightPathLineOfSightFilter losFilter(apRef);
            float fDistanceSq = DAT_142c48d68;
            if (!CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, extendedEndLocation, intersection, losFilter)) {
                float dx = startPathingLocation.Location.x - intersection.Location.x;
                float dy = startPathingLocation.Location.y - intersection.Location.y;
                fDistanceSq = dx * dx + dy * dy;
            }
            if (fDistanceSq >= fMinDistanceSq) {
                if (fDistanceSq < DAT_142c48d68)
                    arEndLocation = moveVector * (sqrtf(fDistanceSq) - fRadius) + arStartLocation;
                BSPathingLocation intersection2;
                bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(intersection, arEndLocation, intersection2);
                if (!bResult)
                    bResult = CombatNavmeshUtilities::CheckNavmeshLineOfSight(startPathingLocation, arEndLocation, intersection2);
                arEndLocation = intersection2.Location;
                arEndLocation.z += pActor ? pActor->GetFloatHeight() : 0.0f;
            }
        }
    } else {
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1410b5890

#define HK_MASKTOCMP_F DAT_142c62ee0
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "NiPoint3A.h"
#include "Workshop_ContextData.h"
#include "Workshop_PlacementItemData.h"

#include <DirectXMath.h>



#include "Workshop_PlacementItemData.h"
#include "NiPoint3.h"
#include <stddef.h>

class NiAVObject;
class hknpBSWorld;
struct hknpBodyId;

// Collision object and transform declarations used by Workshop::CastSelection.
#include "NiTransform.h"

class CFilter;
class bhkNPCollisionObject
{
public:
    void* vtbl;
    uint64_t unk08;
    NiAVObject* sceneObject;
    NiAVObject* GetSceneObject() const { return sceneObject; }
    const hknpShape* GetShape() const;
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld*, const hknpBodyId&);
    CFilter GetCollisionFilterInfo() const;
    bool GetAabb(hkAabb& bounds) const;
    bool GetTransform(hkTransformf& transform) const;
};

#include "TESObjectREFR.h"
TESObjectREFR* FUN_140408580(NiAVObject* object);

void FUN_1401fe920(NiAVObject* object, const NiTransform& localTransform,
                   const bhkNPCollisionObject& body, hkTransformf& bodyTransform);

static_assert(offsetof(NiTransform, m_Translate) == 0x30, "translation offset");
static_assert(offsetof(NiTransform, m_fScale) == 0x3c, "scale offset");
static_assert(sizeof(NiTransform) == 0x40, "transform size");
static_assert(offsetof(bhkNPCollisionObject, sceneObject) == 0x10, "scene object offset");


#include "Workshop_PlacementItemData.h"
#include "NiPoint3.h"

extern float DAT_1458df638;
static float DAT_1436dba9c = 69.99124908447265625f;


#include "hkPlanarPrelude.h"
#include <stddef.h>

struct hknpBodyId;
class hknpShape : public hkReferencedObject
{
public:
    virtual void vf20() const;
    virtual void vf28() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
};
class hknpBSCustomCollisionFilter;
extern unsigned int DAT_142e3ec9c;

#include "hkcdRay.h"

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
    const void* m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// proven body, kept copy 0x140027280; the ray parameter is __restrict as in the decorated name
inline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
	hkVector4f dir;
	dir.setXYZ_W(direction, fraction);
	dir.zeroIfTrue(dir.equalZero());
	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
	invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
	ray->m_direction = dir;
	ray->m_invDirection = invDir;
}
// Q14: shaped copy of hkcdRay_setDirection for the ray-cast site: computes the zero-mask compare after rb/rbr so the Newton-Raphson multiply orders dir*rb and matches the collector reset store interleave
inline void hkcdRay_setDirection_r6(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
	hkVector4f dir;
	dir.setXYZ_W(direction, fraction);
	dir.zeroIfTrue(dir.equalZero());
	hkVector4f aNonZero = dir;
	const hkQuadFloat32 rb = _mm_rcp_ps(aNonZero.m_quad);
	const hkQuadFloat32 rbr = _mm_mul_ps(aNonZero.m_quad, rb);
	const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(dir.m_quad, _mm_setzero_ps());
	const hkQuadFloat32 d = _mm_sub_ps(*(__m128*)hkMath::hkSse_floatTwo, rbr);
	const hkQuadFloat32 e = _mm_mul_ps(rb, d);
	hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
	const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(dir.m_quad), 31), 31);
	huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
	hkVector4f invDir;
	invDir.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
	invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
	ray->m_direction = dir;
	ray->m_invDirection = invDir;
}
inline void hkcdRay_setOriginDirection_r6(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
	hkcdRay_setDirection_r6(direction, fraction, &ray);
	ray.m_origin = origin;
}
inline void hkcdRay_setEndPoints_r6(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
	hkVector4f dir;
	dir.setSub(end, start);
	hkcdRay_setOriginDirection_r6(ray, start, dir, fraction);
}
// Q14: shaped copy of hkcdRay_setDirection for the shape-cast site: uses a shared zero local and ray->m_direction directly so the zero compares order dir==0 and the Newton-Raphson multiply orders dir*rb
inline void hkcdRay_setDirection_r21(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
	ray->m_direction.setXYZ_W(direction, fraction);
	const __m128 z = _mm_setzero_ps();
	ray->m_direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(z, ray->m_direction.m_quad), ray->m_direction.m_quad);
	const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(z, ray->m_direction.m_quad);
	const hkQuadFloat32 rb = _mm_rcp_ps(ray->m_direction.m_quad);
	const hkQuadFloat32 rbr = _mm_mul_ps(ray->m_direction.m_quad, rb);
	const hkQuadFloat32 d = _mm_sub_ps(*(__m128*)hkMath::hkSse_floatTwo, rbr);
	const hkQuadFloat32 e = _mm_mul_ps(rb, d);
	hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
	const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(ray->m_direction.m_quad), 31), 31);
	huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
	hkVector4f invDir;
	invDir.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
	invDir.setInt24W(ray->m_direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
	ray->m_invDirection = invDir;
}
inline void hkcdRay_setOriginDirection_r21(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
	hkcdRay_setDirection_r21(direction, fraction, &ray);
	ray.m_origin = origin;
}
inline void hkcdRay_setEndPoints_r21(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
	hkVector4f dir;
	dir.setSub(end, start);
	hkcdRay_setOriginDirection_r21(ray, start, dir, fraction);
}

// kept copy 0x14042fcf0 (hkcdRay::setOriginDirection; the shared hkcdRay is data only)
inline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
	hkcdRay_setDirection(direction, fraction, &ray);
	ray.m_origin = origin;
}

// kept copy 0x140027460 (hkcdRay::setEndPoints)
inline void hkcdRay_setEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
	hkVector4f dir;
	dir.setSub(end, start);
	hkcdRay_setOriginDirection(ray, start, dir, fraction);
}

struct hknpRayCastQuery : hknpCollisionQuery
{
    // body as the kept copy 0x140237980: flags set after the end points
    hknpRayCastQuery(hkVector4fParameter start, hkVector4fParameter end)
    {
        hkcdRay_setEndPoints_r6(ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        flags = 0;
    }
    hkcdRay ray;
    unsigned int flags;
};

class hknpCollisionQueryCollector;
struct hknpShapeCastQuery;
class hknpBody;
struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBody
{
public:
    hkTransformf transform;
    unsigned int flags;
    unsigned int collisionFilterInfo;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
};
static_assert(sizeof(hknpBody) == 0x90, "body array stride");

// Scoped read access on the Havok world thread-safety check.
class BodyReadAccess
{
public:
    explicit BodyReadAccess(hknpThreadSafetyCheck& check) : check_(check) { check_.acquireReadAccess(); }
    ~BodyReadAccess() { check_.releaseReadAccess(); }
private:
    hknpThreadSafetyCheck& check_;
};

struct QueryConfiguration {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    const void* filter;
};
class hknpWorld
{
public:
    // Unchecked body lookup; caller holds BodyReadAccess.
    const hknpBody& getBodyUnchecked(hknpBodyId id) const;
    const hknpBody& getBody(hknpBodyId id) const;
    void castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const;
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    hkArray<hknpBody> m_bodies;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    const QueryConfiguration* queryConfiguration;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};
static_assert(offsetof(hknpWorld, m_bodies) == 0x20, "body array offset");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "world safety check offset");
class hknpBSWorld : public hknpWorld {};


extern __m128 DAT_143828670;

class hknpBSCustomCollisionFilter
{
public:
    virtual bool isCollisionEnabled(int aQueryType, hknpBodyId aBodyIdA, hknpBodyId aBodyIdB) const;
    hknpBSCustomCollisionFilter(unsigned __int64 mask, unsigned int filterGroup)
        : flags(0xffff0001), type(4),
          layerMask(mask), option(false)
    {
        group = filterGroup;
    }
    unsigned int flags;
    unsigned int unknown0c;
    unsigned char type;
    unsigned __int64 layerMask;
    unsigned int group;
    bool option;
};

struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyId>
{
    hknpBodyId() {}
    explicit hknpBodyId(int id) : hkHandle<unsigned int, 0x7fffffff, hknpBodyId>(id) {}
};
inline const hknpBody& hknpWorld::getBodyUnchecked(hknpBodyId id) const { return m_bodies[(int)id.value()]; }
// Havok SDK accessor, HK_FORCE_INLINE in the SDK: the body read under the world's read-access check.
__forceinline const hknpBody& hknpWorld::getBody(hknpBodyId id) const { BodyReadAccess access(m_threadSafetyCheck); return getBodyUnchecked(id); }

typedef hknpMaterialId HitMaterialId;

// Upper 16 bits of the collision filter info (filter group).
static inline unsigned short FilterGroup(const unsigned int& flags)
{
    return reinterpret_cast<const unsigned short*>(&flags)[1];
}

struct HitBodyFields
{
    void reset()
    {
        bodyId = hknpBodyId(0x7fffffff);
        shapeKey = 0xffffffff;
        materialId = HitMaterialId::invalid();
        filterInfo = 0;
        userData = 0;
    }
    hknpBodyId bodyId;
    HitMaterialId materialId;
    unsigned int shapeKey;
    unsigned int filterInfo;
    unsigned __int64 userData;
};

struct hknpCollisionResult
{
    hknpCollisionResult() {}
    void reset()
    {
        queryType = 0;
        position.setZero();
        normal.setZero();
        fraction = 3.40282e38f;
        queryBody.reset();
        targetBody.reset();
    }
    hkVector4f position;
    hkVector4f normal;
    float fraction;
    unsigned int unknown24;
    HitBodyFields queryBody;
    HitBodyFields targetBody;
    unsigned __int64 queryType;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : hints(0), earlyOut(DAT_143828670) {}
    static void operator delete(void* storage, hk_size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(storage, static_cast<int>(size));
    }
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    unsigned int hints;
    __m128 earlyOut;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }
    virtual void reset()
    {
        earlyOut = DAT_143828670;
        hit.reset();
        hitValid = false;
    }
    virtual void addHit(const hknpCollisionResult&);
    virtual bool hasHit() const { return hitValid != false; }
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    hknpCollisionResult hit;
    hkBool hitValid;
};

namespace Workshop {
class ForwardCastCollector : public hknpClosestHitCollector
{
public:
    explicit ForwardCastCollector(const hknpBSWorld& queryWorld) : world(&queryWorld) {}
    virtual void addHit(const hknpCollisionResult&);
    const hknpBSWorld* world;
};
}

typedef Workshop::ForwardCastCollector ForwardRayCollectorState;

static_assert(offsetof(hknpBSCustomCollisionFilter, layerMask) == 0x18, "filter mask offset");
static_assert(offsetof(hknpBSCustomCollisionFilter, option) == 0x24, "filter option offset");
static_assert(sizeof(HitBodyFields) == 0x18, "hit body fields size");
static_assert(offsetof(ForwardRayCollectorState, hit) + offsetof(hknpCollisionResult, fraction) == 0x40, "collector fraction offset");
static_assert(offsetof(ForwardRayCollectorState, hit) + offsetof(hknpCollisionResult, targetBody) == 0x60, "target body offset");
static_assert(offsetof(ForwardRayCollectorState, hitValid) == 0x80, "hit state offset");
static_assert(offsetof(ForwardRayCollectorState, world) == 0x90, "collector world offset");

// Ray-cast query and collector helpers.
#include "hkPlanarPrelude.h"


#include "f4_common.h"
#include <stddef.h>

class TESObjectREFR;


struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    void* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int size) const;
};

// Chunked arena container used for clamped references and body IDs.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
    struct Page
    {
        T entries[PageSize];
        Page* next;
    };

public:
    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
          pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {}

    ~BSTObjectArena();

    template <class U, class A, unsigned int N>
    friend unsigned int AddUnique(BSTObjectArena<U, A, N>& arArena, const U& arValue);

    struct Iterator
    {
        const T* entry;
        const Page* page;

        Iterator(const T* position, const Page* chunk)
            : entry(position), page(chunk)
        {}
        Iterator(const Iterator& other) : entry(other.entry), page(other.page) {}
        const T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++() { Next(); return *this; }

        void Next()
        {
            ++entry;
            if (entry >= page->entries + PageSize)
            {
                page = page->next;
                if (page)
                    entry = page->entries;
            }
        }
    };

    Iterator End() const
    {
        const T* position = pCurrAddPos;
        if (pCurr && position >= pCurr->entries + PageSize && pCurr->next)
            position = pCurr->next->entries;
        return Iterator(position, 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() :
            Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

private:
    // Linear search over arena entries using a caller-supplied equality predicate.
    template <class Compare>
    int Find(const T& value, const Compare& compare) const
    {
        int index = 0;
        Iterator it = Begin();
        const Iterator end = End();
        for (; it.entry != end.entry; ++index, it.Next())
            if (compare(*it.entry, value))
                return index;
        return -1;
    }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->entries + PageSize)
        {
            Page* page = pAvail;
            if (page)
                pAvail = page->next;
            else
                page = static_cast<Page*>(this->Allocate(sizeof(Page)));

            if (page)
            {
                page->next = 0;
                *ppTail = page;
                ppTail = &page->next;
                pCurr = page;
            }
            else
            {
                pCurr = 0;
            }
            pCurrAddPos = pCurr->entries;
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }

        T* entry = pCurrAddPos;
        ++Size;
        pCurrAddPos = entry + 1;
        return entry;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

// Equality predicate for BSTObjectArena searches.
template <class T>
struct BSTObjectArenaEqual
{
    bool operator()(const T& a, const T& b) const { return a == b; }
};

// Adds the value unless the arena already holds it; returns the index of the value.
template <class T, class A, unsigned int N>
inline unsigned int AddUnique(BSTObjectArena<T, A, N>& arArena, const T& arValue)
{
    int index = arArena.Find(arValue, BSTObjectArenaEqual<T>());
    if (index == -1)
    {
        index = arArena.Size;
        T* entry = static_cast<T*>(arArena.Reserve());
        if (entry)
            *entry = arValue;
    }
    return index;
}

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ForwardRefArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> ForwardBodyArena;

static_assert(sizeof(ForwardRefArena) == 0x40, "reference arena size");
static_assert(sizeof(ForwardBodyArena) == 0x40, "body arena size");


#include "hkPlanarPrelude.h"
#include "NiPoint3.h"

bool getBestFitPlane(unsigned int pointCount, const float* points, unsigned int pointStride,
                     const float* weights, unsigned int weightStride, float* plane);


#include <math.h>


extern __m128 DAT_142c66a90;

// Havok-to-Gamebryo coordinate conversion using the per-unit inverse world scale.
NiPoint3 ConvertCastPoint(const hkVector4f& p)
{
    NiPoint3 point;
    point.x = p.getComponent(0).getReal() * DAT_1436dba9c;
    point.y = p.getComponent(1).getReal() * DAT_1436dba9c;
    point.z = p.getComponent(2).getReal() * DAT_1436dba9c;
    return point;
}


class hknpBSWorld;
namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}

extern float DAT_1436dc248;

void* FUN_14024b470(ForwardRefArena& arena);
void* FUN_14024b590(ForwardBodyArena& arena);

// Scene-graph collision traversal helper.
struct ForwardSceneScan { unsigned int* count; };
int FUN_14022b6f0(NiAVObject*, ForwardSceneScan&);


class bhkWorld
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    hknpBSWorld* physicsWorld;
};


extern const TESObjectREFR* DAT_145aa4388;



class CFilter
{
public:
    CFilter() : flags(0) {}
    unsigned int flags;
};



struct hknpShapeCastQuery : hknpCollisionQuery
{
    hknpShapeCastQuery(const hknpShape& sourceShape, hkVector4fParameter start, hkVector4fParameter end)
        : shape(&sourceShape), accuracy(0.001f)
    {
        // body as the kept copy 0x140065000
        unknown70 = 0;
        unknown64 = 0.0f;
        unknown68 = 0.0f;
        hkcdRay_setEndPoints_r21(ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    const hknpShape* shape;
    hkcdRay ray;
    float accuracy;
    float unknown64;
    float unknown68;
    void* unknown70;
};


namespace Workshop {
class hknpWorkshopCastCollector : public hknpClosestHitCollector
{
public:
    hknpWorkshopCastCollector(const hknpBSWorld&, bool, const TESObjectREFR*, bool, bool);
    virtual void reset();

    virtual void addHit(const hknpCollisionResult&);
    const hknpBSWorld* world;
    const TESObjectREFR* ignoredReference;
    void* unknownA0;
    hknpBodyId lastBody;
    bool optionAC;
    bool optionAD;
    bool optionAE;
};
}

static_assert(offsetof(hknpShapeCastQuery, shape) == 0x20, "shape pointer offset");
static_assert(offsetof(hknpShapeCastQuery, ray) + offsetof(hkcdRay, m_origin) == 0x30, "shape origin offset");
static_assert(offsetof(hknpShapeCastQuery, ray) + offsetof(hkcdRay, m_invDirection) == 0x50, "shape inverse offset");
static_assert(offsetof(hknpShapeCastQuery, accuracy) == 0x60, "shape accuracy offset");
static_assert(offsetof(hknpShapeCastQuery, unknown70) == 0x70, "shape final pointer offset");
static_assert(sizeof(Workshop::hknpWorkshopCastCollector) == 0xb0, "collector extent");
static_assert(offsetof(Workshop::hknpWorkshopCastCollector, hit) + offsetof(hknpCollisionResult, fraction) == 0x40, "fraction offset");
static_assert(offsetof(Workshop::hknpWorkshopCastCollector, hit) + offsetof(hknpCollisionResult, targetBody) == 0x60, "body offset");
static_assert(offsetof(Workshop::hknpWorkshopCastCollector, hitValid) == 0x80, "hit offset");

void FUN_141d6d8f0(void* object);
void FUN_141d6d8b0(void* object);
NiPoint3 FUN_140243ab0(const hkVector4f& vector);

class bhkAutoWorldMark
{
public:
    enum MarkType { Read };
    bhkAutoWorldMark(const bhkWorld*, MarkType);
    ~bhkAutoWorldMark()
    {
        if (lock)
        {
            if (mode == 0)
                FUN_141d6d8f0(lock);
            else
                FUN_141d6d8b0(lock);
        }
    }

private:
    void* lock;
    unsigned int mode;
};

// Range adapters for BSTArray iteration.
template <class T, class Alloc>
T const* begin(const BSTArray<T, Alloc>& arr) { return arr.size == 0 ? 0 : static_cast<T const*>(arr.data); }
template <class T, class Alloc>
T const* end(const BSTArray<T, Alloc>& arr) { return arr.size == 0 ? 0 : static_cast<T const*>(arr.data) + arr.size; }



#include <intrin.h>

namespace Workshop {
struct GroundInfo
{
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> SupportingRefsA;
    NiPoint3 ForwardClampPosWS;
    TESObjectREFR* pSettledRef;
    TESObjectREFR* pCeilingRef;
    float GroundHeight;
    float GroundHeightAtCenter;
    float CeilingHeight;
    float DepthSunk;
    float BoundHeight;
    float BoundMaxZ;
    hknpBodyId SettledBody;
    hknpBodyId CeilingBody;
    bool SinkValid;
    bool IsGround;
    bool Unsupported;
    bool Intersects;
};
}

static_assert(sizeof(Workshop::GroundInfo) == 0x60, "ground info extent");
static_assert(offsetof(Workshop::GroundInfo, CeilingHeight) == 0x40, "ceiling height offset");
static_assert(offsetof(Workshop::GroundInfo, Unsupported) == 0x5a, "unsupported offset");

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlacementHandle;
bool FUN_14000ac90(const PlacementHandle&, TESObjectREFR*&);
unsigned int FUN_14021ee30(ForwardRefArena&, TESObjectREFR* const&);
unsigned int FUN_14021f030(ForwardBodyArena&, const hknpBodyId&);

// Scoped reference wrapper resolving a placement handle to a TESObjectREFR.
class PlacementReference
{
public:
    explicit PlacementReference(const PlacementHandle& handle)
    {
        TESObjectREFR* acquired = 0;
        FUN_14000ac90(handle, acquired);
        value = acquired;
    }

    ~PlacementReference()
    {
        if (value)
            static_cast<BSHandleRefObject*>(value)->DecRefCount();
    }

    TESObjectREFR* value;
};



struct TESObjectREFRBounds {
    virtual void vpad000() = 0;
    virtual void vpad008() = 0;
    virtual void vpad010() = 0;
    virtual void vpad018() = 0;
    virtual void vpad020() = 0;
    virtual void vpad028() = 0;
    virtual void vpad030() = 0;
    virtual void vpad038() = 0;
    virtual void vpad040() = 0;
    virtual void vpad048() = 0;
    virtual void vpad050() = 0;
    virtual void vpad058() = 0;
    virtual void vpad060() = 0;
    virtual void vpad068() = 0;
    virtual void vpad070() = 0;
    virtual void vpad078() = 0;
    virtual void vpad080() = 0;
    virtual void vpad088() = 0;
    virtual void vpad090() = 0;
    virtual void vpad098() = 0;
    virtual void vpad0a0() = 0;
    virtual void vpad0a8() = 0;
    virtual void vpad0b0() = 0;
    virtual void vpad0b8() = 0;
    virtual void vpad0c0() = 0;
    virtual void vpad0c8() = 0;
    virtual void vpad0d0() = 0;
    virtual void vpad0d8() = 0;
    virtual void vpad0e0() = 0;
    virtual void vpad0e8() = 0;
    virtual void vpad0f0() = 0;
    virtual void vpad0f8() = 0;
    virtual void vpad100() = 0;
    virtual void vpad108() = 0;
    virtual void vpad110() = 0;
    virtual void vpad118() = 0;
    virtual void vpad120() = 0;
    virtual void vpad128() = 0;
    virtual void vpad130() = 0;
    virtual void vpad138() = 0;
    virtual void vpad140() = 0;
    virtual void vpad148() = 0;
    virtual void vpad150() = 0;
    virtual void vpad158() = 0;
    virtual void vpad160() = 0;
    virtual void vpad168() = 0;
    virtual void vpad170() = 0;
    virtual void vpad178() = 0;
    virtual void vpad180() = 0;
    virtual void vpad188() = 0;
    virtual void vpad190() = 0;
    virtual void vpad198() = 0;
    virtual void vpad1a0() = 0;
    virtual void vpad1a8() = 0;
    virtual void vpad1b0() = 0;
    virtual void vpad1b8() = 0;
    virtual void vpad1c0() = 0;
    virtual void vpad1c8() = 0;
    virtual void vpad1d0() = 0;
    virtual void vpad1d8() = 0;
    virtual void vpad1e0() = 0;
    virtual void vpad1e8() = 0;
    virtual void vpad1f0() = 0;
    virtual void vpad1f8() = 0;
    virtual void vpad200() = 0;
    virtual void vpad208() = 0;
    virtual void vpad210() = 0;
    virtual void vpad218() = 0;
    virtual void vpad220() = 0;
    virtual void vpad228() = 0;
    virtual void vpad230() = 0;
    virtual void vpad238() = 0;
    virtual void vpad240() = 0;
    virtual void vpad248() = 0;
    virtual void vpad250() = 0;
    virtual void vpad258() = 0;
    virtual void vpad260() = 0;
    virtual void vpad268() = 0;
    virtual void vpad270() = 0;
    virtual void vpad278() = 0;
    virtual void vpad280() = 0;
    virtual void vpad288() = 0;
    virtual void vpad290() = 0;
    virtual void vpad298() = 0;
    virtual void vpad2a0() = 0;
    virtual void vpad2a8() = 0;
    virtual void vpad2b0() = 0;
    virtual void vpad2b8() = 0;
    virtual void vpad2c0() = 0;
    virtual void vpad2c8() = 0;
    virtual void vpad2d0() = 0;
    virtual void vpad2d8() = 0;
    virtual void vpad2e0() = 0;
    virtual void vpad2e8() = 0;
    virtual void vpad2f0() = 0;
    virtual void vpad2f8() = 0;
    virtual void vpad300() = 0;
    virtual void vpad308() = 0;
    virtual void vpad310() = 0;
    virtual void vpad318() = 0;
    virtual void vpad320() = 0;
    virtual void vpad328() = 0;
    virtual void vpad330() = 0;
    virtual void vpad338() = 0;
    virtual void vpad340() = 0;
    virtual void vpad348() = 0;
    virtual void vpad350() = 0;
    virtual void vpad358() = 0;
    virtual void vpad360() = 0;
    virtual void vpad368() = 0;
    virtual void vpad370() = 0;
    virtual void vpad378() = 0;
    virtual void vpad380() = 0;
    virtual void vpad388() = 0;
    virtual void vpad390() = 0;
    virtual void vpad398() = 0;
    virtual void vpad3a0() = 0;
    virtual void vpad3a8() = 0;
    virtual void vpad3b0() = 0;
    virtual void vpad3b8() = 0;
    virtual void vpad3c0() = 0;
    virtual void vpad3c8() = 0;
    virtual void vpad3d0() = 0;
    virtual void vpad3d8() = 0;
    virtual void vpad3e0() = 0;
    virtual void vpad3e8() = 0;
    virtual void vpad3f0() = 0;
    virtual void vpad3f8() = 0;
    virtual void vpad400() = 0;
    virtual void vpad408() = 0;
    virtual void vpad410() = 0;
    virtual void vpad418() = 0;
    virtual void vpad420() = 0;
    virtual void vpad428() = 0;
    virtual void vpad430() = 0;
    virtual void vpad438() = 0;
    virtual void vpad440() = 0;
    virtual void vpad448() = 0;
    virtual void vpad450() = 0;
    virtual void vpad458() = 0;
    virtual NiAVObject* Get3D() const = 0;
    virtual void vpad468() = 0;
    virtual void vpad470() = 0;
    virtual void vpad478() = 0;
    virtual void vpad480() = 0;
    virtual void vpad488() = 0;
    virtual void vpad490() = 0;
    virtual NiPoint3 GetBoundMin() const = 0;
    virtual NiPoint3 GetBoundMax() const = 0;
};

// src: PC_PDB_2019 0x1402152a0
namespace Workshop { bool CastSelection(const ContextData&, const PlacementItemData&, GroundInfo&, const hkVector4f&, NiPoint3&, NiPoint3&, ForwardRefArena&, ForwardBodyArena&); }

bool Workshop::CastSelection(const ContextData& arContext, const PlacementItemData& arItemData, GroundInfo& arGroundInfo,
                             const hkVector4f& arCastVector, NiPoint3& arCurTransl, NiPoint3& arCurEulerRot,
                             ForwardRefArena& arClampedRefsA, ForwardBodyArena& arClampedBodiesA)
{
    bool result = false;
    if (arContext.pParentCell)
    {
        const bhkWorld* pWorld = arContext.pParentCell->GetHavokWorld();
        if (pWorld && pWorld->physicsWorld)
        {
            if (arItemData.ForwardCast)
            {
                hkVector4f hitNormWS[4];
                const bhkNPCollisionObject& collision = **static_cast<bhkNPCollisionObject**>(arItemData.BodyA.data);
                const bhkWorld& world = *pWorld;
                NiPoint3 look = arContext.LookDir;

                hkAabb shapeAABB;
                {
                    const hknpShape* shape = collision.GetShape();
                    shape->calcAabb(hkTransformf::getIdentity(), shapeAABB);
                    const float upperCap = DAT_1436dc248;
                    float* upper = shapeAABB.m_max.getQuad().m128_f32;
                    upper[0] = upper[0] >= upperCap ? upperCap : upper[0];
                    upper[1] = upper[1] >= upperCap ? upperCap : upper[1];
                    upper[2] = upper[2] >= upperCap ? upperCap : upper[2];

                    const float lowerCap = -upperCap;
                    float* lower = shapeAABB.m_min.getQuad().m128_f32;
                    lower[0] = lower[0] > lowerCap ? lower[0] : lowerCap;
                    lower[1] = lower[1] > lowerCap ? lower[1] : lowerCap;
                    lower[2] = lower[2] > lowerCap ? lower[2] : lowerCap;
                }

                hkVector4f scaledCast;
                scaledCast.getQuad() = _mm_mul_ps(_mm_set1_ps(4.0f), arCastVector.getQuad());
                look.Unitize();
                float faceY = look.y <= 0.0f ? shapeAABB.m_min.getQuad().m128_f32[1] : shapeAABB.m_max.getQuad().m128_f32[1];

                hkVector4f castStartLoc[4];
                float castStartDistances[4];
                {
                    const hkVector4f& upperCorner = shapeAABB.m_max;
                    const float lowerX = shapeAABB.m_min.getQuad().m128_f32[0];
                    const float lowerZ = shapeAABB.m_min.getQuad().m128_f32[2];

                    unsigned int i = 0;
                    hkVector4f* position = castStartLoc;
                    do
                    {
                        hkVector4f& corner = *position;
                        corner = upperCorner;
                        corner.getQuad().m128_f32[1] = faceY;
                        if (i == 1)
                        {
                            corner.getQuad().m128_f32[2] = lowerZ;
                        }
                        else if (i == 2)
                        {
                            corner.getQuad().m128_f32[2] = lowerZ;
                            corner.getQuad().m128_f32[0] = lowerX;
                        }
                        else if (i == 3)
                        {
                            corner.getQuad().m128_f32[0] = lowerX;
                        }
                        ++position;
                    } while (++i < 4);
                }
                float longestSquared = 0.0f;
                for (unsigned int i = 0; i < 4; ++i)
                {
                    const unsigned int next = i < 3 ? i + 1 : 0;
                    const float squared = castStartLoc[i].distanceToSquared(castStartLoc[next]).getReal();
                    castStartDistances[i] = squared;
                    if (!(longestSquared > squared))
                        longestSquared = squared;
                }
                const float edgeTolerance = longestSquared * 4.0f;

                hkTransformf dropBodyTransf;
                NiTransform curTransf;
                collision.GetTransform(dropBodyTransf);
                curTransf.m_fScale = 1.0f;
                curTransf.m_Translate.x = arCurTransl.x; curTransf.m_Translate.y = arCurTransl.y; curTransf.m_Translate.z = arCurTransl.z;
                curTransf.m_Rotate.FromEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x, arCurEulerRot.y);
                curTransf.m_fScale = 1.0f;
                TESObjectREFR* pBodyRef = FUN_140408580(collision.sceneObject);
                if (pBodyRef)
                {
                    NiAVObject* object = reinterpret_cast<const TESObjectREFRBounds*>(pBodyRef)->Get3D();
                    FUN_1401fe920(object, curTransf, collision, dropBodyTransf);
                }

                hkVector4f itemCastNegHK, castDelta;
                NiPoint3 start;
                {
                    start = arCurTransl;
                    itemCastNegHK.getQuad() = _mm_mul_ps(_mm_set1_ps(-1.0f), arCastVector.getQuad());
                    itemCastNegHK.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    const NiPoint3A& viewpoint = DAT_145aa4388->data.Location;
                    __declspec(align(16)) NiPoint3A startPoint;
                    startPoint.x = start.x;
                    startPoint.y = start.y;
                    startPoint.z = start.z;
                    const NiPoint3A offset = viewpoint - startPoint;
                    const float distance = sqrtf(offset.SqrXYLength());
                    itemCastNegHK.getQuad() = _mm_mul_ps(itemCastNegHK.getQuad(), _mm_set1_ps(distance * DAT_1458df638));

                    castDelta.setSub(scaledCast, itemCastNegHK);
                    start += ConvertCastPoint(itemCastNegHK);
                }
                NiMatrix3 castBodyRot;
                castBodyRot.FromEulerAnglesZXY(arContext.fZAngle, 0.0f, 0.0f);
                const __m128 xyzMask = DirectX::g_XMMask3;
                unsigned int accepted = 0;
                bool sceneScanFlag = false;
                dropBodyTransf.getRotation().getColumn(0).getQuad() = _mm_and_ps(_mm_load_ps(castBodyRot.m_pEntry[0].m_pt), xyzMask);
                dropBodyTransf.getRotation().getColumn(2).getQuad() = _mm_and_ps(_mm_load_ps(castBodyRot.m_pEntry[2].m_pt), xyzMask);
                dropBodyTransf.getRotation().getColumn(1).getQuad() = _mm_and_ps(_mm_load_ps(castBodyRot.m_pEntry[1].m_pt), xyzMask);

                ForwardRefArena hitRefsA;
                ForwardBodyArena hitBodiesA;
                hkVector4f hitLocWS[4];

                float fhitWeight[4];
                float nearest = 3.402823466e+38F;
                for (unsigned int i = 0; i < 4; ++i)
                {
                    hkVector4f origin;
                    origin.setTransformedPos(dropBodyTransf, castStartLoc[i]);
                    origin.add(itemCastNegHK);

                    hkVector4f end;
                    end.setAdd(origin, castDelta);
                    hknpRayCastQuery query(origin, end);
                    hknpBSCustomCollisionFilter customFilter(0x20022016, 0x60000);
                    query.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
                    query.m_filter = &customFilter;
                    const hknpWorld& rayWorld = *world.physicsWorld;
                    ForwardRayCollectorState collector(*world.physicsWorld);
                    rayWorld.castRay(query, &collector);

                    if (collector.hitValid)
                    {
                        const hknpBodyId& body = collector.hit.targetBody.bodyId;
                        TESObjectREFR* pref = TESHavokUtilities::FindBodyIdRef(*world.physicsWorld, body);
                        if (pref)
                        {
                            const TESForm* base = reinterpret_cast<const TESForm*>(pref->data.pObjectReference);
                            if (base->cFormType == 0x20)
                            {
                                const bhkNPCollisionObject* pCollision = bhkNPCollisionObject::Getbhk(world.physicsWorld, hknpBodyId(body));
                                NiAVObject* scene = pCollision ? pCollision->GetSceneObject() : 0;
                                if (scene)
                                {
                                    // Read body collision filter info under world read lock.
                                    const unsigned int filterInfo = world.physicsWorld->getBody(body).collisionFilterInfo;
                                    unsigned int lotherCount = 0;
                                    ForwardSceneScan scan = {&lotherCount};
                                    FUN_14022b6f0(scene, scan);
                                    if (lotherCount != 0)
                                    {
                                        if ((filterInfo & 0x7f) == 2)
                                            sceneScanFlag = true;
                                    }
                                    else
                                    {
                                        sceneScanFlag = true;
                                    }
                                }
                            }
                            AddUnique(hitRefsA, pref);
                        }
                        else if (FilterGroup(collector.hit.targetBody.filterInfo) == 7)
                            AddUnique(hitBodiesA, body);

                        hitLocWS[i] = collector.hit.position;
                        const float distance = query.ray.m_direction.length<3, HK_ACC_MID, HK_SQRT_SET_ZERO>().getReal() * collector.hit.fraction;
                        hitNormWS[i] = collector.hit.normal;
                        if (!(distance >= nearest))
                            nearest = distance;
                        fhitWeight[i] = 1.0f;
                        ++accepted;
                    }
                    else
                    {
                        fhitWeight[i] = 0.0f;
                        hitLocWS[i] = origin;
                    }
                }

                hkVector4f normal;
                bool edgeDistorted = false;
                if (accepted > 2)
                {
                    float bestPlane[4];
                    getBestFitPlane(4, reinterpret_cast<const float*>(hitLocWS), sizeof(hkVector4f),
                                    fhitWeight, sizeof(float), bestPlane);
                    normal.set(bestPlane[0], bestPlane[1], bestPlane[2], 0.0f);

                    for (unsigned int j = 0; j < 4 && !edgeDistorted; ++j)
                    {
                        const unsigned int next = j < 3 ? j + 1 : 0;
                        const float squared = hitLocWS[j].distanceToSquared(hitLocWS[next]).getReal();
                        if (fabsf(squared - castStartDistances[j]) > edgeTolerance)
                            edgeDistorted = true;
                    }
                }

                const float normalZ = fabsf(normal.getComponent<2>().getReal());
                if (!(normalZ > 0.2f) && accepted > 2 && normal.isOk<3>())
                {
                    hkVector4f direction = castDelta;
                    direction.normalize<3>();
                    if (direction.dot<3>(normal).getReal() > 0.0f)
                        normal.getQuad() = _mm_mul_ps(normal.getQuad(), _mm_set1_ps(-1.0f));

                    hkVector4f centroid;
                    centroid.set(0.0f, 0.0f, 0.0f, 0.0f);
                    for (unsigned int j = 0; j < 4; ++j)
                        centroid.add(hitLocWS[j]);
                    centroid.getQuad() = _mm_mul_ps(centroid.getQuad(), _mm_set1_ps(0.25f));

                    NiPoint3 backward;
                    backward.x = 0.0f;
                    backward.y = -1.0f;
                    backward.z = 0.0f;
                    __declspec(align(16)) float components[4];
                    components[3] = 0.0f;
                    const NiPoint3 rotated = curTransf.m_Rotate * backward;
                    components[0] = rotated.x;
                    components[1] = rotated.y;
                    components[2] = rotated.z;
                    hkVector4f facing;
                    facing.getQuad() = _mm_load_ps(components);

                    float angle = hkMath::acos(facing.dot<3>(normal).getReal());

                    hkVector4f up;
                    up.getQuad() = DAT_142c66a90;
                    hkVector4f cross;
                    cross.setCross(normal, up);
                    if (cross.dot<3>(facing).getReal() > 0.0f)
                        angle = -angle;

                    arCurEulerRot.z += angle;
                    arCurTransl = ConvertCastPoint(centroid);

                    for (TESObjectREFR* ref : hitRefsA)
                    {
                        if (ref)
                        {
                            TESObjectREFR** entry = static_cast<TESObjectREFR**>(FUN_14024b470(arClampedRefsA));
                            if (entry)
                                *entry = ref;
                        }
                    }
                    for (const hknpBodyId& id : hitBodiesA)
                    {
                        hknpBodyId* entry = static_cast<hknpBodyId*>(FUN_14024b590(arClampedBodiesA));
                        if (entry)
                            *entry = id;
                    }
                    result = !edgeDistorted && !sceneScanFlag;
                }
                else if (accepted != 0)
                {
                    look *= nearest * DAT_1436dba9c;
                    look += start;
                    arCurTransl.x = look.x; arCurTransl.y = look.y; arCurTransl.z = look.z;
                    result = true;
                    arGroundInfo.Unsupported = result;
                }
                else
                    result = false;
            }
            else
            {
                const bhkWorld& world = *pWorld;
                const float lowerLimit = -3.402823466e+38F;
                bool done = false;
                if (!(lowerLimit >= arGroundInfo.CeilingHeight))
                {
                    const PlacementReference spitem(arItemData.hPlacementItem);
                    if (spitem.value)
                    {
                        // Query object bounding box Z extents through TESObjectREFR virtuals.
                        const TESObjectREFRBounds* bounds = reinterpret_cast<const TESObjectREFRBounds*>(spitem.value);
                        const float top = bounds->GetBoundMax().z;
                        const float bottom = bounds->GetBoundMin().z;
                        arCurTransl.z = arGroundInfo.CeilingHeight - (top - bottom) + arItemData.ZOffset;
                        if (arGroundInfo.pCeilingRef)
                            FUN_14021ee30(arClampedRefsA, arGroundInfo.pCeilingRef);
                        result = true;
                        done = true;
                    }
                }

                if (!done)
                {
                    Workshop::hknpWorkshopCastCollector collector(*world.physicsWorld, true, 0, true, false);
                    bhkNPCollisionObject* pBody;
                    if (arItemData.BodyA.size == 1)
                        pBody = *static_cast<bhkNPCollisionObject* const*>(arItemData.BodyA.data);
                    else
                        pBody = 0;
                    if (!pBody)
                    {
                        float top = lowerLimit;
                        for (bhkNPCollisionObject* candidate : arItemData.BodyA)
                        {
                            hkAabb aabb;
                            candidate->GetAabb(aabb);
                            const float upperZ = aabb.m_max.getComponent<2>().getReal();
                            if (upperZ > top)
                            {
                                top = upperZ;
                                pBody = candidate;
                            }
                        }
                    }
                    if (pBody)
                    {
                        hkTransformf bodyTransform;
                        pBody->GetTransform(bodyTransform);
                        NiTransform transform;
                        transform.m_fScale = 1.0f;
                        transform.m_Translate.x = arCurTransl.x; transform.m_Translate.y = arCurTransl.y; transform.m_Translate.z = arCurTransl.z;
                        transform.m_Rotate.FromEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x, arCurEulerRot.y);
                        transform.m_fScale = 1.0f;
                        const PlacementReference pref(arItemData.hPlacementItem);
                        NiAVObject* object;
                        if (pref.value)
                        {
                            object = reinterpret_cast<const TESObjectREFRBounds*>(pref.value)->Get3D();
                        }
                        else
                            object = 0;
                        FUN_1401fe920(object, transform, *pBody, bodyTransform);

                        collector.Workshop::hknpWorkshopCastCollector::reset();
                        const hknpShape* shape = pBody->GetShape();
                        if (arItemData.DropProxyA.size != 0)
                            shape = static_cast<const hknpShape* const*>(arItemData.DropProxyA.data)[0];

                        const hkVector4f castStart = bodyTransform.getTranslation();
                        hkVector4f castEnd;
                        castEnd.setAdd(castStart, arCastVector);
                        hknpShapeCastQuery query(*shape, castStart, castEnd);
                        query.m_filterData.m_collisionFilterInfo = pBody->GetCollisionFilterInfo().flags;
                        // Read default world query filter under read access lock.
                        const void* queryFilter;
                        {
                            hknpBSWorld& filterWorld = *world.physicsWorld;
                            BodyReadAccess access(filterWorld.m_threadSafetyCheck);
                            queryFilter = filterWorld.queryConfiguration->filter;
                        }
                        query.m_filter = queryFilter;

                        const hkRotationf rot = bodyTransform.getRotation();
                        {
                            bhkAutoWorldMark mark(&world, bhkAutoWorldMark::Read);
                            const hknpWorld& queryWorld = *world.physicsWorld;
                            queryWorld.castShape(query, rot, &collector, 0);
                        }
                        if (collector.hitValid)
                        {
                            hkSimdFloat32 numerator;
                            const float hitFraction = collector.hit.fraction;
                            numerator.m_real = _mm_load_ss(&hitFraction);
                            numerator.m_real = _mm_shuffle_ps(numerator.m_real, numerator.m_real, 0);
                            const __m128 direction = query.ray.m_direction.getQuad();
                            const __m128 w = _mm_shuffle_ps(direction, direction, 0xff);
                            const __m128 reciprocal = _mm_rcp_ps(w);
                            const __m128 refined = _mm_mul_ps(_mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatTwo), _mm_mul_ps(reciprocal, w)), reciprocal);
                            const __m128 scale = _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), w),
                                                              _mm_mul_ps(refined, numerator.m_real));
                            const float fractionScale = _mm_cvtss_f32(scale);
                            hkVector4f castResultVec;
                            castResultVec.getQuad() = _mm_mul_ps(_mm_set1_ps(fractionScale), arCastVector.getQuad());

                            const NiPoint3 niCastResult = FUN_140243ab0(castResultVec);
                            arCurTransl.x += niCastResult.x;
                            arCurTransl.y += niCastResult.y;
                            arCurTransl.z += niCastResult.z;
                            if (niCastResult.z > arGroundInfo.GroundHeight)
                            {
                                const hknpBodyId& bodyId = collector.hit.targetBody.bodyId;
                                TESObjectREFR* pHitRef = TESHavokUtilities::FindBodyIdRef(*world.physicsWorld, bodyId);
                                if (pHitRef)
                                    FUN_14021ee30(arClampedRefsA, pHitRef);
                                else if (FilterGroup(collector.hit.targetBody.filterInfo) == 7)
                                    FUN_14021f030(arClampedBodiesA, bodyId);
                                result = true;
                            }
                        }
                    }
                }
                arCurEulerRot.x = arCurEulerRot.y = 0.0f;
            }
        }
    }
    return result;
}

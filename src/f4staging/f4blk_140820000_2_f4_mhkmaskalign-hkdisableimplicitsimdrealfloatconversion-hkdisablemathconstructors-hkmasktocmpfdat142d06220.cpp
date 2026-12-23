// src/f4staging/f4blk_140820000_2_f4_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142d06220.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142d06220
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkcdRay.h"

// @f4 0x140822d90
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140822d90 {
// src: PC_PDB_2019 0x140822d90
#define HK_MASKTOCMP_F DAT_142d06220
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

extern "C" const float DAT_145a58970; // fBS2HkScaleSC // src: PC_PDB_2019 0x145a58970
static const float fHk2BSScaleSC = 69.99125f; // src: PC_PDB_2019 0x14374c508
extern "C" const unsigned int DAT_142e3ec9c; // hknpBSCustomCollisionFilter::QueryFilterValueSC // src: PC_PDB_2019 0x142e3ec9c
extern __declspec(thread) int DAT_146a8c9c0; // TLS memory context tag // src: PC_PDB_2019 0x146a8c9c0
extern __declspec(thread) unsigned char DAT_146a8d539; // TLS world mark flag // src: PC_PDB_2019 0x146a8d539

class bhkCollisionFilter;
extern "C" bhkCollisionFilter* DAT_1458e0ad8; // bhkCollisionFilter::pinstanceS // src: PC_PDB_2019 0x1458e0ad8

class hknpBSWorld;
extern "C" void FUN_141d6d8d0(const hknpBSWorld* self); // hknpBSWorld::markForRead // src: PC_PDB_2019 0x141d6d8d0
extern "C" void FUN_141d6d8f0(const hknpBSWorld* self); // hknpBSWorld::unmarkForRead // src: PC_PDB_2019 0x141d6d8f0
extern "C" void FUN_141d6d8b0(const hknpBSWorld* self); // hknpBSWorld::unmarkForWrite // src: PC_PDB_2019 0x141d6d8b0

struct hkcdRayQueryFlags
{
    enum Enum {};
};

struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
};

// src: PC_PDB_2019 (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type { TYPE_BS_CUSTOM = 4 };
    hkEnum<Type, unsigned char> m_type;
};

// src: PC_PDB_2019 (hknpCollisionQuery)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: PC_PDB_2019 (hknpRayCastQuery)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery(const hkVector4f& start, const hkVector4f& end)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkVector4f d;
        d.setXYZ_W(dir, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_ray.m_origin = start;
        m_ray.m_direction = d;
        m_ray.m_invDirection = inv;
        m_flags = 0;
    }
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

// src: PC_PDB_2019 (CFilter)
struct CFilter
{
    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkCollisionFilter)
class bhkCollisionFilter
{
public:
    unsigned char pad_00[0x1a0];
    unsigned __int64 iLayerFlagA[64]; // 0x1a0
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter)
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter()
    {
        m_type = TYPE_BS_CUSTOM;
        CollideAgainstLayers = 0;
        CustomFilter.uiFilter = 0;
        IgnoreNoCollisionFlag = false;
    }
    virtual ~hknpBSCustomCollisionFilter() {}
    virtual bool isCollisionEnabled(int, bool, const void*, const void*) const;

    unsigned __int64 CollideAgainstLayers; // 0x18
    CFilter CustomFilter; // 0x20
    bool IgnoreNoCollisionFlag; // 0x24
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_NONE = 0 };
};

// src: PC_PDB_2019 (hknpCollisionResult)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeMaterialId(0xffff)
            , m_shapeKey(0xffffffff)
            , m_shapeCollisionFilterInfo(0)
            , m_shapeUserData(0)
        {}
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    void reset()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryType = hknpCollisionQueryType::QUERY_NONE;
        m_hitResult = 0;
        m_queryBodyInfo = BodyInfo();
        m_hitBodyInfo = BodyInfo();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() {}

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpClosestHitCollector)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }
    virtual ~hknpClosestHitCollector() {}
    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

// src: PC_PDB_2019 (hknpWorld)
class hknpWorld : public hkReferencedObject
{
public:
    void castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 (bhkWorld)
class bhkWorld
{
public:
    unsigned char pad_00[0x60];
    hknpBSWorld* spWorldNP;
};

// TLS memory context scope (0x9c0)
struct AllocationTagScope
{
    int previous;
    AllocationTagScope(int tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

// src: PC_PDB_2019 (bhkAutoWorldMark)
struct bhkAutoWorldMark
{
    const hknpBSWorld* pWorld;
    int eMark;

    bhkAutoWorldMark(const bhkWorld* apWorld, int aeMark) : eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
            {
                if (eMark == 0)
                    FUN_141d6d8d0(pWorld);
            }
        }
        else
        {
            pWorld = 0;
            eMark = 2;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
        {
            if (eMark == 0)
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
        }
    }
};

namespace CameraCaster
{
    bool CastRay(bhkWorld* apWorld, const NiPoint3& arFrom, NiPoint3& arTo)
    {
        bool bHit = false;
        if (apWorld)
        {
            hkVector4f fromHk;
            fromHk(0) = arFrom.x * DAT_145a58970;
            fromHk(1) = arFrom.y * DAT_145a58970;
            fromHk(2) = arFrom.z * DAT_145a58970;
            fromHk(3) = 0.0f;
            hkVector4f toHk;
            toHk(0) = arTo.x * DAT_145a58970;
            toHk(1) = arTo.y * DAT_145a58970;
            toHk(2) = arTo.z * DAT_145a58970;
            toHk(3) = 0.0f;
            hknpRayCastQuery rayCastQuery(fromHk, toHk);

            unsigned __int64 collideAgainstLayers = DAT_1458e0ad8->iLayerFlagA[39] & 0xfffffffdbfffffffui64;

            hknpBSCustomCollisionFilter customFilter;
            customFilter.CollideAgainstLayers = collideAgainstLayers;
            customFilter.CustomFilter.uiFilter = 0x90000;
            rayCastQuery.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
            rayCastQuery.m_filter = &customFilter;

            AllocationTagScope tagScope(0x33);
            bhkAutoWorldMark worldMark(apWorld, 0);

            hknpClosestHitCollector col;
            apWorld->spWorldNP->castRay(rayCastQuery, &col);

            bHit = col.hasHit();
            if (bHit)
            {
                float x = col.m_hit.m_position.getComponent(0).getReal();
                arTo.x = x * fHk2BSScaleSC;
                float y = col.m_hit.m_position.getComponent(1).getReal();
                arTo.y = y * fHk2BSScaleSC;
                float z = col.m_hit.m_position.getComponent(2).getReal();
                arTo.z = z * fHk2BSScaleSC;
            }
        }
        return bHit;
    }
}
}   // namespace f4m_140822d90
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

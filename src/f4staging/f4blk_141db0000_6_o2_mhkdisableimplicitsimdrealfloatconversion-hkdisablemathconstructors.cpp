// src/f4staging/f4blk_141db0000_6_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141db6bc0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141db6bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpCollisionQueryCollector;
struct hknpRayCastQuery;
class hknpWorld;
class hknpBSWorld;

class hknpWorld
{
public:
    void castRay(const hknpRayCastQuery& arQuery, hknpCollisionQueryCollector* apCollector) const;
};

class hknpBSWorld : public hknpWorld
{
public:
    char _pad0[0x6d0];
    void* m_userData;
};

extern void FUN_141d6d8d0(hknpBSWorld* apWorld);
extern void FUN_141d6d8f0(hknpBSWorld* apWorld);
extern void FUN_141d6d8b0(hknpBSWorld* apWorld);

// The query-side pointer stored in the world's user data.
struct hknpBSWorldUserData
{
    char _pad0[0x60];
    hknpBSWorld* m_world;
};

struct hknpBodyInfo
{
    int m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned int m_shapeKey;
    unsigned int m_shapeCollisionFilterInfo;
    unsigned long long m_shapeUserData;
};

struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    hknpBodyInfo m_queryBodyInfo;
    hknpBodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

struct hknpRagdollPenetrationHitCollector
{
    void** __vftable;
    unsigned int m_hints;
    char _pad1[4];
    hkVector4f m_earlyOutThreshold;
    hknpCollisionResult m_hit;
    bool m_hasHit;
    char _pad3[15];
    hknpBSWorld* rWorld;
};

extern const hkVector4f DAT_143828670;
extern const float DAT_142cbf224;
extern void* DAT_142e435d8[];
extern __declspec(thread) unsigned char DAT_146a8d539;

// src: PC_PDB_2019 0x141db6bc0
bool CastRay(hknpBSWorld const& arWorld, hknpRayCastQuery const& arQuery, hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    hknpRagdollPenetrationHitCollector rayCollector;
    rayCollector.m_earlyOutThreshold = DAT_143828670;
    rayCollector.__vftable = DAT_142e435d8;
    rayCollector.m_hit.m_fraction = DAT_142cbf224;
    rayCollector.m_hit.m_position.setZero();
    rayCollector.m_hit.m_normal.setZero();
    rayCollector.m_hints = 0;
    rayCollector.rWorld = (hknpBSWorld*)&arWorld;
    rayCollector.m_hit.m_queryType = 0;
    rayCollector.m_hit.m_hitResult = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hasHit = false;

    int access = 0;
    hknpBSWorld* world;
    void* userData = &arWorld ? arWorld.m_userData : nullptr;
    if (DAT_146a8d539 == 0)
    {
        if (userData != nullptr)
        {
            world = ((hknpBSWorldUserData*)userData)->m_world;
            if (world != nullptr)
                FUN_141d6d8d0(world);
        }
        else
        {
            world = nullptr;
        }
    }
    else
    {
        world = nullptr;
        access = 2;
    }

    arWorld.castRay(arQuery, (hknpCollisionQueryCollector*)&rayCollector);

    if (world != nullptr)
    {
        if (access == 0)
            FUN_141d6d8f0(world);
        else
            FUN_141d6d8b0(world);
    }

    if (rayCollector.m_hasHit)
    {
        arHitPointWS = rayCollector.m_hit.m_position;
        arHitNormalWS = rayCollector.m_hit.m_normal;
        return true;
    }
    return false;
}
}   // namespace f4m_141db6bc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

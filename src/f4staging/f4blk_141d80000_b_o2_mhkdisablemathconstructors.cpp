// src/f4staging/f4blk_141d80000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d8b6f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d8b6f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}

struct hknpQueryFilterData
{
    unsigned short m_materialId;
    unsigned short m_pad2;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char m_data[0x10];
};

struct hknpBody
{
    char m_pad0[0x44];
    unsigned int m_collisionFilterInfo;
    char m_pad48[0x90 - 0x48];
};

struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

    __forceinline bool IsCollisionEnabled(unsigned int auiFilterA, unsigned int auiFilterB) const
    {
        CFilter filter = SelectFilter(auiFilterA, auiFilterB);
        if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
        {
            unsigned int uiGroup = filter.GetGroup();
            if (!uiGroup)
                return true;
            if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
                return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
        }
        return false;
    }

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b6f0
int hknpBSCustomCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* pOut = pairs;
    hknpBodyIdPair* pIn = pairs;
    for (int i = 0; i < numPairs; ++i, ++pIn)
    {
        const hknpBody& bodyA = world.getBody(pIn->m_bodyA);
        const hknpBody& bodyB = world.getBody(pIn->m_bodyB);
        if (IsCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo))
        {
            *pOut = *pIn;
            ++pOut;
        }
    }
    return (int)(pOut - pairs);
}
}   // namespace f4m_141d8b6f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

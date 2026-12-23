// src/f4staging/f4blk_141760000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14176e300
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14176e300 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    char m_pad0[0x40];
    unsigned int m_flags;               // +0x40
    char m_pad44[0x6c - 0x44];
    unsigned int m_broadPhaseId;        // +0x6c
    char m_pad70[0x90 - 0x70];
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

class hknpCollisionCacheManager
{
public:
    static void filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair, hkContainerHeapAllocator>& pairs);
};

// src: PC_PDB_2019 0x14176e300
void hknpCollisionCacheManager::filterBodyPairs(hknpWorld* world, hkArray<hknpBodyIdPair, hkContainerHeapAllocator>& pairs)
{
    int numOut = 0;
    const int numPairs = pairs.getSize();
    for (int i = 0; i < numPairs; i++)
    {
        const hknpBodyIdPair& pair = pairs[i];
        const hknpBody& bodyA = world->getBody(pair.m_bodyA);
        if (bodyA.isValid() && bodyA.isAddedToWorld())
        {
            const hknpBody& bodyB = world->getBody(pair.m_bodyB);
            if (bodyB.isValid() && bodyB.isAddedToWorld())
            {
                pairs[numOut++] = pair;
            }
        }
    }
    pairs.setSize(numOut);
}
}   // namespace f4m_14176e300
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

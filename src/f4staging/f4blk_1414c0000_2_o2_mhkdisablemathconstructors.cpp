// src/f4staging/f4blk_1414c0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414c2320
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c2320 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    char m_data[0x10];
};

struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteGuard
{
    __forceinline WriteGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireWriteAccess(); }
    __forceinline ~WriteGuard() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    char m_pad0[0x60];
    hknpBodyId m_id;                        // +0x60
    hknpBodyId m_nextAttachedBodyId;        // +0x64
    hknpMotionId m_motionId;                // +0x68
    unsigned int m_broadPhaseId;            // +0x6c
    char m_pad70[0x90 - 0x70];
};

class hknpMotion
{
public:
    char m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;       // +0x28
    char m_pad2c[0x80 - 0x2c];
};

class hknpMotionManager
{
public:
    void markMotionForDeletion(hknpMotionId id);

    char m_pad0[0x8];
    hkArray<hknpMotion> m_motions;          // +0x08
};

class hknpWorld;

template <class P0, class P1>
class hkSignal2
{
public:
    void fire(P0 p0, P1 p1);
    char m_data[0x8];
};

class hknpWorld
{
public:
    void removeBodyFromMotion(hknpBody* body);

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }
    __forceinline hknpMotion& accessMotion(hknpMotionId motionId)
    {
        WriteGuard guard(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;             // +0x20
    char m_pad30[0xd8 - 0x30];
    hknpMotionManager m_motionManager;      // +0xd8
    char m_padf0[0x508 - 0xf0];
    hkSignal2<hknpWorld*, hknpMotionId> m_motionDestroyedSignal;   // +0x508
    char m_pad510[0x690 - 0x510];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // +0x690
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414c2320
void hknpWorld::removeBodyFromMotion(hknpBody* body)
{
    if (body->isAddedToWorld())
        getBody(body->m_id);

    const hknpBodyId bodyId = body->m_id;
    const hknpMotionId motionId = body->m_motionId;
    hknpMotion& motion = accessMotion(motionId);

    if (body->m_nextAttachedBodyId.value() == bodyId.value())
    {
        m_motionDestroyedSignal.fire(this, motionId);
        m_motionManager.markMotionForDeletion(motionId);
    }
    else
    {
        hknpBodyId prevId = body->m_nextAttachedBodyId;
        while (m_bodies[prevId.value()].m_nextAttachedBodyId.value() != bodyId.value())
            prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;

        hknpBody* prev = &m_bodies[prevId.value()];
        if (prev == body)
        {
            motion.m_firstAttachedBodyId.m_value = 0x7fffffff;
        }
        else
        {
            prev->m_nextAttachedBodyId = body->m_nextAttachedBodyId;
            motion.m_firstAttachedBodyId = prevId;
        }
        body->m_nextAttachedBodyId = bodyId;
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(body->m_motionId);
    }
    body->m_motionId.m_value = 0x7fffffff;
}
}   // namespace f4m_1414c2320
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

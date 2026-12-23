// src/f4staging/f4blk_141d60000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d6d330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d6d330 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpBroadPhaseIdDiscriminant;
typedef hkHandle<hkUint32, 0xffffffff, hknpBroadPhaseIdDiscriminant> hknpBroadPhaseId;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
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
    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x6c - 0x44];
    hknpBroadPhaseId m_broadPhaseId;
    char m_pad70[0x90 - 0x70];

    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId.value() + 1 != 0; }
};

struct ReadAccessGuard
{
    __forceinline ReadAccessGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadAccessGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return bodyId.value() != 0x7fffffff && bodyId.value() < (hkUint32)m_bodies.getCapacity() &&
            m_bodies[bodyId.value()].isValid();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId)
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return isBodyValid(bodyId) && m_bodies[bodyId.value()].isAddedToWorld();
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    char m_pad6a0[0x6d0 - 0x6a0];
};

class hknpBSWorld : public hknpWorld
{
public:
    void activateBody(hknpBodyId aBodyId);
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x141d6d330
void hknpBSWorld::activateBody(hknpBodyId aBodyId)
{
    hkBool32 bAdded = isBodyAdded(aBodyId);
    if (bAdded)
        hknpWorld::activateBody(aBodyId);
    else
        deferActivationForPendingBody(aBodyId);
}
}   // namespace f4m_141d6d330
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

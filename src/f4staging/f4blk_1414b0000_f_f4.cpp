// src/f4staging/f4blk_1414b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414bfea0
namespace f4m_1414bfea0 {
struct hknpMotionId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_c8[0xc8];
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    void markMotionForDeletion(hknpMotionId motionId);
};

template <typename A, typename B>
struct hkSignal2
{
    void fire(A a, B b);
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    unsigned char m_mid[0x508 - 0x10 - sizeof(hknpBodyManager) - sizeof(hknpMotionManager)];
    hkSignal2<hknpWorld*, hknpMotionId> m_motionDestroyedSignal;
    unsigned char m_mid2[0x690 - 0x508 - sizeof(hkSignal2<hknpWorld*, hknpMotionId>)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void destroyMotions(hknpMotionId* ids, int numIds);
};

// src: PC_PDB_2019 0x1414bfea0
void hknpWorld::destroyMotions(hknpMotionId* ids, int numIds)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    for (int i = 0; i < numIds; ++i)
    {
        hknpMotionId motionId = ids[i];
        m_motionDestroyedSignal.fire(this, motionId);
        m_motionManager.markMotionForDeletion(motionId);
    }
}
}   // namespace f4m_1414bfea0

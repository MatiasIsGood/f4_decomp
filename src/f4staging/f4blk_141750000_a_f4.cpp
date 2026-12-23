// src/f4staging/f4blk_141750000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14175a0d0
namespace f4m_14175a0d0 {
struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    unsigned char m_data[128];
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

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    unsigned char m_pad10_d8[0xd8 - 0x10];
    hknpMotionManager m_motionManager;
    unsigned char m_padE8_690[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x14175a0d0
hknpMotion& hknpWorld::accessMotion(hknpMotionId motionId)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace f4m_14175a0d0

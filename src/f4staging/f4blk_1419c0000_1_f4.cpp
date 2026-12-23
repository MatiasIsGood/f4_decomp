// src/f4staging/f4blk_1419c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419c10c0
namespace f4m_1419c10c0 {
struct hknpConstraintId
{
    unsigned int m_value;
};

struct hknpConstraint
{
    unsigned char m_padding00_16[0x16];
    unsigned char m_flags;
    unsigned char m_padding17_38[0x38 - 0x17];
};

class hknpConstraintManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpConstraint* m_constraints;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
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

class hknpWorld
{
public:
    unsigned char m_padding00_120[0x120];
    hknpConstraintManager m_constraintManager;
    unsigned char m_padding128_690[0x690 - 0x120 - sizeof(hknpConstraintManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    bool isConstraintEnabled(hknpConstraintId constraintId) const;
};

// src: PC_PDB_2019 0x1419c10c0
bool hknpWorld::isConstraintEnabled(hknpConstraintId constraintId) const
{
    bool enabled;
    const hknpConstraint* constraint;
    {
        hknpReadAccessGuard guard1(m_threadSafetyCheck);
        {
            hknpReadAccessGuard guard2(m_threadSafetyCheck);
            {
                hknpReadAccessGuard guard3(m_threadSafetyCheck);
            }
            constraint = &m_constraintManager.m_constraints[constraintId.m_value];
        }
        enabled = !((constraint->m_flags >> 2) & 1);
    }
    return enabled;
}
}   // namespace f4m_1419c10c0

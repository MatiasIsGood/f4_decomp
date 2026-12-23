// src/f4staging/f4blk_141d80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d84cc0
namespace f4m_141d84cc0 {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool operator==(const hknpBodyId& arOther) const
    {
        return m_serialAndIndex == arOther.m_serialAndIndex;
    }
};

struct hknpConstraintIdDiscriminant
{
};

typedef hkHandle<unsigned int, 0x7FFFFFFFu, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpActivationMode
{
    enum Enum
    {
        DONT_ACTIVATE = 0,
        ACTIVATE = 1
    };
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;

        explicit ReadAccess(hknpThreadSafetyCheck& arCheck) : m_check(arCheck)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess()
        {
            m_check.releaseReadAccess();
        }
    };

    uint8_t aState[0x10];
};

struct hknpConstraint
{
    enum Flags
    {
        FLAG_IS_DISABLED = 0x04
    };

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    uint8_t aConstraintMid[0x0E];
    uint8_t m_flags;
    uint8_t aConstraintTail[0x21];
};

class hknpWorld
{
public:
    void disableConstraint(hknpConstraintId aId);
    void removeBodies(const hknpBodyId* apBodyIds, int aiNumBodies, hknpActivationMode::Enum aeMode);

    uint8_t aWorldHeader[0x128];
    hknpConstraint* m_constraints;
    uint8_t aWorldMid[0x560];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpPhysicsSystemData;

class hknpPhysicsSystem
{
public:
    uint8_t aSystemHeader[0x18];
    hknpWorld* getWorld() const { return m_world; }
    hknpWorld* m_world;
    uint8_t aSystemMid[0x10];
    hkArray<hknpConstraintId, hkContainerHeapAllocator> m_constraints;
};

class NiObject : public NiRefObject
{
};

class bhkPhysicsSystem : public NiObject
{
public:
    virtual bool RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId>& arBodyIdA);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d84cc0
bool bhkPhysicsSystem::RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId>& arBodyIdA)
{
    if (!spSystemInstance || arBodyIdA.getSize() == 0)
    {
        return false;
    }

    for (int i = 0; i < spSystemInstance->m_constraints.getSize(); ++i)
    {
        const hknpConstraint* pConstraintA;
        {
            hknpWorld* pWorld = spSystemInstance->getWorld();
            hknpConstraintId kId = spSystemInstance->m_constraints[i];
            hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
            {
                hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
            }
            pConstraintA = &pWorld->m_constraints[kId.value()];
        }
        int iIndex = arBodyIdA.indexOf(pConstraintA->m_bodyIdA);
        if (iIndex == -1)
        {
            hknpWorld* pWorld = spSystemInstance->getWorld();
            hknpConstraintId kId = spSystemInstance->m_constraints[i];
            const hknpConstraint* pConstraint;
            {
                hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
                {
                    hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
                }
                pConstraint = &pWorld->m_constraints[kId.value()];
            }
            iIndex = arBodyIdA.indexOf(pConstraint->m_bodyIdB);
        }
        if (iIndex != -1)
        {
            bool bEnabled;
            {
                hknpWorld* pWorld = spSystemInstance->getWorld();
                hknpConstraintId kId = spSystemInstance->m_constraints[i];
                hknpThreadSafetyCheck::ReadAccess kAccess(pWorld->m_threadSafetyCheck);
                const hknpConstraint* pConstraint;
                {
                    hknpThreadSafetyCheck::ReadAccess kOuter(pWorld->m_threadSafetyCheck);
                    {
                        hknpThreadSafetyCheck::ReadAccess kInner(pWorld->m_threadSafetyCheck);
                    }
                    pConstraint = &pWorld->m_constraints[kId.value()];
                }
                bEnabled = (pConstraint->m_flags & hknpConstraint::FLAG_IS_DISABLED) == 0;
            }
            if (bEnabled)
            {
                spSystemInstance->getWorld()->disableConstraint(spSystemInstance->m_constraints[i]);
            }
        }
    }

    spSystemInstance->getWorld()->removeBodies(arBodyIdA.begin(), arBodyIdA.getSize(), hknpActivationMode::ACTIVATE);
    return true;
}
}   // namespace f4m_141d84cc0

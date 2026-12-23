// src/f4staging/f4blk_141dc0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dc7b90
namespace f4m_141dc7b90 {
class bhkWorld;
class hknpAllHitsCollector;

class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime;       // 00
    hkPadSpu<float> m_endTime;         // 04
    hkPadSpu<float> m_deltaTime;       // 08
    hkPadSpu<float> m_invDeltaTime;    // 0C
};

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint8 m_data[0x28];
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    const hkVector4f& getGravity()
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_gravity;
    }

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead

    hkUint8 pad000[0x5b0];
    hkVector4f m_gravity;                       // 5B0
    hkUint8 pad5c0[0x690 - 0x5c0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
    hkUint8 pad6b8[0x6d0 - 0x6b8];
    bhkWorld* pbhkWorld;                        // 6D0
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                {
                    if (eType == kRead)
                        pWorld->FUN_141d6d8d0();
                    else
                        pWorld->FUN_141d6d890();
                }
            }
            else
                pWorld = 0;
        }
        else
        {
            eType = kNone;
            pWorld = 0;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpAllHitsCollector
{
public:
    virtual ~hknpAllHitsCollector();
};

class bhkCharacterPointCollector : public hknpAllHitsCollector
{
public:
    bhkCharacterPointCollector(hknpBodyId aBodyId, bhkWorld* apWorld, bhkCharacterPointCollector* apIgnoredCollector);
    virtual ~bhkCharacterPointCollector();
    void handleCollisions();

    hkUint8 pad008[0x400 - 0x8];
    bhkWorld* pWorld;   // 400
    hkUint8 pad408[0x420 - 0x408];
};

class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct ObjectInteraction;

    void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector,
        hknpAllHitsCollector& startPointCollector, hkArray<ObjectInteraction, hkContainerHeapAllocator>* objectInteractionsOut);

    hkUint8 pad10[0x30 - 0x10];
    hknpBodyId m_bodyId;   // 30
};

class NiObject
{
public:
    void* vtbl;          // 00
    hkUint32 uiRefCount; // 08
};

class bhkCharacterProxy : public NiObject
{
public:
    void Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut);
    hknpBSWorld* FUN_141e1d040();   // GethknpBSWorldRw

    hkRefPtr<hkReferencedObject> spProxyNP;                        // 10
    hkUint8 pad18[0x20 - 0x18];
    bhkCharacterPointCollector m_ignoredCollisionStartCollector;   // 20
};

// src: PC_PDB_2019 0x141dc7b90
void bhkCharacterProxy::Integrate(hkStepInfo& arInfo, hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>* apObjectInteractionsOut)
{
    hknpCharacterProxy* pProxy = static_cast<hknpCharacterProxy*>(spProxyNP.val());
    if (pProxy)
    {
        hknpBSWorld* pBSWorld = FUN_141e1d040();
        bhkWorld* pWorld = pBSWorld ? pBSWorld->pbhkWorld : 0;
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        bhkCharacterPointCollector castCollector(pProxy->m_bodyId, pWorld, &m_ignoredCollisionStartCollector);
        m_ignoredCollisionStartCollector.pWorld = pWorld;
        pProxy->integrateWithCollectors(arInfo, FUN_141e1d040()->getGravity(), castCollector, m_ignoredCollisionStartCollector, apObjectInteractionsOut);
        m_ignoredCollisionStartCollector.handleCollisions();
        m_ignoredCollisionStartCollector.pWorld = 0;
    }
}
}   // namespace f4m_141dc7b90

// src/f4staging/f4blk_141770000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417733c0
namespace f4m_1417733c0 {
class hkSecondaryCommandDispatcher : public hkReferencedObject {};
class hknpThreadSafetyCheck {public:void acquireReadAccess();void releaseReadAccess();};
class WorldReadAccess {hknpThreadSafetyCheck* check;public:WorldReadAccess(hknpThreadSafetyCheck& value) : check(&value) {check->acquireReadAccess();}~WorldReadAccess() {check->releaseReadAccess();}};
class hknpBody;
struct hknpBodyManager {unsigned char prefix[16];hkArray<hknpBody> m_bodies;};
class hknpWorld
{
    unsigned char prefix[16];
    hknpBodyManager m_bodyManager;
    unsigned char other[1632];
    hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    int getBodyCapacity() {WorldReadAccess guard(m_threadSafetyCheck);return m_bodyManager.m_bodies.getCapacity();}
};
class hknpSolverData;
class hknpSimulationThreadContext;
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
    struct Entry {unsigned short m_nextEntry,m_eventType;void* m_signal;};
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry> m_entryPool;
    hkArray<unsigned short> m_bodyToEntryMap;
public:
    hknpEventDispatcher(hknpWorld* world);
    virtual ~hknpEventDispatcher();
};
// src: PC_PDB_2019 0x1417733c0
hknpEventDispatcher::hknpEventDispatcher(hknpWorld* world)
{
    m_solverData=0;
    m_simulationThreadContext=0;
    m_commandWriter=0;
    m_world=world;
    m_firstFreeElement=0xffff;
    m_entryPool.reserve(256);
    m_bodyToEntryMap.setSize(m_world->getBodyCapacity(),static_cast<unsigned short>(0xffff));
}



}   // namespace f4m_1417733c0

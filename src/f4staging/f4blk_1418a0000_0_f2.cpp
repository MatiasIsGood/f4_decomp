// src/f4staging/f4blk_1418a0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418a0100
namespace f4m_1418a0100 {
class hkbGeneratorSyncInfo
{
public:
    struct SyncPoint
    {
        int m_id;
        float m_time;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
};

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
struct hkbNodeChildInfo;
class hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, hkbEvent);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*>&);
    virtual void getActiveEvents(hkPointerMap<int, bool>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>&) const;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext&, const hkbGeneratorOutput**, hkbGeneratorOutput&, float) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext&);
    virtual void setLocalTime(const hkbContext&, float);
    virtual void startEcho(float);
    virtual void preUpdate(const hkbContext&, float);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>&, const hkbContext&);
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone() = 0;
    virtual float getBlendInDuration() const = 0;
};

class hkbStateMachine
{
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo& syncInfo, hkbTransitionEffect* transition) const;
};

// src: PC_PDB_2019 0x1418a0100
bool hkbStateMachine::isTransitionInAbutmentRange(const hkbGeneratorSyncInfo& syncInfo,
                                                  hkbTransitionEffect* transition) const
{
    if (syncInfo.m_duration != 0.0f)
    {
        const float blendInDuration = transition ? transition->getBlendInDuration() : 0.0f;
        return syncInfo.m_duration - blendInDuration <= syncInfo.m_localTime;
    }
    return true;
}
}   // namespace f4m_1418a0100

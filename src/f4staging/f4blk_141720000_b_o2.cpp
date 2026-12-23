// src/f4staging/f4blk_141720000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14172b210
namespace f4m_14172b210 {
struct hkbGenerator
{
    char data[8];
};

class hkbNode
{
public:
    char data[8];
};

struct hkbBehaviorGraph;

struct hkbCharacter
{
    char data[0x80];
    hkbBehaviorGraph* behavior;
};

struct hkbBehaviorGraph
{
    char data[0x110];
    void* wildcardFlags;
    char data2[0x178 - 0x118];
    void* field178;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    char rest[96 - 24];
};

struct hkArray
{
    void* data;
    int size;
    int capacity;
};

struct StateInfo
{
    char data[0x58];
    hkbGenerator* clip;
};

class hkbStateMachine
{
public:
    char data[0xa8];
    int m_startStateId;
    char data2[0xc6 - 0xac];
    char m_startStateMode;
    char data3[0xd0 - 0xc7];
    hkArray m_states;
    char rest[328 - 0xe0];

public:
    int getStateIndex(int stateId) const;

private:
    int getStartStateId(const hkbContext& context);
    friend hkbGenerator* FUN_14172b210(hkbStateMachine&, const hkbContext&, bool, int);
};

namespace BShkbUtils
{
    void CopyVariablesToMembersToNode(hkbNode& node, const hkbContext& context);
}

// src: PC_PDB_2019 0x14172b210
hkbGenerator* FUN_14172b210(hkbStateMachine& arStateMachine, const hkbContext& arContext,
                            bool abInitiallyInactive, int aiStartStateID)
{
    hkbStateMachine* machine = &arStateMachine;
    const hkbContext* context = &arContext;
    int stateId = aiStartStateID;

    if (aiStartStateID == -1 && arStateMachine.m_states.size > 0)
    {
        stateId = arStateMachine.m_startStateId;
        if (!abInitiallyInactive)
            BShkbUtils::CopyVariablesToMembersToNode((hkbNode&)arStateMachine, arContext);

        if (arStateMachine.m_startStateMode == 1)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior;
            hkbBehaviorGraph* graph = root ? root : arContext.m_character->behavior;
            if (!graph)
                goto foundState;
            if (!root)
                root = arContext.m_character->behavior;
            if (!root->wildcardFlags)
                goto foundState;
            hkbBehaviorGraph* behavior = arContext.m_behavior;
            if (!behavior)
                goto foundState;
            if (!behavior->field178)
                goto foundState;
        }
        stateId = arStateMachine.getStartStateId(arContext);
    }

foundState:
    int index = arStateMachine.getStateIndex(stateId);
    if (index < 0 || index >= arStateMachine.m_states.size)
        return nullptr;

    index = arStateMachine.getStateIndex(stateId);
    StateInfo* info = ((StateInfo**)arStateMachine.m_states.data)[index];
    hkbGenerator* clip = info->clip;
    return clip ? clip : nullptr;
}
}   // namespace f4m_14172b210

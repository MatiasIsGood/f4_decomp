// src/f4staging/f4blk_1411f0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1411f2280
namespace f4m_1411f2280 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingRequest
{
public:
    BSPathingRequest();
    virtual ~BSPathingRequest();

    char requestState[0x138];
};

struct CombatPathingGoalRange
{
    CombatPathingGoalRange() : fMinGoalDistance(FLT_MAX), fMaxGoalDistance(FLT_MAX) {}

    float fMinGoalDistance;
    float fMaxGoalDistance;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest() : pCombatController(0), uiPathFlags(0), pSearchPolicy(0), pGoalPolicy(0) {}
    virtual ~CombatPathingRequest();

    void* pCombatController;
    unsigned int uiPathFlags;
    CombatPathingGoalRange GoalRange;
    void* pSearchPolicy;
    void* pGoalPolicy;
};

struct CombatPathingLocationWeightedGoal;
struct BSFastNavmeshTriLocation;

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    CombatPathingRequestMultiGoal();
    virtual ~CombatPathingRequestMultiGoal();

    BSTArray<CombatPathingLocationWeightedGoal> GoalArray;
    BSTArray<BSFastNavmeshTriLocation> GoalLocationArray;
    unsigned int uiChosenGoal;
};

// src: PC_PDB_2019 0x1411f2280
CombatPathingRequestMultiGoal::CombatPathingRequestMultiGoal() : uiChosenGoal(0xFFFFFFFF)
{
}
}   // namespace f4m_1411f2280

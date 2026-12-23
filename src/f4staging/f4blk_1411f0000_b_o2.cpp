// src/f4staging/f4blk_1411f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411fbad0
namespace f4m_1411fbad0 {
class CombatUtilities {
public:
    template <class A, class B, class C>
    static bool CheckDistanceCloser(const A& a, const B& b, const C& c);
};

struct BSFastNavmeshTriLocationOwner {
    virtual void unused0();
    virtual unsigned int GetNavmeshID();
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned int uiPad08;
    unsigned int uiPad0C;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_None = 0,
        RESULT_Unchanged = 1,
        RESULT_Changed = 2,
    };
};

class CombatNavmeshSearchNode {
public:
    BSFastNavmeshTriLocationOwner* pNavmesh;
    unsigned short usTriangle;
};

struct GoalLocation {
    unsigned int uiKey;
    float fValue;
    NiPoint3 kPoint;
};

struct GoalLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    GoalLocation& operator[](unsigned int i) { return static_cast<GoalLocation*>(data)[i]; }
};

class CombatPathingGoalPolicyFollow {
public:
    char unused00[40];
    unsigned int hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    GoalLocationArray kGoalLocations;
    unsigned int uiDesiredGoalIndex;
    unsigned int uiCurrentGoalIndex;

    static int CompareKeys(unsigned int a, unsigned int b) {
        return a > b ? 1 : (a < b ? -1 : 0);
    }
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode);
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFollow::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    int result = 0;
    unsigned int key = (arNode.pNavmesh->GetNavmeshID() << 16) | arNode.usTriangle;
    int found = -1;
    bool hit = false;
    if (kGoalLocations.size == 0) {
        found = 0;
    } else {
        int hi = kGoalLocations.size - 1;
        int lo = 0;
        while (lo <= hi && found == -1) {
            unsigned int k = kGoalLocations[lo + ((hi - lo) >> 1)].uiKey;
            int mid = lo + ((hi - lo) >> 1);
            int compare = CompareKeys(key, k);
            if (compare > 0) {
                lo = mid + 1;
            } else if (compare < 0) {
                hi = mid - 1;
            } else {
                found = mid;
                hit = true;
            }
        }
        if (found == -1)
            found = lo;
    }
    unsigned int index = hit ? found : 0xFFFFFFFFu;
    if (index != 0xFFFFFFFFu) {
        unsigned int desired = uiDesiredGoalIndex;
        if (index == desired
            || uiCurrentGoalIndex == 0xFFFFFFFF
            || CombatUtilities::CheckDistanceCloser(kGoalLocations[index].kPoint, kGoalLocations[uiCurrentGoalIndex].kPoint, kGoalLocations[desired].kPoint)) {
            uiCurrentGoalIndex = index;
            result = (index != desired) + 1;
        }
    }
    return (CombatPathingGoalPolicy::RESULT)result;
}
}   // namespace f4m_1411fbad0

// @f4 0x1411fbdf0
namespace f4m_1411fbdf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    float m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj48
{
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d7ad48[];
Object3* FUN_140d89690(void*, void*, Object2*);

void* FUN_1411fbdf0(Object* apArg1, void* apArg2, Object2* apArg3, float apArg4, float apArg5, float apArg6)
{
    StackObj48 tmp;
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m0 = DAT_142d7ad48;
    (&apArg1->m10)[0] = 0;
    apArg1->m14 = apArg3->m0;
    apArg1->m18 = apArg3->m4;
    (&apArg1->m1c)[0] = apArg3->m8;
    apArg1->m2c = 0;
    apArg1->m20 = apArg4;
    apArg1->m24 = apArg5;
    apArg1->m28 = apArg6;
    apArg1->m10 = (FUN_140d89690(apArg2, &tmp, apArg3))->m0;
    return apArg1;
}
}   // namespace f4m_1411fbdf0

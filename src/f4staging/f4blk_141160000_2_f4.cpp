// src/f4staging/f4blk_141160000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1411620f0
namespace f4m_1411620f0 {
void FUN_1410cb900(void* node);

struct __declspec(novtable) CombatBehaviorTreeNode {
    virtual void Run() = 0;
    char data[0x20];
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
};

class CombatBehaviorCastConcentrationSpell;

template <class T, class P>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode {
    P param;
    CombatBehaviorTreeNodeObject1(const P& p) : param(p) {}
    virtual void Run();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* guard);

CombatBehaviorTreeNode* FUN_1411620f0(const bool* param)
{
    typedef CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool> Node;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x30, 0, false);
    return mem ? new (mem) Node(*param) : 0;
}
}   // namespace f4m_1411620f0

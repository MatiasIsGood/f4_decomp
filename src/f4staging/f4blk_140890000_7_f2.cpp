// src/f4staging/f4blk_140890000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408977a0
namespace f4m_1408977a0 {
class CombatBehaviorGunFire;
extern void FUN_14088f500(CombatBehaviorGunFire*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    unsigned char executionState[0x110];
    unsigned currentOffset;
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGunBurstFire {
public:
    unsigned char state[12];
    float burstTime;
    unsigned char timingState[8];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

extern const float DAT_142c4b1f4;

template <>
// src: PC_PDB_2019 0x1408977a0
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Exit(CombatBehaviorThread* apThread) const {
    CombatBehaviorGunBurstFire* behavior = reinterpret_cast<CombatBehaviorGunBurstFire*>(
        apThread->stack.pBuffer + apThread->currentOffset);
    if (behavior->burstTime > DAT_142c4b1f4) {
        BehaviorCursor current = DAT_146a8c8f0->GetCurrent();
        BehaviorFrames* frames = current.frames;
        BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
        FUN_14088f500(reinterpret_cast<CombatBehaviorGunFire*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    }
    apThread->stack.uiSize -= sizeof(CombatBehaviorGunBurstFire);
}
}   // namespace f4m_1408977a0

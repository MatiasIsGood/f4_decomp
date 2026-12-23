// src/f4staging/f4blk_1410f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410fb200
namespace f4m_1410fb200 {
struct CombatContext;
struct CombatProcedure
{
    virtual void Initialize();
    virtual void Start();
    virtual void Stop();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update();

    uint32_t procedureId;
    uint32_t flags;
    uint32_t elapsedTime;
    uint32_t status;
};

struct CombatTask
{
    CombatProcedure* procedure;
};

extern __declspec(thread) CombatContext* DAT_146a8c8f0;
bool FUN_1410bf000(CombatTask* task);
void FUN_1410c7fd0(CombatContext* context, bool reset);
void FUN_1410c7be0(CombatContext* context);

void FUN_1410fb200(CombatTask* task)
{
    const uint32_t finished = 6;
    task->procedure->Update();
    if (!memcmp(&task->procedure->status, &finished, sizeof(finished)))
    {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        return FUN_1410c7be0(context);
    }

    if (task->procedure->status - 1 > 3 || FUN_1410bf000(task))
        return FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410fb200

// @f4 0x1410fb2c0
namespace f4m_1410fb2c0 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release)
struct Res1410fb2c0 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder1410fb2c0 {
    Res1410fb2c0* ptr;   // +0x00
};

extern "C" Res1410fb2c0* FUN_14108b190(Res1410fb2c0*);

void FUN_1410fb2c0(Holder1410fb2c0* self, Res1410fb2c0* p)
{
    Res1410fb2c0* np = FUN_14108b190(p);
    Res1410fb2c0* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_1410fb2c0

// @f4 0x1410fb350
namespace f4m_1410fb350 {
struct Node_1410fb350
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410fb350* a_node, Node_1410fb350* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1410fb350
{
    Node_1410fb350* node;
};

uint32_t FUN_1410fb350(NodeRef_1410fb350* a_this, Node_1410fb350* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410fb350

// @f4 0x1410fb3c0
namespace f4m_1410fb3c0 {
struct Condition
{
    uint16_t operation;
    uint8_t valueType;
    uint8_t flags;
};

typedef uint8_t (*ConditionTest)(const Condition* condition, const Condition* operand);
extern ConditionTest** DAT_145a5cf50;

struct ConditionVisitor
{
    const Condition* operand;
    uint32_t FUN_1410fb3c0(const Condition* condition);
};

uint32_t ConditionVisitor::FUN_1410fb3c0(const Condition* condition)
{
    if (!(condition->flags & 0x80))
    {
        const Condition* input = operand;
        const uint8_t result = DAT_145a5cf50[condition->valueType][input->valueType](condition, input);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410fb3c0

// @f4 0x1410fb430
namespace f4m_1410fb430 {
struct Value_1410fb430
{
    char pad00[2];
    uint8_t type;       // 0x02
    uint8_t flags;      // 0x03: bit 7 = comparable, bit 0 = result to match
};

typedef bool (*CompareFn_1410fb430)(Value_1410fb430* a, Value_1410fb430* b);

extern CompareFn_1410fb430** DAT_145a5cf50;     // [type of a][type of b]

int FUN_1410fb430(Value_1410fb430** other, Value_1410fb430* value)
{
    if (value->flags & 0x80)
    {
        Value_1410fb430* second = *other;
        bool result = DAT_145a5cf50[value->type][second->type](value, second);
        if (result != (bool)(value->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1410fb430

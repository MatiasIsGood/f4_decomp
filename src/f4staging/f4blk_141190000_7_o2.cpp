// src/f4staging/f4blk_141190000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411970c0
namespace f4m_1411970c0 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* DAT_146a8c8f0;

void FUN_1410c7fd0(CombatContext* context, bool flag);
void FUN_1410c7be0(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner1411970c0 {
    CombatTask* task;

    void FUN_1411970c0();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner1411970c0::FUN_1411970c0()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = DAT_146a8c8f0;
        FUN_1410c7fd0(context, true);
        FUN_1410c7be0(context);
    } else if (!task->IsRunning()) {
        FUN_1410c7be0(DAT_146a8c8f0);
    }
}
}   // namespace f4m_1411970c0

// @f4 0x141197170
namespace f4m_141197170 {
struct ObjectReader;

struct CombatObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long references;
};

struct CombatObjectReference
{
    CombatObject* object;
};

CombatObject* FUN_14108b190(ObjectReader* reader);

void FUN_141197170(CombatObjectReference* reference, ObjectReader* reader)
{
    CombatObject* replacement = FUN_14108b190(reader);
    CombatObject* previous = reference->object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        reference->object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            return previous->DeleteThis();
    }
}
}   // namespace f4m_141197170

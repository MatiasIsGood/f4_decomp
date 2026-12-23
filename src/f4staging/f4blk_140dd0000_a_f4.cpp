// src/f4staging/f4blk_140dd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140dda160
namespace f4m_140dda160 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class AIProcess;

struct AITimer {
    float expiration;
    AITimer() : expiration(-FLT_MAX) {}
};
struct ActorKnowledge
{
    char pad00[0x18];
    uint32_t state;     // 0x18
    AITimer timer;        // 0x1c
};

class Actor
{
public:
    char pad00[0x20];
    class Handle {
    public:
        virtual void Slot0();
        virtual void DeleteThis();
        volatile long count;
        void DecRefHandle()
        {
            if ((AtomicDecrement(&count) & 0x3ff) == 0)
                DeleteThis();
        }
    } handle;   // 0x20
    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;     // 0x300
};

struct ActorPointer {
    Actor* value;
    explicit ActorPointer(Actor* resolved) : value(resolved) {}
    ~ActorPointer() { if (value) value->handle.DecRefHandle(); }
};
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
bool FUN_140023740(uint32_t* handle, Actor** out);
// AIProcess::GetActorKnowledge
ActorKnowledge* FUN_140e46370(AIProcess* process, Actor* actor);
// AIProcess::ForceDetectionUpdate
void FUN_140e3ce50(AIProcess* process);

struct ActorHandleArray
{
    uint32_t* data;     // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10
};

class ClearActorCachedFightReactionFunctor
{
public:
    Actor* pActor;     // 0x00
};

class ProcessLists
{
public:
    char pad00[0x40];
    ActorHandleArray HighActorHandleArray;     // 0x40
    template <class T> void ForHighProcessArray(T& aVisitor) const;
};

template <>
// src: PC_PDB_2019 0x140dda160
void ProcessLists::ForHighProcessArray<ClearActorCachedFightReactionFunctor>(ClearActorCachedFightReactionFunctor& aVisitor) const
{
    for (uint32_t i = 0; i < HighActorHandleArray.size; ++i)
    {
        uint32_t actorHandle = HighActorHandleArray.data[i];
        Actor* resolved = 0;
        FUN_140023740(&actorHandle, &resolved);
        ActorPointer spactor(resolved);
        Actor* actor = spactor.value;
        if (actor)
        {
            if (actor->pCurrentProcess)
            {
                ActorKnowledge* knowledge = FUN_140e46370(actor->pCurrentProcess, aVisitor.pActor);
                if (knowledge)
                {
                    knowledge->state = 4;
                    knowledge->timer = AITimer();
                    FUN_140e3ce50(actor->pCurrentProcess);
                }
            }
        }
    }
}
}   // namespace f4m_140dda160

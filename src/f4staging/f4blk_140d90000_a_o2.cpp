// src/f4staging/f4blk_140d90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d9a020
namespace f4m_140d9a020 {
struct ActorProcess;
struct Actor;
struct ObjectReference;
struct ObjectHandle;

struct ActiveInteraction
{
    uint8_t interactionState[0x24];
    uint8_t type;
    uint8_t interactionData[0xb3];
    uint32_t participantCount;
};

struct ObjectReference
{
    uint8_t referenceState[0x28];
    uint32_t referenceCountAndFlags;
};

extern uint32_t DAT_1438cce04;
ActiveInteraction* FUN_140e2a710(ActorProcess* process);
void FUN_14000a8a0(ObjectHandle* handle, ObjectReference* reference);
void FUN_140f54d50(ActiveInteraction* interaction, const ObjectHandle& handle);
void FUN_140d892e0(Actor* actor, ActiveInteraction* interaction);

struct ObjectHandle
{
    uint32_t value;

    explicit ObjectHandle(ObjectReference* reference)
    {
        if (reference && !(reference->referenceCountAndFlags & 0x3ff))
            value = DAT_1438cce04;
        else
            FUN_14000a8a0(this, reference);
    }
};

struct ActorDispatch
{
    void (*baseMethods[0x100])();
    void (*endInteraction)(Actor*);
};

struct Actor
{
    ActorDispatch* methods;
    uint8_t actorState[0x2f8];
    ActorProcess* process;
    uint8_t processState[0x20];
    void* interactionController;

    ActiveInteraction* GetInteraction()
    {
        return process ? FUN_140e2a710(process) : 0;
    }

    void FUN_140d9a020(ObjectReference* reference);
};

void Actor::FUN_140d9a020(ObjectReference* reference)
{
    ActiveInteraction* current = GetInteraction();
    if (!current || current->type != 0x16)
        return;

    ActiveInteraction* interaction = GetInteraction();
    if (!interaction || !interaction->participantCount)
        return;

    {
        ObjectHandle handle(reference);
        FUN_140f54d50(interaction, handle);
    }
    if (!interaction->participantCount)
    {
        if (interactionController)
            return methods->endInteraction(this);
        FUN_140d892e0(this, 0);
    }
}
}   // namespace f4m_140d9a020

// @f4 0x140d9a110
namespace f4m_140d9a110 {
struct Part;
bool FUN_140e3d0a0(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140d9a110();
};

// Hands the part on when there is one.
bool Owner::FUN_140d9a110()
{
    if (part)
        return FUN_140e3d0a0(part);
    return false;
}
}   // namespace f4m_140d9a110

// @f4 0x140d9a130
namespace f4m_140d9a130 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e3d0c0(Part* part);

// Passes the part on when there is one.
void FUN_140d9a130(Owner* owner)
{
    if (owner->part)
        FUN_140e3d0c0(owner->part);
}
}   // namespace f4m_140d9a130

// @f4 0x140d9a150
namespace f4m_140d9a150 {
void FUN_14009be60(void*, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls FUN_14009be60).
void FUN_140d9a150(void* p0)
{
    FUN_14009be60(*reinterpret_cast<void**>(static_cast<char*>(p0) + 0x100), 0);
}
}   // namespace f4m_140d9a150

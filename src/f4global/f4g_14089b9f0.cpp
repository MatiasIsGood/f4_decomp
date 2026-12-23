#include "f4_common.h"

// addr: 0x14089b9f0
// src: PC_PDB_2019 0x14089b9f0
// src: public symbol name, PC_PDB_2019 0x14089b9f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter

class CombatBehaviorContextThrow_14089b9f0;
class CombatBehaviorStack_14089b9f0;
class CombatBehaviorThread_14089b9f0;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct CombatStaticBlackboardMemberArray_14089b9f0
{
    char pad00[0x18];
    unsigned int size;
};

struct BGSObjectInstance_14089b9f0
{
    void* object;
    void* instanceData;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...> >::QInstance
CombatStaticBlackboardMemberArray_14089b9f0& FUN_14089c270();
// CombatBehaviorStack::CheckBuffer
void FUN_14086c050(CombatBehaviorStack_14089b9f0* stack, unsigned int size);
// CombatStaticBlackboard<...>::CombatStaticBlackboard
void* FUN_14089b270(CombatBehaviorContextThrow_14089b9f0* board);
// BGSObjectInstance::BGSObjectInstance
void* FUN_1402f7b50(BGSObjectInstance_14089b9f0* instance, void* form, void* data);
// CombatBehaviorThread::Descend
void FUN_1410c7c40(CombatBehaviorThread_14089b9f0* thread, unsigned int child);

struct BGSObjectInstanceInit_14089b9f0 : public BGSObjectInstance_14089b9f0
{
    BGSObjectInstanceInit_14089b9f0(void* form, void* data) throw() { FUN_1402f7b50(this, form, data); }
};

struct CombatStaticBlackboard_14089b9f0
{
    CombatStaticBlackboard_14089b9f0() throw() { FUN_14089b270((CombatBehaviorContextThrow_14089b9f0*)this); }
};

class CombatBehaviorContextThrow_14089b9f0 : public CombatStaticBlackboard_14089b9f0
{
public:
    CombatBehaviorContextThrow_14089b9f0() throw() : target(0), weapon(0, 0), handle(0xffffffff), time(-3.402823466e+38F) {}
    void* target;
    BGSObjectInstanceInit_14089b9f0 weapon;
    unsigned int handle;
    float time;
};

class CombatBehaviorStack_14089b9f0
{
public:
    char* Allocate(unsigned int size)
    {
        unsigned int end = used + size;
        FUN_14086c050(this, end);
        unsigned int start = used;
        used = end;
        return buffer + start;
    }
    char* buffer;
    unsigned int capacity;
    unsigned int used;
};

struct CombatBehaviorContextIndex_14089b9f0
{
    CombatBehaviorContextIndex_14089b9f0(unsigned int v) : value(v) {}
    unsigned int value;
    unsigned int reserved;
};

struct CombatBehaviorContextFrame_14089b9f0
{
    CombatBehaviorContextFrame_14089b9f0(CombatBehaviorThread_14089b9f0* t, unsigned int i) : thread(t), index(i) {}
    CombatBehaviorThread_14089b9f0* thread;
    CombatBehaviorContextIndex_14089b9f0 index;
};

class CombatBehaviorThread_14089b9f0
{
public:
    CombatBehaviorStack_14089b9f0 stack;
    char pad10[0x108];
    unsigned int depth;
    char pad11c[0xc];
    CombatBehaviorContextFrame_14089b9f0 frame;
    char pad138[0x10];
    int state;
};

class CombatBehaviorTreeCreateContextNode_14089b9f0
{
public:
    void FUN_14089b9f0(CombatBehaviorThread_14089b9f0* apThread) const;
};

// Pushes a fresh throw context and the previous context frame onto the thread stack, then descends.
void CombatBehaviorTreeCreateContextNode_14089b9f0::FUN_14089b9f0(CombatBehaviorThread_14089b9f0* apThread) const
{
    unsigned int size = (FUN_14089c270().size + 3) & ~3;
    size = (size + sizeof(CombatBehaviorContextThrow_14089b9f0)) & ~3;
    new (apThread->stack.Allocate(size)) CombatBehaviorContextThrow_14089b9f0;
    CombatBehaviorContextFrame_14089b9f0* saved = (CombatBehaviorContextFrame_14089b9f0*)apThread->stack.Allocate(sizeof(CombatBehaviorContextFrame_14089b9f0));
    saved->thread = apThread->frame.thread;
    saved->index = apThread->frame.index;
    apThread->frame = CombatBehaviorContextFrame_14089b9f0(apThread, apThread->depth - 1);
    if (apThread->state != 1)
        FUN_1410c7c40(apThread, 0);
}

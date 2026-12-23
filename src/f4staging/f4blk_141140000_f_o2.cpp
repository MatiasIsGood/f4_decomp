// src/f4staging/f4blk_141140000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14114f070
namespace f4m_14114f070 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14114f070 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14114f070 {
    Res14114f070* ptr;       // +0x00
};

extern "C" Res14114f070* FUN_14108b190(Res14114f070*);

void FUN_14114f070(Holder14114f070* self, Res14114f070* p)
{
    Res14114f070* np = FUN_14108b190(p);
    Res14114f070* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14114f070

// @f4 0x14114fe60
namespace f4m_14114fe60 {
class Actor;

struct ActorHandle
{
    uint32_t uiHandle;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    uint64_t m_vtable;
    uint64_t m_kBase08;
    uint64_t m_kBase10;
    uint64_t m_kBase18;
    BSHandleRefObject m_kRefObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern "C" float DAT_142c4b1f4;
extern "C" uint32_t DAT_1438cce04;
extern "C" bool FUN_140023870(const ActorHandle* apHandle, NiPointer<Actor>* apOut);
extern "C" void FUN_140dad120(Actor* apActor);

struct CachedActorRef
{
    Actor* pCached;
    ActorHandle hActor;
};

struct CombatActorSmartPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
    CachedActorRef kRef;
};

class CombatController
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    uint32_t m_hAttacker;
    uint32_t m_hTarget;
    uint64_t m_kField70; uint64_t m_kField78; uint64_t m_kField80; uint64_t m_kField88;
    uint64_t m_kField90; uint64_t m_kField98; uint64_t m_kFieldA0; uint64_t m_kFieldA8;
    uint64_t m_kFieldB0; uint64_t m_kFieldB8; uint64_t m_kFieldC0; uint64_t m_kFieldC8;
    uint64_t m_kFieldD0; uint64_t m_kFieldD8; uint64_t m_kFieldE0; uint64_t m_kFieldE8;
    uint64_t m_kFieldF0; uint64_t m_kFieldF8; uint64_t m_kField100; uint64_t m_kField108;
    uint64_t m_kField110; uint64_t m_kField118; uint64_t m_kField120; uint64_t m_kField128;
    uint64_t m_kField130; uint64_t m_kField138; uint64_t m_kField140; uint64_t m_kField148;
    uint64_t m_kField150; uint64_t m_kField158; uint64_t m_kField160; uint64_t m_kField168;
    uint64_t m_kField170;
    Actor* m_pCachedAttacker;
};

class CombatBehaviorContext
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    CombatController* m_pController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150;
    CombatBehaviorContext* m_pContext;
};

extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct AITimer
{
    float fStartTime;
    float fEndTime;
};

class CombatBehaviorHover
{
public:
    void Exit();

    void* m_pPath;
    void* m_pAimController;
    AITimer m_kHoverTimer;
    AITimer m_kStrafeTimer;
};

// src: PC_PDB_2019 0x14114fe60
void CombatBehaviorHover::Exit()
{
    if (DAT_142c4b1f4 >= m_kHoverTimer.fEndTime)
        return;

    CombatController* pController = DAT_146a8c8f0->m_pContext->m_pController;
    uint32_t uiHandle = pController->m_hAttacker;
    Actor* pCachedAttacker = pController->m_pCachedAttacker;

    const uint32_t* pHandleSource = pCachedAttacker != 0 ? &DAT_1438cce04 : &uiHandle;

    CombatActorSmartPtr spattacker;
    spattacker.kRef.pCached = pCachedAttacker;
    uint32_t uiResolvedHandle = *pHandleSource;
    Actor* pSmartActor = 0;
    spattacker.spActor.m_pObject = pSmartActor;
    spattacker.kRef.hActor.uiHandle = uiResolvedHandle;

    Actor* pAttacker = pCachedAttacker;
    if (uiResolvedHandle != 0)
    {
        FUN_140023870(&spattacker.kRef.hActor, &spattacker.spActor);
        pSmartActor = spattacker.spActor.m_pObject;
        pAttacker = pSmartActor;
        spattacker.pActor = pSmartActor;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    if (pAttacker != 0)
        FUN_140dad120(pAttacker);

    if (pSmartActor != 0)
        pSmartActor->m_kRefObject.DecRefCount();
}
}   // namespace f4m_14114fe60

// @f4 0x14114ff40
namespace f4m_14114ff40 {
struct FUN_14114ff40_Stream;

void FUN_14108bbf0(FUN_14114ff40_Stream* stream, void* form); // writes a form reference

struct FUN_14114ff40_Value
{
    void FUN_140e8f060(FUN_14114ff40_Stream* stream); // writes the value
    uint64_t data;
};

// Reasoned: two form references and two values, written in order.
struct FUN_14114ff40_Record
{
    void*               first;  // 0x00
    void*               second; // 0x08
    FUN_14114ff40_Value third;  // 0x10
    FUN_14114ff40_Value fourth; // 0x18

    void FUN_14114ff40(FUN_14114ff40_Stream* stream);
};

void FUN_14114ff40_Record::FUN_14114ff40(FUN_14114ff40_Stream* stream)
{
    FUN_14108bbf0(stream, first);
    FUN_14108bbf0(stream, second);
    third.FUN_140e8f060(stream);
    fourth.FUN_140e8f060(stream);
}
}   // namespace f4m_14114ff40

// @f4 0x14114ff90
namespace f4m_14114ff90 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_14114ff90
{
public:
    virtual ~RefObject_14114ff90() throw();
    virtual void DeleteThis() throw();
    long refCount;                  // 0x08
};

struct Source_14114ff90;
RefObject_14114ff90* FUN_14108b190(Source_14114ff90* source) throw();
void FUN_140e8f110(void* target, Source_14114ff90* source) throw();

struct Pair_14114ff90
{
    void FUN_14114ff90(Source_14114ff90* source);

    RefObject_14114ff90* first;     // 0x00
    RefObject_14114ff90* second;    // 0x08
    char partA[8];                  // 0x10
    char partB[8];                  // 0x18
};

void Pair_14114ff90::FUN_14114ff90(Source_14114ff90* source)
{
    RefObject_14114ff90* a = FUN_14108b190(source);
    RefObject_14114ff90* old = first;
    if (old != a)
    {
        if (a)
            _InterlockedIncrement(&a->refCount);
        first = a;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    RefObject_14114ff90* b = FUN_14108b190(source);
    old = second;
    if (old != b)
    {
        if (b)
            _InterlockedIncrement(&b->refCount);
        second = b;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    FUN_140e8f110(partA, source);
    FUN_140e8f110(partB, source);
}
}   // namespace f4m_14114ff90

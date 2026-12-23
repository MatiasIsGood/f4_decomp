// src/f4staging/f4blk_140f10000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f11310
namespace f4m_140f11310 {
class BSHandleRefObject
{
public:
    void* vtbl;
    volatile long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class TESObjectREFR
{
public:
    uint8_t pad0[0x20];
    BSHandleRefObject handleRef;
    void IncRefCount() { handleRef.IncRefCount(); }
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        T* p = rhs.m_pObject;
        if (p)
            p->IncRefCount();
        m_pObject = p;
    }
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
};

template <class I>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
};

class AIProcess;

class VATS
{
public:
    uint8_t pad0[0x40];
    int eMode;
    uint8_t pad44[0x90 - 0x44];
    Actor* pTarget;
    float GetUpdateMult(const TESObjectREFR* apRef) const;
};

extern VATS* DAT_1458e2a30;
extern float DAT_145b5b6d0;

namespace ProcessLists
{
struct ActorAndProcess
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
    AIProcess* pProcess;
    float fDelta;

    ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspActor, AIProcess* apProcess, float afDelta);
};

// src: PC_PDB_2019 0x140f11310
ActorAndProcess::ActorAndProcess(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspActor, AIProcess* apProcess, float afDelta)
    : spActor(aspActor), pProcess(apProcess), fDelta(afDelta)
{
    if (afDelta == 0.0f)
    {
        fDelta = DAT_145b5b6d0;
        VATS* pVATS = DAT_1458e2a30;
        if (pVATS->eMode == 1 && spActor.m_pObject == pVATS->pTarget)
            fDelta *= pVATS->GetUpdateMult(spActor.m_pObject);
    }
}
}
}   // namespace f4m_140f11310

// @f4 0x140f11650
namespace f4m_140f11650 {
class Actor;
struct AIProcess;

// Reference counted sub-object every reference keeps alive.  src: CommonLibF4
class BSHandleRefObject
{
public:
    virtual void Unk_00();      // 0x00
    virtual void DeleteThis();  // 0x08

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;  // 0x08
};

// Movement and animation state of an actor.  src: CommonLibF4
struct ActorState
{
    uint32_t pad00[2];                 // 0x00 vtable
    uint32_t moveMode : 14;            // 0x08:00
    uint32_t flyState : 3;             // 0x08:14
    uint32_t lifeState : 4;            // 0x08:17
    uint32_t knockState : 4;           // 0x08:21
    uint32_t meleeAttackState : 3;     // 0x08:25
    uint32_t talkingToPlayer : 1;      // 0x08:28
    uint32_t forceRun : 1;             // 0x08:29
    uint32_t forceSneak : 1;           // 0x08:30
    uint32_t headTracking : 1;         // 0x08:31
    uint32_t reanimating : 1;          // 0x0C:00
    uint32_t weaponState : 3;          // 0x0C:01
    uint32_t wantBlocking : 1;         // 0x0C:04
    uint32_t flightBlocked : 1;        // 0x0C:05
    uint32_t recoil : 2;               // 0x0C:06
    uint32_t allowFlying : 1;          // 0x0C:08
    uint32_t staggered : 1;            // 0x0C:09
    uint32_t inWrongProcessLevel : 1;  // 0x0C:10
    uint32_t stance : 3;               // 0x0C:11
    uint32_t gunState : 4;             // 0x0C:14
    uint32_t interactingState : 2;     // 0x0C:18
    uint32_t headTrackRotation : 1;    // 0x0C:20
    uint32_t inSyncAnim : 1;           // 0x0C:21
};

//  src: PDB 1.10.155
class Actor
{
public:
    void DecRef() { handleRefObject.DecRefCount(); }
    void Process(float afDelta);  // src: PC_PDB_2019

    char pad000[0x10];                  // 0x000 vtable, form id, ...
    uint32_t formFlags;                 // 0x010  src: CommonLibF4
    char pad014[0x0C];                  // 0x014
    BSHandleRefObject handleRefObject;  // 0x020  src: F4SE
    char pad030[0xF8];                  // 0x030
    ActorState actorState;              // 0x128  src: CommonLibF4
    char pad138[0x198];                 // 0x138
    uint32_t niFlags;                   // 0x2D0  src: CommonLibF4
    char pad2D4[0x2C];                  // 0x2D4
    AIProcess* currentProcess;          // 0x300  src: CommonLibF4
};

// The AI of one actor.  src: PDB 1.10.155
struct AIProcess
{
    bool CheckCombatDelayTimer() const;  // src: PC_PDB_2019

    char pad000[0x48];         // 0x00
    float fHourLastProcessed;  // 0x48  src: PDB 1.10.155
};

// A handle to an actor, stored in the process lists.  src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t m_handle;  // 0x00
};

//  src: CommonLibF4
template <class T>
class NiPointer
{
public:
    NiPointer() :
        m_pObject(nullptr)
    {}

    T* get() const { return m_pObject; }

    T* m_pObject;  // 0x00
};

// Drops the reference a handle handed out.  src: CommonLibF4
inline void ReleaseActor(Actor* apActor)
{
    if (apActor != nullptr) {
        apActor->DecRef();
    }
}

// The calendar singleton.  src: CommonLibF4
class Calendar
{
public:
    float GetTimeScale() const;  // src: PC_PDB_2019
};

// The rotating index of a process list.  src: PDB 1.10.155
struct LowListIndexWrapper
{
    // Hands out the next slot of this pass and says whether it is a real one.
    bool Advance(uint32_t& aiIndex)
    {
        aiIndex = static_cast<uint32_t>(_InterlockedIncrement(&iIndex));
        return aiIndex <= iCount;
    }

    volatile long iIndex;  // 0x00
    uint32_t iStart;       // 0x04
    uint32_t iCount;       // 0x08
};

bool FUN_140023870(const BSPointerHandle& ahHandle, NiPointer<Actor>& apActor);
int FUN_140db8920(Actor* apActor);

extern const float DAT_142c56178;       // 0.3 hours
extern LowListIndexWrapper DAT_145ac9308;
extern float DAT_145ac8e94;             // the current game hour
extern float DAT_145ac8e98;             // the time step of this pass
extern bool DAT_145ac8e9d;              // the pass ran out of time
extern __int64 DAT_145ac92f0;           // start of the pass
extern __int64 DAT_145ac92f8;           // time budget of the pass
extern Calendar* DAT_1458d0ac0;         // the calendar singleton

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();  // src: PC_PDB_2019
};

//  src: PDB 1.10.155
class ProcessLists
{
public:
    void AddActorToTempChangeList(Actor* apActor);  // src: PC_PDB_2019

protected:
    void DoUpdateLowList(bool abCheckTime);  // src: PC_PDB_2019 0x140f11650

private:
    struct HandleArray
    {
        BSTArrayHeapAllocator allocator;  // 0x00
        BSTArrayBase base;                // 0x10
    };

    char pad000[0x58];           // 0x000
    HandleArray LowActorHandleArray;  // 0x058  src: PDB 1.10.155
};

// Gives every actor of the low process list its turn, a slice of the list per
// call, and stops when the time budget of the pass is used up.
// Hands out the next slot of this pass. False when the pass is out of time or
// has gone once round the list (the index is then put back).
inline bool NextLowIndex(uint32_t& aiIndex)
{
    if (DAT_145ac8e9d) {
        return false;
    }
    aiIndex = static_cast<uint32_t>(_InterlockedIncrement(&DAT_145ac9308.iIndex));
    bool bValid = aiIndex <= DAT_145ac9308.iCount;
    if (!bValid) {
        _InterlockedDecrement(&DAT_145ac9308.iIndex);
    }
    return bValid;
}

void ProcessLists::DoUpdateLowList(bool abCheckTime)
{
    const float fMinElapsed = DAT_142c56178;

    uint32_t index;
    while (NextLowIndex(index)) {
        uint32_t slot = (DAT_145ac9308.iStart - 1 + index) % DAT_145ac9308.iCount;
        if (slot >= LowActorHandleArray.base.size) {
            return;
        }

        Actor* actor = nullptr;
        {
            NiPointer<Actor> spactor;
            FUN_140023870(reinterpret_cast<const BSPointerHandle*>(LowActorHandleArray.allocator.data)[slot], spactor);
            actor = spactor.get();
        }
        if (actor != nullptr) {
            uint32_t niFlags = actor->niFlags;
            uint8_t uiBit9 = static_cast<uint8_t>(niFlags >> 9);
            if ((uiBit9 & 1) == 0) {
                uint32_t formFlags = actor->formFlags;
                uint8_t uiBit21 = static_cast<uint8_t>(formFlags >> 21);
                if ((uiBit21 & 1) == 0) {
                    uint8_t uiBit1 = static_cast<uint8_t>(niFlags >> 1);
                    if ((uiBit1 & 1) != 0) {
                        AIProcess* process = actor->currentProcess;
                        if (process != nullptr) {
                            if (((static_cast<uint8_t>(formFlags >> 11) & 1) != 0)
                                || ((static_cast<uint8_t>(formFlags >> 5) & 1) != 0)
                                || FUN_140db8920(actor) != 3) {
                                actor->actorState.inWrongProcessLevel = true;
                                AddActorToTempChangeList(actor);
                            } else {
                                float delta = DAT_145ac8e98;
                                float hourLastProcessed;
                                float elapsed;
                                if (delta != 0.0f
                                    || (hourLastProcessed = process->fHourLastProcessed,
                                        (elapsed = DAT_145ac8e94 - hourLastProcessed) >= fMinElapsed / DAT_1458d0ac0->GetTimeScale())
                                    || elapsed < 0.0f
                                    || hourLastProcessed < 0.0f) {
                                    if (process->CheckCombatDelayTimer()) {
                                        actor->Process(delta);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (abCheckTime) {
            DAT_145ac8e9d = BSPrecisionTimer::GetTimer() - DAT_145ac92f0 > DAT_145ac92f8;
        }
        if (DAT_145ac8e9d) {
            ReleaseActor(actor);
            return;
        }
        ReleaseActor(actor);
    }
}
}   // namespace f4m_140f11650

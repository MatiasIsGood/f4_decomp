// src/f4staging/f4blk_140800000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14080f970
namespace f4m_14080f970 {
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
  public:
    unsigned uiHandle;
};
template <class T, class H> class BSPointerHandle {
  public:
    H handle;
    BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle &rhs) const { return handle.uiHandle == rhs.handle.uiHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class BSReadWriteLock {
  public:
    unsigned writer, state;
    void LockForWrite() throw();
    void UnlockWrite();
};
template <class T> struct WritePolicy {
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
struct SourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct __declspec(align(16)) CharacterData {
    float transforms[4][16];
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct SceneArray {
    CharacterData *data;
    unsigned capacity, allocatorState, size;
};
class Actor;
class BGSSynchronizedAnimationInstance {
  public:
    char ownership[16];
    SceneArray CurSceneCharactersA;
    char AllSceneCharactersA[24];
    BSReadWriteLock CharacterALock;
    void RevertActorForSyncAnim(Actor &) throw();
};
struct ChangeRegistrationForTransformDelta {
    BGSSynchronizedAnimationInstance *instance;
    Actor *actor;
    bool add;
};
namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F &functor;
};
} // namespace AnimationSystemUtils
class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager() throw();
    long refCount;
    template <class F> void ForEachAnimationGraph(F &) throw();
};
struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() throw() : ptr(0) {}
    ~ManagerPtr() throw() {
        BSAnimationGraphManager *manager = ptr;
        if (manager && _InterlockedDecrement(&manager->refCount) == 0)
            delete manager;
    }
};
class IAnimationGraphManagerHolder {
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &) const throw();
    bool GetAnimationGraphManager(ManagerPtr &out) const throw() { return GetAnimationGraphManagerImpl(out); }
};
class hknpBSWorld;
class CFilter {
  public:
    unsigned uiFilter;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[48];
        void (*SetCollisionFilterInfo)(bhkNPCollisionObject *, unsigned) throw();
    };
    VTable *vtable;
    void SetFilter(unsigned filter) throw() { vtable->SetCollisionFilterInfo(this, filter); }
    CFilter GetCollisionFilterInfo() const throw();
};
class bhkCharacterController : public bhkNPCollisionObject {
  public:
    char controllerState[0x300 - sizeof(bhkNPCollisionObject)];
    unsigned iFlags, eWantState;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(iFlags >> bit) & 1) != 0; }
    char movementState[0x334 - 0x308];
    float fPitchAngle, fRollAngle;
};
class TESRace {
  public:
    char raceForm[0x1a0];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(flags >> bit) & 1) != 0; }
};
class AIProcess {
  public:
    unsigned char QCodeWeaponCulled() const throw();
    void SetProcessingForceEquip(bool) throw();
};
class TESObjectREFR {
  public:
    struct VTable {
        void *baseMethods[90];
        bool (*IsPlayerRef)(TESObjectREFR *) throw();
    };
    VTable *vtable;
    char referenceBases[0x48 - 8];
    IAnimationGraphManagerHolder animHolder;
    bool IsPlayerRef() throw() { return vtable->IsPlayerRef(this); }
    ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
  public:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    unsigned actorFlags;
    char actorState[0x300 - 0x138];
    AIProcess *currentProcess;
    char raceState[0x418 - 0x308];
    TESRace *race;
    void SetRagdollInstant(bool) throw();
    bhkCharacterController *GetCharController() const throw();
};
class PlayerCamera {
  public:
    void StopTempForced3rdPerson() throw();
};
extern Actor *DAT_1459d6fd0;
extern Actor *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_140e03e80(Actor *, bool) throw();
extern hknpBSWorld *FUN_141d7f860(const bhkNPCollisionObject *) throw();
extern void FUN_141d6d890(const hknpBSWorld *) throw();
extern void FUN_141d6d8b0(const hknpBSWorld *) throw();
extern void FUN_141d6d8f0(const hknpBSWorld *) throw();
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(hknpBSWorld *p) throw() : world(p), mode(Write) {
        if (!DAT_146a8d539) {
            if (world)
                FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw() {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

// src: PC_PDB_2019 0x14080f970
void BGSSynchronizedAnimationInstance::RevertActorForSyncAnim(Actor &arActor) throw() {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(CharacterALock);
    CharacterData *character = 0;
    for (unsigned i = 0; i < CurSceneCharactersA.size; ++i) {
        character = &CurSceneCharactersA.data[i];
        if (arActor.GetHandle() == character->hRefr)
            break;
    }
    arActor.SetRagdollInstant(false);
    if (character && character->bAddedToScene) {
        character->bAddedToScene = false;
        FUN_140e03e80(&arActor, false);
        ChangeRegistrationForTransformDelta unregisterMoveFunctor = {this, &arActor, false};
        AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> hkbgraphVisitor = {
            unregisterMoveFunctor};
        {
            ManagerPtr manager;
            if (arActor.animHolder.GetAnimationGraphManager(manager))
                manager.ptr->ForEachAnimationGraph(hkbgraphVisitor);
        }
        character->DeltaTransformSourceA.Clear();
        if (bhkCharacterController *controller = arActor.GetCharController()) {
            WorldLock lock(FUN_141d7f860(controller));
            CFilter cfilter = controller->GetCollisionFilterInfo();
            cfilter.uiFilter = (cfilter.uiFilter & 0xffff) | (character->uiStoredCollisionGroup << 16);
            controller->SetFilter(cfilter.uiFilter);
            controller->eWantState = arActor.IsPlayerRef() ? 6 : 0;
            if (TESRace *race = arActor.race) {
                if (race->HasFlag(3))
                    controller->iFlags |= 1u << 25;
                else
                    controller->iFlags &= ~(1u << 25);
                if (race->HasFlag(4))
                    controller->iFlags |= 1u << 26;
                else
                    controller->iFlags &= ~(1u << 26);
            }
            if (!controller->HasFlag(25))
                controller->fPitchAngle = 0;
            if (!controller->HasFlag(26))
                controller->fRollAngle = 0;
        }
        if (&arActor == DAT_1459d6fd0) {
            if (character->bForcedTo3rdPerson)
                DAT_1458ceb28->StopTempForced3rdPerson();
            AIProcess *process = DAT_145aa4388->currentProcess;
            if (process && (process->QCodeWeaponCulled() & 2))
                process->SetProcessingForceEquip(true);
        }
        arActor.actorFlags &= ~(1u << 21);
    }
}
}   // namespace f4m_14080f970

// @f4 0x14080fc60
namespace f4m_14080fc60 {
class DispatchInterface14080fc60_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14080fc60_6f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_140815450(uint64_t, uint64_t);

void FUN_14080fc60(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    uint64_t localState3;
    *reinterpret_cast<uint32_t*>(arg2 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x43c) | 0x800000);
    localState1.value1 = arg1;
    localState1.value2 = arg2;
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    localState1.value3 = 1;
    localState2 = 0;
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface14080fc60_41*>(arg2 + 0x48)->Invoke(reinterpret_cast<uintptr_t>(&localState2));
    if (!(static_cast<uint8_t>(callResult651) == 0)) {
        const uint64_t value721 = localState2;
        FUN_140815450(value721, reinterpret_cast<uintptr_t>(&localState3));
    }
    const uint64_t value871 = localState2;
    if (!(value871 == 0)) {
        const uint32_t atomicValue971 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value871 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue971 != 0)) {
            const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value871);
            reinterpret_cast<DispatchInterface14080fc60_6f*>(value871)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x134) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x134) | 0x200000);
}
}   // namespace f4m_14080fc60

// @f4 0x14080ff70
namespace f4m_14080ff70 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

// A set of actors playing one synchronized animation.
class BGSSynchronizedAnimationInstance {
public:
    // One actor taking part.
    struct ActorSyncInfo {
        char unk000[0x108];
        BSPointerHandle<Actor> hActor;
        char unk10C[0x38];
        bool bEarlyExit;
        char unk145[0xB];
    };

    void FlagActorForEarlyExit(Actor& arActor);

    uint64_t unk00;
    uint64_t unk08;
    BSTArray<ActorSyncInfo> m_Actors;
};

// src: PC_PDB_2019 0x14080ff70
void BGSSynchronizedAnimationInstance::FlagActorForEarlyExit(Actor& arActor)
{
    ActorSyncInfo* pIter = m_Actors.begin();
    ActorSyncInfo* pEnd = m_Actors.end();
    for (; pIter != pEnd; ++pIter) {
        if (arActor.GetHandle() == pIter->hActor) {
            pIter->bEarlyExit = true;
            break;
        }
    }
}
}   // namespace f4m_14080ff70

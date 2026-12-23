// src/f4staging/f4blk_140eb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ebf3f0
namespace f4m_140ebf3f0 {
// src: modding community (ObjectRefHandle: a 32-bit handle, returned through the caller's buffer)
struct PlayerSlotHandle {
    uint32_t value;

    PlayerSlotHandle(const PlayerSlotHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: a global holding a handle at +0x64 and a byte at +0x1A6
struct PlayerSlotTracker {
    uint8_t unk000[0x64];
    uint32_t handle;   // 64
    uint8_t unk068[0x1a6 - 0x68];
    bool flag1A6;      // 1A6
};

extern PlayerSlotTracker* DAT_1458ceb28;

// src: RTTI (.?AVPlayerCharacter@@); the two handle getters used here
class PlayerSlotCharacter {
public:
    PlayerSlotHandle FUN_140d89690();
    PlayerSlotHandle FUN_140e0f130();
};

// src: RTTI (PlayerCharacter, its base at +0x128); fields from this function
struct PlayerSlotBaseView {
    uint8_t unk000[0xb98];
    float unkB98;  // B98 (reset to -FLT_MAX)
};

void FUN_140e15820(PlayerSlotBaseView* base, bool flag);  // the base class's version of this slot

// src: RTTI (slot 33 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. When one
// of the player's two handles is the tracker's, sets the tracker's byte (the first handle stores the inverse of the
// flag, the second stores true); then resets +0xB98 and runs the base slot.
void FUN_140ebf3f0(PlayerSlotBaseView* base, bool flag)
{
    PlayerSlotCharacter* player = reinterpret_cast<PlayerSlotCharacter*>(reinterpret_cast<char*>(base) - 0x128);
    PlayerSlotTracker* tracker = DAT_1458ceb28;
    if (player->FUN_140d89690().value == tracker->handle) {
        DAT_1458ceb28->flag1A6 = !flag;
    } else {
        tracker = DAT_1458ceb28;
        if (player->FUN_140e0f130().value == tracker->handle) {
            DAT_1458ceb28->flag1A6 = true;
        }
    }
    base->unkB98 = -FLT_MAX;
    FUN_140e15820(base, flag);
}
}   // namespace f4m_140ebf3f0

// @f4 0x140ebf760
namespace f4m_140ebf760 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: modding community (NiRefObject: the reference count at +8; slot 0 the scalar deleting destructor)
class PlayerCreatedObject {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0 (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct PlayerCreatedPointer {
    PlayerCreatedObject* object;

    PlayerCreatedPointer& operator=(PlayerCreatedObject* other) throw()
    {
        PlayerCreatedObject* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeletingDestructor(1);
            }
        }
        return *this;
    }
};

class PlayerCharacterCreateView;
PlayerCreatedObject* FUN_14161b790(void* memory, PlayerCharacterCreateView* player, uint32_t flags);  // the object's constructor; returns it

// src: RTTI (slot 7 of PlayerCharacter's vtable for its base at +0x48); the function's name is not known. Makes a new
// 0x3D0-byte object for the player on the engine heap (16-byte aligned), stores it in the pointer and says whether it
// is set.
bool FUN_140ebf760(void* base, PlayerCreatedPointer* result)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x3d0, 0x10, true);
    PlayerCreatedObject* object = memory ? FUN_14161b790(memory, reinterpret_cast<PlayerCharacterCreateView*>(reinterpret_cast<char*>(base) - 0x48), 0) : 0;
    *result = object;
    return result->object != 0;
}
}   // namespace f4m_140ebf760

// @f4 0x140ebfe70
namespace f4m_140ebfe70 {
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace {
struct DisableFootIKFunctor {
    bool disabled;
};
}

namespace AnimationSystemUtils {
template <class Visitor>
struct VisithkbGraphFunctor {
    Visitor& visitor;
};
}

struct BSIntrusiveRefCounted {
    mutable long refCount;
};
class BShkbAnimationGraph;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool SetActiveGraph(unsigned int graphIndex);
    // ForEachAnimationGraph specialization for the foot IK visitor.
    void FUN_140ecec50(AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor>& visitor);

    unsigned char channelArrays[0x30];
    struct {
        unsigned int capacityAndStorage;
        union {
            BShkbAnimationGraph** heap;
            BShkbAnimationGraph* inlineGraph[1];
        };
        BSTArrayBase elements;
    } spGraphA;
    struct SubManagerArray : BSTArrayHeapAllocator, BSTArrayBase {} spSubManagersA;
    unsigned char eventQueueAndVariableCache[0x58];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned int uiActiveGraph;
};

typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;

namespace AnimationSystemUtils {
template <class Event>
bool GetEventSourcePointerFromGraph(const ManagerPtr& manager, unsigned int graphIndex, BSTEventSource<Event>*& source);
}

class ActorMediator : public BSTEventSink<BSAnimationGraphEvent> {};
extern ActorMediator* DAT_145aa4710;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
    unsigned char referenceData[0x110 - 0x50];
};
class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    unsigned char targetState[0x10];
};
struct IMovementInterface { virtual ~IMovementInterface(); };
struct IMovementState : IMovementInterface {};
class ActorState : public IMovementState {
    uint32_t stateFlags[2];
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent> {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    unsigned char actorData[0x490 - 0x148];
};
class PlayerCharacter : public Actor {
protected:
    virtual void PostCreateAnimationGraphManager(ManagerPtr& manager);

private:
    enum { kKeepThirdPersonGraph = 0x10 };
    unsigned char playerData[0xdfe - sizeof(Actor)];
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140ebfe70
void PlayerCharacter::PostCreateAnimationGraphManager(ManagerPtr& manager)
{
    Actor::PostCreateAnimationGraphManager(manager);
    if (manager.get() && manager->spGraphA.elements.size == 2) {
        if (manager->uiActiveGraph == 0 && !(movementFlags & kKeepThirdPersonGraph))
            manager->SetActiveGraph(1);

        const unsigned int inactiveGraph = (manager->uiActiveGraph - 1) & 1;
        DisableFootIKFunctor disableFootIKFunctor;
        {
            BSTEventSource<BSAnimationGraphEvent>* animationEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, animationEvents))
                animationEvents->UnregisterSink(DAT_145aa4710);
        }

        {
            BSTEventSource<BSMovementDataChangedEvent>* movementEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, movementEvents))
                movementEvents->UnregisterSink(this);
        }

        {
            BSTEventSource<BSTransformDeltaEvent>* transformEvents = nullptr;
            if (AnimationSystemUtils::GetEventSourcePointerFromGraph(manager, inactiveGraph, transformEvents))
                transformEvents->UnregisterSink(this);
        }

        {
            disableFootIKFunctor.disabled = manager->uiActiveGraph == 1;
            AnimationSystemUtils::VisithkbGraphFunctor<DisableFootIKFunctor> visitor = { disableFootIKFunctor };
            manager->FUN_140ecec50(visitor);
        }
    }
}
}   // namespace f4m_140ebfe70

// @f4 0x140ebffa0
namespace f4m_140ebffa0 {
struct RefCounted_140ebffa0 {
    void* unk00;
    long refCount;
};

struct Owner_140ebffa0 {
    uint8_t unk00[0xb30];
    RefCounted_140ebffa0* target;
};

struct ScrapArray_140ebffa0 {
    uint8_t unk00[0x10];
    uint32_t count;
    uint32_t unk14;
    void* unk18;
};

struct Functor_140ebffa0 {
    void* unk00;
    ScrapArray_140ebffa0* allocator;
};

extern char DAT_142c49db8;

void FUN_141b10f40(void* array, Functor_140ebffa0* functor, uint32_t count, uint32_t mode, uint32_t itemSize);
bool FUN_140431070(Owner_140ebffa0* owner, ScrapArray_140ebffa0* array);
void FUN_140eca020(ScrapArray_140ebffa0* array, RefCounted_140ebffa0** target);

bool FUN_140ebffa0(Owner_140ebffa0* owner, ScrapArray_140ebffa0* array)
{
    uint32_t count = array->count;
    Functor_140ebffa0 functor = { &DAT_142c49db8, array };
    FUN_141b10f40(&array->unk18, &functor, count, 2, 8);
    bool ok = FUN_140431070(owner, array);
    RefCounted_140ebffa0* target = owner->target;
    if (!target)
        return ok;
    _InterlockedIncrement(&target->refCount);
    RefCounted_140ebffa0* savedTarget = target;
    FUN_140eca020(array, &savedTarget);
    return true;
}
}   // namespace f4m_140ebffa0

// src/f4staging/f4blk_140f20000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f2a010
namespace f4m_140f2a010 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCInterfaceView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f382b0(DirectControlInterface* control, void* value, float amount) throw();  // the step for this slot

// src: RTTI (slot 7 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Direct Control" interface when it has one.
void FUN_140f2a010(MovementControllerNPCInterfaceView* view, void* value, float amount)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f382b0(control.object, value, amount);
    }
}
}   // namespace f4m_140f2a010

// @f4 0x140f2a0a0
namespace f4m_140f2a0a0 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCInterfaceView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f384c0(DirectControlInterface* control, float a, float b) throw();  // the step for this slot

// src: RTTI (slot 6 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Direct Control" interface when it has one.
void FUN_140f2a0a0(MovementControllerNPCInterfaceView* view, float a, float b)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f384c0(control.object, a, b);
    }
}
}   // namespace f4m_140f2a0a0

// @f4 0x140f2a130
namespace f4m_140f2a130 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's interface vtable at +0x138); slot 1 is called first
class MovementControllerNPCInterfaceView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f38550(DirectControlInterface* control, void* value, float amount) throw();  // the step for this slot

// src: RTTI (slot 7 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Direct Control" interface when it has one.
void FUN_140f2a130(MovementControllerNPCInterfaceView* view, void* value, float amount)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x138, FUN_140f37de0(), &control)) {
        FUN_140f38550(control.object, value, amount);
    }
}
}   // namespace f4m_140f2a130

// @f4 0x140f2a1c0
namespace f4m_140f2a1c0 {
class BSFixedString;
const BSFixedString& FUN_140f37de0() throw();  // the "Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: RTTI (MovementControllerNPC's interface vtable at +0x138); fields from this function
struct MovementControllerNPCUpdateView {
    uint8_t unk00[0x6a];
    bool directControlPending;  // 6A
};

// src: reasoned layout from this function: the controller's state interface at +0x128 (vtable slots 1 to 6)
class MovementControllerNPCStateView {
public:
    virtual void v00() throw();
    virtual void v01() throw();
    virtual void v02() throw();
    virtual void v03() throw();
    virtual bool v04() throw();
    virtual bool v05() throw();
    virtual bool v06() throw();
};

// src: modding community (BSTSmartPointer, released by hand at the end of its scope)
struct DirectControlHandle {
    DirectControlInterface* object;

    void Release() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlHandle* result) throw();  // finds the named interface
void FUN_140f385d0(DirectControlInterface* control) throw();  // the direct-control update step

// src: RTTI (slot 8 of MovementControllerNPC's interface vtable at +0x138); the function's name is not known. When
// the flag at +0x6A is set, clears it, updates the "Direct Control" interface (when the controller has one), then
// drives the state interface at controller+0x128 through its slots.
void FUN_140f2a1c0(MovementControllerNPCUpdateView* view)
{
    if (view->directControlPending) {
        view->directControlPending = false;
        DirectControlHandle control;
        control.object = 0;
        char* controller = reinterpret_cast<char*>(view) - 0x138;
        if (FUN_1424ee660(controller, FUN_140f37de0(), &control)) {
            FUN_140f385d0(control.object);
        }
        MovementControllerNPCStateView* state = reinterpret_cast<MovementControllerNPCStateView*>(controller + 0x128);
        if (state->v04()) {
            state->v02();
        } else if (state->v05()) {
            if (state->v06()) {
                state->v03();
            } else {
                state->v01();
            }
        }
        control.Release();
    }
}
}   // namespace f4m_140f2a1c0

// @f4 0x140f2a280
namespace f4m_140f2a280 {
// src: reasoned layout: the controller's state object (slots 1-6 used here)
class MovementControllerState18 {
public:
    virtual void Slot00();
    virtual void Slot01();   // slot 1
    virtual void Slot02();   // slot 2
    virtual void Slot03();   // slot 3
    virtual bool Slot04();   // slot 4
    virtual bool Slot05();   // slot 5
    virtual bool Slot06();   // slot 6
};

// src: RTTI (MovementControllerNPC; this part sits at +0x18 of the state object); the started flag at +0x63
struct MovementControllerPart18 {
    uint8_t unk00[0x63];
    bool started;  // 63
};

// src: RTTI (slot 1 of the MovementControllerNPC vtable for this part); the function's name is not known. Runs once:
// slot 2 when slot 4 agrees; otherwise, when slot 5 agrees, slot 3 or slot 1 depending on slot 6.
void FUN_140f2a280(MovementControllerPart18* part)
{
    if (part->started) {
        return;
    }
    part->started = true;
    MovementControllerState18* state = reinterpret_cast<MovementControllerState18*>(reinterpret_cast<char*>(part) - 0x18);
    if (state->Slot04()) {
        state->Slot02();
    } else if (state->Slot05()) {
        if (state->Slot06()) {
            state->Slot03();
        } else {
            state->Slot01();
        }
    }
}
}   // namespace f4m_140f2a280

// @f4 0x140f2a300
namespace f4m_140f2a300 {
class BSFixedString;
const BSFixedString& FUN_140f3bf60() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x140); slot 1 is called first
class MovementControllerNPCPlannerView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f3c180(DirectControlInterface* control, void* value) throw();  // the step for this slot

// src: RTTI (slot 2 of MovementControllerNPC's interface vtable at +0x140); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Planner Direct Control" interface when it has one.
void FUN_140f2a300(MovementControllerNPCPlannerView* view, void* value)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x140, FUN_140f3bf60(), &control)) {
        FUN_140f3c180(control.object, value);
    }
}
}   // namespace f4m_140f2a300

// @f4 0x140f2a380
namespace f4m_140f2a380 {
class BSFixedString;
const BSFixedString& FUN_140f3bf60() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: releasing the last reference deletes the object)
struct DirectControlPointer {
    DirectControlInterface* object;

    DirectControlPointer() throw() : object(0) {}
    ~DirectControlPointer() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x140); slot 1 is called first
class MovementControllerNPCPlannerView {
public:
    virtual void v00();
    virtual void v01();
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlPointer* result) throw();  // finds the named interface
void FUN_140f3c1e0(DirectControlInterface* control, float value) throw();  // the step for this slot

// src: RTTI (slot 3 of MovementControllerNPC's interface vtable at +0x140); the function's name is not known. Calls
// slot 1, then hands the arguments to the controller's "Planner Direct Control" interface when it has one.
void FUN_140f2a380(MovementControllerNPCPlannerView* view, float value)
{
    view->v01();
    DirectControlPointer control;
    if (FUN_1424ee660(reinterpret_cast<char*>(view) - 0x140, FUN_140f3bf60(), &control)) {
        FUN_140f3c1e0(control.object, value);
    }
}
}   // namespace f4m_140f2a380

// @f4 0x140f2a400
namespace f4m_140f2a400 {
// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Smart pointer holding one reference (NiPointer).
template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }

    T* object;
};

class MovementAgent : public NiRefObject
{
};

struct AgentKey;
struct MovementState;
class MovementControllerNPC;

AgentKey* FUN_140f3bf60() throw();
bool FUN_1424ee660(MovementControllerNPC* controller, AgentKey* key, NiPointer<MovementAgent>* agent) throw();
void FUN_140f3c230(MovementAgent* agent, MovementState* state) throw();

// The interface MovementControllerNPC implements at 0x140.
class IMovementStateHandler
{
public:
    virtual ~IMovementStateHandler();
    virtual void Update();
    void FUN_140f2a400(MovementState* state);
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();

    uint8_t data[0x138];
};

// The full controller with its interface subobject at 0x140.
class MovementControllerNPCObject : public MovementControllerNPC, public IMovementStateHandler
{
};

// Updates, then hands the state to the controller's agent for this key, if it has one.
void IMovementStateHandler::FUN_140f2a400(MovementState* state)
{
    Update();
    NiPointer<MovementAgent> agent;
    AgentKey* key = FUN_140f3bf60();
    if (FUN_1424ee660(static_cast<MovementControllerNPCObject*>(this), key, &agent))
        FUN_140f3c230(agent.object, state);
}
}   // namespace f4m_140f2a400

// @f4 0x140f2a480
namespace f4m_140f2a480 {
class BSFixedString;
const BSFixedString& FUN_140f3bf60() throw();  // the "Planner Direct Control" interface name (a function-local static)

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class DirectControlInterface {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: RTTI (MovementControllerNPC's planner interface vtable at +0x140); fields from this function
struct MovementControllerNPCPlannerUpdateView {
    uint8_t unk00[0x63];
    bool directControlPending;  // 63
};

// src: reasoned layout from this function: the controller's state interface at +0x128 (vtable slots 1 to 6)
class MovementControllerNPCStateView {
public:
    virtual void v00() throw();
    virtual void v01() throw();
    virtual void v02() throw();
    virtual void v03() throw();
    virtual bool v04() throw();
    virtual bool v05() throw();
    virtual bool v06() throw();
};

// src: modding community (BSTSmartPointer, released by hand at the end of its scope)
struct DirectControlHandle {
    DirectControlInterface* object;

    void Release() throw()
    {
        DirectControlInterface* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

bool FUN_1424ee660(void* controller, const BSFixedString& name, DirectControlHandle* result) throw();  // finds the named interface
void FUN_140f3c2c0(DirectControlInterface* control) throw();  // the planner direct-control update step

// src: RTTI (slot 5 of MovementControllerNPC's planner interface vtable at +0x140); the function's name is not known.
// When the flag at +0x63 is set, clears it, updates the "Planner Direct Control" interface (when the controller has one), then
// drives the state interface at controller+0x128 through its slots.
void FUN_140f2a480(MovementControllerNPCPlannerUpdateView* view)
{
    if (view->directControlPending) {
        view->directControlPending = false;
        DirectControlHandle control;
        control.object = 0;
        char* controller = reinterpret_cast<char*>(view) - 0x140;
        if (FUN_1424ee660(controller, FUN_140f3bf60(), &control)) {
            FUN_140f3c2c0(control.object);
        }
        MovementControllerNPCStateView* state = reinterpret_cast<MovementControllerNPCStateView*>(controller + 0x128);
        if (state->v04()) {
            state->v02();
        } else if (state->v05()) {
            if (state->v06()) {
                state->v03();
            } else {
                state->v01();
            }
        }
        control.Release();
    }
}
}   // namespace f4m_140f2a480

// @f4 0x140f2a540
namespace f4m_140f2a540 {
class Widget_140f2a540
{
public:
    virtual void v00();
    virtual void ActionE();         // 0x08
    virtual void ActionA();         // 0x10
    virtual void ActionD();         // 0x18
    virtual bool TestA();           // 0x20
    virtual bool TestB();           // 0x28
    virtual bool TestC();           // 0x30
};

class Owner_140f2a540
{
public:
    void FUN_140f2a540(uint8_t value);

    char pad00[0x128];
    Widget_140f2a540 widget;        // 0x128
    char pad130[0x76];
    uint8_t state;                  // 0x1a6
};

void Owner_140f2a540::FUN_140f2a540(uint8_t value)
{
    if (state != value)
    {
        state = value;
        Widget_140f2a540& w = widget;
        if (w.TestA())
            w.ActionA();
        else if (w.TestB())
        {
            if (w.TestC())
                w.ActionD();
            else
                w.ActionE();
        }
    }
}
}   // namespace f4m_140f2a540

// @f4 0x140f2a5d0
namespace f4m_140f2a5d0 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac6130;

uint64_t FUN_140f2a5d0(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac6130;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 2;
    return callResult1;
}
}   // namespace f4m_140f2a5d0

// @f4 0x140f2a600
namespace f4m_140f2a600 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac6138;

uint64_t FUN_140f2a600(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac6138;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 3;
    return callResult1;
}
}   // namespace f4m_140f2a600

// @f4 0x140f2a630
namespace f4m_140f2a630 {
// src: PC_PDB_2019 0x140f2a630

struct MovementControllerActiveSetDescription;

// The registered state interface a movement controller hands out for a name. Its
// state record accessor (fifth entry) yields the current movement state value, and
// its fourth entry is called to refresh the controller once a set is activated.
class IMovementSetState
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual const int* GetStateRecord();
};

class MovementControllerAI
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual IMovementSetState* GetRegisteredState(const BSFixedString& name);
    bool ActivateSet(const MovementControllerActiveSetDescription& aSet);

private:
    int unkMemory[0x52];
};

class MovementControllerNPC : public MovementControllerAI
{
private:
    void DoSetAnimationDriven();

    int unk150[0x12];
    int eMovementType;
    int unk19c;
    bool bFlying;
    bool bControlsDriven;
};

extern BSFixedString DAT_146594740;
extern BSFixedString DAT_146594698;

extern MovementControllerActiveSetDescription* DAT_145ac6140;
extern MovementControllerActiveSetDescription* DAT_145ac6148;
extern MovementControllerActiveSetDescription* DAT_145ac6150;
extern MovementControllerActiveSetDescription* DAT_145ac6158;

// Picks the active set description that matches the controller's control mode and
// current movement state, activates it, and clears the movement type when the new
// set took over.
void MovementControllerNPC::DoSetAnimationDriven()
{
    IMovementSetState* pState = GetRegisteredState(DAT_146594740);

    bool bSecond = false;
    bool bThird = false;

    if (pState)
    {
        bSecond = (*pState->GetStateRecord() == 2);
        bThird = (*pState->GetStateRecord() == 3);
    }

    bool bActivated;
    if (bControlsDriven)
        bActivated = ActivateSet(*DAT_145ac6158);
    else if (bThird)
        bActivated = ActivateSet(*DAT_145ac6148);
    else if (bSecond)
        bActivated = ActivateSet(*DAT_145ac6150);
    else
        bActivated = ActivateSet(*DAT_145ac6140);

    if (bActivated && eMovementType != 0)
    {
        eMovementType = 0;

        IMovementSetState* pOther = GetRegisteredState(DAT_146594698);
        if (pOther)
            pOther->unk18();
    }
}
}   // namespace f4m_140f2a630

// @f4 0x140f2a700
namespace f4m_140f2a700 {
extern "C" void* DAT_145ac6178;
extern "C" void* DAT_146594698;
extern "C" bool FUN_1424ed550(void* self, void* arg);

struct Cls_140f2a700 {
    void* vtable;
    uint8_t unk08[0x190];
    uint32_t field198;
};

extern "C" void FUN_140f2a700(Cls_140f2a700* self)
{
    if (!FUN_1424ed550(self, DAT_145ac6178)) {
        return;
    }
    self->field198 = 1;
    void* obj = reinterpret_cast<void* (*)(Cls_140f2a700*, void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->vtable) + 0x18))(self, &DAT_146594698);
    if (obj == nullptr) {
        return;
    }
    void** vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*)>(vt[2])(obj);
}
}   // namespace f4m_140f2a700

// @f4 0x140f2a760
namespace f4m_140f2a760 {
// Movement sub-interfaces, in vtable order (1.10.155 PDB). // src: PDB 1.10.155
class BSFixedString;
struct MovementCorrection;
struct IMovementInterface;
struct IMovementSetTweener;

struct IMovementInterface
{
    virtual void dtor() = 0;
};

struct IMovementSetTweener : IMovementInterface
{
    virtual bool SetupTweenerForNextAnim(const MovementCorrection* apCorrection) = 0;
    virtual void ClearTweenerData() = 0;
    virtual void InitTweeningCorrection() = 0;
};

// A movement controller hands out its registered sub-interfaces by type name.
struct IMovementControllerRegisterInterface
{
    virtual void dtor() = 0;
    virtual bool RegisterInterface(const BSFixedString* apType, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString* apType) = 0;
    virtual IMovementInterface* GetInterface_2(const BSFixedString* apType) = 0;
};

enum MOVEMENT_TYPE
{
    MT_CONTROLS_WITH_TWEENER = 0xf
};

// Movement controller of an NPC; only the state this function touches is laid out. // src: PDB 1.10.155
class MovementControllerNPC : public IMovementControllerRegisterInterface
{
public:
    void DoSetMotionDrivenControlsWithTweener(); // src: PDB 1.10.155

    unsigned char m_baseState[0x190];   // state of the movement controller base classes
    MOVEMENT_TYPE eMovementType;        // +0x198
};

extern unsigned __int64 DAT_145ac6180;  // active-set description for this movement type
extern unsigned char DAT_146594698[];   // IMovementSetTweener type name

// MovementControllerAI::ActivateSet // src: PDB 1.10.155
bool FUN_1424ed550(MovementControllerNPC* apController, void* apActiveSet);

void MovementControllerNPC::DoSetMotionDrivenControlsWithTweener()
{
    if (FUN_1424ed550(this, (void*)DAT_145ac6180))
    {
        eMovementType = MT_CONTROLS_WITH_TWEENER;
        IMovementSetTweener* pTweener = static_cast<IMovementSetTweener*>(
            this->GetInterface_2((const BSFixedString*)DAT_146594698));
        if (pTweener != nullptr)
            pTweener->InitTweeningCorrection();
    }
}
}   // namespace f4m_140f2a760

// @f4 0x140f2a7c0
namespace f4m_140f2a7c0 {
// Embedded state controller: slot 1 stops, slot 2 starts, slot 4 reports whether it should run.
class StateController
{
public:
    virtual ~StateController();
    virtual void Stop();
    virtual void Start();
    virtual void Slot03();
    virtual bool ShouldRun();
};

// Embedded listener; slot 5 is told about the change.
class ChangeListener
{
public:
    virtual ~ChangeListener();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void OnChanged();
};

// Object with a toggle that restarts its controller when it changes.
struct ToggledObject
{
    uint8_t headerData[0x128];
    StateController controller;  // 0x128
    ChangeListener listener;     // 0x130
    uint8_t pad138[0x69];
    bool enabled;                // 0x1a1

    void FUN_140f2a7c0(bool value);
};

// Sets the toggle; on a change notifies the listener and starts or stops the controller.
void ToggledObject::FUN_140f2a7c0(bool value)
{
    if (value != enabled)
    {
        listener.OnChanged();
        enabled = value;
        if (controller.ShouldRun())
            controller.Start();
        else
            controller.Stop();
    }
}
}   // namespace f4m_140f2a7c0

// @f4 0x140f2a830
namespace f4m_140f2a830 {
class DispatchInterface140f2a830_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac6190;
extern uint64_t DAT_145ac6188;

uint64_t FUN_140f2a830(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140f2a830_13*>((arg1 + 0x128))->Invoke();
    const uint64_t value3 = DAT_145ac6190;
    if (static_cast<uint8_t>(callResult1) != 0) {
        const uint64_t callResult2 = FUN_1424ed550(arg1, value3);
        if (static_cast<uint8_t>(callResult2) == 0) {
            return callResult2;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 4;
        return callResult2;
    }
    const uint64_t value4 = DAT_145ac6188;
    const uint64_t callResult2 = FUN_1424ed550(arg1, value4);
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 4;
    return callResult2;
}
}   // namespace f4m_140f2a830

// @f4 0x140f2a880
namespace f4m_140f2a880 {
class DispatchInterface140f2a880_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac61a0;
extern uint64_t DAT_145ac6198;

uint64_t FUN_140f2a880(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140f2a880_13*>((arg1 + 0x128))->Invoke();
    const uint64_t value3 = DAT_145ac61a0;
    if (static_cast<uint8_t>(callResult1) != 0) {
        const uint64_t callResult2 = FUN_1424ed550(arg1, value3);
        if (static_cast<uint8_t>(callResult2) == 0) {
            return callResult2;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 5;
        return callResult2;
    }
    const uint64_t value4 = DAT_145ac6198;
    const uint64_t callResult2 = FUN_1424ed550(arg1, value4);
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 5;
    return callResult2;
}
}   // namespace f4m_140f2a880

// @f4 0x140f2a8d0
namespace f4m_140f2a8d0 {
// The global movement/pathing manager pointer.  src: reasoned name
extern "C" void* DAT_145ac6160;

// Advances the movement for the agent and reports whether it succeeded.
// src: reasoned name
extern "C" bool FUN_1424ed550(void* self, void* manager);

// The movement agent state object.  src: reasoned name
struct Agent
{
    uint8_t m_auGap000[0x198];
    int32_t m_iState;  // 0x198
};

// src: reasoned name — enters the movement state when the update succeeds.
void FUN_140f2a8d0(Agent* self)
{
    if (FUN_1424ed550(self, DAT_145ac6160))
        self->m_iState = 6;
}
}   // namespace f4m_140f2a8d0

// @f4 0x140f2a900
namespace f4m_140f2a900 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac6168;

uint64_t FUN_140f2a900(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac6168;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 7;
    return callResult1;
}
}   // namespace f4m_140f2a900

// @f4 0x140f2a930
namespace f4m_140f2a930 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac6170;

uint64_t FUN_140f2a930(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac6170;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 8;
    return callResult1;
}
}   // namespace f4m_140f2a930

// @f4 0x140f2a960
namespace f4m_140f2a960 {
class DispatchInterface140f2a960_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac61b0;
extern uint64_t DAT_145ac61a8;

uint64_t FUN_140f2a960(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140f2a960_13*>((arg1 + 0x128))->Invoke();
    const uint64_t value3 = DAT_145ac61b0;
    if (static_cast<uint8_t>(callResult1) != 0) {
        return FUN_1424ed550(arg1, value3);
    }
    const uint64_t value4 = DAT_145ac61a8;
    return FUN_1424ed550(arg1, value4);
}
}   // namespace f4m_140f2a960

// @f4 0x140f2a9a0
namespace f4m_140f2a9a0 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac61b8;

uint64_t FUN_140f2a9a0(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac61b8;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 10;
    return callResult1;
}
}   // namespace f4m_140f2a9a0

// @f4 0x140f2a9d0
namespace f4m_140f2a9d0 {
uint64_t FUN_1424ed550(uint64_t, uint64_t);

extern uint64_t DAT_145ac61c0;

uint64_t FUN_140f2a9d0(uint64_t arg1)
{
    const uint64_t value1 = DAT_145ac61c0;
    const uint64_t callResult1 = FUN_1424ed550(arg1, value1);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x198) = 11;
    return callResult1;
}
}   // namespace f4m_140f2a9d0

// @f4 0x140f2aa00
namespace f4m_140f2aa00 {
struct Object_140f2aa00
{
    char pad[0x198];
    uint32_t state;
};

extern void* DAT_145ac61c8;

bool FUN_1424ed550(Object_140f2aa00* self, void* arg);

void FUN_140f2aa00(Object_140f2aa00* self)
{
    if (FUN_1424ed550(self, DAT_145ac61c8))
        self->state = 0xc;
}
}   // namespace f4m_140f2aa00

// @f4 0x140f2aa30
namespace f4m_140f2aa30 {
class MovementControllerNPC {
public:
  enum MOVEMENT_TYPE {
    MT_0, MT_1, MT_2, MT_3, MT_4, MT_5, MT_6, MT_7,
    MT_8, MT_9, MT_10, MT_11, MT_12, MT_13, MT_14, MT_15
  };
  void DoSetMotionDrivenControlsWithTweener();

private:
  char base[0x1a4];
  bool bSetLoaded;
  bool bFullSetLoaded;
  void DoSetAnimationDriven();
  void DoSetMotionDrivenControls();
  void DoSetAnimationDrivenAllowPlannerRotation();
  void DoSetAnimationDrivenAllowControlsRotation();
  void DoSetStaticPathing();
  void ForceCurrentMovementType(MOVEMENT_TYPE aeType);
};
extern void FUN_140f28710(MovementControllerNPC *self);
extern void FUN_140f287d0(MovementControllerNPC *self);
extern void FUN_140f2a5d0(MovementControllerNPC *self);
extern void FUN_140f2a600(MovementControllerNPC *self);
extern void FUN_140f2a8d0(MovementControllerNPC *self);
extern void FUN_140f2a9a0(MovementControllerNPC *self);
extern void FUN_140f2a9d0(MovementControllerNPC *self);

// src: PC_PDB_2019 0x140f2aa30
void MovementControllerNPC::ForceCurrentMovementType(MOVEMENT_TYPE aeType) {
  bSetLoaded = false;
  bFullSetLoaded = false;
  switch (aeType) {
  case MT_0:
  case MT_1:
  case MT_2:
  case MT_3:
  case MT_4:
  case MT_5:
  case MT_6:
  case MT_12:
  case MT_13:
  case MT_14:
  case MT_15:
    FUN_140f28710(this);
    break;
  case MT_10:
  case MT_11:
    FUN_140f287d0(this);
    break;
  }
  switch (aeType) {
  case MT_0:
    DoSetAnimationDriven();
    break;
  case MT_1:
    DoSetMotionDrivenControls();
    break;
  case MT_2:
    FUN_140f2a5d0(this);
    break;
  case MT_3:
    FUN_140f2a600(this);
    break;
  case MT_4:
    DoSetAnimationDrivenAllowPlannerRotation();
    break;
  case MT_5:
    DoSetAnimationDrivenAllowControlsRotation();
    break;
  case MT_6:
    FUN_140f2a8d0(this);
    break;
  case MT_10:
    FUN_140f2a9a0(this);
    break;
  case MT_11:
    FUN_140f2a9d0(this);
    break;
  case MT_12:
    DoSetStaticPathing();
    break;
  case MT_15:
    DoSetMotionDrivenControlsWithTweener();
    break;
  }
}
}   // namespace f4m_140f2aa30

// @f4 0x140f2abe0
namespace f4m_140f2abe0 {
struct ControllerOwner;

struct StateController
{
    virtual ~StateController();
    virtual void Advance();
    virtual void Restart();
    virtual void Complete();
    virtual bool ShouldRestart();
    virtual bool CanAdvance();
    virtual bool ShouldComplete();
};

void FUN_140f2abe0(ControllerOwner* owner)
{
    const size_t controllerOffset = 0x128;
    StateController* controller = reinterpret_cast<StateController*>(
        reinterpret_cast<unsigned char*>(owner) + controllerOffset);

    if (controller->ShouldRestart())
        return controller->Restart();

    if (controller->CanAdvance())
    {
        if (controller->ShouldComplete())
            return controller->Complete();
        return controller->Advance();
    }
}
}   // namespace f4m_140f2abe0

// @f4 0x140f2ac50
namespace f4m_140f2ac50 {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x20];
    void* m20;
};

struct Object2
{
    void* m0;
};

Object2* FUN_14006b2a0();

void* FUN_140f2ac50(void* apArg1, int apArg2)
{
    int value7 = 394;
    if (apArg2 != -0x1)
    {
        if (0 != apArg2)
        {
            if (apArg2 != 1) {
                if (apArg2 != 2)
                {
                    goto L_2f;
                }
                value7 = 0x4a + apArg2;
            } else {
                value7 = 0x4b;
            }
        }
        else
        {
            value7 = 0x4a;
        }
    }
L_2f: ;
    void* value9 = 0;
    if ((int)value7 < 0x18a)
    {
        Object* sub = (Object*)FUN_14006b2a0();
        value9 = *(void**)((uint8_t*)sub + (__int64)(value7) * 8 + 0x20);
    }
    return value9;
}
}   // namespace f4m_140f2ac50

// @f4 0x140f2ace0
namespace f4m_140f2ace0 {
extern char DAT_1458d5220;
extern char DAT_1458d5078;

void FUN_141b41ed0(void* dst, const void* src);

bool FUN_140f2ace0(void* self, uint32_t index, void* dst)
{
    switch (index)
    {
    case 0:
        FUN_141b41ed0(dst, &DAT_1458d5078);
        return true;
    case 1:
        FUN_141b41ed0(dst, &DAT_1458d5220);
        return true;
    }
    return false;
}
}   // namespace f4m_140f2ace0

// @f4 0x140f2ad30
namespace f4m_140f2ad30 {
struct Self140f2ad30 {
    char f0;
    char f1;
    char f2;
    char f3;
    char f4;
    char f5;
    char f6;
    char f7;
    char f8;
    char f9;
    char f10;
    char f11;
    char f12;
    char f13;
    char f14;
    char f15;
    char f16;
    char f17;
    char f18;
    char f19;
    char f20;
    char f21;
    char f22;
    char f23;
    char f24;
    char f25;
    char f26;
    char f27;
    char f28;
    char f29;
    char f30;
    char f31;
    char f32;
    char f33;
    char f34;
    char f35;
    char f36;
    char f37;
    char f38;
    char f39;
    char f40;
    char f41;
    char f42;
    char f43;
    char f44;
    char f45;
    char f46;
    char f47;
    char f48;
    char f49;
    char f50;
    char f51;
    char f52;
    char f53;
    char f54;
    char f55;
    char f56;
    char f57;
    char f58;
    char f59;
    char f60;
    char f61;
    char f62;
    char f63;
    char f64;
    char f65;
    char f66;
    char f67;
    char f68;
    char f69;
    char f70;
    char f71;
    char f72;
    char f73;
    char f74;
    char f75;
    char f76;
    char f77;
    char f78;
    char f79;
    char f80;
    char f81;
    char f82;
    char f83;
    char f84;
    char f85;
    char f86;
    char f87;
    char f88;
    char f89;
    char f90;
    char f91;
    char f92;
    char f93;
    char f94;
    char f95;
    char f96;
    char f97;
    char f98;
    char f99;
    char f100;
    char f101;
    char f102;
    char f103;
    char f104;
    char f105;
    char f106;
    char f107;
    char f108;
    char f109;
    char f110;
    char f111;
    char f112;
    char f113;
    char f114;
    char f115;
    char f116;
    char f117;
    char f118;
    char f119;
    char f120;
    char f121;
    char f122;
    char f123;
    char f124;
    char f125;
    char f126;
    char f127;
    char f128;
    char f129;
    char f130;
    char f131;
    char f132;
    char f133;
    char f134;
    char f135;
    char f136;
    char f137;
    char f138;
    char f139;
    char f140;
    char f141;
    char f142;
    char f143;
    char f144;
    char f145;
    char f146;
    char f147;
    char f148;
    char f149;
    char f150;
    char f151;
    char f152;
    char f153;
    char f154;
    char f155;
    char f156;
    char f157;
    char f158;
    char f159;
    char f160;
    char f161;
    char f162;
    char f163;
    char f164;
    char f165;
    char f166;
    char f167;
    char f168;
    char f169;
    char f170;
    char f171;
    char f172;
    char f173;
    char f174;
    char f175;
    char f176;
    char f177;
    char f178;
    char f179;
    char f180;
    char f181;
    char f182;
    char f183;
    char f184;
    char f185;
    char f186;
    char f187;
    char f188;
    char f189;
    char f190;
    char f191;
    char f192;
    char f193;
    char f194;
    char f195;
    char f196;
    char f197;
    char f198;
    char f199;
    char f200;
    char f201;
    char f202;
    char f203;
    char f204;
    char f205;
    char f206;
    char f207;
    char f208;
    char f209;
    char f210;
    char f211;
    char f212;
    char f213;
    char f214;
    char f215;
    char f216;
    char f217;
    char f218;
    char f219;
    char f220;
    char f221;
    char f222;
    char f223;
    char f224;
    char f225;
    char f226;
    char f227;
    char f228;
    char f229;
    char f230;
    char f231;
    char f232;
    char f233;
    char f234;
    char f235;
    char f236;
    char f237;
    char f238;
    char f239;
    char f240;
    char f241;
    char f242;
    char f243;
    char f244;
    char f245;
    char f246;
    char f247;
    char f248;
    char f249;
    char f250;
    char f251;
    char f252;
    char f253;
    char f254;
    char f255;
    char f256;
    char f257;
    char f258;
    char f259;
    char f260;
    char f261;
    char f262;
    char f263;
    char f264;
    char f265;
    char f266;
    char f267;
    char f268;
    char f269;
    char f270;
    char f271;
    char f272;
    char f273;
    char f274;
    char f275;
    char f276;
    char f277;
    char f278;
    char f279;
    char f280;
    char f281;
    char f282;
    char f283;
    char f284;
    char f285;
    char f286;
    char f287;
    char f288;
    char f289;
    char f290;
    char f291;
    char f292;
    char f293;
    char f294;
    char f295;
    char f296;
    char f297;
    char f298;
    char f299;
    char f300;
    char f301;
    char f302;
    char f303;
    char f304;
    char f305;
    char f306;
    char f307;
    char f308;
    char f309;
    char f310;
    char f311;
    char f312;
    char f313;
    char f314;
    char f315;
    char f316;
    char f317;
    char f318;
    char f319;
    char f320;
    char f321;
    char f322;
    char f323;
    char f324;
    char f325;
    char f326;
    char f327;
    char f328;
    char f329;
    char f330;
    char f331;
    char f332;
    char f333;
    char f334;
    char f335;
    char f336;
    char f337;
    char f338;
    char f339;
    char f340;
    char f341;
    char f342;
    char f343;
    char f344;
    char f345;
    char f346;
    char f347;
    char f348;
    char f349;
    char f350;
    char f351;
    char f352;
    char f353;
    char f354;
    char f355;
    char f356;
    char f357;
    char f358;
    char f359;
    char f360;
    char f361;
    char f362;
    char f363;
    char f364;
    char f365;
    char f366;
    char f367;
    char f368;
    char f369;
    char f370;
    char f371;
    char f372;
    char f373;
    char f374;
    char f375;
    char f376;
    char f377;
    char f378;
    char f379;
    char f380;
    char f381;
    char f382;
    char f383;
    char f384;
    char f385;
    char f386;
    char f387;
    char f388;
    char f389;
    char f390;
    char f391;
    char f392;
    char f393;
    char f394;
    char f395;
    char f396;
    char f397;
    char f398;
    char f399;
    char f400;
    char f401;
    char f402;
    char f403;
    char f404;
    char f405;
    char f406;
    char f407;
    char f408;
    char f409;
    char f410;
    char f411;
    char f412;
    char f413;
    char f414;
    char f415;
    char f416;
    char f417;
    char f418;
    char f419;
    char f420;
    char f421;
    char f422;
    bool value;
};

void FUN_140f2ad30(Self140f2ad30* self)
{
    self->value = true;
}
}   // namespace f4m_140f2ad30

// @f4 0x140f2ad40
namespace f4m_140f2ad40 {
// src: reasoned layout: the controller's part at +0x128 (slots 1-3 are the three ways to stop it)
class MovementControllerStopPart {
public:
    virtual void Slot00();
    virtual void Slot01();  // slot 1
    virtual void Slot02();  // slot 2
    virtual void Slot03();  // slot 3
};

// src: RTTI (.?AVMovementControllerNPC@@); fields from this function
struct MovementControllerStopView {
    uint8_t unk000[0x128];
    MovementControllerStopPart part;  // 128
    uint8_t unk130[0x19c - 0x130];
    int pendingStop;                  // 19C (1, 2 or 3)
    uint8_t unk1A0[7];
    bool unk1A7;                      // 1A7
};

// src: RTTI (slot 10 of MovementControllerNPC's vtable); the function's name is not known. Clears the byte at +0x1A7
// and carries out the pending stop request on the part at +0x128, then clears the request.
void FUN_140f2ad40(MovementControllerStopView* controller)
{
    controller->unk1A7 = false;
    switch (controller->pendingStop) {
    case 0:
        controller->pendingStop = 0;
        break;
    case 1:
        controller->part.Slot02();
        controller->pendingStop = 0;
        break;
    case 2:
        controller->part.Slot01();
        controller->pendingStop = 0;
        break;
    case 3:
        controller->part.Slot03();
        controller->pendingStop = 0;
        break;
    default:
        controller->pendingStop = 0;
        break;
    }
}
}   // namespace f4m_140f2ad40

// @f4 0x140f2add0
namespace f4m_140f2add0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: RTTI (.?AVMovementControllerNPC@@); fields from these functions
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock lock;          // 30
    void* unk38;
    void* unk40;
    uint32_t agentCount;      // 48
    uint32_t unk4C;
    void* agents;             // 50
    void* unk58;
    void* unk60;
    void* unk68;
    void* pathFollower;       // 70
};

void FUN_140f2b8f0(void** agents, void* a, void* b, uint32_t count) throw();  // dispatches to the agents

// src: RTTI (slot 1 of MovementControllerNPC's vtable) and a reasoned name. Under the controller's lock, dispatches the
// two arguments to its agents.
void DispatchToAgents(MovementControllerNPC* controller, void* a, void* b)
{
    BSAutoSpinLock locker(&controller->lock);
    FUN_140f2b8f0(&controller->agents, a, b, controller->agentCount);
}
}   // namespace f4m_140f2add0

// @f4 0x140f2ae50
namespace f4m_140f2ae50 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: RTTI (.?AVMovementControllerNPC@@); fields from these functions
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock lock;          // 30
    void* unk38;
    void* unk40;
    uint32_t agentCount;      // 48
    uint32_t unk4C;
    void* agents;             // 50
    void* unk58;
    void* unk60;
    void* unk68;
    void* pathFollower;       // 70
};

// src: modding community (BSIntrusiveRefCounted: the reference count at +8)
struct MovementInterface {
    void* vtable;
    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: copying takes a reference)
struct MovementInterfacePointer {
    MovementInterface* object;

    MovementInterfacePointer(const MovementInterfacePointer& other) : object(other.object)
    {
        if (other.object) {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
};

// src: modding community (BSTArray<BSTSmartPointer<...>> at +0x38 of the controller: heap block, then the count)
struct MovementInterfaceArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void PushBack(const MovementInterfacePointer& item) throw()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(MovementInterfacePointer));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<MovementInterfacePointer*>(allocator.data)[index]) MovementInterfacePointer(item);
        }
    }
};

// src: RTTI (slot 2 of MovementControllerNPC's vtable); the function's name is not known. Under the controller's
// lock, appends a reference to the given interface to the array at +0x38.
void FUN_140f2ae50(MovementControllerNPC* controller, const MovementInterfacePointer& item)
{
    BSAutoSpinLock locker(&controller->lock);
    reinterpret_cast<MovementInterfaceArray*>(&controller->unk38)->PushBack(item);
}
}   // namespace f4m_140f2ae50

// @f4 0x140f2af10
namespace f4m_140f2af10 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: RTTI (.?AVMovementControllerNPC@@); fields from these functions
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    BSSpinLock lock;          // 30
    void* unk38;
    void* unk40;
    uint32_t agentCount;      // 48
    uint32_t unk4C;
    void* agents;             // 50
    void* unk58;
    void* unk60;
    void* unk68;
    void* pathFollower;       // 70
};

void FUN_140db2460(void* follower, void* argument) throw();  // the path follower's handler

// src: RTTI (slot 3 of MovementControllerNPC's vtable) and a reasoned name. Under the controller's lock, passes the
// argument to its path follower when it has one.
void ForwardToPathFollower(MovementControllerNPC* controller, void* argument)
{
    BSAutoSpinLock locker(&controller->lock);
    if (controller->pathFollower) {
        FUN_140db2460(controller->pathFollower, argument);
    }
}
}   // namespace f4m_140f2af10

// @f4 0x140f2af90
namespace f4m_140f2af90 {
struct MovementVector;

struct NPCMovementQuery
{
    virtual ~NPCMovementQuery();
    virtual bool FUN_140f2af90(MovementVector& position, MovementVector& velocity);
    virtual bool ReadPreviousMovement(MovementVector& position, MovementVector& velocity);
    virtual bool ReadPosition(MovementVector& position);
    virtual bool ReadVelocity(MovementVector& velocity);
};

bool NPCMovementQuery::FUN_140f2af90(MovementVector& position, MovementVector& velocity)
{
    return ReadPosition(position) && ReadVelocity(velocity);
}
}   // namespace f4m_140f2af90

// @f4 0x140f2afe0
namespace f4m_140f2afe0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& src) : x(src.x), y(src.y), z(src.z) {}
    NiPoint3& operator=(const NiPoint3& src) { x = src.x; y = src.y; z = src.z; return *this; }
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;

class NiMatrix3 {
public:
    NiPoint3 TransposeTimes(const NiPoint3& pt) const {
        return NiPoint3(entry[0][0] * pt.x + entry[1][0] * pt.y + entry[2][0] * pt.z,
            entry[0][1] * pt.x + entry[1][1] * pt.y + entry[2][1] * pt.z,
            entry[0][2] * pt.x + entry[1][2] * pt.y + entry[2][2] * pt.z);
    }
    float entry[3][4];
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x40];
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
    float GetScale() const;
    char pad50[0xC0];
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    char pad08[0x10];
};

class IMovementState {
public:
    virtual ~IMovementState();
    void GetCCRotation(NiMatrix3& arRetRotation) const;
};

class Actor : public TESObjectREFR, public MagicTarget, public IMovementState {
};

namespace AnimationSystemUtils {
    bool GetDeltaTransform(const IAnimationGraphManagerHolder& arHolder, float afScale, float afDeltaTime, NiPoint3& arTranslate, NiPoint3& arEulerRotation, bool& arbInBlendOnlyTransition);
}

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    char pad08[0x118];
};

class IMovementMessageInterface { public: virtual ~IMovementMessageInterface(); };
class IMovementMotionDrivenControl { public: virtual ~IMovementMotionDrivenControl(); };
class IMovementSelectIdle { public: virtual ~IMovementSelectIdle(); };
class IMovementDirectControl { public: virtual ~IMovementDirectControl(); };
class IMovementPlannerDirectControl { public: virtual ~IMovementPlannerDirectControl(); };
class IMovementQueryAnimDeltas {
public:
    virtual ~IMovementQueryAnimDeltas();
private:
    virtual bool GetRemainingDeltas(float afTimeRemaining, NiPoint3& arOutRemainingDelta, NiPoint3& arOutRemainingRotDelta) const = 0;
};

class MovementControllerNPC : public MovementControllerAI, public IMovementMessageInterface, public IMovementMotionDrivenControl,
    public IMovementSelectIdle, public IMovementDirectControl, public IMovementPlannerDirectControl, public IMovementQueryAnimDeltas {
public:
    char pad150[0x40];
    Actor* pActor;
private:
    virtual bool GetRemainingDeltas(float afTimeRemaining, NiPoint3& arOutRemainingDelta, NiPoint3& arOutRemainingRotDelta) const;
};

// src: PC_PDB_2019 0x140f2afe0
bool MovementControllerNPC::GetRemainingDeltas(float afTimeRemaining, NiPoint3& arOutRemainingDelta, NiPoint3& arOutRemainingRotDelta) const
{
    arOutRemainingDelta = DAT_145c08da0;
    arOutRemainingRotDelta = DAT_145c08da0;
    if (pActor) {
        bool binTransition = false;
        NiPoint3 delta = DAT_145c08da0;
        if (AnimationSystemUtils::GetDeltaTransform(*pActor, pActor->GetScale(), afTimeRemaining, delta, arOutRemainingRotDelta, binTransition)) {
            NiMatrix3 rot;
            pActor->GetCCRotation(rot);
            arOutRemainingDelta = rot.TransposeTimes(delta);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f2afe0

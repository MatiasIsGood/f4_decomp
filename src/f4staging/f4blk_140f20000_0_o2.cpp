// src/f4staging/f4blk_140f20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f20970
namespace f4m_140f20970 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual uint8_t vf9();
};

extern unsigned char DAT_146594838[];
Object2* FUN_140dadbf0(void*);

uint8_t FUN_140f20970(Object* apArg1)
{
    uint8_t value8 = 0;
    Object2* result = (Object2*)FUN_140dadbf0(apArg1->pActor);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(DAT_146594838);
            if (result2 != 0)
            {
                value8 = result2->vf9();
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace f4m_140f20970

// @f4 0x140f209f0
namespace f4m_140f209f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* pActor;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int32_t m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual uint8_t vf10();
};

extern uint8_t DAT_146594838[];
extern "C" Object2* FUN_140dadbf0(void*);

uint8_t FUN_140f209f0(Object* a)
{
    uint8_t result = 1;
    Object2* controller = (Object2*)FUN_140dadbf0(a->pActor);
    Object3* movement = controller->m0;
    if (controller->m0 != 0)
    {
        Object3* pinned = controller->m0;
        _InterlockedIncrement((long*)&controller->m0->m8);
        if (pinned != 0)
        {
            Object4* path = (Object4*)pinned->vf3(&DAT_146594838[0]);
            if (path != 0)
            {
                result = path->vf10();
            }
            if (_InterlockedDecrement((long*)&pinned->m8) == 0)
            {
                pinned->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace f4m_140f209f0

// @f4 0x140f20ba0
namespace f4m_140f20ba0 {
extern uint8_t DAT_146594830;
extern uint8_t DAT_146594838;

class RefObj {
public:
    virtual void Release(unsigned int flags) = 0;
    virtual void unk08(void* arg) = 0;
    virtual void unk10() = 0;
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            Release(1);
    }

    long refCount;
};

class Manager : public RefObj {
public:
    virtual RefObj* find(void* key) = 0;
};

class Entry : public RefObj {
public:
    virtual unsigned int state(void** p) = 0;
    virtual unsigned int check(void** p) = 0;
};

class BSPathingRequest : public RefObj {};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) : ptr(o.ptr) {
        if (o.ptr)
            _InterlockedIncrement(&((RefObj*)o.ptr)->refCount);
    }
};

class MovementControllerNPC : public RefObj {};

class Actor {
public:
    virtual ~Actor() {}
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

class ActorMover {
public:
    void* unk00;
    Actor* pActor;
    bool IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut);
};

// src: PC_PDB_2019 0x140f20ba0
bool ActorMover::IsRequestCompleteResend(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, bool* apRequestFailedOut)
{
    bool result = true;
    bool out = result;

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ctrl = pActor->QMovementControllerNPC();
    RefObj* manager = (RefObj*)ctrl.ptr;
    int index = -1;

    if (manager)
    {
        RefObj* found = ((Manager*)manager)->find(&DAT_146594838);
        if (found)
        {
            void* local = 0;
            found->unk08(&local);

            if (local && arRequest.ptr == local)
            {
                result = ((Entry*)found)->state(&local) == 1;
                out = ((Entry*)found)->check(&local) == 1;
            }
            else
            {
                result = false;
                out = false;
                RefObj* setter = ((Manager*)manager)->find(&DAT_146594830);
                if (setter)
                    setter->unk08(&arRequest);
            }

            if (local)
            {
                ((RefObj*)local)->DecRef();
            }
        }
    }

    if (apRequestFailedOut)
        *apRequestFailedOut = out;

    if (manager)
    {
        manager->DecRef();
    }
    return result;
}
}   // namespace f4m_140f20ba0

// @f4 0x140f20cf0
namespace f4m_140f20cf0 {
struct Controller;
struct ControllerSource;
struct ControllerState;
struct InterfaceId;

extern const InterfaceId DAT_146594838;

struct ControllerOperations
{
    void (*destroy)(Controller*, uint32_t);
    void (*retainResources)(Controller*);
    void (*releaseResources)(Controller*);
    ControllerState* (*query)(Controller*, const InterfaceId&);
};

struct Controller
{
    const ControllerOperations* operations;
    volatile long references;
};

struct StateOperations
{
    void (*reserved[13])();
    bool (*isReady)(ControllerState*);
};

struct ControllerState
{
    const StateOperations* operations;
};

struct ControllerReference
{
    Controller* controller;

    explicit ControllerReference(const ControllerReference& source) : controller(source.controller)
    {
        if (source.controller)
            _InterlockedIncrement(&source.controller->references);
    }

    void ReleaseNonNull()
    {
        if (!_InterlockedDecrement(&controller->references))
            controller->operations->destroy(controller, 1);
    }
};

struct ControllerTask
{
    void* dispatch;
    ControllerSource* source;

    bool FUN_140f20cf0();
};

const ControllerReference& FUN_140dadbf0(ControllerSource* source);

bool ControllerTask::FUN_140f20cf0()
{
    bool ready = false;
    ControllerReference retained(FUN_140dadbf0(source));
    if (retained.controller)
    {
        ControllerState* state = retained.controller->operations->query(retained.controller, DAT_146594838);
        if (state)
            ready = state->operations->isReady(state);
        retained.ReleaseNonNull();
    }
    return ready;
}
}   // namespace f4m_140f20cf0

// @f4 0x140f20d70
namespace f4m_140f20d70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual unsigned char vf11();
};


extern unsigned char DAT_146594838[];
Object2* FUN_140dadbf0(void*);

unsigned char FUN_140f20d70(Object* apArg1)
{
    Object2* result;
    Object3* value3;
    void* value2;
    Object4* result2;
    unsigned char result3;
    void* result4;
    result = (Object2*)FUN_140dadbf0(apArg1->m8);
    value3 = result->m0;
    if (result->m0 != 0)
    {
        value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        value3 = (Object3*)value2;
    }
    unsigned char value6;
    if (value3 != 0)
    {
        result2 = (Object4*)value3->vf3(DAT_146594838);
        if (result2 == 0)
        {
            goto L_4c;
        }
        result3 = result2->vf11();
        if (result3 == 0)
        {
            goto L_4c;
        }
        value6 = 1;
    }
    else
    {
        L_4c: ;
        value6 = 0;
    }
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            result4 = value3->vf0(1);
        }
    }
    return value6;
}
}   // namespace f4m_140f20d70

// @f4 0x140f20df0
namespace f4m_140f20df0 {
class BSFixedString;
struct IMovementInterface;
struct BSTSmartPointerIntrusiveRefCount {};

// src: RTTI and movement controller symbols. Reference count inferred from ownership operations.
class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ControllerVirtual1();
    virtual void ControllerVirtual2();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

    long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: Pathing request symbols. Reference count and type query inferred from usage.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    long DecRef() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

    long refCount;
};

// src: Smart pointer types in the movement controller and pathing request signatures.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    ~BSTSmartPointer() {
        T* object = pointer;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* Acquire() const {
        T* object = 0;
        if (pointer) {
            object = pointer;
            _InterlockedIncrement(&object->refCount);
        }
        return object;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI and MovementPathManagerArbiter symbols. Request query inferred from its output.
class IMovementQueryPathingState {
public:
    virtual ~IMovementQueryPathingState();
    virtual void GetCurrentRequest(BSPathingRequest*& request) const;
    virtual void PathingStateVirtual2();
    virtual void PathingStateVirtual3();
    virtual void PathingStateVirtual4();
    virtual void PathingStateVirtual5();
    virtual void PathingStateVirtual6();
    virtual void PathingStateVirtual7();
    virtual void PathingStateVirtual8();
    virtual void PathingStateVirtual9();
    virtual void PathingStateVirtual10();
    virtual bool IsPathing() const;
};

extern BSFixedString DAT_146594838;

// src: PC_PDB_2019 movement controller getter.
class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

unsigned int FUN_140798c50(); // src: PC_PDB_2019 PathingRequestStopMoving::GetClassType

// src: PC_PDB_2019 ActorMover layout.
class ActorMover {
public:
    virtual ~ActorMover();
    bool IsStopping() const;

private:
    Actor* pActor;
};

// src: PC_PDB_2019 0x140f20df0
bool ActorMover::IsStopping() const {
    bool stopping = false;
    MovementControllerNPC* controller = pActor->QMovementControllerNPC().Acquire();
    if (controller) {
        const IMovementQueryPathingState* pathingState =
            reinterpret_cast<const IMovementQueryPathingState*>(controller->GetInterface(DAT_146594838));
        if (pathingState && pathingState->IsPathing()) {
            BSPathingRequest* sprequest = 0;
            pathingState->GetCurrentRequest(sprequest);
            stopping = sprequest && sprequest->GetType() == FUN_140798c50();
            BSPathingRequest* request = sprequest;
            if (request && request->DecRef() == 0) {
                delete request;
            }
        }
        if (controller->DecRef() == 0) {
            delete controller;
        }
    }
    return stopping;
}
}   // namespace f4m_140f20df0

// @f4 0x140f20ee0
namespace f4m_140f20ee0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char FUN_140f20ee0();
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object4* vf3(void*);
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual unsigned char vf12();
};

extern unsigned char DAT_146594838[];
Object2* FUN_140dadbf0(void*);

unsigned char Object::FUN_140f20ee0()
{
    unsigned char value8 = 0;
    Object2* result = (Object2*)FUN_140dadbf0(this->m8);
    Object3* value9 = result->m0;
    if (result->m0 != 0)
    {
        Object3* value2 = result->m0;
        _InterlockedIncrement((long*)&result->m0->m8);
        if (value2 != 0)
        {
            Object4* result2 = (Object4*)value2->vf3(DAT_146594838);
            if (result2 != 0)
            {
                value8 = result2->vf12();
            }
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace f4m_140f20ee0

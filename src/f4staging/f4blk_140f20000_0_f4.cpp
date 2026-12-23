// src/f4staging/f4blk_140f20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140f20a70
namespace f4m_140f20a70 {
// src: PC_PDB_2019 (class key)
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject)
    {
        if (other.pObject) {
            RefManager::Acquire(other.pObject);
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (class key)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// The movement interface the controller hands out for the pathing query; slots named by use.  src: reasoned name
class UnkPathingInterface {
public:
    virtual ~UnkPathingInterface();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void Unk10() = 0;
    virtual int GetRequestState(BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual int GetRequestResult(BSTSmartPointer<BSPathingRequest>& request) = 0;
};

struct UnkInterfaceID;
extern UnkInterfaceID DAT_146594838;

// src: PC_PDB_2019 (class key)
class MovementControllerNPC : public BSIntrusiveRefCounted {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
    virtual void Unk08();
    virtual void Unk10();
    // Returns the controller's interface registered under the given id, or null.  src: reasoned name
    virtual UnkPathingInterface* QueryInterface(const UnkInterfaceID& id);
};

// src: PC_PDB_2019 (class key)
class Actor {
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (class key)
class ActorMover {
public:
    virtual ~ActorMover();

    bool IsRequestComplete(BSTSmartPointer<BSPathingRequest>& request, bool* succeeded) const;

    Actor* actor;  // 08
};

// src: PC_PDB_2019 0x140f20a70
bool ActorMover::IsRequestComplete(BSTSmartPointer<BSPathingRequest>& request, bool* succeeded) const
{
    bool complete = true;
    bool success = true;
    BSTSmartPointer<MovementControllerNPC> controller(actor->QMovementControllerNPC());
    if (controller.pObject) {
        UnkPathingInterface* pathing = controller.pObject->QueryInterface(DAT_146594838);
        if (pathing) {
            BSTSmartPointer<BSPathingRequest> current;
            pathing->GetCurrentRequest(current);
            if (current.pObject && request.pObject == current.pObject) {
                complete = pathing->GetRequestState(current) == 1;
                success = pathing->GetRequestResult(current) == 1;
            } else {
                complete = false;
                success = false;
            }
        }
    }
    if (succeeded) {
        *succeeded = success;
    }
    return complete;
}
}   // namespace f4m_140f20a70

// @f4 0x140f20f60
namespace f4m_140f20f60 {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSPathingRequest); the goal and flag offsets are read from the game code
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    char cRequestData0C[0x4c];
    NiPoint3 kGoalLocation;          // 0x58
    char cRequestData64[0x1e];
    unsigned char cRequestFlags;     // 0x82
    // bit 1 of the request flags
    bool IsFlag1Set() const { return (cRequestFlags & 2u) > 0u; }
};

// The path-following interface of the movement controller (slot 1 gives the current request).
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arspRequest) const;
};

// src: PC_PDB_2019 (MovementControllerNPC; slot 3 looks an interface up by its id)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* QueryInterface(const void* apInterfaceID);
};

extern const char DAT_146594838[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::GetCurrentGoal)
class ActorMover
{
public:
    bool GetCurrentGoal(NiPoint3& arRetLocation) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// The goal of the path the actor is following, if it has one.
// src: PC_PDB_2019 0x140f20f60
bool ActorMover::GetCurrentGoal(NiPoint3& arRetLocation) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->QueryInterface(DAT_146594838);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingRequest> spRequest;
            if (pPathFollowing->GetCurrentRequest(spRequest) && !spRequest->IsFlag1Set())
            {
                arRetLocation = spRequest->kGoalLocation;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140f20f60

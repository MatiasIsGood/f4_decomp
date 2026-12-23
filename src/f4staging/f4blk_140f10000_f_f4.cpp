// src/f4staging/f4blk_140f10000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f1f300
namespace f4m_140f1f300 {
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

// src: PC_PDB_2019 (BSPathingRequest::SetActorAvoidanceParametersNoActor)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    void SetActorAvoidanceParametersNoActor();
};

class BSPathingSolution;

// src: PC_PDB_2019 (BSPathing::MakeSimpleRequestFromPath)
class BSPathing
{
public:
    bool MakeSimpleRequestFromPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest) const;
};

// The path-following interface of the movement controller; slot 3 takes a precomputed path and its request.
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest);
};

// src: PC_PDB_2019 (MovementControllerNPC); slot 3 looks an interface up by the address of its id
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* unresolved_vfunc_3(const void* apInterfaceID);
};

extern BSPathing* DAT_1458ceb18;     // BSPathing::pInstance
extern const char DAT_146594830[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::SetStaticPath)
class ActorMover
{
public:
    bool SetStaticPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest);

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// Starts a precomputed path through the actor's movement controller.
// src: PC_PDB_2019 0x140f1f300
bool ActorMover::SetStaticPath(const BSTSmartPointer<BSPathingSolution>& aspPath, BSTSmartPointer<BSPathingRequest>& aspRequest)
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->unresolved_vfunc_3(DAT_146594830);
        if (pPathFollowing)
        {
            DAT_1458ceb18->MakeSimpleRequestFromPath(aspPath, aspRequest);
            if (aspRequest)
            {
                aspRequest->SetActorAvoidanceParametersNoActor();
                pPathFollowing->unresolved_vfunc_3(aspPath, aspRequest);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140f1f300

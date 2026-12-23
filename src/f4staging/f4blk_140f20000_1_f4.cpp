// src/f4staging/f4blk_140f20000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140f21050
namespace f4m_140f21050 {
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

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (BSPathingLocation layout and operator=)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                       // 0x10
    const void* pNavMeshes;                              // 0x18: const BSTArray<const BSNavmeshInfo*>*
    BSTSmartPointer<BSPathingCell> spCell;               // 0x20
    unsigned short usTriangle;                           // 0x28
    unsigned char uiFlags;                               // 0x2a
    unsigned char uiClientData;                          // 0x2b
    unsigned int uiPad2C;

    // bit 1 of the location flags
    bool IsFlag1Set() const { return (uiFlags & 2u) > 0u; }
};

// src: PC_PDB_2019 (BSPathingRequest); the goal and flag offsets are read from the game code
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    char cRequestData0C[0x4c];
    BSPathingLocation kGoalLocation; // 0x58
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
    bool GetCurrentGoal(BSPathingLocation& arRetLocation) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// The goal of the path the actor is following, if it has one.
// src: PC_PDB_2019 0x140f21050
bool ActorMover::GetCurrentGoal(BSPathingLocation& arRetLocation) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->QueryInterface(DAT_146594838);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingRequest> spRequest;
            if (pPathFollowing->GetCurrentRequest(spRequest) && !spRequest->kGoalLocation.IsFlag1Set())
            {
                arRetLocation = spRequest->kGoalLocation;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140f21050

// @f4 0x140f21130
namespace f4m_140f21130 {
class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int);
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedExchangeAdd(&uiRefCount, -1) - 1 == 0)
            DeleteThis(1);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RP>
class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            rhs.pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pOld = pPtr;
        if (rhs.pPtr != pOld)
        {
            T* pNew = rhs.pPtr;
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }
};

class IMovementQueryPathingRequest
{
public:
    virtual void Slot00();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

class MovementControllerNPC
{
public:
    virtual void DeleteThis(unsigned int);
    virtual void Slot08();
    virtual void Slot10();
    virtual IMovementQueryPathingRequest* QueryInterface(void* apType);
    volatile long uiRefCount;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& FUN_140dadbf0() const;
};

extern uint8_t DAT_146594838;

class ActorMover
{
public:
    virtual ~ActorMover();
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const;
    Actor* pActor;
};

// src: PC_PDB_2019 0x140f21130
bool ActorMover::GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spController(pActor->FUN_140dadbf0());
    if (spController)
    {
        IMovementQueryPathingRequest* pQuery = spController->QueryInterface(&DAT_146594838);
        if (pQuery)
        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
            if (pQuery->GetCurrentRequest(sprequest))
            {
                aspRetPathingRequest = sprequest;
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140f21130

// @f4 0x140f213a0
namespace f4m_140f213a0 {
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

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (BSPathingLocation layout and operator=)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                       // 0x10
    const void* pNavMeshes;                              // 0x18: const BSTArray<const BSNavmeshInfo*>*
    BSTSmartPointer<BSPathingCell> spCell;               // 0x20
    unsigned short usTriangle;                           // 0x28
    unsigned char uiFlags;                               // 0x2a
    unsigned char uiClientData;                          // 0x2b
    unsigned int uiPad2C;

    // bit 1 of the location flags
    bool IsFlag1Set() const { return (uiFlags & 2u) > 0u; }
};

struct DistanceFromPointToPathInfo;

// src: PC_PDB_2019 (BSPathingSolution: intrusive count first, ~BSPathingSolution, ComputeDistanceFromPathAndGoal)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arInfo);
};

// The path-following interface of the movement controller (slot 1 gives the current request).
class IMovementPathFollowing
{
public:
    virtual ~IMovementPathFollowing();
    virtual bool unresolved_vfunc_1(void* apRequest) const;
    virtual bool unresolved_vfunc_2(BSTSmartPointer<BSPathingSolution>& arspPath) const;   // fills the current path
};

// src: PC_PDB_2019 (MovementControllerNPC; slot 3 looks an interface up by its id)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementPathFollowing* unresolved_vfunc_3(const void* apInterfaceID);   // looks an interface up by its id
};

extern const char DAT_146594838[];   // the path-following interface id

// src: PC_PDB_2019 (Actor::QMovementControllerNPC)
class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 (ActorMover::ComputeDistanceFromPathAndGoal)
class ActorMover
{
public:
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arRetDistanceInfo) const;

    void* pUnknown00;
    Actor* pActor;   // 0x08
};

// Measures how far a location is from the path the actor is following and from its goal.
// src: PC_PDB_2019 0x140f213a0
bool ActorMover::ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arRetDistanceInfo) const
{
    bool bResult = false;
    BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
    if (spController)
    {
        IMovementPathFollowing* pPathFollowing = spController->unresolved_vfunc_3(DAT_146594838);
        if (pPathFollowing)
        {
            BSTSmartPointer<BSPathingSolution> spPath;
            if (pPathFollowing->unresolved_vfunc_2(spPath))
                bResult = spPath->ComputeDistanceFromPathAndGoal(arLocation, arRetDistanceInfo);
        }
    }
    return bResult;
}
}   // namespace f4m_140f213a0

// @f4 0x140f214a0
namespace f4m_140f214a0 {
class TESObjectREFR;

template <unsigned int N, unsigned int I>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther);
    BSPointerHandle& operator=(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; return *this; }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    volatile long refCount;
};

class PathingDoor {
public:
    virtual ~PathingDoor();
    virtual uint32_t GetType() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;

    volatile long refCount;
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual void Unk08();
    virtual uint32_t GetType() const;

    volatile long refCount;
};

class MovementMessageActivateDoor : public MovementMessage {
public:

    BSTSmartPointer<PathingDoor> spDoor;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    char data[0x30];
};


class IMovementPlayActionInterface {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage>& arspAction, float& arfIgnore, BSPathingLocation& arLocation);
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk08();
    virtual void Unk10();
    virtual IMovementPlayActionInterface* FindInterface(const char* apInterfaceName);

    volatile long refCount;
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class ActorMover {
public:
    virtual ~ActorMover();
    bool GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOutDoor, BSPathingLocation& arOutMarkerLocation) const;

    Actor* pActor;
};

extern char DAT_1465948e0[];
extern "C" uint32_t FUN_142534e90();
extern "C" uint32_t FUN_140777a40();

bool ActorMover::GetNextTeleportDoorOnLoadedPath(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOutDoor, BSPathingLocation& arOutMarkerLocation) const
{
    bool bResult = pActor != 0;
    if (bResult) {
        const BSTSmartPointer<MovementControllerNPC>& src = pActor->QMovementControllerNPC();
        MovementControllerNPC* controller = src.pPtr;
        if (src.pPtr)
            _InterlockedIncrement(&src.pPtr->refCount);
        if (controller) {
            IMovementPlayActionInterface* pinterface = controller->FindInterface(DAT_1465948e0);
            if (pinterface) {
                BSTSmartPointer<MovementMessage> spaction;
                BSPathingLocation actionLocation;
                float fignore = 0.0f;
                if (pinterface->GetNextAction(spaction, fignore, actionLocation) && spaction->GetType() == FUN_142534e90()) {
                    const BSTSmartPointer<PathingDoor>& srcDoor = static_cast<MovementMessageActivateDoor*>(spaction.pPtr)->spDoor;
                    PathingDoor* door = srcDoor.pPtr;
                    if (srcDoor.pPtr)
                        _InterlockedIncrement(&srcDoor.pPtr->refCount);
                    if (door && door->GetType() == FUN_140777a40()) {
                        bResult = true;
                        arhOutDoor = door->QDoor();
                        arOutMarkerLocation = actionLocation;
                    } else {
                        bResult = false;
                    }
                    if (door && _InterlockedExchangeAdd(&door->refCount, -1) - 1 == 0)
                        delete door;
                } else {
                    bResult = false;
                }
            }
            if (_InterlockedDecrement(&controller->refCount) == 0)
                delete controller;
        }
    }
    return bResult;
}
}   // namespace f4m_140f214a0

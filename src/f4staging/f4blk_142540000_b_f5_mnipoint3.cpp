// src/f4staging/f4blk_142540000_b_f5_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <algorithm>
#include "Setting.h"
#include "BSReadWriteLock.h"

// @f4 0x14254b9a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14254b9a0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14254b9a0 (function name, locals, class layouts); the interface slots are read from the calls

void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

// src: PC_PDB_2019 (NiPoint3A, 0x10 bytes: a NiPoint3 padded to one aligned SIMD register)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; return *this; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }

    float pad_000c;
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefManager<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arRhs) : pPtr(arRhs.pPtr) { RefManager<T>::Acquire(arRhs.pPtr); }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld)
        {
            RefManager<T>::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool unknown048() const;
};

class BSNavmeshInfo;

// src: PC_PDB_2019 (bspathfinding/bspathinglocation.h, 0x30 bytes)
class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& arPoint, const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    void SetLocation(const NiPoint3& arPoint);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};


class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool unknown030() const;
    virtual bool unknown038() const;
    virtual bool unknown040() const;
    virtual bool unknown048() const;
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual bool unknown080(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor) const;
};

class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool unknown020(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor) const;
};

class BSPathingSolution;

class MovementMessage : public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    virtual ~MovementMessage();
};

class MovementMessageActivateDoor : public MovementMessage
{
public:
    MovementMessageActivateDoor(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor);

    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
    void* pUnknown18;
};

class IMovementMessageInterface
{
public:
    virtual ~IMovementMessageInterface();
    virtual void unknown008();
    virtual void unknown010(const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arspMessage);
};

class IMovementQueryPathFollowing
{
public:
    class INodeVisitor
    {
    public:
        virtual ~INodeVisitor();
        virtual bool Visit(const void* apNode) = 0;
    };

    virtual ~IMovementQueryPathFollowing();
    virtual void unknown008() const;
    virtual void unknown010() const;
    virtual void unknown018() const;
    virtual void unknown020() const;
    virtual void unknown028() const;
    virtual void unknown030() const;
    virtual void unknown038() const;
    virtual void unknown040() const;
    virtual void unknown048() const;
    virtual void unknown050() const;
    virtual void unknown058() const;
    virtual void unknown060() const;
    virtual void unknown068() const;
    virtual bool unknown070(float afDistance, NiPoint3& arPoint, NiPoint3& arTangent, const float& arfLimit) const;
    bool GetPointAtDistance(float afDistance, NiPoint3& arPoint, NiPoint3& arTangent, float afLimit = -1.0f) const
    {
        return unknown070(afDistance, arPoint, arTangent, afLimit);
    }
    virtual void unknown078() const;
    virtual void unknown080() const;
    virtual void unknown088() const;
    virtual void unknown090() const;
    virtual bool unknown098(NiPoint3A& arPoint, float& arfDistance) const;
    virtual void unknown0a0() const;
    virtual void unknown0a8() const;
    virtual void unknown0b0() const;
    virtual void unknown0b8() const;
    virtual void unknown0c0() const;
    virtual bool IterateOverNextNodes(INodeVisitor& arVisitor) const;
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(const void* apID);
};

// src: PC_PDB_2019 (bspathfinding/imovementstate.h; slot names as in the verified 0x142544cd0)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const;
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const;
    virtual void DoGetCurrentMaxSpeeds(void* apMaxSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;

    void GetPathingLocation(BSPathingLocation& arLocation) const { DoGetPathingLocation(arLocation); }
    void GetEulerAngles(NiPoint3& arAngles) const { DoGetEulerAngles(arAngles); }
    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    float GetMovementWidth() const { return DoGetMovementWidth(); }
    float GetMovementLength() const { return DoGetMovementLength(); }
    float GetMovementHeight() const { return DoGetMovementHeight(); }
    float DenormalizeAcceleration(float afAcceleration) const;
};

namespace MovementUtils
{
    bool ComputeTimeAndDistanceToStop(float afSpeed, float afDeceleration, float& arfTime, float& arfDistance);
}

class BSPathing
{
public:
    bool GetNavMeshZForLocation(BSPathingLocation& arLocation, float& arfZ);
};

// src: PC_PDB_2019 (MovementAvoidBoxQuery, 0x40 bytes)
class MovementAvoidBoxQuery
{
public:
    BSPathingLocation Location;
    float fWidth;
    float fLength;
    float fHeading;
    float fUnknown3C;
};

// src: PC_PDB_2019 (MovementAvoidBoxResult, 0x10 bytes)
class MovementAvoidBoxResult
{
public:
    MovementAvoidBoxResult() : eResult(-1) {}

    int eResult;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PC_PDB_2019 (MovementAvoidBoxResultSignal, 0x18 bytes)
class MovementAvoidBoxResultSignal
{
public:
    bool GetResult(MovementAvoidBoxResult& arResult)
    {
        bool bReady = _InterlockedCompareExchange(&iSignal, -1, 1) == 1;
        if (bReady)
        {
            arResult = Result;
            _InterlockedExchange(&iSignal, 0);
        }
        return bReady;
    }

    MovementAvoidBoxResult Result;
    long iSignal;
};

class MovementAvoidBoxManager
{
public:
    bool AddOperation(unsigned int auiID, const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal& arSignal);
};

extern BSPathing* DAT_1458ceb18;
extern MovementAvoidBoxManager* DAT_145a6bda8;
extern const unsigned char DAT_1465948e0[];
extern const unsigned char DAT_1465946a0[];
extern SettingT<INISettingCollection> bAvoidBoxTriggersFailure;
extern SettingT<INISettingCollection> fMaxDistanceToOpenDoor;
extern const float DAT_142c4b1b8;
extern const float DAT_142c4b1a0;
extern const float DAT_142c89538;
extern const float DAT_142c5fdb0;
extern const float DAT_142c4b1f0;

namespace MovementPathManagerAgentReturnData
{
    enum AGENT_RESULT
    {
        AGENT_CONTINUE = 0,
        AGENT_FAILED = 1,
        AGENT_WAIT = 2,
        AGENT_REPATH = 3,
        AGENT_FAILED_NO_PATH = 4
    };
}

struct MovementPathManagerUpdateData
{
    enum UPDATE_TYPE
    {
    };

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pUnknown08;
    const IMovementState* pMovementState;
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
};

namespace
{
    class SkipJumpNode : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        SkipJumpNode(float afDistance, BSPathingLocation& arLocation, NiPoint3& arTangent)
            : fDistance(afDistance), pLocation(&arLocation), pTangent(&arTangent), bDone(false)
        {
        }
        virtual bool Visit(const void* apNode);

        float fDistance;
        BSPathingLocation* pLocation;
        NiPoint3* pTangent;
        bool bDone;
    };

    class IsClosedDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        IsClosedDoorOnPath(float afMaxDistance, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
            : DoorLocation(NiPoint3::ZERO), pspDoor(&arspDoor), bFound(false)
        {
            if (fMaxDistanceToOpenDoor.Float() < afMaxDistance)
                fMaxDistance = fMaxDistanceToOpenDoor.Float();
            else
                fMaxDistance = afMaxDistance;
        }
        virtual bool Visit(const void* apNode);

        float fMaxDistance;
        NiPoint3A DoorLocation;
        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pspDoor;
        bool bFound;
    };

    class IsTeleportDoorOnPath : public IMovementQueryPathFollowing::INodeVisitor
    {
    public:
        IsTeleportDoorOnPath(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor)
            : pspDoor(&arspDoor), bFound(false)
        {
        }
        virtual bool Visit(const void* apNode);

        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pspDoor;
        bool bFound;
    };
}

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    enum STATE
    {
        STATE_IDLE = 0,
        STATE_WAITING_FOR_RESULT = 1,
        STATE_WAITING_FOR_DOOR = 2
    };

private:
    MovementPathManagerAgentReturnData::AGENT_RESULT Update(const MovementPathManagerUpdateData&);
    bool DoMinimalDoorUpdate();
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor, const IMovementQueryPathFollowing* apPath);

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    STATE eState;
    float fNormalizedDeceleration;
    MovementAvoidBoxQuery AvoidBoxQuery;
    MovementAvoidBoxResultSignal AvoidBoxResult;
    BSReadWriteLock Lock;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spLastDoor;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
    bool bCanOpenDoors;
};

// src: PC_PDB_2019 0x14254b9a0
MovementPathManagerAgentReturnData::AGENT_RESULT MovementPathManagerAgentAvoidBox::Update(const MovementPathManagerUpdateData&)
{
    MovementPathManagerAgentReturnData::AGENT_RESULT eResult = MovementPathManagerAgentReturnData::AGENT_CONTINUE;
    switch (eState)
    {
    case STATE_IDLE:
    {
        const IMovementQueryPathFollowing* pPath = static_cast<const IMovementQueryPathFollowing*>(pRegisterInterface->unknown018(DAT_1465948e0));
        if (pPath)
        {
            BSPathingLocation currentLocation;
            pMovementState->GetPathingLocation(currentLocation);
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell(currentLocation.GetCell());
            if (spCell && spCell->unknown048())
            {
                float fspeed = pMovementState->GetMovementSpeed();
                float fdeceleration = pMovementState->DenormalizeAcceleration(fNormalizedDeceleration);
                float ftimeToStop = 0.0f;
                float fdistanceToStop = 0.0f;
                if (fdeceleration >= 5.0f)
                    MovementUtils::ComputeTimeAndDistanceToStop(fspeed, fdeceleration, ftimeToStop, fdistanceToStop);

                AvoidBoxQuery.fWidth = pMovementState->GetMovementWidth() * 0.5f * 0.8f;
                AvoidBoxQuery.fLength = pMovementState->GetMovementHeight() * 0.25f;
                AvoidBoxQuery.Location = currentLocation;
                NiPoint3A euler;
                pMovementState->GetEulerAngles(euler);
                AvoidBoxQuery.fHeading = euler.z;

                NiPoint3A pointOnPath;
                float fpathDistToStop = 0.0f;
                if (pPath->unknown098(pointOnPath, fpathDistToStop))
                {
                    fdistanceToStop += pMovementState->GetMovementLength() * 0.5f;
                    NiPoint3A stoppingPoint;
                    stoppingPoint = pointOnPath;
                    NiPoint3A tangentOnPath;
                    tangentOnPath = NiPoint3::ZERO;
                    if (fpathDistToStop < fdistanceToStop || !pPath->GetPointAtDistance(fdistanceToStop, stoppingPoint, tangentOnPath, -1.0f))
                        fdistanceToStop = fpathDistToStop;

                    AvoidBoxQuery.Location = BSPathingLocation(stoppingPoint, currentLocation);

                    SkipJumpNode skipJumps(fdistanceToStop, AvoidBoxQuery.Location, tangentOnPath);
                    pPath->IterateOverNextNodes(skipJumps);

                    NiPoint3 center = AvoidBoxQuery.Location.Location;
                    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spdoor;
                    IsClosedDoorOnPath isClosedDoorOnPath(fdistanceToStop, spdoor);
                    pPath->IterateOverNextNodes(isClosedDoorOnPath);
                    if (isClosedDoorOnPath.bFound && ProcessDoorOnPath(spdoor, pPath))
                    {
                        eState = STATE_WAITING_FOR_DOOR;
                        eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
                        break;
                    }

                    float fnavmeshZ = center.z;
                    DAT_1458ceb18->GetNavMeshZForLocation(AvoidBoxQuery.Location, fnavmeshZ);
                    AvoidBoxQuery.Location.SetLocation(NiPoint3(center.x, center.y, fnavmeshZ));
                    if (tangentOnPath.x != 0.0f || tangentOnPath.y != 0.0f)
                        AvoidBoxQuery.fHeading = tangentOnPath.GetZAngleFromVector();
                }
                DAT_145a6bda8->AddOperation(MyID, AvoidBoxQuery, AvoidBoxResult);
                eState = STATE_WAITING_FOR_RESULT;
            }
        }
        else if (DoMinimalDoorUpdate())
        {
            eState = STATE_WAITING_FOR_DOOR;
            eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
        }
        break;
    }
    case STATE_WAITING_FOR_RESULT:
    {
        MovementAvoidBoxResult res;
        if (AvoidBoxResult.GetResult(res))
        {
            bool bClear = res.eResult == 1;
            if (!bClear)
                eResult = bAvoidBoxTriggersFailure.uValue.b ? MovementPathManagerAgentReturnData::AGENT_FAILED_NO_PATH : MovementPathManagerAgentReturnData::AGENT_FAILED;
            eState = STATE_IDLE;
            if (!bClear && res.spDoor && !res.spDoor->unknown048() && !res.spDoor->unknown040())
            {
                if (res.spDoor->unknown038() && bCanOpenDoors)
                {
                    if (!spLockData || spLockData->unknown020(res.spDoor))
                    {
                        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spdoorHit;
                        if (!res.spDoor->unknown080(spdoorHit))
                        {
                            if (pRegisterInterface)
                            {
                                IMovementMessageInterface* pMessages = static_cast<IMovementMessageInterface*>(pRegisterInterface->unknown018(DAT_1465946a0));
                                if (pMessages)
                                {
                                    BSTSmartPointer<MovementMessageActivateDoor, BSTSmartPointerIntrusiveRefCount> spMessage(new MovementMessageActivateDoor(res.spDoor));
                                    pMessages->unknown010(spMessage);
                                    eState = STATE_WAITING_FOR_DOOR;
                                    eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
                                    spLastDoor = res.spDoor;
                                }
                            }
                        }
                        else
                        {
                            const IMovementQueryPathFollowing* pPath = static_cast<const IMovementQueryPathFollowing*>(pRegisterInterface->unknown018(DAT_1465948e0));
                            if (pPath)
                            {
                                IsTeleportDoorOnPath isDoorOnPath(spdoorHit);
                                pPath->IterateOverNextNodes(isDoorOnPath);
                                if (isDoorOnPath.bFound)
                                    eResult = MovementPathManagerAgentReturnData::AGENT_CONTINUE;
                            }
                        }
                    }
                }
                else if (res.spDoor->unknown030())
                {
                    eResult = MovementPathManagerAgentReturnData::AGENT_REPATH;
                }
            }
        }
        break;
    }
    case STATE_WAITING_FOR_DOOR:
        if (spLastDoor)
        {
            if (spLastDoor->unknown040())
                eResult = MovementPathManagerAgentReturnData::AGENT_WAIT;
            else
            {
                eState = STATE_IDLE;
                spLastDoor = 0;
            }
        }
        break;
    }
    return eResult;
}
}   // namespace f4m_14254b9a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

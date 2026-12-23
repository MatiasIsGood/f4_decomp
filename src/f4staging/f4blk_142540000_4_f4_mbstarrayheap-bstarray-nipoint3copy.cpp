// src/f4staging/f4blk_142540000_4_f4_mbstarrayheap-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>

// @f4 0x142544200
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_142544200 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member and method names, layouts)

struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (the member at offset 0 and its intrusive copy, assignment and release forms)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRefCount();
    }
    BSTSmartPointer(const BSTSmartPointer& arPtr)
    {
        T* pObject = arPtr.pPtr;
        pPtr = pObject;
        if (arPtr.pPtr)
            pObject->IncRefCount();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        T* pOld = pPtr;
        if (pOld != arPtr.pPtr)
        {
            if (arPtr.pPtr)
                arPtr.pPtr->IncRefCount();
            pPtr = arPtr.pPtr;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the element, its constructor form and member layout)
class BSPathingAvoidNode
{
public:
    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, int aeType)
    {
        Point1 = arPoint;
        fRadius = afRadius;
        fCost = afCost;
        eType = aeType;
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    int eType;
};

// src: PDB 1.10.155 (members and the default constructor's values)
class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// src: PDB 1.10.155 (member layout)
struct AvoidActorInfo
{
    NiPoint3 CurrentLocation;
    NiPoint3 AvoidNodeLocation;
    NiPoint3 MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned int iActorID;
    float fActorRadius;
    float fTimeSinceLastCheck;
    float fMovementSpeed;
    bool bTriggerRepath;
};

// src: PDB 1.10.155 (the shared array base types and its accessors and Add form)
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aItem)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        T* pSlot = &static_cast<T*>(this->QBuffer())[index];
        if (pSlot)
            new (pSlot) T(aItem);
        return index;
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (the refcounted array form; its layout is unproven here)
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator>
{
public:
    BSTArrayRefCounted() : uiRefCount(0) {}
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount();

    long uiRefCount;
};

class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual float unknown008() const;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

private:
    long uiRefCount;
};

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int auiMyID, const MovementAvoidancePriority& arMyPriority, unsigned int auiActorID,
                          const MovementAvoidancePriority& arActorPriority) const;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    MovementActorAvoidanceParameters& QActorAvoidanceParameters();

private:
    uint8_t unknown008[0x90];
public:
    BSTSmartPointer<BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>, BSTSmartPointerIntrusiveRefCount> spAvoidNodeArray;
private:
    uint8_t unknown0A0[0x60];
public:
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual unsigned int unknown008(const NiPoint3& arPoint, float afRange, void* apData, unsigned int auiCount) const;
    virtual void GetAvoidancePriority(unsigned int auiID, float afHeight, float afSpeed, MovementAvoidancePriority& arPriority) const;
};

// src: PDB 1.10.155 (the virtual order; the movement-height and velocity-obstacle slots used here, and the speed conversion)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(void* apLocation) const;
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
    virtual float DoGetMovementPitch() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters(void* apParameters) const;
    virtual const void* DoGetDefaultMovementParameters() const;
    virtual float DoGetFlightAngleGain() const;
    virtual unsigned int DoGetCharacterState() const;
    virtual bool DoGetUseVelocityObstacles() const;

    float GetMovementHeight() const { return DoGetMovementHeight(); }
    bool GetUseVelocityObstacles() const { return DoGetUseVelocityObstacles(); }
    float DenormalizeSpeed(float afSpeed) const;
};

class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual unsigned int unknown038() const;
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void unknown008();
    virtual void unknown010();
    virtual IMovementQueryPathingState* unknown018(const void* apID);
};

extern const unsigned char DAT_146594838[];
extern IMovementAvoidanceManager* DAT_145ad2fc0;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1b8;
extern const float DAT_1438aa408;
extern const float DAT_1438aa420;
extern const NiPoint3 DAT_1438487e0;

// src: PDB 1.10.155 (the movement-state member at offset 0x10; the rest is not used here)
class MovementAgent
{
public:
    virtual ~MovementAgent();

private:
    uint8_t unknown008[0x8];
public:
    const IMovementState* pMovementState;
};

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance();
};

// src: PDB 1.10.155 (bases and members)
class MovementAgentActorAvoider : public MovementAgent,
                                  public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    enum STATE
    {
        FULL_AVOIDANCE = 0,
        ADD_AVOID_NODES_ONLY = 1
    };

    virtual ~MovementAgentActorAvoider();
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);

private:
    void UpdateAvoidActors(float afDelta);

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;
};

// src: PC_PDB_2019 0x142544200
void MovementAgentActorAvoider::AddRestrictionsForRepath(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
{
    IMovementQueryPathingState* pPathingState = pRegisterInterface ? pRegisterInterface->unknown018(DAT_146594838) : 0;
    if (!pPathingState || pPathingState->unknown038() != 2)
        UpdateAvoidActors(0.0f);

    if (AvoidActorsA.size == 0)
        return;

    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = aspRequest->spAvoidNodeArray;
    if (!pAvoidNodes)
    {
        pAvoidNodes = new BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>;
        aspRequest->spAvoidNodeArray = pAvoidNodes;
    }

    // Keep the default movement parameters alive while the request is updated.
    MovementAvoidancePriority pathPriority;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spParameters(aspRequest->spDefaultParameters);
    float fSpeed = spParameters ? spParameters->unknown008() : DAT_142c48d60;
    const IMovementState* pState = pMovementState;
    IMovementAvoidanceManager* pManager = DAT_145ad2fc0;
    float fHeight = pState->GetMovementHeight();
    pManager->GetAvoidancePriority(MyID, fHeight, pState->DenormalizeSpeed(fSpeed), pathPriority);

    for (unsigned int i = 0; i < AvoidActorsA.size; ++i)
    {
        AvoidActorInfo& rInfo = AvoidActorsA[i];
        bool bAvoid = aspRequest->QActorAvoidanceParameters().ShouldAvoidActor(MyID, pathPriority, rInfo.iActorID, rInfo.Priority);
        // Moving actors can be handled by velocity obstacles instead of fixed nodes.
        bool bMoving = pMovementState->GetUseVelocityObstacles() && !(rInfo.fMovementSpeed < DAT_142c4b1b8);
        if (bAvoid && !bMoving)
        {
            pAvoidNodes->Add(BSPathingAvoidNode(rInfo.CurrentLocation, DAT_1438aa408 + rInfo.fActorRadius, DAT_1438aa420, 2));
            rInfo.AvoidNodeLocation = rInfo.CurrentLocation;
        }
        else
        {
            rInfo.AvoidNodeLocation = DAT_1438487e0;
        }
        rInfo.bTriggerRepath = false;
    }
}
}   // namespace f4m_142544200
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

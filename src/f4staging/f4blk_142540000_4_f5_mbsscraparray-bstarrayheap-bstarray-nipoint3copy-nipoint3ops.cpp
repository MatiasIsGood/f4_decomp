// src/f4staging/f4blk_142540000_4_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x142544cd0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142544cd0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142544cd0 (function name)
// src: PDB 1.10.155 (class, member and method names, layouts)

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingRequest;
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

// src: PDB 1.10.155 (the member at offset 0 and its intrusive copy form)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}
    MovementAvoidancePriority& operator=(const MovementAvoidancePriority& arRhs)
    {
        iPriority = arRhs.iPriority;
        iTieBreaker = arRhs.iTieBreaker;
        return *this;
    }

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

// src: PDB 1.10.155 (the shared array base types; the forms this function calls)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    unsigned int Add(const T& aItem)
    {
        unsigned int index = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        T* pSlot = &static_cast<T*>(this->QBuffer())[index];
        if (pSlot)
            new (pSlot) T(aItem);
        return index;
    }
    unsigned int AddUninitialized()
    {
        unsigned int index = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructDefaultItems(index, 1);
        return index;
    }
    bool InitialReserve(unsigned int auiCount)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }
    template <class TOther, class OtherAllocator>
    bool CopyTo(BSTArray<TOther, OtherAllocator>& arOther) const;
    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

private:
    void ConstructDefaultItems(unsigned int auiStartIndex, unsigned int auiCount);
};

class IMovementAvoidanceManager
{
public:
    // src: PDB 1.10.155 (the nested data's size and the fields filled from it; the names are ours)
    struct AvoidanceData
    {
        NiPoint3 Location;
        NiPoint3 unknown00C;
        MovementAvoidancePriority Priority;
        unsigned int iActorID;
        float fActorRadius;
        float fMovementSpeed;
    };

    virtual ~IMovementAvoidanceManager();
    virtual unsigned int GetNClosestActorsWithinRangeOfPoint(const NiPoint3& arPoint, float afRadius, AvoidanceData* apActors, unsigned int auiMaxCount) const;
    virtual void GetAvoidancePriority(unsigned int auiID, MovementAvoidancePriority& arPriority) const;
    virtual void GetAvoidancePriority(unsigned int auiID, float afHeight, float afSpeed, MovementAvoidancePriority& arPriority) const;
    virtual bool CanActorDetectActorForAvoidance(unsigned int auiFirstID, unsigned int auiSecondID) const;
};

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

    float GetMovementLength() const { return DoGetMovementLength(); }
    float GetMovementHeight() const { return DoGetMovementHeight(); }
    bool GetUseVelocityObstacles() const { return DoGetUseVelocityObstacles(); }
    float DenormalizeSpeed(float afSpeed) const;
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void unknown008();
    virtual void unknown010();
    virtual IMovementParameters* unknown018(const void* apID);
};

extern const unsigned char DAT_146594b18[];
extern float DAT_1438aa3c0;
extern float DAT_1438aa3a8;
extern float DAT_1438aa390;
extern unsigned int DAT_1438aa3d8;
extern float DAT_142c4b1a0;
extern float DAT_142c48f30;
extern float DAT_142c5a81c;
extern IMovementAvoidanceManager* DAT_145ad2fc0;
extern const NiPoint3 DAT_1438487e0;
extern float DAT_142c4b1b8;
extern float DAT_1438aa378;

namespace
{
    // src: PDB 1.10.155 (the helper's name and signature)
    bool FindAvoidInfoByNumericID(const AvoidActorInfo& arInfo, unsigned int auiID);
}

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

class BSPathingRequest
{
private:
    uint8_t unknown000[0x100];
public:
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
};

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

private:
    bool IsActorOverlappingPath(const AvoidActorInfo& arInfo) const;

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;

public:
    void UpdateAvoidActors(float afTimeDelta);
};

void MovementAgentActorAvoider::UpdateAvoidActors(float afTimeDelta)
{
    NiPoint3 actorLocation;
    pMovementState->DoGetLocation(actorLocation);
    NiPoint3 eulerAngles;
    pMovementState->DoGetEulerAngles(eulerAngles);

    IMovementParameters* pParameters = pRegisterInterface->unknown018(DAT_146594b18);
    float fSpeed = pParameters ? pParameters->unknown008() : 0.0f;

    float fRadius = fSpeed * DAT_1438aa3c0;
    fRadius = fRadius > DAT_1438aa3a8 ? DAT_1438aa3a8 : (fRadius < DAT_1438aa390 ? DAT_1438aa390 : fRadius);
    fRadius += DAT_142c4b1a0 * pMovementState->GetMovementLength();
    unsigned int auiMaxCount = 0x20;
    if (auiMaxCount > DAT_1438aa3d8)
        auiMaxCount = DAT_1438aa3d8;

    IMovementAvoidanceManager::AvoidanceData avoidActorsA[32];

    unsigned int auiCount = DAT_145ad2fc0->GetNClosestActorsWithinRangeOfPoint(actorLocation, fRadius, avoidActorsA, auiMaxCount);

    unsigned int auiOldSize = AvoidActorsA.size;  // Q14: the live array's size for the reserve call, kept for the bytes (the PDB lists no such local)
    BSTArray<AvoidActorInfo, BSScrapArrayAllocator> oldArrayCopy;

    oldArrayCopy.InitialReserve(auiOldSize);
    AvoidActorsA.CopyTo(oldArrayCopy);
    AvoidActorsA.Clear(false);

    for (unsigned int i = 0; i < auiCount; ++i)
    {
        IMovementAvoidanceManager::AvoidanceData* pData = &avoidActorsA[i];  // Q14: the location and speed copies read through this pointer, the other fields through the array, as the original addresses them
        if (avoidActorsA[i].iActorID != MyID)
        {
            float fDifference = avoidActorsA[i].Location.z - actorLocation.z;
            fDifference = fabsf(fDifference);
            if (fDifference < pMovementState->GetMovementHeight() * DAT_142c5a81c)
            {
                int iFound = -1;
                unsigned int auiOldCount = oldArrayCopy.size;
                AvoidActorInfo* pOldBuffer = static_cast<AvoidActorInfo*>(oldArrayCopy.QBuffer());
                for (unsigned int j = 0; j < auiOldCount && iFound == -1; ++j)
                {
                    if (FindAvoidInfoByNumericID(pOldBuffer[j], avoidActorsA[i].iActorID))
                        iFound = static_cast<int>(j);
                }
                bool bNew = iFound == -1;
                AvoidActorInfo* pInfo;
                if (bNew)
                {
                    unsigned int index = AvoidActorsA.AddUninitialized();
                    pInfo = &AvoidActorsA[index];
                    pInfo->iActorID = avoidActorsA[i].iActorID;
                    pInfo->fActorRadius = avoidActorsA[i].fActorRadius;
                    pInfo->fTimeSinceLastCheck = 0.0f;
                    pInfo->AvoidNodeLocation = DAT_1438487e0;
                }
                else
                {
                    unsigned int index = AvoidActorsA.Add(pOldBuffer[static_cast<unsigned int>(iFound)]);
                    pInfo = &AvoidActorsA[index];
                    pInfo->fTimeSinceLastCheck += afTimeDelta;
                }
                const float fMinSpeed = DAT_142c4b1b8;  // Q14: the speed threshold read once before the copies
                pInfo->CurrentLocation = pData->Location;
                pInfo->MovementDirection.x = avoidActorsA[i].unknown00C.x;
                pInfo->MovementDirection.y = avoidActorsA[i].unknown00C.y;
                pInfo->MovementDirection.z = avoidActorsA[i].unknown00C.z;
                pInfo->fMovementSpeed = pData->fMovementSpeed;
                pInfo->Priority = avoidActorsA[i].Priority;

                bool bFar = fMinSpeed <= pInfo->fMovementSpeed;
                bool bUseOld = bNew || (fMinSpeed <= oldArrayCopy[static_cast<unsigned int>(iFound)].fMovementSpeed);
                if (pMovementState->GetUseVelocityObstacles())
                {
                    if (bUseOld)
                    {
                        if (!bFar)
                            pInfo->bTriggerRepath = IsActorOverlappingPath(*pInfo);
                    }
                    else if (bFar)
                    {
                        pInfo->bTriggerRepath = pInfo->AvoidNodeLocation != DAT_1438487e0;
                    }
                }
                else
                {
                    pInfo->bTriggerRepath = (bUseOld != bFar) || (DAT_1438aa378 < pInfo->fTimeSinceLastCheck);
                    if (pInfo->bTriggerRepath)
                        pInfo->bTriggerRepath = IsActorOverlappingPath(*pInfo);
                    if (pInfo->bTriggerRepath)
                        pInfo->fTimeSinceLastCheck = 0.0f;
                }
            }
        }
    }
    float fDenormalizedSpeed = 0.0f;
    if (spRequest && spRequest->spDefaultParameters)
    {
        const IMovementState* pState = pMovementState;  // Q14: the state pointer read before the speed call, as the original orders it
        fDenormalizedSpeed = pState->DenormalizeSpeed(spRequest->spDefaultParameters->unknown008());
    }
    DAT_145ad2fc0->GetAvoidancePriority(MyID, pMovementState->GetMovementHeight(), fDenormalizedSpeed, Priority);
}

}   // namespace f4m_142544cd0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

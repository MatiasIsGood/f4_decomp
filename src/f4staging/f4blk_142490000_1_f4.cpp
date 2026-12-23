// src/f4staging/f4blk_142490000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424913f0
namespace f4m_1424913f0 {
// src: PC_PDB_2019 0x1424913f0

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AutoMemContext
{
    int32_t iPrevContext;

    AutoMemContext(int32_t aiContext)
        : iPrevContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiContext;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = iPrevContext;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            apObj->DeleteThis();
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    T* operator->() const
    {
        return pPtr;
    }

    BSTSmartPointer& operator=(T* apNew)
    {
        T* pOld = pPtr;
        if (apNew != pOld)
        {
            if (apNew)
                Policy<T>::Acquire(apNew);
            pPtr = apNew;
            if (pOld)
                Policy<T>::Release(pOld);
        }
        return *this;
    }
};

class BSPathingCell;
class BSNavmeshInfo;
class MovementMessage;
class BSPathingAvoidNodeArray;
class BSPathingLockData;

class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    BSPathingLocation& operator=(const BSPathingLocation& aRhs);
};

struct BSVirtualPathingNode
{
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

class BSPathingSolution
{
public:
    uint32_t uiRefCount;
    uint32_t uiPad04;
    uint32_t uiCapacityFlags;
    uint32_t uiPad0c;
    union
    {
        BSVirtualPathingNode* pExternal;
        uint8_t kInternalBuffer[sizeof(BSVirtualPathingNode) * 2];
    };
    uint32_t uiSize;

    const BSVirtualPathingNode* GetData() const
    {
        return (uiCapacityFlags & 0x80000000u)
            ? reinterpret_cast<const BSVirtualPathingNode*>(kInternalBuffer)
            : pExternal;
    }

    const BSPathingLocation& GetLastLocation() const
    {
        uint32_t uiCount = uiSize;
        return GetData()[uiCount - 1].Location;
    }
};

struct BSPathingStart
{
    BSPathingLocation Location;
    float fTangent;
};

struct BSPathingGoal
{
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingSearchAreaRestrictions
{
    NiPoint3 Center;
    float fRadius;
};

struct BSPathingRestrictions
{
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

struct BSPathingSearchParameters
{
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

struct BSPathingActorAttributes
{
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

struct BSPathingMovementParameters
{
    uint64_t uiReserved00;
    uint64_t uiReserved08;
    uint64_t uiReserved10;
    uint32_t uiFlags;

    void SetFlag(uint32_t auiFlag)
    {
        uiFlags |= auiFlag;
    }
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
    uint32_t uiPad0c;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingMovementParameters MovementParameters;
    BSPathingActorAttributes ActorAttributes;
    uint64_t aTrailingData[8];

    BSPathingRequest();

    void SetStartLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Start.Location.uiClientData;
        Start.Location = aLocation;
        Start.Location.uiClientData = uiSaved;
    }

    void SetGoalLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Goal.Location.uiClientData;
        Goal.Location = aLocation;
        Goal.Location.uiClientData = uiSaved;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

class BSPathing
{
public:
    virtual ~BSPathing();

    bool MakeSimpleRequestFromPath(
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const;
};

bool BSPathing::MakeSimpleRequestFromPath(
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const
{
    AutoMemContext kMemContext(0x4a);

    bool bResult = false;
    BSPathingSolution* pPath = aspPath.pPtr;
    if (pPath && pPath->uiSize > 1)
    {
        aspRetRequest = new BSPathingRequest();
        aspRetRequest->SetStartLocation(aspPath->GetData()[0].Location);
        aspRetRequest->SetGoalLocation(aspPath->GetLastLocation());
        aspRetRequest->MovementParameters.SetFlag(0x800);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1424913f0

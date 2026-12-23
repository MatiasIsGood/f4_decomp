// src/f4staging/f4blk_142540000_4_f4_mbstarrayheap-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x142544920
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142544920 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return ((T*)this->QBuffer())[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->QBuffer())[i]; }
    uint32_t GetSize() const { return this->size; }
};

struct BSTObjectArenaScrapAlloc {
    void* pScrapHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T aObjects[N];
        Page* pNext;
    };

    // src: reasoned (the game's Add(const T&) returns an index; its body is inlined here)
    unsigned int Add(const T& rObject)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(rObject);
        return Size - 1;
    }

    void RemoveHeadPage(bool bFree)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        if (!bFree) {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void ClearFront(bool bFree)
    {
        ((T*)pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= (char*)&pHead->pNext)
            RemoveHeadPage(bFree);
        --Size;
    }

    void Clear(bool bFree)
    {
        while (Size)
            ClearFront(bFree);
        while (pHead)
            RemoveHeadPage(bFree);
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

private:
    void* Reserve();
};

namespace VelocityObstacle {
class ObstacleMovingSphere {
public:
    ObstacleMovingSphere();
    ~ObstacleMovingSphere();
    // src: reasoned (seven floats, copied member-wise; field names guessed)
    NiPoint3 kApex;
    NiPoint3 kAxis;
    float fHalfAngle;
};
namespace Utilities {
bool BuildVOForMovingSphere(float fRadius, const NiPoint3& rkPosition, float fOtherRadius, const NiPoint3& rkVelocity, ObstacleMovingSphere& rObstacle);
}
}


class MovementAvoidancePriority {
public:
    uint32_t uiPriority;
    uint32_t uiFlags;
};

class MovementActorAvoidanceParameters {
public:
    bool ShouldAvoidActor(unsigned int uiID, const MovementAvoidancePriority& rPriority, unsigned int uiOtherID, const MovementAvoidancePriority& rOtherPriority) const;
};

class BSPathingRequest {
public:
    MovementActorAvoidanceParameters& QActorAvoidanceParameters();
};

template <class T>
class BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

struct AvoidActorInfo {
    NiPoint3 kPosition;
    uint32_t unk0c[3];
    NiPoint3 kDirection;
    MovementAvoidancePriority Priority;
    unsigned int uiID;
    float fRadius;
    uint32_t unk34;
    float fSpeed;
    uint32_t unk3c;
};

class IMovementAgentState {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual float GetRadius() const;
};

class IMovementControllerRegisterInterface;

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint32_t uiRefCount;
    IMovementAgentState* pMovementController;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent {
public:
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryActorAvoidance {
public:
    virtual ~IMovementQueryActorAvoidance();
    virtual bool v1() const;
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const = 0;
};

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
    virtual bool GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const;

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    uint32_t eState;
};

// src: PC_PDB_2019 0x142544920
bool MovementAgentActorAvoider::GetSphereObstacles(BSTObjectArena<VelocityObstacle::ObstacleMovingSphere, BSTObjectArenaScrapAlloc, 32>& arMovingSphereObstacles) const
{
    arMovingSphereObstacles.Clear(false);
    if (spRequest) {
        float fRadius = pMovementController->GetRadius();
        for (uint32_t i = 0; i < AvoidActorsA.GetSize(); ++i) {
            if (spRequest->QActorAvoidanceParameters().ShouldAvoidActor(MyID, Priority, AvoidActorsA[i].uiID, AvoidActorsA[i].Priority)) {
                VelocityObstacle::ObstacleMovingSphere robstacle;
                if (VelocityObstacle::Utilities::BuildVOForMovingSphere(fRadius, AvoidActorsA[i].kPosition, AvoidActorsA[i].fRadius, AvoidActorsA[i].kDirection * AvoidActorsA[i].fSpeed, robstacle))
                    arMovingSphereObstacles.Add(robstacle);
            }
        }
    }
    return arMovingSphereObstacles.Size != 0;
}
}   // namespace f4m_142544920
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

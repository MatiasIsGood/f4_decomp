// src/f4staging/f4blk_142540000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14254c130
#pragma push_macro("CurrentlyMoving")
#pragma push_macro("FindClosestPointOnPathXY")
#pragma push_macro("GetClosedDoorClosestToPoint")
#pragma push_macro("ValidateDoorBetweenPoints")
namespace f4m_14254c130 {
extern const __m128 DAT_142c4a520;
extern float DAT_1438ab720;

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, 0x99);
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

static inline __m128 Normalize(__m128 v) {
        __m128 dot = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(dot, dot, 0x99);
        dot = _mm_add_ss(dot, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        dot = _mm_add_ss(dot, yz);
        dot = _mm_shuffle_ps(dot, dot, 0);
        __m128 length = _mm_sqrt_ps(dot);
        __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        return _mm_and_ps(_mm_and_ps(_mm_div_ps(v, length), nonzero), finite);
}

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    __m128 Load() const { return _mm_load_ps(&x); }
    void Unitize() { _mm_store_ps(&x, Normalize(Load())); }
    
    NiPoint3A operator-(const NiPoint3A& other) const { NiPoint3A delta; _mm_store_ps(&delta.x, _mm_sub_ps(Load(), other.Load())); return delta; }
    float Dot(const NiPoint3A& other) const { return _mm_cvtss_f32(Dot3(Load(), other.Load())); }
    float w;
};
class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void Slot28(); virtual void Slot30(); virtual void Slot38(); virtual void Slot40();
    virtual bool HasDoors() const;
    long uiRefCount;
};
class BSNavmesh { public: virtual ~BSNavmesh(); long uiRefCount; };
class BSPathingDoor { public: virtual ~BSPathingDoor(); long uiRefCount; };
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && !_InterlockedDecrement(&old->uiRefCount)) delete old;
    }
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class IMovementState {
public:
    virtual void Slot00(); virtual void Slot08();
    virtual void GetLocation(BSPathingLocation&) const;
    void GetDirectionVector(NiPoint3&, bool) const;
};
class BSPathingSolution {
public:
    bool IsValid() const;
    bool FindPointOnPath(float, float, bool, float&, NiPoint3A&, float) const;
};
class IMovementQueryPathFollowing;
class MovementPathManagerAgentAvoidBox {
    char movementBase[16];
    IMovementState* pMovementState;
    char agentData[144];
    BSPathingSolution* spPathingSolution;
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor>&, const IMovementQueryPathFollowing*);
    bool DoMinimalDoorUpdate();
};
#define CurrentlyMoving FUN_1424cbac0
#define FindClosestPointOnPathXY FUN_14249e350
#define GetClosedDoorClosestToPoint FUN_1424b6dd0
#define ValidateDoorBetweenPoints FUN_14254d4d0
extern bool CurrentlyMoving(const IMovementState*);
extern void FindClosestPointOnPathXY(BSPathingSolution*, const NiPoint3&, float, float&, NiPoint3&);
extern bool GetClosedDoorClosestToPoint(BSNavmesh*, const NiPoint3A&, float, BSTSmartPointer<BSPathingDoor>&, NiPoint3&);
extern bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>&, const NiPoint3A&, const NiPoint3A&);

// src: PC_PDB_2019 0x14254c130
bool MovementPathManagerAgentAvoidBox::DoMinimalDoorUpdate()
{
    bool result = false;
    BSPathingLocation currentLocation;
    pMovementState->GetLocation(currentLocation);
    BSTSmartPointer<BSPathingCell> spCell = currentLocation.GetCell();
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (spCell.ptr && spCell.ptr->HasDoors() && currentLocation.GetNavMesh(spnavmesh) && CurrentlyMoving(pMovementState)) {
        NiPoint3A currentPoint(currentLocation.Location);
        if (spPathingSolution && spPathingSolution->IsValid()) {
            float distance = DAT_1438ab720;
            NiPoint3A forwardPoint, forwardDirection;
            pMovementState->GetDirectionVector(forwardDirection, true);
            forwardDirection.Unitize();
            float retParam;
            FindClosestPointOnPathXY(spPathingSolution, currentPoint, 0.0f, retParam, forwardPoint);
            spPathingSolution->FindPointOnPath(retParam, distance, true, retParam, forwardPoint, 1.0f);
            if ((currentPoint - forwardPoint).Dot(forwardDirection) > 0.0f) {
                NiPoint3A doorLoc;
                BSTSmartPointer<BSPathingDoor> spdoor;
                if (GetClosedDoorClosestToPoint(spnavmesh.ptr, currentPoint, distance, spdoor, doorLoc) &&
                    ValidateDoorBetweenPoints(spdoor, currentLocation.Location, forwardPoint) &&
                    ProcessDoorOnPath(spdoor, 0))
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_14254c130
#pragma pop_macro("CurrentlyMoving")
#pragma pop_macro("FindClosestPointOnPathXY")
#pragma pop_macro("GetClosedDoorClosestToPoint")
#pragma pop_macro("ValidateDoorBetweenPoints")

// @f4 0x14254cce0
namespace f4m_14254cce0 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation&);
    unsigned char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual void Unknown08();
    virtual unsigned int GetMessageType() const;
    long refCount;
};

class MovementMessageJump {
public:
    static unsigned int GetClassType();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* action = ptr;
        if (action && !_InterlockedDecrement(&action->refCount))
            delete action;
    }
    T* ptr;
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>&) const;
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

namespace {
class SkipJumpNode {
public:
    virtual ~SkipJumpNode();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode&, float, float);
    float threshold;
    BSPathingLocation& location;
    NiPoint3& tangent;
    bool skipJump;
};

// src: PC_PDB_2019 0x14254cce0
BSContainer::ForEachResult SkipJumpNode::operator()(const BSPathingNode& arNode, float, float afDistance)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (skipJump) {
        if (afDistance > threshold) {
            location = arNode.Location;
            tangent = arNode.Tangent;
            result = BSContainer::kStop;
        } else {
            skipJump = false;
        }
    } else if (afDistance > threshold) {
        result = BSContainer::kStop;
    } else {
        BSTSmartPointer<MovementMessage> spactionAtNode;
        skipJump = arNode.GetActionAtNode(spactionAtNode) &&
                   spactionAtNode.ptr->GetMessageType() == MovementMessageJump::GetClassType();
    }
    return result;
}
}
}   // namespace f4m_14254cce0

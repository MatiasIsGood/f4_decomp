// src/f4staging/f4blk_142560000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x142569090
namespace f4m_142569090 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    const NiPoint3A& operator=(const NiPoint3A& rhs) {
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiUnknown00; // meaning unknown
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& src) : pPtr(src.pPtr) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiUnknown00);
    }
    ~BSTSmartPointer() {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiUnknown00))
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& src) {
        if (src.pPtr != pPtr) {
            T* previous = pPtr;
            if (src.pPtr)
                _InterlockedIncrement(&src.pPtr->uiUnknown00);
            pPtr = src.pPtr;
            if (previous && !_InterlockedDecrement(&previous->uiUnknown00))
                delete previous;
        }
        return *this;
    }
    T* pPtr;
};

template<unsigned N> class BSTSmallArrayHeapAllocator;
template<> class BSTSmallArrayHeapAllocator<4> {
public:
    unsigned uiUnknown00; // meaning unknown
    void* uiUnknown08; // meaning unknown
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingCell;
class BSNavmeshInfo;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};

class BSPathingStart : public BSPathingLocation {
public:
    float uiUnknown30; // meaning unknown
};

class BSPathingGoal {
public:
    NiPoint3 uiUnknown00; // meaning unknown
    float uiUnknown0C; // meaning unknown
    BSPathingLocation uiUnknown10; // meaning unknown
    float uiUnknown40; // meaning unknown
    float uiUnknown44; // meaning unknown
    float uiUnknown48; // meaning unknown
};

class BSPathingRestrictions {
public:
    void* uiUnknown00; // meaning unknown
    float uiUnknown08; // meaning unknown
    float uiUnknown0C; // meaning unknown
    float uiUnknown10; // meaning unknown
    float uiUnknown14; // meaning unknown
};

class BSPathingSearchParameters {
public:
    float uiUnknown00; // meaning unknown
    float uiUnknown04; // meaning unknown
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class BSPathingActorAttributes {
public:
    float uiUnknown00; // meaning unknown
    float uiUnknown04; // meaning unknown
    float uiUnknown08; // meaning unknown
    void* uiUnknown10; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
    unsigned char uiUnknown1C; // meaning unknown
};

class MovementActorAvoidanceParameters {
public:
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<4>> uiUnknown00; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
static_assert(offsetof(BSPathingRequest, spDefaultParameters) == 0x100, "request layout");
struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    const BSTSmartPointer<BSPathingRequest> spRequest;
};

struct MovementTweenerAgentOutputData;
struct ICheckEndReachedFunctor {
    virtual ~ICheckEndReachedFunctor();
    virtual bool UnknownVirtual08(const PathFollowerStateUpdateData&) const;
};

class MovementVector {
public:
    enum TYPE : int {};
    void SetDirection(const NiPoint3&);
    MovementVector(TYPE type, const NiPoint3& direction, float speed) : uiUnknown10(speed) {
        if (type == 0)
            static_cast<NiPoint3&>(uiUnknown00) = direction;
        else if (type == 1)
            SetDirection(direction);
    }
    MovementVector(const MovementVector& rhs)
        : uiUnknown00(rhs.uiUnknown00), uiUnknown10(rhs.uiUnknown10) {}
    NiPoint3A uiUnknown00; // meaning unknown
    float uiUnknown10; // meaning unknown
};

template<class T> struct WeightedModifier;
template<> struct WeightedModifier<NiPoint3> {
    float uiUnknown00; // meaning unknown
    NiPoint3 uiUnknown04; // meaning unknown
    WeightedModifier& operator=(const WeightedModifier& other) {
        uiUnknown00 = other.uiUnknown00;
        uiUnknown04.x = other.uiUnknown04.x;
        uiUnknown04.y = other.uiUnknown04.y;
        uiUnknown04.z = other.uiUnknown04.z;
        return *this;
    }
};

template<> struct WeightedModifier<MovementVector> {
    float uiUnknown00; // meaning unknown
    MovementVector uiUnknown10; // meaning unknown
};

template<> struct WeightedModifier<BSTSmartPointer<IMovementParameters>> {
    float uiUnknown00; // meaning unknown
    BSTSmartPointer<IMovementParameters> uiUnknown08; // meaning unknown
};

class MovementPlannerAgentReturnDataSmallDelta {
public:
    WeightedModifier<MovementVector> Translation;
    WeightedModifier<NiPoint3> Angle;
    WeightedModifier<BSTSmartPointer<IMovementParameters>> spParameters;
};

class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    enum PATH_FOLLOWER_STATE_RESULT : int {};
};

class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData&, MovementPlannerAgentReturnDataSmallDelta&, MovementTweenerAgentOutputData&);
    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};
extern const float DAT_142c48d60;
extern const NiPoint3 DAT_1438487e0;

// src: PC_PDB_2019 0x142569090
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT PathFollowerStateKeepLastDirection::Update(const PathFollowerStateUpdateData& arData, MovementPlannerAgentReturnDataSmallDelta& arReturnPlannerData, MovementTweenerAgentOutputData&)
{
    const MovementVector movement(static_cast<MovementVector::TYPE>(0), LastDirectionEuler, fLastSpeed);
    WeightedModifier<MovementVector> translation = { DAT_142c48d60, movement };
    arReturnPlannerData.Translation = translation;
    WeightedModifier<NiPoint3> angle = { 0.5f, DAT_1438487e0 };
    arReturnPlannerData.Angle = angle;
    if (arData.spRequest.pPtr) {
        WeightedModifier<BSTSmartPointer<IMovementParameters>> parameters = {
            1.0f, arData.spRequest.pPtr->spDefaultParameters
        };
        arReturnPlannerData.spParameters = parameters;
    }
    return pCheckEndReachedFunctor && pCheckEndReachedFunctor->UnknownVirtual08(arData)
        ? static_cast<PATH_FOLLOWER_STATE_RESULT>(1)
        : static_cast<PATH_FOLLOWER_STATE_RESULT>(0);
}
}   // namespace f4m_142569090

// @f4 0x1425693f0
namespace f4m_1425693f0 {
struct Ref {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};

extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern void* DAT_143036960[];
struct Object {void** vtable;void* unknown;Ref* ref;void FUN_142567830();void FUN_1425693f0();};
void Object::FUN_1425693f0(){vtable=DAT_143036960;{Context context(0x32);if(ref)ref->Drop();ref=0;}if(ref)ref->Drop();ref=0;FUN_142567830();}
}   // namespace f4m_1425693f0

// @f4 0x142569b40
namespace f4m_142569b40 {

// This unit's copy of the internal-linkage header constant fBS2HkScaleSC (1 / Havok scale), set at startup.
extern const float DAT_146595184;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;          // 10
    hkUint8 m_numShapeKeyBits; // 12
    hkUint8 m_dispatchType;    // 13
    float m_convexRadius;      // 14
};

class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* __cdecl createSphereShape(const hkVector4f& center, float radius);
};

class hknpBody;

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    hkUint64 uiUnknown00;  // meaning unknown
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 20
    hkcdRay m_ray;                      // 30
    hkPadSpu<float> m_accuracy;           // 60
    hkPadSpu<float> m_startTolerance;     // 64
    hkPadSpu<float> m_hitTolerance;       // 68
    hkPadSpu<const hknpBody*> m_body;     // 70
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle();

    hkUint64 uiUnknown00;   // meaning unknown
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& arQuery, const hkRotationf& arRotation, unsigned char aucType);

    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    hkUint64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

namespace bhkCollisionQuery
{
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& arRequest);
}

class IPathFollowerState
{
public:
    virtual ~IPathFollowerState();
};

class PathFollowerStateShortcut : public IPathFollowerState
{
private:
    void SubmitTrace(const NiPoint3& arOrigin, const NiPoint3& arTarget, float afRadius, unsigned int auiCollisionFilter);

    bhkCollisionQueryResultHandle hCastResult;   // 08
    hkRefPtr<hknpSphereShape> spCastShape;       // 10
};

// src: PC_PDB_2019 0x142569b40
void PathFollowerStateShortcut::SubmitTrace(const NiPoint3& arOrigin, const NiPoint3& arTarget, float afRadius,
                                            unsigned int auiCollisionFilter)
{
    if (!spCastShape) {
        const float fRadius = DAT_146595184 * afRadius;  // Q14: A local selects the original reference-count registers.
        spCastShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(hkVector4f::getZero(), fRadius));
    }
    const float fScale = DAT_146595184;  // one load of the scale for the convex radius and both endpoints, as the original
    spCastShape->m_convexRadius = afRadius * fScale;

    hkVector4f from;
    from(0) = arOrigin.x * fScale;
    from(1) = arOrigin.y * fScale;
    from(2) = arOrigin.z * fScale;
    from(3) = 0.0f;
    hkVector4f to;
    to(0) = arTarget.x * fScale;
    to(1) = arTarget.y * fScale;
    to(2) = arTarget.z * fScale;
    to(3) = 0.0f;

    hknpShapeCastQuery query;
    query.m_filterData.m_userData = 0;
    query.uiUnknown00 = 0;
    query.m_filterData.m_materialId.m_value = hknpMaterialId::InvalidValue;
    query.m_levelOfDetail = 0;
    query.m_shape = spCastShape;
    query.m_body = 0;
    query.m_accuracy = 0.001f;
    query.m_startTolerance = 0.0f;
    query.m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    query.m_ray.m_origin = from;
    query.m_ray.m_direction = direction;
    query.m_ray.m_invDirection = inverse;

    query.m_filterData.m_collisionFilterInfo = auiCollisionFilter;

    hkRotationf rot;
    rot.setIdentity();
    bhkCollisionQueryRequest req(query, rot, 1);
    hCastResult = bhkCollisionQuery::RequestQuery(req);
}
}   // namespace f4m_142569b40

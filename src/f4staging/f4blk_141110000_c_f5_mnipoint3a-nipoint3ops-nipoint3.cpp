// src/f4staging/f4blk_141110000_c_f5_mnipoint3a-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Setting.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x14111cb60
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14111cb60 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Local names for the reduced class views, math and map helpers, and temporaries.
// The symbol record names apNode, arConnectionArray, currentVector, dir, rotatedDirection,
// rotatedDir, newPathingLocation, uikey, newLocation and currentPathingLocation.
// The few DirectXMath declarations this function uses.
namespace DirectX
{
    typedef __m128 XMVECTOR;
    struct __declspec(align(16)) XMVECTORI32
    {
        union
        {
            int i[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };
    extern const XMVECTORI32 g_XMMask3;

    inline XMVECTOR XMVector3Dot(const XMVECTOR V1, const XMVECTOR V2)
    {
        XMVECTOR vDot = _mm_mul_ps(V1, V2);
        XMVECTOR vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
        vDot = _mm_add_ss(vDot, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vDot = _mm_add_ss(vDot, vTemp);
        return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
    }

    inline XMVECTOR XMVector3Cross(const XMVECTOR V1, const XMVECTOR V2)
    {
        XMVECTOR vTemp1 = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(3, 0, 2, 1));
        XMVECTOR vTemp2 = _mm_shuffle_ps(V2, V2, _MM_SHUFFLE(3, 1, 0, 2));
        XMVECTOR vResult = _mm_mul_ps(vTemp1, vTemp2);
        vTemp1 = _mm_shuffle_ps(vTemp1, vTemp1, _MM_SHUFFLE(3, 0, 2, 1));
        vTemp2 = _mm_shuffle_ps(vTemp2, vTemp2, _MM_SHUFFLE(3, 1, 0, 2));
        vTemp1 = _mm_mul_ps(vTemp1, vTemp2);
        vResult = _mm_sub_ps(vResult, vTemp1);
        return _mm_and_ps(vResult, g_XMMask3);
    }
}

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class CombatPathingRequest;
class BSPathingLocation;

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        iEdgeIndex = arOther.iEdgeIndex;
    }
    int iEdgeIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template <class Storage>
class CombatFlagsT {
public:
    Storage Flags;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fDistance = arOther.fDistance;
        usUserData = arOther.usUserData;
        ucGoalIndex = arOther.ucGoalIndex;
        Flags = arOther.Flags;
    }
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class Node, class Link>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class FirstType, class SecondType>
struct BSTTuple {
    BSTTuple(FirstType first, SecondType second) : First(first), Second(second) {}
    FirstType First;
    SecondType Second;
};

template <class Item>
class BSTArray<Item, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class First, class Second>
    unsigned Add(First aFirst, Second aSecond);
};

template <class Item>
class BSScrapArray : public BSTArray<Item, BSScrapArrayAllocator> {};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> > CombatConnections;

class BSPathingLocation {
public:
    BSPathingLocation();
    explicit BSPathingLocation(const BSFastNavmeshTriLocation&);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingRequest : BSIntrusiveRefCounted {
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
};

class CombatPathingRequest : public BSPathingRequest {};

class CombatPathBuilder {
public:
    bool CheckStraightPath(BSPathingLocation&, BSPathingLocation&, bool);
};

// src: PC_PDB_2019 AStarSearch, AStarNodeHeap, AStarQueue, BSPrecisionTimer
// Local views of the arena and map retain only the owning fields.
struct BSPrecisionTimer {
    __int64 iStartTime, iTargetTime;
};

class AStarSearchBase : public BSIntrusiveRefCounted {};

template <class Node, class Link, int QueueCount>
class AStarSearch : public AStarSearchBase {
    typedef AStarNode<Node, Link> Entry;
protected:
    virtual ~AStarSearch();
    struct {
        struct {
            struct Page;
            Page *pHead, **ppTail, *pCurr, *pAvail;
            char *pCurrAddPos, *pCurrHeadPos;
            unsigned Size;
        } Arena;
    } NodeHeap;
    struct {
        struct MapTraits {} traits;
        struct {
            unsigned uiActiveEntry, uiAllocatedSize;
            struct Page;
            Page *root, *pAvailNodes;
        } policy;
    } AStarNodeMap;
    struct {
        float fMaxFitness;
        Entry* Buckets[20];
    } SearchQueue;
    Entry *pBestNodeSoFar, *pLastSearchedNode, *pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTArray<Entry*, BSTSmallArrayHeapAllocator<sizeof(Entry*) * QueueCount> > ConnectedNodes;
    bool bIsRunningInTasklet;
public:
    void ClearSearchNodes();
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    // Q14: Read the builder through an inline accessor.
    CombatPathBuilder* GetBuilder() const { return pBuilder; }
    CombatPathingRequest* spRequest;

    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation&, float, unsigned short,
                                             unsigned char, CombatFlagsT<char>);
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation&);
};

// CombatObjectBase derives from NiRefObject. The intervening bases add no fields.
struct CombatFlankingSearchData : NiRefObject {
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    NiPoint3 StartDirection;
    NiPoint3 ChosenLocation;
    float fStartAngle;
    float fGoalAngle;
    float fCurrentAngle;
    float fStartDistance;
    float fFlankDistance;
    float fRange;
    unsigned uiDirection;
};

typedef BSTTuple<unsigned char, bool> NodeMapValue;

struct NodeMapEntry {
    unsigned Key;
    NodeMapValue Value;
    NodeMapEntry* pNext;
};

// Q14: Pass a default callback with an empty constructor to Insert.
struct NoOpPreviousValueFunctor { NoOpPreviousValueFunctor() {} };

struct FlankingNodeMap {
    struct TableTraits {} traits;
    struct HashPolicy {} hashPolicy;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    NodeMapEntry* pTerminator;
    struct HeapAllocator {} allocator;
    NodeMapEntry* pTable;

    const NodeMapEntry* Find(unsigned key) const;
    void Insert(const unsigned& key, unsigned hash, const NodeMapValue& value,
                const NoOpPreviousValueFunctor& previous = NoOpPreviousValueFunctor());
};

class CombatPathingSearchPolicy {
protected:
    CombatNavmeshSearch* pSearch;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
protected:
    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
protected:
    CombatFlankingSearchData* spSearchData;
    void* spTargetLocationSearch;
    struct NodeMapTraits {} nodeMapPolicy;
    FlankingNodeMap NodeMap;
};

class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
    bool GetNodeConnections(const CombatAStarNode* apNode, CombatConnections& arConnectionArray);
};

extern SettingT<GameSettingCollection> fCombatFlankingLocationGridSize;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult;
extern SettingT<GameSettingCollection> fCombatFlankingAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax;
extern SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionMult;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange;
extern SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin;
extern SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax;
extern SettingT<GameSettingCollection> fCombatFlankingRotateAngle;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin;
extern SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax;
extern float DAT_1437d4ca8;
extern float DAT_145ad9258;
extern float DAT_145ad9270;
extern const DirectX::XMVECTORI32 DAT_142c4a520;

bool FUN_14085b270(FlankingNodeMap*, NodeMapEntry*, unsigned, const unsigned&, const NodeMapValue&, const void*);
void FUN_14087a730(FlankingNodeMap*);
extern "C" float cosf(float);
extern "C" float sinf(float);
extern "C" float fmodf(float, float);

class CombatUtilities {
public:
    static bool CheckPathingLineOfSight(BSPathingLocation&, const NiPoint3&, BSPathingLocation&);
};

float MapRangeClamped(float, float, float, float, float);

class BSUtilities {
public:
    static void RotateVector(NiPoint3&, float, unsigned);
    static void RotateVector(const NiPoint3&, float, NiPoint3&, unsigned);
};

namespace BSCRC32 {
    void GenerateCRC(unsigned&, unsigned, unsigned);
}

// Q14: Give the three-component point 16-byte alignment for packed loads and stores.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A {
    AlignedPoint3A() {}
    // Q14: Load each axis component with a scalar intrinsic before using the aligned vector.
    AlignedPoint3A(const NiPoint3& pt) {
        x = _mm_cvtss_f32(_mm_load_ss(&pt.x));
        y = _mm_cvtss_f32(_mm_load_ss(&pt.y));
        z = _mm_cvtss_f32(_mm_load_ss(&pt.z));
    }
    AlignedPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }

    __m128 Load() const { return _mm_load_ps(&x); }
    void Store(__m128 v) { _mm_store_ps(&x, v); }
    float Normalize(__m128& zero);
    void Unitize(const __m128& zero);
};

// Q14: Compute the differences in z, y, x order before writing the point.
static inline void Difference(NiPoint3& out, const NiPoint3& lhs, const NiPoint3& rhs)
{
    const float z = lhs.z - rhs.z;
    const float y = lhs.y - rhs.y;
    const float x = lhs.x - rhs.x;
    out.x = x;
    out.y = y;
    out.z = z;
}

// Q14: Return length before the finite mask. Share the zero set after sqrt across all three normalizations.
inline __m128 NormalizeXM(const __m128& vector, __m128& zero, __m128& length, __m128& finite)
{
    length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
    zero = _mm_setzero_ps();
    const __m128 normalized = _mm_div_ps(vector, length);
    finite = _mm_cmpneq_ps(length, DAT_142c4a520.v);
    const __m128 nonzero = _mm_cmpneq_ps(length, zero);
    return _mm_and_ps(_mm_and_ps(nonzero, normalized), finite);
}

inline float AlignedPoint3A::Normalize(__m128& zero)
{
    __m128 finite, length;
    Store(NormalizeXM(Load(), zero, length, finite));
    return _mm_cvtss_f32(_mm_and_ps(length, finite));
}

// Q14: Use the shorter normalization when the caller needs only a direction.
inline void AlignedPoint3A::Unitize(const __m128& zero)
{
    const __m128 v = Load();
    const __m128 len = _mm_sqrt_ps(DirectX::XMVector3Dot(v, v));
    const __m128 valid = _mm_cmpneq_ps(len, DAT_142c4a520.v);
    Store(_mm_and_ps(_mm_and_ps(_mm_cmpneq_ps(len, zero), _mm_div_ps(v, len)), valid));
}

// Q14: Use temporary CRC outputs for lookup and insertion. Compute the second hash at the call site.
struct GridHash {
    unsigned result;
    explicit GridHash(unsigned key) { BSCRC32::GenerateCRC(result, key, 0); }
};

inline const NodeMapEntry* FlankingNodeMap::Find(unsigned key) const
{
    const unsigned crc = GridHash(key).result;
    if (pTable) {
        const NodeMapEntry* entry = &pTable[crc & (uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key)
                    return entry;
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    return 0;
}

inline void FlankingNodeMap::Insert(const unsigned& key, unsigned hash, const NodeMapValue& value,
                                    const NoOpPreviousValueFunctor& previous)
{
    while (!FUN_14085b270(this, pTable, hash, key, value, &previous))
        FUN_14087a730(this);
}

// Q14: Take the minimum by value and clamp through references.
template <class T> inline T BSMin(T a, T b) { return a < b ? a : b; }
template <class T> inline T NiClamp(const T& value, const T& low, const T& high) { return value > high ? high : value < low ? low : value; }

// Q14: Read the direction multipliers through a float view of the setting union.
inline const float& SettingValue(const Setting& setting)
{
    return *reinterpret_cast<const float*>(&setting.uValue);
}

// src: PC_PDB_2019 0x14111cb60
bool CombatPathingSearchPolicyDistract::GetNodeConnections(
    const CombatAStarNode* apNode, CombatConnections& arConnectionArray)
{
    const unsigned direction = static_cast<unsigned>(apNode->iKey) & 0xF;
    const bool clockwise = (direction & 1) > 0;
    const CombatNavmeshSearchNode& nodeData = apNode->NodeData;
    const NiPoint3& location = nodeData.Location;
    // Q14: Copy the goal point and retain the initial parent test for the turn limit and loop.
    const NiPoint3 target = pSearch->spRequest->Goal.Location.Location;
    const unsigned directionIndex = direction >> 1;
    const int directionSign = (directionIndex & 1) ? -1 : 1;
    const int directionOffset = (static_cast<int>(directionIndex + 1) / 2) * directionSign;
    const bool atStart = apNode->pParentAStarNode == 0;
    const float goalAngleInDegrees = directionOffset * SettingValue(fCombatFlankingDirectionGoalAngleOffset) + spSearchData->fGoalAngle;
    const float goalAngle = goalAngleInDegrees * DAT_145ad9258;
    AlignedPoint3A currentVector;
    Difference(currentVector, location, target);
    float angle;
    if (currentVector.x != 0.0f || currentVector.y != 0.0f)
        angle = currentVector.GetZAngleFromVector();
    else
        angle = spSearchData->fStartAngle;
    const float relativeAngle = clockwise ? angle - spSearchData->fStartAngle : spSearchData->fStartAngle - angle;
    const float currentAngle = spSearchData->fCurrentAngle;
    const float fullTurn = DAT_145ad9270;
    float angleTravelled = fmodf(relativeAngle, fullTurn);
    if (angleTravelled < 0.0f)
        angleTravelled += fullTurn;
    if (!(angleTravelled > currentAngle))
        angleTravelled = currentAngle;

    float tangent;
    if (apNode->pParentAStarNode) {
        tangent = (location - apNode->pParentAStarNode->NodeData.Location).GetZAngleFromVector();
    } else {
        tangent = pSearch->spRequest->Start.Tangent;
    }

    if (angleTravelled > goalAngle) {
        const CombatFlagsT<char> flags = {0};
        arConnectionArray.Add(pSearch->CreateSearchNode(nodeData, 0.0f, 0, 0, flags), BSFastNavmeshEdgeHandle());
        pSearch->ClearSearchNodes();
        spSearchData->ChosenLocation = location;
    } else {
        const float fFlankDistance = spSearchData->fFlankDistance;
        float stepDistance = fCombatFlankingStepDistanceMult.uValue.f * fFlankDistance;
        // Q14: Reuse the same limit for both sides of the step clamp.
        float stepLimit = fCombatFlankingStepDistanceMax.uValue.f;
        if (stepDistance > stepLimit || stepDistance < (stepLimit = fCombatFlankingStepDistanceMin.uValue.f))
            stepDistance = stepLimit;

        // Q14: Keep the flank range across normalization and read the range again for the measured distance.
        const float fRange = spSearchData->fRange;
        __m128 zero;
        const float length = currentVector.Normalize(zero);
        const float flankDistance = fFlankDistance - fRange;
        const float range = length - spSearchData->fRange;
        // Q14: Share one across the scale, weight, turn and rotation expressions.
        const float one = 1.0f;
        const float distanceScale = directionOffset * SettingValue(fCombatFlankingDirectionDistanceMult) + one;
        float rangeFraction = range / (distanceScale * flankDistance);
        if (rangeFraction <= 0.0f)
            rangeFraction = 0.0f;

        // Q14: Convert the signed axis inline and keep the perpendicular separate from the loop rotation.
        AlignedPoint3A perpendicular;
        perpendicular.Store(DirectX::XMVector3Cross(
            currentVector.Load(), AlignedPoint3A(clockwise ? NiPoint3::UNIT_Z : -NiPoint3::UNIT_Z).Load()));
        perpendicular.Unitize(zero);
        const float rotateAngle = directionOffset * SettingValue(fCombatFlankingDirectionRotateAngleOffset) + fCombatFlankingRotateAngle.uValue.f;
        AlignedPoint3A rotatedDirection;
        BSUtilities::RotateVector(spSearchData->StartDirection,
                                  (clockwise ? -DAT_145ad9258 : DAT_145ad9258) * rotateAngle, rotatedDirection, 2);

        float transverseWeight = angleTravelled / goalAngle * (rangeFraction < one ? rangeFraction : one);
        const float minWeight = MapRangeClamped(rangeFraction, 1.0f - fCombatFlankingDirectionDistancePercentRange.uValue.f,
                                                one, 0.0f, fCombatFlankingDirectionDistancePercentMult.uValue.f);
        if (transverseWeight <= minWeight)
            transverseWeight = minWeight;
        if (rangeFraction > one) {
            rangeFraction = BSMin(rangeFraction * rangeFraction - one, one);
        } else {
            rangeFraction = 0.0f;
        }

        const __m128 steerScale = _mm_set1_ps(fCombatFlankingDirectionMult.uValue.f);
        // Q14: Form the radial term first, then the aligned transverse term. Add forward to transverse before subtraction.
        NiPoint3A radial;
        radial = _mm_mul_ps(_mm_mul_ps(currentVector.Load(), _mm_set1_ps(rangeFraction)), steerScale);
        __declspec(align(16)) NiPoint3A transverse;
        transverse = _mm_mul_ps(_mm_mul_ps(perpendicular.Load(), _mm_set1_ps(transverseWeight)), steerScale);
        NiPoint3A steering;
        steering = _mm_mul_ps(_mm_set1_ps(one - transverseWeight), rotatedDirection.Load());
        steering = NiPoint3A(_mm_add_ps(steering, transverse)) - radial;
        AlignedPoint3A dir;
        dir.Store(steering);
        dir.Unitize(zero);

        if (tangent < 3.402823466e+38f) {
            float delta = dir.GetZAngleFromVector() - tangent;
            float turnSign = 0.0f;
            if (delta != 0.0f) {
                turnSign = one;
                if (delta < 0.0f) {
                    if (delta > -3.14159265f) {
                        delta = -delta;
                        turnSign = -1.0f;
                    } else {
                        delta += DAT_1437d4ca8;
                    }
                } else if (delta > 3.14159265f) {
                    delta = DAT_1437d4ca8 - delta;
                    turnSign = -1.0f;
                }
            }
            delta = fabsf(delta);
            float maxTurn;
            if (atStart) {
                maxTurn = fCombatFlankingMaxTurnAngleStart.uValue.f;
            } else {
                angleTravelled -= goalAngle;
                maxTurn = MapRangeClamped(angleTravelled, 0.0f,
                                          fCombatFlankingMaxTurnAngleRange.uValue.f * DAT_145ad9258,
                                          fCombatFlankingMaxTurnAngleMin.uValue.f,
                                          fCombatFlankingMaxTurnAngleMax.uValue.f);
            }
            maxTurn = maxTurn * DAT_145ad9258;
            if (delta > maxTurn) {
                const float heading = maxTurn * turnSign + tangent;
                const float x = sinf(heading);
                const float y = cosf(heading);
                dir = NiPoint3(x, y, 0.0f);
            }
        }

        unsigned connectionCount = iCombatFlankingAngleOffsetCount.uValue.u;
        if (atStart)
            connectionCount = 1;
        for (unsigned index = 0; index < connectionCount; ++index) {
            AlignedPoint3A rotatedDir;
            rotatedDir.Store(dir.Load());
            if (index != 0) {
                const float sign = (index & 1) ? -1.0f : one;
                float offset = (static_cast<float>((index + 1) >> 1) * fCombatFlankingAngleOffset.uValue.f) * sign;
                offset = NiClamp(offset, -fCombatFlankingAngleOffsetMax.uValue.f, fCombatFlankingAngleOffsetMax.uValue.f);
                const float rotation = clockwise ? DAT_145ad9258 : -DAT_145ad9258;
                BSUtilities::RotateVector(rotatedDir, rotation * offset, 2);
            }

            // Q14: Extract the displacement lanes separately and assign a three-component point to the aligned location.
            const __m128 displacement = _mm_mul_ps(rotatedDir.Load(), _mm_set1_ps(stepDistance));
            const float x = _mm_cvtss_f32(displacement) + location.x;
            const float y = _mm_cvtss_f32(_mm_shuffle_ps(displacement, displacement, 0x55)) + location.y;
            const float z = _mm_cvtss_f32(_mm_shuffle_ps(displacement, displacement, 0xAA)) + location.z;
            AlignedPoint3A newLocation;
            newLocation = NiPoint3(x, y, z);
            const float inverseGridSize = 1.0f / fCombatFlankingLocationGridSize.uValue.f;
            // Q14: Mask each coordinate before shifting and keep the low four bits explicit.
            unsigned uikey = ((static_cast<int>(newLocation.y * inverseGridSize) & 0x3FFF) << 4) |
                            ((static_cast<int>(newLocation.x * inverseGridSize) & 0x3FFF) << 18) | (direction & 0xF);

            // Q14: Hash a value copy, pass the original key by reference and construct the map value in the call.
            const unsigned gridKey = uikey;
            if (!NodeMap.Find(gridKey)) {
                BSPathingLocation currentPathingLocation(nodeData);
                BSPathingLocation newPathingLocation;
                const bool bLOS = CombatUtilities::CheckPathingLineOfSight(currentPathingLocation, newLocation, newPathingLocation);
                if (bLOS &&
                    pSearch->GetBuilder()->CheckStraightPath(currentPathingLocation, newPathingLocation, true)) {
                    arConnectionArray.Add(pSearch->CreateSearchNode(newPathingLocation), BSFastNavmeshEdgeHandle());
                    NodeMap.Insert(uikey, GridHash(gridKey).result, NodeMapValue(static_cast<unsigned char>(index), false));
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_14111cb60
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

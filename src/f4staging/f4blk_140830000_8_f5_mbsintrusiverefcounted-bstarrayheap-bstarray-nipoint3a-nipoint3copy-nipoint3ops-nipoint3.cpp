// src/f4staging/f4blk_140830000_8_f5_mbsintrusiverefcounted-bstarrayheap-bstarray-nipoint3a-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "IMovementInterface.h"
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "BSPathingLocation.h"
#include <math.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x140838330
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140838330 {
// Repositions a companion along its existing path toward the actor it follows. From its current node, the route is
// walked while nodes continue toward the target and the traveled distance stays within a share of the distance
// remaining. The selected location is adjusted for a water triangle and oriented toward the path's
// last node. Only a selected location with no navmesh or with a failed camera test uses the rear fallback.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// Q14: a 16-byte aligned point for the subtraction results (the two difference locals and the unnamed differences,
// which the game keeps in 16-byte aligned slots and moves with movaps); it stands in for the alignment the shared
// NiPoint3A header does not declare. Named points use __declspec(align(16)) NiPoint3A directly.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
};

class BSNavmeshInfo;
class BSPathingCell;
class BSVirtualPathingNode;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSNavmesh
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool IsWaterTriangle(unsigned short ausTriangle) const;
};

// In the shared header BSPathingLocation contains data only. These are the project's
// official PC symbols for the two copied-location constructors, destructor and native lookup.
extern "C" BSPathingLocation* FUN_142488de0(BSPathingLocation* self,const BSPathingLocation& source);
extern "C" BSPathingLocation* FUN_142489110(BSPathingLocation* self,const NiPoint3& point,const BSPathingLocation& source);
extern "C" void FUN_1424891c0(BSPathingLocation* self);
extern "C" bool FUN_142489830(const BSPathingLocation* self,BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>& mesh);
// Q14: RAII for the two local copies while using the canonical field-only header.
class ScopedPathingLocation {
    BSPathingLocation value;
public:
    explicit ScopedPathingLocation(const BSPathingLocation& other) { FUN_142488de0(&value,other); }
    ScopedPathingLocation(const NiPoint3& point,const BSPathingLocation& other) { FUN_142489110(&value,point,other); }
    ~ScopedPathingLocation() { FUN_1424891c0(&value); }
    const BSPathingLocation& Get() const { return value; }
};
class MovementMessage;
class BSPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 BSPathingSolution
typedef BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathingNodeArray;
// Q14: element access as BSTArray<T>::operator[] does it (the shared header has no operator[])
static inline const BSPathingNode& NodeAt(const PathingNodeArray& path,unsigned int index)
{
    return static_cast<const BSPathingNode*>(path.QBuffer())[index];
}
static_assert(sizeof(BSPathingNode)==0x48, "PC path node stride");
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // BSTSmallArray<BSVirtualPathingNode, 2>
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    PathingNodeArray CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

static_assert(offsetof(BSPathingSolution, CurrentPathingNodes) == 0x90 && sizeof(BSPathingSolution) == 0xB0, "PC_PDB_2019 layout");
// src: the PC Pathing secondary table for BSPathingCellManager binds slot 9 to Pathing::GetWaterHeight.
class BSPathingCellManager
{
public:
    virtual ~BSPathingCellManager();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual float GetWaterHeight(const BSPathingLocation& arLocation) const;
};
extern BSPathingCellManager* DAT_145a060e0;

class IMovementMessageInterface : public IMovementInterface
{
public:
    // PC controller slot 1 copies these values into its queued OptWarpToMessage entries.
    virtual void DispatchWarpToLocation(const BSPathingLocation& arLocation, const NiPoint3& arAngle);
};

// src: PC Standard, Flight and Virtual path followers register this exact interface.
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual void unk08();
    virtual void unk10();
    virtual float GetPathPosition() const;
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    // Ground, flight and virtual path followers all use this output slot; it owns a retained solution.
    virtual void GetPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution) const;
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void AdvancePathPosition(float afIndex);
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& name, IMovementInterface& interface);
    virtual const IMovementInterface* QInterface(const BSFixedString& name) const;
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
};

class TESObjectREFR
{
public:
    bool GetInterior() const;
};

class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    const NiPoint3& GetLocationOnActor() const;
    float GetRadius() const;
    float GetFloatHeight() const;
};

namespace MovementUtils
{
    void ComputeEulerAnglesFromDirection(const NiPoint3& arDirection, NiPoint3& arAngles);
}

NiPoint3A MakeRearOffsetVector(const Actor& arActor, float afDistance);

extern SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping;
extern SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping;
// The PC initializers independently name these keys. Their static objects are not yet named in the shared map.
extern BSFixedString DAT_1465946a0; // IMovementMessageInterface type key
extern BSFixedString DAT_1465948e0; // IMovementQueryPathFollowing type key
extern const DirectX::XMVECTORI32 DAT_142c4a520;
extern const float DAT_142c52e94;
extern const float DAT_142d0790c;

class CompanionWarpUtil
{
private:
    bool IsInAirCheck(const Actor& aWarpSubject, const Actor& aWarpToTarget) const;
    bool CheckTargetCellForFollowerWarping(const Actor& aWarpSubject, const Actor& aWarpToTarget);
    bool CheckIsOutOfLos(const Actor& aWarpSubject);
    bool CheckSphereOutOfLos(const NiPoint3A& akPoint, float afRadius);
    bool ProcessWarpRequestInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, NiPoint3A& aOffsetVector, bool aCheckLOS);
    bool ProcessWarpRequestUsingPathInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, float aDistanceRemainingOnPath, bool aCheckLOS);

public:
    float PathToStraightLineFailRatio;
    unsigned short FailCount;
    unsigned short FailThreshold;
    unsigned short FramesToSkip;
    unsigned short FramesToWaitAfterWarp;
};

// Q14: aligned SIMD subtraction preserving materialized temporaries
inline AlignedPoint3A PointSub(const NiPoint3& a, const NiPoint3& b) { return AlignedPoint3A(_mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x))); }
// Q14: the engine's SIMD point length (three-lane sum of squares, broadcast square root, an infinite length gives zero)
inline float PointLength(const NiPoint3& akPoint)
{
    __m128 vPoint = _mm_load_ps(&akPoint.x); __m128 vLengthSq = _mm_mul_ps(vPoint, vPoint);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(1, 2, 1, 2));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vLength = _mm_sqrt_ps(vLengthSq);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(vLength, DAT_142c4a520), vLength));
}

// Q14: the engine's SIMD three-lane dot product
inline float PointDot(const NiPoint3& akLeft, const NiPoint3& akRight)
{
    __m128 vDot = _mm_mul_ps(_mm_load_ps(&akLeft.x), _mm_load_ps(&akRight.x));
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_cvtss_f32(vDot);
}

// NiPoint3A::Unitize, kept copy 0x140026a20 (the shared NiPoint3A header declares no Unitize: a derived point carries it)
struct __declspec(align(16)) NiPoint3AU : public NiPoint3A
{
    NiPoint3AU(const NiPoint3& pt) : NiPoint3A(pt) {}
    void Unitize()
    {
        __m128 v = _mm_load_ps(&x);
        const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(v, v));
        v = _mm_div_ps(v, length);
        const __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        const __m128 finite = _mm_cmpneq_ps(DAT_142c4a520, length);
        _mm_store_ps(&x, _mm_and_ps(_mm_and_ps(v, nonzero), finite));
    }
};

// src: PC_PDB_2019 0x140838330
bool CompanionWarpUtil::ProcessWarpRequestUsingPathInternal(const Actor& aWarpSubject, const Actor& aWarpToTarget, float aDistanceRemainingOnPath, bool aCheckLOS)
{
    bool bSuccess = false;
    IMovementMessageInterface* pWarpInterface = aWarpSubject.QMovementControllerNPC().pPtr
        ? static_cast<IMovementMessageInterface*>(aWarpSubject.QMovementControllerNPC().pPtr->GetInterface(DAT_1465946a0)) : 0;
    IMovementQueryPathFollowing* pPathInterface = aWarpSubject.QMovementControllerNPC().pPtr
        ? static_cast<IMovementQueryPathFollowing*>(aWarpSubject.QMovementControllerNPC().pPtr->GetInterface(DAT_1465948e0)) : 0;

    if (pWarpInterface && pPathInterface
        && !IsInAirCheck(aWarpSubject, aWarpToTarget)
        && CheckTargetCellForFollowerWarping(aWarpSubject, aWarpToTarget)
        && (!aCheckLOS || CheckIsOutOfLos(aWarpSubject)))
    {
        // Reset the countdown after the entry gates, even if no path is available.
        FramesToSkip = FramesToWaitAfterWarp;
        FailCount = 0;

        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> pathingSolution;
        pPathInterface->GetPathingSolution(pathingSolution);
        if (pathingSolution.pPtr && pathingSolution->CurrentPathingNodes.size > 1)
        {
            float fWarpDistance = fabsf(fPercentOfPathToJumpForCompanionWarping.Float());
            fWarpDistance = fWarpDistance < 1.0f ? fWarpDistance : 1.0f;
            if (aWarpToTarget.GetInterior())
                fWarpDistance += (1.0f - fWarpDistance) * fDistanceModForInteriorCompanionWarping.Float();
            // The clamped share of the path becomes the distance budget in the same variable.
            fWarpDistance *= aDistanceRemainingOnPath;

            unsigned int uiNumNodes = pathingSolution->CurrentPathingNodes.size;
            unsigned int uiWarpIndex = uiNumNodes - 1;
            unsigned int uiPathIndex = static_cast<unsigned int>(pPathInterface->GetPathPosition());
            if (uiPathIndex < uiWarpIndex)
                uiWarpIndex = uiPathIndex;

            const BSPathingNode* pWarpNode = &NodeAt(pathingSolution->CurrentPathingNodes, uiWarpIndex);
            const BSPathingNode* pNode = pWarpNode;
            unsigned int uiNextIndex = uiWarpIndex + 1;
            // NiPoint3A is 16-byte aligned in the engine (the shared header omits it)
            __declspec(align(16)) NiPoint3A targetPos(aWarpToTarget.GetLocationOnActor());
            __declspec(align(16)) NiPoint3A subjectPos(aWarpSubject.GetLocationOnActor());
            float fDistance = PointLength(PointSub(subjectPos, AlignedPoint3A(pNode->Location.Location)));
            AlignedPoint3A subToTarVec = PointSub(targetPos, subjectPos);
            // Only a node whose direction still points toward the anchor can replace the default current node.
            while (uiNextIndex < uiNumNodes && fDistance < fWarpDistance)
            {
                __declspec(align(16)) NiPoint3A nodePos(pNode->Location.Location);
                AlignedPoint3A nodeToTarVec = PointSub(nodePos, subjectPos);
                if (PointDot(nodeToTarVec, subToTarVec) <= 0.0f)
                    break;
                uiWarpIndex = uiNextIndex - 1;
                pWarpNode = pNode;
                pNode = &NodeAt(pathingSolution->CurrentPathingNodes, uiNextIndex);
                ++uiNextIndex;
                __declspec(align(16)) NiPoint3A nextPos(pNode->Location.Location);
                fDistance += PointLength(PointSub(nextPos, nodePos));
            }

            // Retain a position copy independently of the path solution. Its mesh has its own reference.
            ScopedPathingLocation warpNodeLocation(pWarpNode->Location);
            __declspec(align(16)) NiPoint3A warpPoint(warpNodeLocation.Get().Location);
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> navmeshPtr;
            if (FUN_142489830(&warpNodeLocation.Get(),navmeshPtr) && CheckSphereOutOfLos(warpPoint, aWarpSubject.GetRadius()))
            {
                if (navmeshPtr->IsWaterTriangle(warpNodeLocation.Get().usTriangle))
                {
                    float fWaterHeight = DAT_145a060e0->GetWaterHeight(warpNodeLocation.Get());
                    float fSurface = warpPoint.z > fWaterHeight ? warpPoint.z : fWaterHeight;
                    warpPoint.z = aWarpSubject.GetFloatHeight() + fSurface + DAT_142c52e94;
                }

                bSuccess = true;
                // Create a second location with the adjusted position; keep the first as the navigation context.
                ScopedPathingLocation goalLocation(warpPoint, warpNodeLocation.Get());

                unsigned int uiLastIndex = pathingSolution->CurrentPathingNodes.size;
                const BSPathingNode* pLastNode = uiLastIndex ? &NodeAt(pathingSolution->CurrentPathingNodes, uiLastIndex - 1) : 0;
                // Q14: the difference to the last node is copied into a point of its own before the conditional (register order)
                NiPoint3AU warpDirection(pLastNode ? NiPoint3(pLastNode->Location.Location - warpPoint) : NiPoint3::ZERO);
                warpDirection.Unitize();
                NiPoint3 eulerAngles;
                MovementUtils::ComputeEulerAnglesFromDirection(warpDirection, eulerAngles);
                pPathInterface->AdvancePathPosition(static_cast<float>(uiWarpIndex));
                pWarpInterface->DispatchWarpToLocation(goalLocation.Get(), eulerAngles);
            }
            else
            {
                NiPoint3A offsetVector = MakeRearOffsetVector(aWarpToTarget, DAT_142d0790c);
                bSuccess = ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, offsetVector, false);
            }
        }
    }

    if (!bSuccess)
        ++FramesToSkip;
    return bSuccess;
}
}   // namespace f4m_140838330
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

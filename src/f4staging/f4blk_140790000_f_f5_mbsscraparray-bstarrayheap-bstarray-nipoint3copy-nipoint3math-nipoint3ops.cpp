// src/f4staging/f4blk_140790000_f_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include <math.h>
#include <DirectXMath.h>

// @f4 0x14079f880
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14079f880 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingDoor;
class BGSAction;
class HandleManager;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
  public:
    class Entry
    {
      public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};
// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
  public:
    BSPathingLocation Location;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PC_PDB_2019 BSPathingNode
class BSPathingNode
{
  public:
    BSPathingLocation Location;
    NiPoint3 Tangent;
    float unk3c;
    uint64_t unk40;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocatorCore
class BSTSmallArrayHeapAllocatorCore
{
  public:
    uint32_t QAllocSize() const { return uiAllocSize; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator
template <uint32_t N> class BSTSmallArrayHeapAllocator
{
  public:
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[N + 8];
    } ExtendedBuffer;
};

// src: PC_PDB_2019 TESForm
class TESForm
{
  public:
    virtual ~TESForm();

    uint64_t SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
  public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    void* pParentCell;
    OBJ_REFR data;
    void* pLoadedData;
    void* pInventoryList;
    void* spExtraList;
    uint64_t unk108;
};

// src: PC_PDB_2019 MagicTarget
class MagicTarget
{
  public:
    virtual ~MagicTarget();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 ActorState
class ActorState
{
  public:
    virtual ~ActorState();

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
  public:
    float GetFlightRadius() const;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    uint32_t QAllocSize() const { return Allocator::QAllocSize(); }
    bool SetAllocSize(uint32_t auiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), auiAllocSize,
                                          sizeof(T));
    }
    template <class A> unsigned int Add(A aArg);
    template <class A, class B> unsigned int Add(A aArg1, B aArg2);
};

template <class T> class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
  public:
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    explicit BSScrapArray(unsigned int auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    void SetLoadedVirtualNodeIndices(int aiFirst, int aiLast);

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 BSPathingStart
class BSPathingStart
{
  public:
    BSPathingLocation Location;
    float Tangent;
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
  public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019 BSPathingActorAttributes
class BSPathingActorAttributes
{
  public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    // Q14: the goal becomes the start location at full speed; the goal keeps its own client data
    void SetGoalToStart()
    {
        Goal.fNormalizedSpeedAtGoal = 1.0f;
        unsigned char uiClientData = Goal.Location.uiClientData;
        Goal.Location = Start.Location;
        Goal.Location.uiClientData = uiClientData;
    }

    BSPathingStart Start;
    BSPathingGoal Goal;
    void* pRestrictions[3];
    float fMaxDistance;
    float fMaxCost;
    void* pParameters;
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019 PathingRequestFly
class PathingRequestFly : public BSPathingRequest
{
  public:
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    const BGSAction* pTakeOffAction;
};

// src: PC_PDB_2019 PathingRequestFlyTakeOff
class PathingRequestFlyTakeOff : public PathingRequestFly
{
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_ACTION_FLY_START = 0x4d,
    DEFAULT_OBJECT_ACTION_HOVER_START = 0x50
};

namespace PathBuilderFlight
{
    class ActionInfo
    {
      public:
        const BGSAction* pAction;
        NiPoint3 Offset;
        NiPoint3 unk14;
        float unk20;
        float unk24;
        uint64_t unk28;
    };

    void CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef,
                           BSScrapArray<ActionInfo>& arActionInfo, TESObjectREFR* apTarget);
    bool ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arStart, const NiPoint3& arEnd,
                        float afRadius);
    bool BuildFlightTakeOffPath(const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
}


extern const float DAT_145c08da4;  // NiPoint3::ZERO.y
extern const float DAT_145c08da8;  // NiPoint3::ZERO.z

// Q14: NiPoint3::ZERO read field by field, its y and z by their own data addresses
struct ZeroPoint
{
    static NiPoint3 Get()
    {
        NiPoint3 kZero;
        kZero.x = NiPoint3::ZERO.x;
        kZero.y = DAT_145c08da4;
        kZero.z = DAT_145c08da8;
        return kZero;
    }
};


// The handle lookup, defined ahead of its caller: it reads the handle and writes only the smart pointer.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

namespace InteractionUtils
{
    unsigned int CollectInteractionData(const TESObjectREFR* apRef, DEFAULT_OBJECT aeAction, const TESObjectREFR* apTarget,
                                        PathBuilderFlight::ActionInfo* apInfo, unsigned int auiIndex);
    float GetScale(const TESObjectREFR* apRef);
}

// Q14: stand-in body for the unit's CollectActionInfo, defined ahead of its caller as in the original file; like the
// game's, it only reads the reference it is given
void PathBuilderFlight::CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef,
                                          BSScrapArray<ActionInfo>& arActionInfo, TESObjectREFR* apTarget)
{
    if (arspRef)
    {
        BSScrapArray<ActionInfo> kFound(8);
        for (unsigned int i = 0; i < kFound.QSize(); ++i)
        {
            ActionInfo& rInfo = kFound[i];
            float fScale = InteractionUtils::GetScale(arspRef);
            if (fScale > 0.0f)
                rInfo.unk20 = sqrtf(rInfo.Offset.x * rInfo.Offset.x + rInfo.Offset.y * rInfo.Offset.y) / fScale;
            unsigned int uiIndex = InteractionUtils::CollectInteractionData(arspRef, aeAction, apTarget, &rInfo, i);
            if (uiIndex != 0xffffffff)
            {
                ActionInfo& rOut = arActionInfo[uiIndex];
                rOut.pAction = rInfo.pAction;
                rOut.Offset = rInfo.Offset;
                rOut.unk14 = rInfo.unk14;
                rOut.unk20 = rInfo.unk20;
                rOut.unk24 = rInfo.unk24;
            }
        }
    }
}

namespace PathBuilderFlight
{
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
}

// Q14: same-unit definition of PathBuilderFlight::ValidateVector (0x1407a11a0) ahead of caller for intra-TU alias analysis
bool PathBuilderFlight::ValidateVector(const PathingRequestFly& arRequest, const NiPoint3& arOrigin,
                                       const NiPoint3& arDest, float afRadius)
{
    NiPoint3 kDest = arDest;
    ValidateFlightPathLocation(arRequest, kDest, afRadius);
    if (kDest != arDest)
        return false;
    NiPoint3 kDiff = arDest - arOrigin;
    float fLen = kDiff.UnitizeGetLength();
    unsigned int uiSteps = static_cast<unsigned int>(fLen / afRadius);
    bool bValid = true;
    for (unsigned int i = 0; i <= uiSteps && bValid; ++i)
    {
        NiPoint3 kPt = arOrigin + kDiff * (static_cast<float>(i) * afRadius);
        NiPoint3 kTest = kPt;
        ValidateFlightPathLocation(arRequest, kTest, afRadius);
        bValid = (kTest == kPt);
    }
    return bValid;
}

// Q14: inline normalization via NiPoint3::Length and operator*=
inline void UnitizePoint(NiPoint3& arPoint)
{
    float fLength = arPoint.Length();
    if (fLength > 1e-06f)
    {
        arPoint *= (1.0f / fLength);
    }
    else
    {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
        arPoint.z = 0.0f;
    }
}

// src: PC_PDB_2019 0x14079f880
bool PathBuilderFlight::BuildFlightTakeOffPath(
    const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount>& aspRequest,
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
{
    using namespace DirectX;

    bool bFound = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspRequest->hTarget, spref);
    if (spref)
    {
        aspSolution->VirtualPathingNodes.SetAllocSize(2);
        aspSolution->VirtualPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location));
        aspSolution->VirtualPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location));
        aspSolution->SetLoadedVirtualNodeIndices(0, 1);
        aspSolution->CurrentPathingNodes.SetAllocSize(2);
        aspSolution->CurrentPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location), ZeroPoint::Get());
        aspSolution->CurrentPathingNodes.Add(BSPathingLocation(aspRequest->Start.Location), ZeroPoint::Get());

        aspRequest->SetGoalToStart();

        float fAngle = spref->data.Angle.z;
        float fRadius = aspRequest->ActorAttributes.fRadius;
        DEFAULT_OBJECT eAction = DEFAULT_OBJECT_ACTION_FLY_START;
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)) : 0;
        if (pActor)
        {
            if (pActor->nFlyState == 3)
                eAction = DEFAULT_OBJECT_ACTION_HOVER_START;
            fRadius = pActor->GetFlightRadius();
        }

        BSScrapArray<ActionInfo> actionInfoA(8);
        CollectActionInfo(eAction, spref, actionInfoA, 0);

        XMMATRIX kRot = DirectX::XMMatrixRotationZ(-fAngle);
        NiMatrix3 rot;
        _mm_store_ps(rot.m_pEntry[0].m_pt, kRot.r[0]);
        _mm_store_ps(rot.m_pEntry[1].m_pt, kRot.r[1]);
        _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);  // Q14: the third row straight from the identity constant

        for (unsigned int i = 0; i < actionInfoA.QSize() && !bFound; ++i)
        {
            NiPoint3 kOffset = rot * actionInfoA[i].Offset;
            bool bValid = true;
            if (i < actionInfoA.QSize() - 1)
            {
                NiPoint3 kDir = kOffset;
                UnitizePoint(kDir);
                float fDist = fRadius;
                if (eAction == DEFAULT_OBJECT_ACTION_FLY_START)
                    fDist = (kDir.z != 0.0f) ? (fRadius * 2.0f / fabs(kDir.z)) : fRadius;
                bValid = ValidateVector(*aspRequest.pPtr, aspRequest->Start.Location.Location + kDir * fDist,
                                        aspRequest->Start.Location.Location + kOffset, fRadius);
            }
            if (bValid)
            {
                aspRequest->pTakeOffAction = actionInfoA[i].pAction;
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_14079f880
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

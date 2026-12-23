// src/f4staging/f4blk_141020000_c_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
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
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include <new>
#include <float.h>
#include <math.h>
#include "NiPointer.h"

// @f4 0x14102c540
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14102c540 {
// src: PC_PDB_2019 0x14102c540 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


// Private stand-ins until include/ has the types.

class TESForm;
class TESObjectREFR;
class Actor;
class HandleManager;
class Pathing;
class BSPathingCell;

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class BSPathingLOSGridMap;
class CombatBlackboard;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatSearchDoor;

// The group's grid-map pointer: one pointer (layout only)
template <>
class BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLOSGridMap* pPtr;
};

// src: PDB 1.10.155 (members, GetDistanceSquared); the point and space layout the code touches
class BGSWorldLocation
{
public:
    // src: PDB 1.10.155 (the copy constructor and assignment, member-wise)
    BGSWorldLocation(const BGSWorldLocation& arOther) : Point(arOther.Point), pSpace(arOther.pSpace) {}
    BGSWorldLocation& operator=(const BGSWorldLocation& arOther) { Point = arOther.Point; pSpace = arOther.pSpace; return *this; }

    float GetDistanceSquared(const BGSWorldLocation& arOther) const;

    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PC_PDB_2019 (TESForm layout: the form type byte at +0x1a, size 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    unsigned char cFormType;
};

// src: PDB 1.10.155 (GetWorldLocation); the refcounted second base sits at +0x20
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// src: PDB 1.10.155 (hCurrentCombatTarget at +0x380)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
};

// The handle table's entries (the age and in-use bits beside the object's smart pointer)
template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's body of this look-up; a stale handle is cleared.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// Q14: stand-in for the combat code's handle smart pointer: the owning pointer plus its cached object
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    NiPointer<CombatCluster> spCluster;
};

// src: PDB 1.10.155
class CombatTarget : public CombatActor
{
public:
    uint32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    unsigned short usAttackerCount;
};

// The pair the search array stores: a weight and a world location
template <class T1, class T2>
struct BSTTuple
{
    // src: pair construction on the item loop in BSTArray::ConstructItems.
    BSTTuple(const T1& afirst, const T2& asecond) : first(afirst), second(asecond) {}

    T1 first;
    T2 second;
};

// The dynamic array over the shared allocator and base types: element access, the tuple Add the
// headers define (grow by one, then fill the new element), and the buffer release on destruction
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    // Q14: stand-in for the array's add of a pair: grow by one, then build the pair in place from by-value halves
    template <class First, class Second>
    unsigned int Add(First afirst, Second asecond)
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
            uiIndex = AddUninitialized(functor, this->QAllocSize(), sizeof(T));
        }
        if (uiIndex != static_cast<unsigned int>(-1)) {
            ConstructItems(uiIndex, 1, afirst, asecond);
        }
        return uiIndex;
    }
private:
    // src: BSTArray::ConstructItems<float, BGSWorldLocation>, retained at 0x141033bb0.
    template <class First, class Second>
    void ConstructItems(unsigned int start, unsigned int count, First afirst, Second asecond)
    {
        T* p = &(*this)[start];
        for (unsigned int i = 0; i < count; ++i, ++p)
            new (p) T(afirst, asecond);
    }
};

// The search settings the scores are read through (names from the shared symbol map)
extern SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin;
extern SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax;
extern SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin;
extern SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax;
extern SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance;
extern SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore;

// The score settings by location type, and the priority thresholds
extern Setting* pCombatSearchLocationScoreArray_DAT_1437b83e8[];
extern Setting* pCombatSearchLocationPriorityScoreArray_DAT_1437b8408[];

// The score ceiling the location score is measured against (no map name)
extern float DAT_145ac7a08;


// The pathing singleton (no map name)
extern Pathing* DAT_1458cd038;

// src: PDB 1.10.155 (GetBaseScore, GetScore, CalculatePriority, and the member offsets)
class CombatSearchLocation
{
public:
    enum TYPE {
        TYPE_ALERT_TARGET,
        TYPE_LOST_TARGET,
        TYPE_DETECTION_EVENT,
        TYPE_ATTACK_LOCATION
    };
    enum PRIORITY {
        PRIORITY_NONE,
        PRIORITY_STANDARD,
        PRIORITY_IMPORTANT,
        PRIORITY_CRITICAL
    };

    float GetBaseScore() const { return pCombatSearchLocationScoreArray_DAT_1437b83e8[eType]->uValue.f; }

    float GetScore() const
    {
        return GetBaseScore() - (DAT_145ac7a08 - fScore);
    }

    BGSWorldLocation location;
    uint32_t unk18;
    TYPE eType;
    float fScore;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;

private:
    // Q14: stand-in member (name not in the pack); the location's base score is read at each threshold test, which
    // the compiler hoists out of the threshold loop after it has rewritten the outer loop's element address
    PRIORITY CalculatePriority() const
    {
        PRIORITY ePriority = PRIORITY_NONE;
        for (int iPriority = 3; iPriority > 0; --iPriority) {
            if (GetBaseScore() >= pCombatSearchLocationPriorityScoreArray_DAT_1437b8408[iPriority]->uValue.f) {
                ePriority = static_cast<PRIORITY>(iPriority);
                break;
            }
        }
        return ePriority;
    }

    friend class CombatGroup;
};

// The pathing location the center resolves to (the PDB's layout; the kit header declares no methods)
class BSPathingLocation
{
public:
    bool ResolveToClosestNavmeshAndTriangle();
    ~BSPathingLocation();

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (The sorting functor the search tuples are ordered by)
namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {
};
}

// src: PDB 1.10.155 (MakePathingLocation)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

// src: PDB 1.10.155 (CalculateDistanceSquared)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst, const TESObjectREFR* apSecond);
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiFirst, unsigned int aiLast);
template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiFirst, unsigned int aiLast);

// src: PDB 1.10.155 (members at their offsets)
class CombatGroup
{
public:
    void ComputeSearchArea();

private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// The largest time stamp a search location can hold
// Q14: a namespace-scope constant (read from memory at its compare) rather than the literal at the spot
static const float fMaxTimeStamp = FLT_MAX;

// Q14: The loop below advances one member at a time. A counted advance on
// the local index keeps the increment after smart-pointer cleanup. Plain
// ++uiIndex exchanges the index and location registers under MSVC 2012.
// This inline helper is inferred, without a separate symbol.
static inline unsigned int AdvanceMemberIndex(unsigned int index, unsigned int count)
{
    while (count > 0) {
        ++index;
        --count;
    }
    return index;
}

// src: PC_PDB_2019 0x14102c540
void CombatGroup::ComputeSearchArea()
{
    if (SearchLocations.size == 0 && SearchCenter.pSpace)
        return;

    BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> searchLocationArray;

    if (SearchLocations.size != 0) {
        int iMaxPriority = 0;
        for (unsigned int uiIndex = 0; uiIndex < SearchLocations.size;  ++uiIndex) {
            const int iPriority = SearchLocations[uiIndex].CalculatePriority();
            iMaxPriority = iMaxPriority > iPriority ? iMaxPriority : iPriority;
        }

        for (unsigned int uiIndex = 0; uiIndex < SearchLocations.size;  ++uiIndex) {
            const CombatSearchLocation& arLocation = SearchLocations[uiIndex];
            if (arLocation.fScore <= -FLT_MAX)
                continue;
            if (arLocation.fScore >= fMaxTimeStamp)
                continue;

            const int iPriority = arLocation.CalculatePriority();
            float fWeight;
            if (iPriority >= iMaxPriority) {
                fWeight = arLocation.GetScore();
                if (fWeight < 0.0f)
                    continue;
            } else {
                fWeight = 0.0f;
            }
            searchLocationArray.Add(fWeight, arLocation.location);
        }

        if (SearchCenter.pSpace)
            searchLocationArray.Add(fCombatSearchLocationSearchCenterScore.uValue.f, SearchCenter);
    }

    if (searchLocationArray.size == 0) {
        float fMaxDistanceSquared = fCombatSearchRadiusMemberDistance.uValue.f;
        fMaxDistanceSquared *= fMaxDistanceSquared;

        for (unsigned int uiIndex = 0; uiIndex < MemberArray.size; uiIndex = AdvanceMemberIndex(uiIndex, 1)) {
            CombatHandlePtr<Actor> spmember(MemberArray[uiIndex].QActor());
            // Q14: the member and target pointers named once, so later uses read the register copy
            Actor* pMember = spmember;
            if (pMember) {
                CombatHandlePtr<Actor> sptarget(pMember->hCurrentCombatTarget);
                Actor* pTarget = sptarget;
                float fDistanceSquared;
                if (pTarget) {
                    fDistanceSquared = CombatUtilities::CalculateDistanceSquared(pMember, pTarget);
                    fDistanceSquared = fDistanceSquared < fMaxDistanceSquared ? fDistanceSquared : fMaxDistanceSquared;
                } else {
                    fDistanceSquared = fMaxDistanceSquared;
                }

                float fWeight = (fMaxDistanceSquared - fDistanceSquared) / fMaxDistanceSquared;
                fWeight = fWeight > 0.01f ? fWeight : 0.01f;
                searchLocationArray.Add(fWeight, pMember->GetWorldLocation());
            }
        }
    }

    if (searchLocationArray.size > 0) {
        const TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> functor;
        if (searchLocationArray.size > 1) {
            const unsigned int uiLastIndex = searchLocationArray.size - 1;
            if (uiLastIndex != 0) {
                const unsigned int uiPivotIndex = ArrayPartitionRecursive(searchLocationArray, functor, 0, uiLastIndex);
                if (uiPivotIndex != 0)
                    ArrayQuickSortRecursive(searchLocationArray, functor, 0, uiPivotIndex - 1);
                if (uiPivotIndex < searchLocationArray.size - 1)
                    ArrayQuickSortRecursive(searchLocationArray, functor, uiPivotIndex + 1, uiLastIndex);
            }
        }

        float fTotalWeight = 0.0f;
        SearchCenter = searchLocationArray[searchLocationArray.size - 1].second;

        NiPoint3 weightedOffset = NiPoint3::ZERO;
        const unsigned int uiCount = searchLocationArray.size;
        for (unsigned int uiIndex = 0; uiIndex < uiCount;  ++uiIndex) {
            if (searchLocationArray[uiIndex].second.pSpace == SearchCenter.pSpace) {
                // Q14: the offset named before the weight is read
                const NiPoint3 offset = searchLocationArray[uiIndex].second.Point - SearchCenter.Point;
                const float fWeight = searchLocationArray[uiIndex].first;
                weightedOffset += offset * fWeight;
                fTotalWeight += fWeight;
            }
        }

        weightedOffset *= 1.0f / fTotalWeight;
        NiPoint3 weightedCenterPoint = weightedOffset + SearchCenter.Point;
        SearchCenter.Point = weightedCenterPoint;

        BSPathingLocation centerPathingLocation = DAT_1458cd038->MakePathingLocation(SearchCenter);
        if (centerPathingLocation.ResolveToClosestNavmeshAndTriangle()) {
            weightedCenterPoint.z = centerPathingLocation.Location.z;
            SearchCenter.Point = weightedCenterPoint;
        }

        float fMaxDistanceSquared = 0.0f;
        for (unsigned int uiIndex = 0; uiIndex < searchLocationArray.size;  ++uiIndex) {
            // Q14: the element's space tested through the subscript before the element is named
            if (searchLocationArray[uiIndex].second.pSpace == SearchCenter.pSpace) {
                const BSTTuple<float, BGSWorldLocation>& arTuple = searchLocationArray[uiIndex];
                const float fDistanceSquared = SearchCenter.GetDistanceSquared(arTuple.second);
                fMaxDistanceSquared = fMaxDistanceSquared > fDistanceSquared ? fMaxDistanceSquared : fDistanceSquared;
            }
        }
        fSearchRadius = sqrtf(fMaxDistanceSquared) + fCombatSearchRadiusBufferDistance.uValue.f;

        float fRadiusMin;
        float fRadiusMax;
        if (SearchCenter.pSpace && SearchCenter.pSpace->cFormType == 0x3f) {
             fRadiusMin = fCombatSearchInteriorRadiusMin.uValue.f;
            fRadiusMax = fCombatSearchInteriorRadiusMax.uValue.f;
        } else {
             fRadiusMin = fCombatSearchExteriorRadiusMin.uValue.f;
            fRadiusMax = fCombatSearchExteriorRadiusMax.uValue.f;
        }
        if (fSearchRadius > fRadiusMax)
            fSearchRadius = fRadiusMax;
        else if (fSearchRadius < fRadiusMin)
            fSearchRadius = fRadiusMin;

        if (weightedOffset.x * weightedOffset.x + weightedOffset.y * weightedOffset.y + weightedOffset.z * weightedOffset.z > fSearchRadius * fSearchRadius) {
            weightedOffset.Unitize();
            weightedOffset *= fSearchRadius;
            SearchCenter.Point = weightedOffset + searchLocationArray[searchLocationArray.size - 1].second.Point;
        }
    }
}
}   // namespace f4m_14102c540
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

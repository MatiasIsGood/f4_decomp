#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

#include "Actor.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "Setting.h"

#include <float.h>
#include <intrin.h>
#include <string.h>

class BGSWorldLocation
{
    NiPoint3 Position;
    TESForm* pLocationForm;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

inline void ReleaseInstance(TBO_InstanceData* apData)
{
    if (apData && _InterlockedDecrement(&apData->uiRefCount) == 0)
        delete apData;
}

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    ~BGSObjectInstance()
    {
        ReleaseInstance(pInstanceData);
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectARMO
{
    unsigned char UnusedArmorFields[0x2A4];

public:
    struct InstanceData : TBO_InstanceData
    {
        unsigned char UnusedInstanceFields[0x44];
        unsigned short usArmorRating;
    };

    unsigned short usBaseArmorRating;
};

template<>
class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        ReleaseInstance(pPtr);
    }

    TBO_InstanceData* pPtr;
};

typedef BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> ArmorInstancePtr;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }

private:
    struct IndexCursor
    {
        T* Buffer;
        uint32_t Index;

        bool IsBefore(const IndexCursor& other) const { return Index < other.Index; }
        T& operator*() const { return Buffer[Index]; }
        IndexCursor& operator++() { ++Index; return *this; }
    };

public:
    void DestructItems(uint32_t start, uint32_t count)
    {
        T* buffer = QBuffer() + start;
        IndexCursor item = {buffer, 0};
        const IndexCursor end = {buffer, count};
        for (; item.IsBefore(end); ++item)
            (*item).~T();
    }

    ~BSScrapArray()
    {
        if (this->data)
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace InteractionUtils
{
struct MarkerNode
{
    NiPoint3 Position;
    unsigned char UnusedNodeFields[0x14];
    float fHeading;
};

struct MarkerData
{
    uint32_t uiIndex;
    BSScrapArray<MarkerNode> EntryPoints;
};

}

enum SEX { kMale, kFemale };

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const float DAT_142c4b1f0;
extern const NiPoint3 DAT_145c08da0;
extern SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance;
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;
extern SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax;

inline ObjectRefHandle EmptyObjectRefHandle()
{
    ObjectRefHandle handle;
    handle.iBits = 0;
    return handle;
}

class CombatAcquireObject
{
public:
    CombatAcquireObject()
        : hObject(EmptyObjectRefHandle()), Object(nullptr, nullptr), fRadius(DAT_142c4b1f0),
          Position(DAT_145c08da0), fHeading(-FLT_MAX)
    {
    }
    CombatAcquireObject(const ObjectRefHandle& arHandle, const BGSObjectInstance& arObject,
                        float afRadius, const NiPoint3& arPosition, float afHeading = -FLT_MAX)
        : hObject(arHandle), Object(arObject), fRadius(afRadius), Position(arPosition), fHeading(afHeading)
    {
    }

    ObjectRefHandle hObject;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Position;
    float fHeading;
};

struct CombatRange
{
    float FractionOf(float value) const
    {
        return (value - fMin) / (fMax - fMin);
    }

    float Interpolate(float fraction) const
    {
        return (fMax - fMin) * fraction + fMin;
    }

    float MapTo(float value, const CombatRange& output) const
    {
        return output.Interpolate(FractionOf(value));
    }

    float fMin;
    float fMax;
};

enum ACQUIRE_RESULT
{
    kRejected = 0,
    kNeedsBattery = 10,
    kAvailable = 13
};

class CombatController;
class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer() : pRef(nullptr) {}
    ~NiPointer()
    {
        if (pRef)
            static_cast<BSHandleRefObject*>(pRef)->DecRefCount();
    }
    operator T*() const { return pRef; }

    NiPointer& operator=(T* pointer)
    {
        T* previous = pRef;
        if (previous != pointer)
        {
            if (pointer)
                static_cast<BSHandleRefObject*>(pointer)->IncRefCount();
            pRef = pointer;
            if (previous)
                static_cast<BSHandleRefObject*>(previous)->DecRefCount();
        }
        return *this;
    }

private:
    T* pRef;
};

class CombatBehaviorFindObject
{
public:
    class SearchData
    {
    public:
        ACQUIRE_RESULT CheckLocation(const BGSWorldLocation& arLocation, float afDistanceSquared) const;

        CombatController* pCombatController;
        Actor* pAttacker;
        float fAttackerRadius;
        float fAttackerSpeed;
        BGSWorldLocation AttackerWorldLocation;
        BGSWorldLocation TargetWorldLocation;
        float fCurrentOffensiveScore;
        float fCurrentDefensiveScore;
        CombatRange AcquireRange;
        bool bTargetUnreachable;
    };

    class ObjectData;
    typedef BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArrayStorage;

protected:
    void EvaluateArmor(TESObjectREFR* apArmorRef, float afDistanceSquared, const SearchData& arSearchData);

private:
    ObjectArrayStorage ObjectArray;
    NiPointer<CombatPath> spPath;
};

extern bool FUN_14047f770(const TESObjectREFR*, const Actor*, bool, bool);
extern SEX FUN_140d74630(const Actor*);
namespace InteractionUtils
{
bool GetAllAvailableEntryPoints(TESObjectREFR&, const TESRace&, SEX, bool, bool,
                                TESObjectREFR&, BSScrapArray<MarkerData>&);
}
extern bool FUN_14047bc70(TESObjectREFR*, uint32_t, bool);
extern const ActorHandle& FUN_140d89690(Actor*, ActorHandle&);
extern const ActorHandle& FUN_14047bd90(const TESObjectREFR*, ActorHandle&, uint32_t, bool);
extern const ObjectRefHandle& FUN_140411410(TESObjectREFR*, ObjectRefHandle&);
extern const BGSWorldLocation& FUN_14040bcb0(const TESObjectREFR*, BGSWorldLocation&);
extern float FUN_1404083b0(const TESObjectREFR*);

namespace PowerArmor
{
bool ReferenceHasBattery(TESObjectREFR& arReference);
bool IsPowerArmorBattery(const TESBoundObject* apObject);
TESObjectARMO* GetPowerArmorArmorObject(Actor& arActor, bool abForFirstPerson);
}

struct ReferencePtr
{
    explicit ReferencePtr(TESObjectREFR* apRetainedReference) : pRef(apRetainedReference) {}
    ~ReferencePtr()
    {
        if (pRef)
            static_cast<BSHandleRefObject*>(pRef)->DecRefCount();
    }

    TESObjectREFR* pRef;
};

class ReferenceLookupResult
{
public:
    ReferenceLookupResult() : pRef(nullptr) {}
    ~ReferenceLookupResult() { pRef = nullptr; }
    TESObjectREFR* Get() const { return pRef; }
    void Clear() { pRef = nullptr; }

    void Assign(TESObjectREFR* pointer)
    {
        TESObjectREFR* previous = pRef;
        if (previous != pointer)
        {
            if (pointer)
                static_cast<BSHandleRefObject*>(pointer)->IncRefCount();
            pRef = pointer;
            if (previous)
                static_cast<BSHandleRefObject*>(previous)->DecRefCount();
        }
    }

private:
    TESObjectREFR* pRef;
};
static_assert(sizeof(ReferenceLookupResult) == sizeof(TESObjectREFR*), "lookup output layout");

struct HandleEntry
{
    uint32_t Flags;
    uint32_t UnusedWord;
    BSHandleRefObject* Reference;
};
static_assert(sizeof(HandleEntry) == 0x10, "handle entry layout");
extern HandleEntry DAT_1438cd030[];

extern bool FUN_14000ac90(const ObjectRefHandle&, ReferenceLookupResult&);

extern void FUN_14037c320(void*);

const ENUM_FORM_ID kAmmoForm = static_cast<ENUM_FORM_ID>(0x2C);

class FindObjectIterator
{
public:
    struct ObjectData
    {
        ObjectRefHandle hReference;
        BGSObjectInstance Object;
        float fDistanceSquared;
    };

    struct Results : BSScrapArrayAllocator
    {
        uint32_t size;
        ~Results() { FUN_14037c320(this); }
        ObjectData* QBuffer() { return static_cast<ObjectData*>(data); }
    };

    FindObjectIterator(ENUM_FORM_ID aeType, TESObjectREFR* apAttacker,
                       const NiPoint3& arOrigin, float afSearchRadius);

    ENUM_FORM_ID eFormType;
    const TESBoundObject* pBaseFilter;
    ObjectRefHandle hSearchReference;
    unsigned char SearchState[4];
    float fSearchScore;
    Results Objects;
    NiPoint3 Origin;
    float fSearchRadius;
};

static_assert(sizeof(FindObjectIterator) == 0x50, "find-object iterator layout");
static_assert(offsetof(FindObjectIterator, Objects) == 0x20, "find-object array offset");
static_assert(offsetof(FindObjectIterator, Origin) == 0x40, "find-object origin offset");

class BGSLoadedReferenceCollection
{
public:
    void GatherObjects(FindObjectIterator& arIterator, uint32_t auiFlags);
};

extern BGSLoadedReferenceCollection* DAT_1459d64c8;

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStack;
};

class InventoryItemIterator
{
public:
    explicit InventoryItemIterator(const BGSInventoryItem* apItem) : pItem(apItem) {}
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }
    const BGSInventoryItem& operator*() const { return *pItem; }
    void operator++() { ++pItem; }

private:
    const BGSInventoryItem* pItem;
};

class InventoryItems : public BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
{
public:
    InventoryItemIterator begin() const
    {
        return InventoryItemIterator(size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data));
    }
    InventoryItemIterator end() const
    {
        return InventoryItemIterator(size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data) + size);
    }
};

class BGSInventoryList
{
public:
    unsigned char UnusedInventoryFields[0x58];
    InventoryItems Items;
    float fCachedWeight;
    ObjectRefHandle hOwner;
    BSReadWriteLock InventoryLock;
};

namespace BSContainer
{
enum ForEachResult { kStop, kContinue };
}

namespace ActorUtils
{
class ArmorRatingVisitorBase
{
public:
    ArmorRatingVisitorBase(const Actor& arActor, bool abApplyPerks);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, uint32_t auiStack);
    virtual void VisitArmor();

    const Actor* pActor;
    float fArmorRating;
    unsigned char UnusedVisitorBaseFields[0xC];
};

struct ArmorRatingEntry
{
    unsigned char UnusedArmorEntryFields[0x8];
};

class __declspec(align(16)) ArmorRatingVisitor : public ArmorRatingVisitorBase
{
public:
    ArmorRatingVisitor(const Actor& arActor, bool abApplyPerks)
        : ArmorRatingVisitorBase(arActor, abApplyPerks)
    {
        const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&Ratings);
        Ratings.size = 0;
        Ratings.InitialReserve(allocator, 44, sizeof(ArmorRatingEntry));
    }

    void VisitArmor() override;

    BSScrapArray<ArmorRatingEntry> Ratings;
};
}

struct ContainerArmorVisitor
{
    BGSInventoryItem& ScratchItem;
    ActorUtils::ArmorRatingVisitor& Visitor;
};

class TESContainer;
class BSExtraData;
extern TESContainer* FUN_1404011f0(const TESObjectREFR*);
extern BSContainer::ForEachResult FUN_1410d4820(TESContainer*, const ContainerArmorVisitor&);
extern BSExtraData* FUN_1400436a0(ExtraDataList*, unsigned char);
extern void DispatchIfValid(const void*, void*, void*);
extern void FUN_141b10930(BSReadWriteLock*);
extern void FUN_141b10bf0(BSReadWriteLock*);

template <class T>
struct InventoryReadLockPolicy
{
    static void Lock(T& arLock) { FUN_141b10930(&arLock); }
    static void Unlock(T& arLock) { FUN_141b10bf0(&arLock); }
};

static_assert(sizeof(BGSWorldLocation) == 0x18, "World location size");
static_assert(sizeof(BGSObjectInstance) == 0x10, "Object instance size");
static_assert(sizeof(CombatAcquireObject) == 0x30, "Acquired object size");
static_assert(sizeof(InteractionUtils::MarkerData) == 0x28, "Marker size");
static_assert(sizeof(FindObjectIterator::ObjectData) == 0x20, "Found object size");
static_assert(sizeof(FindObjectIterator) == 0x50, "Search iterator size");
static_assert(sizeof(BGSInventoryList) == 0x80, "Inventory list size");
static_assert(sizeof(ActorUtils::ArmorRatingVisitorBase) == 0x20, "Armor visitor base size");

extern uint32_t FUN_1410d30d0(CombatBehaviorFindObject::ObjectArrayStorage*, CombatAcquireObject,
                              CombatAcquireObject, float);

static_assert(sizeof(CombatBehaviorFindObject::ObjectArrayStorage) == 0x18, "object array layout");
static_assert(sizeof(CombatBehaviorFindObject) == 0x20, "find-object behavior layout");
static_assert(sizeof(CombatBehaviorFindObject::SearchData) == 0x60, "search data layout");

inline bool UsesRestrictedOwnership(const Actor& arActor)
{
    uint32_t flags;
    memcpy(&flags, arActor.m_uFlags, sizeof(flags));
    return ((flags >> 26) & 1) != 0;
}

__forceinline CombatAcquireObject MakeArmorObject(TESObjectREFR& arArmor,
                                                  const InteractionUtils::MarkerNode& arMarker)
{
    const BGSObjectInstance item(reinterpret_cast<TESForm*>(arArmor.data.pObjectReference), nullptr);
    const float fHeading = arMarker.fHeading;
    ObjectRefHandle armorHandle;
    return CombatAcquireObject(FUN_140411410(&arArmor, armorHandle), item,
                               0.0f, arMarker.Position, fHeading);
}

// src: PC_PDB_2019 0x1410ceed0
void CombatBehaviorFindObject::EvaluateArmor(TESObjectREFR* apArmorRef, float afDistanceSquared,
                                            const SearchData& arSearchData)
{
    CombatAcquireObject batteryItem;
    BGSWorldLocation armorLocation;
    if (arSearchData.CheckLocation(FUN_14040bcb0(apArmorRef, armorLocation), afDistanceSquared) != kAvailable ||
        !FUN_14047f770(apArmorRef, arSearchData.pAttacker, true, UsesRestrictedOwnership(*arSearchData.pAttacker)))
        return;

    BSScrapArray<InteractionUtils::MarkerData> markerArray;
    TESRace* pRace = arSearchData.pAttacker->pRace;
    if (!InteractionUtils::GetAllAvailableEntryPoints(
            *arSearchData.pAttacker, *pRace, FUN_140d74630(arSearchData.pAttacker), false, false, *apArmorRef, markerArray))
        return;

    if (FUN_14047bc70(apArmorRef, markerArray.QBuffer()->uiIndex, false))
    {
        InteractionUtils::MarkerData* pMarker = markerArray.QBuffer();
        ActorHandle attackerHandle;
        const ActorHandle& attacker = FUN_140d89690(arSearchData.pAttacker, attackerHandle);
        ActorHandle markerHandle;
        if (FUN_14047bd90(apArmorRef, markerHandle, pMarker->uiIndex, false).iBits != attacker.iBits)
            return;
    }

    if (!PowerArmor::ReferenceHasBattery(*apArmorRef) && !PowerArmor::ReferenceHasBattery(*arSearchData.pAttacker))
    {
        ACQUIRE_RESULT eResult;
        {
            FindObjectIterator batteryIterator(kAmmoForm, arSearchData.pAttacker, apArmorRef->data.Location, fCombatAcquireArmorFindBatteryDistance.uValue.f);
            uint32_t uiGatherFlags = 3 | (static_cast<uint32_t>(!UsesRestrictedOwnership(*arSearchData.pAttacker)) << 3);
            DAT_1459d64c8->GatherObjects(batteryIterator, uiGatherFlags);
            ReferenceLookupResult resolved;
            for (uint32_t uiIndex = 0; uiIndex < batteryIterator.Objects.size && !batteryItem.hObject.iBits; ++uiIndex)
            {
                const TESBoundObject* pCandidate = reinterpret_cast<const TESBoundObject*>(
                    batteryIterator.Objects.QBuffer()[uiIndex].Object.pObject);
                if (PowerArmor::IsPowerArmorBattery(pCandidate))
                {
                    resolved.Clear();
                    FUN_14000ac90(batteryIterator.Objects.QBuffer()[uiIndex].hReference, resolved);
                    if (TESObjectREFR* pBatteryRef = resolved.Get())
                    {
                        const ReferencePtr retained(pBatteryRef);
                        BGSWorldLocation batteryLocation;
                        if (arSearchData.CheckLocation(FUN_14040bcb0(pBatteryRef, batteryLocation),
                                batteryIterator.Objects.QBuffer()[uiIndex].fDistanceSquared) != kRejected)
                        {
                            const FindObjectIterator::ObjectData* pBatteryList = batteryIterator.Objects.QBuffer();
                            float fRadius = FUN_1404083b0(pBatteryRef);
                            ObjectRefHandle batteryHandle;
                            const ObjectRefHandle handle = FUN_140411410(pBatteryRef, batteryHandle);
                            batteryItem = CombatAcquireObject(handle, pBatteryList[uiIndex].Object, fRadius, DAT_145c08da0);
                        }
                    }
                }
            }
            eResult = batteryItem.hObject.iBits ? kAvailable : kNeedsBattery;
        }
        if (eResult != kAvailable)
            return;
    }

    TESObjectARMO* pArmor = PowerArmor::GetPowerArmorArmorObject(*arSearchData.pAttacker, false);
    ArmorInstancePtr spinstanceData;
    BSExtraData* pInstanceExtra = FUN_1400436a0(apArmorRef->spExtraList.pPtr, 0x35);
    if (pInstanceExtra)
        DispatchIfValid(pInstanceExtra, pArmor, &spinstanceData);
    const auto* pArmorInstance = static_cast<const TESObjectARMO::InstanceData*>(spinstanceData.pPtr);
    float fScore = pArmorInstance ? pArmorInstance->usArmorRating : pArmor->usBaseArmorRating;

    ActorUtils::ArmorRatingVisitor visitor(*arSearchData.pAttacker, false);
    if (BGSInventoryList* pInventory = apArmorRef->pInventoryList)
    {
        BSAutoLock<BSReadWriteLock, InventoryReadLockPolicy> lock(pInventory->InventoryLock);
        auto item = pInventory->Items.begin();
        const auto last = pInventory->Items.end();
        for (; item != last; ++item)
        {
            if (visitor(*item, 0xFFFFFFFFu) != BSContainer::kContinue)
                break;
        }
    }
    else if (TESContainer* pContainer = FUN_1404011f0(apArmorRef))
    {
        const ContainerArmorVisitor containerVisitor = {BGSInventoryItem::GetScratchItem(), visitor};
        FUN_1410d4820(pContainer, containerVisitor);
    }

    fScore += visitor.fArmorRating;
    const float fOne = DAT_142c48d60;
    fScore *= batteryItem.hObject.iBits
        ? fCombatAcquireObjectPickupSecondaryItemScoreMult.uValue.f
        : fOne;
    float fCurrent = arSearchData.fCurrentDefensiveScore;
    if (fScore > fCurrent * fCombatAcquireObjectMinimumDefensiveScoreMult.uValue.f)
    {
        float fRange = arSearchData.AcquireRange.fMax;
        float fRatio = fCurrent > 0.0f ? fScore / fCurrent : DAT_142c48d68;
        const float fFullRangeScoreRatio = fCombatAcquireObjectScoreRatioMax.uValue.f;
        if (fRatio < fFullRangeScoreRatio)
        {
            const CombatRange scoreRange = {fOne, fFullRangeScoreRatio};
            fRange = scoreRange.MapTo(fRatio, arSearchData.AcquireRange);
        }

        if (afDistanceSquared <= fRange * fRange)
        {
            InteractionUtils::MarkerNode* pEntry = markerArray.QBuffer()->EntryPoints.QBuffer();
            const CombatAcquireObject armorObject = MakeArmorObject(*apArmorRef, *pEntry);
            FUN_1410d30d0(&ObjectArray, armorObject, batteryItem, fScore);
        }
    }
}

bool FUN_14000ac90(const ObjectRefHandle& handle, ReferenceLookupResult& result)
{
    const uint32_t bits = handle.iBits;
    if (bits)
    {
        const uint32_t index = bits & 0x1fffff;
        const uint32_t generation = bits & 0x3e00000;
        const HandleEntry& entry = DAT_1438cd030[index];
        result.Assign(static_cast<TESObjectREFR*>(entry.Reference));

        const uint32_t flags = entry.Flags;
        if (!(flags & 0x4000000) || (flags & 0x3e00000) != generation ||
            result.Get()->m_uiRefCount >> 11 != index)
        {
            result.Assign(nullptr);
        }
    }
    else
    {
        result.Assign(nullptr);
    }
    return result.Get() != nullptr;
}

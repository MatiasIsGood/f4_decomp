// src/f4staging/f4blk_1410b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1410b1af0
namespace f4m_1410b1af0 {
class NiPoint3;
class NiAVObject;
class TESFile;

class CFilter
{
public:
    CFilter() : uiFilter(0) {}

    unsigned int uiFilter;
};

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// The symbols name both handle types. Their invalid values follow the query defaults.
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>  // base tag inferred
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle(value) {}
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

struct hknpRayCastQuery
{
    hknpRayCastQuery()
    {
        materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        uiFilterInfo = 0;
        uiUnknown10 = 0;
        pUnknown00 = 0;
        ucUnknown18 = 0;
        uiUnknown50 = 0;
    }

    void* pUnknown00;            // meaning unknown
    hknpMaterialId materialId;       // name is a guess from the invalid value
    hkUint32 uiFilterInfo;       // set from the CFilter argument
    hkUint64 uiUnknown10;        // meaning unknown
    hkUint8 ucUnknown18;         // meaning unknown
    hkcdRay m_ray;
    hkUint32 uiUnknown50;        // meaning unknown
};

struct hknpCollisionQueryType
{
    enum Enum { Unknown0 = 0 };  // meaning unknown
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()  // name is a guess
        {
            bodyId = hknpBodyId(hknpBodyId::InvalidValue);
            uiUnknown08 = 0xffffffff;
            materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
            uiUnknown0C = 0;
            uiUnknown10 = 0;
        }

        hknpBodyId bodyId;       // field name inferred
        hknpMaterialId materialId;   // name is a guess
        hkUint32 uiUnknown08;    // meaning unknown
        hkUint32 uiUnknown0C;    // meaning unknown
        hkUint64 uiUnknown10;    // meaning unknown
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::Unknown0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hkUint32 uiHints;  // name inferred
    hkSimdReal earlyOutHitFraction;  // name inferred
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult hit;  // name inferred
    bool hasHitFlag;  // name inferred
};

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    SpecificItemCollector(CFilter&);

    CFilter filter;  // name inferred
    hkUint32 uiUnknown94;  // meaning unknown
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_CLOSEST = 1, COLLECTOR_UNKNOWN3 = 3  // meaning unknown
    };

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_UNKNOWN3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

    void SetStartEnd(const NiPoint3&, const NiPoint3&);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

struct TESFileContainer { TESFile** pFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject*);
};

class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

class TES
{
public:
    NiAVObject* Pick(bhkPickData&);
};

// The TES singleton pointer (a data global with no name in the shared map).
extern TES* DAT_145aa4288;

class CombatUtilities
{
public:
    static bool CalculateExactLOS(Actor*, TESObjectREFR*, const NiPoint3&, const NiPoint3&, int);
};

// src: PC_PDB_2019 0x1410b1af0
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget,
    const NiPoint3& arAttackerLOSLocation, const NiPoint3& arTargetLOSLocation, int aiCollisionLayer)
{
    bool clear = false;  // Q14: holds the outcome across the pick, kept for the bytes (the PDB lists no such local)
    if (aiCollisionLayer == -1)
        aiCollisionLayer = 41;
    Actor* targetActor = apTarget ? (apTarget->cFormType == 65 ? static_cast<Actor*>(apTarget) : 0) : 0;  // Q14: the target as an actor, kept for the bytes
    CFilter icolFilter = apAttacker ? apAttacker->GetCollisionFilter() :
        (targetActor ? targetActor->GetCollisionFilter() : CFilter());
    SpecificItemCollector collector(icolFilter);
    bhkPickData pickData;
    pickData.pnpCollector = &collector;
    pickData.eCollectorType = bhkPickData::COLLECTOR_CLOSEST;
    icolFilter.uiFilter = (icolFilter.uiFilter & ~127u) | (aiCollisionLayer & 127);
    pickData.npCastQuery.uiFilterInfo = icolFilter.uiFilter;
    pickData.SetStartEnd(arAttackerLOSLocation, arTargetLOSLocation);
    NiAVObject* hit = DAT_145aa4288->Pick(pickData);
    if (!hit) {
        clear = true;
    } else {
        TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(hit);
        if (apTarget && reference == apTarget)
            clear = true;
    }
    return clear;
}


}   // namespace f4m_1410b1af0

// @f4 0x1410b1da0
namespace f4m_1410b1da0 {
class TESForm
{
public:
    virtual ~TESForm();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipSlot;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class BGSEquipType : public BaseFormComponent
{
public:
    // slot 7 (the name of the static GetEquipSlot that takes a BGSObjectInstance)
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;
};

class TESObjectWEAP : public TESForm
{
public:
    // The BGSEquipType component (+0xf0).
    BGSEquipType* QEquipType() { return reinterpret_cast<BGSEquipType*>(reinterpret_cast<char*>(this) + 0xf0); }
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);
};

// src: PC_PDB_2019 0x1410b1da0
bool CombatUtilities::IsActorUsingUnarmed(Actor* apActor)
{
    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = apActor->GetUnarmedWeapon();
    BGSEquipSlot* pSlot = static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject);
    return pSlot && apActor->QCurrentProcess() && apActor->QCurrentProcess()->GetEquippedItem(pSlot).pObject == 0;
}
}   // namespace f4m_1410b1da0

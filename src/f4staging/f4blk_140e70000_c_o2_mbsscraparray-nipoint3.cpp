// src/f4staging/f4blk_140e70000_c_o2_mbsscraparray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include <type_traits>

// @f4 0x140e7ca70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e7ca70 {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class TESObjectCELL;
class TESBoundObject;
class MiddleLowProcessData;

// src: PC_PDB_2019 (the reference's base classes and object data).
class BSHandleRefObject : public NiRefObject {};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    BSSpinLock lock;
    bool notifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BGSInventoryListEvent {
public:
    struct Event;
};
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

struct __declspec(align(16)) OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESBoundObject* objectReference;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESForm* GetOwner() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 (package query symbols).
class PackageLocation {
public:
    TESObjectCELL* GetAsInteriorCell(Actor& actor) const;
};

// src: modding community (the package type and schedule records).
enum PTYPE : unsigned char {
    kEat = 3
};

struct PackageSchedule {
    signed char month;
    signed char dayOfWeek;
    unsigned char date;
    signed char hour;
    int duration;
    int reserved;
};

class TESPackage : public TESForm {
public:
    bool GetAcquireRadius(Actor* actor, float& radius);
    unsigned int GetLocationRadius(Actor* actor);
    const NiPoint3 GetLocationCoord(Actor* actor);

    unsigned int packageFlags;
    PTYPE packageType;
    unsigned char interruptOverride;
    unsigned char preferredSpeed;
    unsigned short packageTypeFlags;
    unsigned short interruptFlags;
    PackageSchedule schedule;
    PackageLocation* packageLocation;
};

// src: PC_PDB_2019 (reference enumeration signature).
class TESDataHandler {
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* cell, const NiPoint3& point, float radius,
                                    const NiPoint3& secondPoint, float secondRadius,
                                    bool (*callback)(TESObjectREFR*, __int64), __int64 context);
};

extern TESDataHandler* DAT_1458cf080;
extern SettingT<GameSettingCollection> fAIFindBedChairsDistance;
extern const float DAT_142c48d68;

typedef BSSimpleList<TESObjectREFR*> FurnitureList;
void FUN_1400b4b70(FurnitureList* list, void (*callback)(FurnitureList*, void*), void* context);
bool FUN_140e87570(TESObjectREFR* reference, __int64 context);

// src: PC_PDB_2019 (array and process class names).
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(QBuffer())[index];
    }
};

// src: reasoned name (the furniture search callback's context).
struct BedChairSearchResults {
    Actor* actor;
    BSScrapArray<TESObjectREFR*> references;
    bool sit;
};

struct MiddleHighProcessData {
    // src: reasoned name (the process state preceding the furniture list).
    std::aligned_storage<0xa8, 8>::type processState;
    FurnitureList bedChairs;  // src: reasoned name (candidate furniture for the process).
};

class AIProcess {
    TESPackage* FUN_140e2a710();
    void FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apRefLoc);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: reasoned name (a newly allocated furniture list entry).
struct FurnitureListEntry : FurnitureList {
    explicit FurnitureListEntry(TESObjectREFR* const& item)
    {
        TESObjectREFR* previous = item;
        m_pkNext = 0;
        m_item = previous;
    }
};

// src: PC_PDB_2019 0x140e7ca70
void AIProcess::FindBedChairs(Actor* apActor, bool abSit, TESObjectREFR* apRefLoc)
{
    const NiPoint3& actorPosition = apActor->data.location;
    NiPoint3 pointB(actorPosition.x, actorPosition.y, actorPosition.z);
    TESObjectCELL* cell = apActor->pParentCell;
    TESPackage* package = FUN_140e2a710();
    if (!package)
        return;

    // Q14: Keep the package location lookup before the radius initialization.
    PackageLocation* location = package->packageLocation;
    float facquireDist = 0.0f;
    if (package->packageType == kEat) {
        if (location && location->GetAsInteriorCell(*apActor))
            facquireDist = DAT_142c48d68;
        else
            facquireDist = static_cast<float>(package->GetLocationRadius(apActor));
    } else if (!package->GetAcquireRadius(apActor, facquireDist)) {
        if (location && location->GetAsInteriorCell(*apActor))
            facquireDist = DAT_142c48d68;
        else
            facquireDist = fAIFindBedChairsDistance.uValue.f;
    }

    BedChairSearchResults results;
    FUN_141b10d00(&results.references);
    results.actor = apActor;
    results.sit = abSit;
    if (apRefLoc) {
        DAT_1458cf080->EnumReferencesCloseToPoint(apRefLoc->pParentCell, apRefLoc->data.location,
            facquireDist, apRefLoc->data.location, facquireDist, FUN_140e87570,
            reinterpret_cast<__int64>(&results));
    } else {
        TESDataHandler* handler = DAT_1458cf080;
        handler->EnumReferencesCloseToPoint(cell, pointB, facquireDist,
            package->GetLocationCoord(apActor), facquireDist, FUN_140e87570,
            reinterpret_cast<__int64>(&results));
    }

    MiddleHighProcessData* process = pMiddleHigh;
    while (process->bedChairs.m_pkNext) {
        FurnitureList* next = process->bedChairs.m_pkNext->m_pkNext;
        process->bedChairs.m_pkNext->m_pkNext = 0;
        FurnitureList* node = process->bedChairs.m_pkNext;
        if (node) {
            FUN_1400b4b70(node, 0, 0);
            MemoryManager::Instance().Deallocate(node, false);
        }
        process->bedChairs.m_pkNext = next;
    }
    process->bedChairs.m_item = 0;

    for (unsigned int index = 0; index < results.references.size; ++index) {
        TESObjectREFR*& reference = results.references[index];
        FurnitureList* list = &pMiddleHigh->bedChairs;
        TESObjectREFR* item = reference;
        if (!item)
            continue;

        if (list->m_item) {
            void* storage = MemoryManager::Instance().Allocate(sizeof(FurnitureList), 0, false);
            FurnitureList* node = storage ? new (storage) FurnitureListEntry(list->m_item) : 0;
            node->m_pkNext = list->m_pkNext;
            list->m_pkNext = node;
            list->m_item = reference;
        } else {
            list->m_item = item;
        }
    }

    FurnitureList* head = &pMiddleHigh->bedChairs;
    if (head) {
        bool swapped = true;
        for (; head && swapped; head = head->m_pkNext) {
            swapped = false;
            for (FurnitureList* node = head; node; node = node->m_pkNext) {
                TESObjectREFR* first = head->m_item;
                TESObjectREFR* second = node->m_item;
                if (!first->GetOwner() && second->GetOwner()) {
                    if (second)
                        head->m_item = second;
                    if (first)
                        node->m_item = first;
                    swapped = true;
                }
            }
        }
    }

    if (results.references.data) {
        results.references.Deallocate();
        results.references.size = 0;
    }
    FUN_141b10fc0(&results.references);
}
}   // namespace f4m_140e7ca70
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

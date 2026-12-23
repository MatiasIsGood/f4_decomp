// src/f4staging/f4blk_140c20000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140c23040
namespace f4m_140c23040 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140c22840(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_140c23040(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_140c22840(object);
    }
    return changed;
}
}   // namespace f4m_140c23040

// @f4 0x140c23490
namespace f4m_140c23490 {
void FUN_141b10fd0(void* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* apBase);        // BSTArrayBase::BSTArrayBase

extern const uint32_t DAT_143784f10;   // BSTScatterTable sentinel (MapMarkerData const* -> PipboyObject*)
extern const uint32_t DAT_1436e8c70;   // BSTScatterTable sentinel (uint32 -> ObjectRefHandle)
extern const uint32_t DAT_143784f14;   // BSTScatterTable sentinel (ObjectRefHandle -> PipboyObject*)

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// BSTHashMap<K, V> scatter table; S is the instantiation's empty-chain sentinel.
template <const uint32_t* S>
class BSTHashMap {
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiFreeIndex(0), pSentinel(S), pEntries(0) {}
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;         // 0c
    uint32_t uiFree;             // 10
    uint32_t uiFreeIndex;        // 14
    const uint32_t* pSentinel;   // 18
    uint64_t unk20;
    void* pEntries;              // 28
};

struct PipboyArray {
    PipboyArray() {
        FUN_141b10fd0(&Allocator);
        FUN_141b10d00(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
    uint32_t pad14;
};

class PipboyThrottleManager;
class PipboyValue {
public:
    virtual ~PipboyValue();
};
class PipboyObject : public PipboyValue {
};

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyThrottleManager& arThrottleManager, PipboyValue& arRootValue);
    virtual ~PipboyDataGroup();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
};

class PipboyMapData : public PipboyDataGroup,
    public BSTEventSink<TravelMarkerStateChange::Event>,
    public BSTEventSink<PlayerUpdateEvent>,
    public BSTEventSink<BGSActorCellEvent>,
    public BSTEventSink<TESQuestEvent::Event>,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>,
    public BSTEventSink<CustomMarkerUpdate::Event>,
    public BSTEventSink<LocationMarkerArrayUpdate::Event>,
    public BSTEventSink<LocalMapCameraUpdate::Event>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject);

    PipboyObject& rMapObject;                                // e8
    BSTHashMap<&DAT_143784f10> TravelLocationsMarkers;       // f0
    BSTHashMap<&DAT_1436e8c70> TravelLocationRefrHandles;    // 120
    PipboyArray DoorMarkers;                                 // 150
    PipboyArray DoorRefrHandles;                             // 168
    BSTHashMap<&DAT_143784f14> LocalQuestMarkers;            // 180
    BSTHashMap<&DAT_143784f14> WorldQuestMarkers;            // 1b0
    NiPoint3 PlayerLastLocalPosition;                        // 1e0
    NiPoint3 PlayerLastWorldPosition;                        // 1ec
    PipboyObject* pLocalPlayerMarker;                        // 1f8
    PipboyObject* pWorldPlayerMarker;                        // 200
    PipboyObject* pLocalCustomMarker;                        // 208
    PipboyObject* pWorldCustomMarker;                        // 210
    PipboyObject* pLocalPowerArmorMarker;                    // 218
    PipboyObject* pWorldPowerArmorMarker;                    // 220
    PipboyObject* pWorldMapExtents;                          // 228
    PipboyObject* pLocalMapExtents;                          // 230
};

// src: PC_PDB_2019 0x140c23490
PipboyMapData::PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject)
    : PipboyDataGroup(arThrottleManager, arMapObject),
      rMapObject(arMapObject),
      pLocalPlayerMarker(0),
      pWorldPlayerMarker(0),
      pLocalCustomMarker(0),
      pWorldCustomMarker(0),
      pLocalPowerArmorMarker(0),
      pWorldPowerArmorMarker(0) {
}
}   // namespace f4m_140c23490

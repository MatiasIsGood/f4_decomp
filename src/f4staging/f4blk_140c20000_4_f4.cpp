// src/f4staging/f4blk_140c20000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <windows.h>
#include <math.h>
#include <float.h>
#include <xmmintrin.h>
#include <smmintrin.h>
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140c24390
namespace f4m_140c24390 {
// src: PC_PDB_2019 0x140c24390
// Game/Interface/PipboyMapData.cpp

// Updates the map marker of a reference whose travel marker state changed, under the map's lock: the marker's
// "can travel to", "visible" and type values, then its position.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class MapMarkerData;
class PipboyObject;
class ActorValue;
class HandleManager;
class BGSLocation;
class BGSKeyword;
class TESObjectCELL;
class PipboyPrimitiveValueCommon;
struct PlayerUpdateEvent;
struct BGSActorCellEvent;
struct TESLocationClearedEvent;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace TESQuestEvent
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace CustomMarkerUpdate
{
    struct Event;
}
namespace LocationMarkerArrayUpdate
{
    struct Event;
}
namespace LocalMapCameraUpdate
{
    struct Event;
}

// What an event sink answers the event source with
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0   // src: reasoned (the answer this handler gives)
};

// A reference handle.  The engine's handle copies itself, so one returned by value travels through a hidden pointer.
// src: PC_PDB_2019 class layouts (the form of the kit's BSPointerHandle.h)
template <int V0, int V1> class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther)
    {
        iBits = arOther.iBits;
        return *this;
    }

    unsigned int iBits;   // 0x0
};

template <class T0, class T1>
class BSPointerHandle : public T1
{
};

// A reference.  src: PC_PDB_2019 class layouts (TESForm 0x20, the reference counter at 0x20, data at 0xc0, size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Predestroy();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual BGSLocation* GetEditorLocation();   // slot 76 (+0x260)

    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;   // 0xB8
    OBJ_REFR data;   // 0xC0
    void* pLoadedData;   // 0xF0
    void* pInventoryList;   // 0xF8
    void* spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10A
    bool bPredestroyed;   // 0x10B
};

template <class T> class NiPointer;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias keeps the caller's smart pointer out of memory between its uses, as the game's code has it
    static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

// A smart pointer to a reference
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) : m_pObject(0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* m_pObject;   // 0x00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

namespace TravelMarkerStateChange
{
    // A travel marker's state changed: its reference and data, and the marker selected on the map
    struct Event
    {
        const RefrHandle hMarkerRef;   // 0x00
        MapMarkerData const* pData;   // 0x08
        const unsigned int SelectedMarkerIndex;   // 0x10
        const bool Discovered;   // 0x14
    };
}

// A marker on the map
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_LOCAL,
        MARKER_SCOPE_WORLD
    };
};

// The kind of a map marker
enum MARKER_TYPE
{
    MARKER_TYPE_None = 0
};

// The data behind a map marker
class MapMarkerData
{
public:
    bool GetTravelLoc() const;
    bool GetVisible() const;
    bool GetHidden() const;
    MARKER_TYPE GetMarkerType() const;
};

// One primitive value of a pipboy object.  src: PC_PDB_2019 (slots)
template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void unresolved_vfunc_1();   // 0x08
    virtual void unresolved_vfunc_2();   // 0x10
    virtual void unresolved_vfunc_3();   // 0x18
    virtual void unresolved_vfunc_4();   // 0x20
    virtual void ValueChanged();         // 0x28

    void* unk08;
    void* unk10;
    T value;   // 0x18
};

// An object shown by the pipboy; its values are looked up by name
class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
    template <class T>
    const T* GetMember(const BSFixedString& arName) const;
};

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

// One slot of a scatter table: the key, the value and the next slot of its chain
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }


protected:
    const entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        const entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
            rValue = pEntry->kValue;
        return pEntry != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// The table a hash map keeps by default
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                  8> Traits;
};

// The table object sits at +8, after the two empty bases
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableBase<typename Table<Key, Value>::Traits>
{
};

// A four-lane vector, as the physics library's.  src: PC_PDB_2019 (one 16-byte register, aligned)
struct __declspec(align(16)) hkVector4f
{
    hkVector4f() {}
    void setSub(const hkVector4f& arA, const hkVector4f& arB);
    float length3() const;

    __m128 m_quad;
};

extern const __m128 DAT_142c4a520;   // infinity in every lane

void hkVector4f::setSub(const hkVector4f& arA, const hkVector4f& arB)
{
    m_quad = _mm_sub_ps(arA.m_quad, arB.m_quad);
}

float LengthOf(const __m128& v)
{
    __m128 sq = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    sq = _mm_and_ps(sq, _mm_cmpneq_ps(sq, DAT_142c4a520));
    return _mm_cvtss_f32(sq);
}

// The map's sink for travel marker events; its event handler is the map's ProcessEvent
class TravelMarkerEventSink : public BSTEventSink<TravelMarkerStateChange::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                              BSTEventSource<TravelMarkerStateChange::Event>* apSource);
};

// The map's sink for actor value events
class ActorValueEventSink : public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
};

// Stores a flag in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<bool>& arValue, bool abValue)
{
    if (arValue.value != abValue)
    {
        arValue.value = abValue;
        arValue.ValueChanged();
    }
}

// Stores the marker type in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<unsigned int>& arValue, unsigned int auiValue)
{
    if (arValue.value != auiValue)
    {
        arValue.value = auiValue;
        arValue.ValueChanged();
    }
}

// The data every pipboy screen shares.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    CRITICAL_SECTION lock;   // 0x60
    void* unk088;
    void* unk090;
};

template <class T>
struct CriticalSectionPolicy
{
    static void Lock(T& arSection) { EnterCriticalSection(&arSection); }
    static void Unlock(T& arSection) { LeaveCriticalSection(&arSection); }
};

// The function object of the first search through the marker's location.  It shares the marker's workshop flags,
// the keyword and the marker type with the search.
// src: reasoned (a stand-in for the lambda of BGSLocation::ForEachSpecialRef<<lambda_ab494eda68996b2ee6fa153a8de869ea>>)
struct WorkshopDataFunctor
{
    WorkshopDataFunctor(bool& arbmarkerToUpdateIsWorkshop, bool& arbexcluded, BGSKeyword*& arpraider,
                        PipboyPrimitiveValue<unsigned int>*& arpmarkerType, const TravelMarkerStateChange::Event& arevt)
        : pbmarkerToUpdateIsWorkshop(&arbmarkerToUpdateIsWorkshop), pbexcluded(&arbexcluded), praider(&arpraider),
          ppmarkerType(&arpmarkerType), pevt(&arevt)
    {
    }

    bool* pbmarkerToUpdateIsWorkshop;   // 0x00
    bool* pbexcluded;   // 0x08
    BGSKeyword** praider;   // 0x10
    PipboyPrimitiveValue<unsigned int>** ppmarkerType;   // 0x18
    const TravelMarkerStateChange::Event* pevt;   // 0x20
};

// The function object of the second search through a location: the keyword and the workshop flag it sets.
// src: reasoned (a stand-in for the lambda of BGSLocation::ForEachSpecialRef<<lambda_f6114e888cdff5f161397da877388832>>)
struct WorkshopKeywordFunctor
{
    WorkshopKeywordFunctor(BGSKeyword*& arpraider, bool& arbcurrentMarkerIsWorkshop)
        : praider(&arpraider), pbcurrentMarkerIsWorkshop(&arbcurrentMarkerIsWorkshop)
    {
    }

    BGSKeyword** praider;   // 0x00
    bool* pbcurrentMarkerIsWorkshop;   // 0x08
};

// Runs a function object over the special references of a location.
// src: PC_PDB_2019 (BGSLocation::ForEachSpecialRef<...>, PipboyMapData.cpp)
void FUN_140c2a250(BGSLocation* apLocation, const WorkshopDataFunctor& arFunctor);
void FUN_140c2a430(BGSLocation* apLocation, const WorkshopKeywordFunctor& arFunctor);

// The pipboy map.  src: PC_PDB_2019 (layout, size 568)
class PipboyMapData : public PipboyDataGroup,
                      public TravelMarkerEventSink,
                      public BSTEventSink<PlayerUpdateEvent>,
                      public BSTEventSink<BGSActorCellEvent>,
                      public BSTEventSink<TESQuestEvent::Event>,
                      public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      public BSTEventSink<CustomMarkerUpdate::Event>,
                      public BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      public BSTEventSink<LocalMapCameraUpdate::Event>,
                      public BSTEventSink<TESLocationClearedEvent>,
                      public ActorValueEventSink
{
protected:
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                              BSTEventSource<TravelMarkerStateChange::Event>* apSource);

private:
    PipboyObject& rMapObject;   // 0xE8
    BSTHashMap<MapMarkerData const*, PipboyObject*, BSTDefaultScatterTable> TravelLocationsMarkers;   // 0xF0
    BSTHashMap<unsigned int, RefrHandle, BSTDefaultScatterTable> TravelLocationRefrHandles;   // 0x120
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> DoorMarkers;   // 0x150
    BSTArray<RefrHandle, BSTArrayHeapAllocator> DoorRefrHandles;   // 0x168
    BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable> LocalQuestMarkers;   // 0x180
    BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable> WorldQuestMarkers;   // 0x1B0
    NiPoint3 PlayerLastLocalPosition;   // 0x1E0
    NiPoint3 PlayerLastWorldPosition;   // 0x1EC
    PipboyObject* pLocalPlayerMarker;   // 0x1F8
    PipboyObject* pWorldPlayerMarker;   // 0x200
    PipboyObject* pLocalCustomMarker;   // 0x208
    PipboyObject* pWorldCustomMarker;   // 0x210
    PipboyObject* pLocalPowerArmorMarker;   // 0x218
    PipboyObject* pWorldPowerArmorMarker;   // 0x220
    PipboyObject* pWorldMapExtents;   // 0x228
    PipboyObject* pLocalMapExtents;   // 0x230

public:
    RefrHandle GetTravelLocationRefr(unsigned int auiTravelLocation) const;

private:
    static void UpdateMarkerPositionFromRef(PipboyObject& arMarker, RefrHandle ahRefr, MapMarker::MARKER_SCOPE aeScope,
                                            float afHeightReference);
};

// The screens of the pipboy; the map is one of them.  src: PC_PDB_2019 (layout)
class PipboyDataManager
{
public:
    void* unk000;
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0A0
    void* unk0A8;   // 0x0A8
    void* unk0B0;   // 0x0B0
    void* unk0B8;   // 0x0B8
    void* unk0C0;   // 0x0C0
    void* unk0C8;   // 0x0C8
    void* unk0D0;   // 0x0D0
    void* unk0D8;   // 0x0D8
    void* unk0E0;   // 0x0E0
    void* unk0E8;   // 0x0E8
    void* unk0F0;   // 0x0F0
    void* unk0F8;   // 0x0F8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1A0
    void* unk1A8;   // 0x1A8
    void* unk1B0;   // 0x1B0
    void* unk1B8;   // 0x1B8
    void* unk1C0;   // 0x1C0
    void* unk1C8;   // 0x1C8
    void* unk1D0;   // 0x1D0
    void* unk1D8;   // 0x1D8
    void* unk1E0;   // 0x1E0
    void* unk1E8;   // 0x1E8
    void* unk1F0;   // 0x1F0
    void* unk1F8;   // 0x1F8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2A0
    void* unk2A8;   // 0x2A8
    void* unk2B0;   // 0x2B0
    void* unk2B8;   // 0x2B8
    void* unk2C0;   // 0x2C0
    void* unk2C8;   // 0x2C8
    void* unk2D0;   // 0x2D0
    void* unk2D8;   // 0x2D8
    void* unk2E0;   // 0x2E0
    void* unk2E8;   // 0x2E8
    void* unk2F0;   // 0x2F0
    void* unk2F8;   // 0x2F8
    void* unk300;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* unk388;   // 0x388
    void* unk390;   // 0x390
    void* unk398;   // 0x398
    void* unk3A0;   // 0x3A0
    void* unk3A8;   // 0x3A8
    void* unk3B0;   // 0x3B0
    void* unk3B8;   // 0x3B8
    void* unk3C0;   // 0x3C0
    void* unk3C8;   // 0x3C8
    void* unk3D0;   // 0x3D0
    void* unk3D8;   // 0x3D8
    void* unk3E0;   // 0x3E0
    void* unk3E8;   // 0x3E8
    void* unk3F0;   // 0x3F0
    void* unk3F8;   // 0x3F8
    void* unk400;   // 0x400
    void* unk408;   // 0x408
    void* unk410;   // 0x410
    void* unk418;   // 0x418
    void* unk420;   // 0x420
    void* unk428;   // 0x428
    void* unk430;   // 0x430
    void* unk438;   // 0x438
    void* unk440;   // 0x440
    void* unk448;   // 0x448
    void* unk450;   // 0x450
    void* unk458;   // 0x458
    void* unk460;   // 0x460
    void* unk468;   // 0x468
    void* unk470;   // 0x470
    void* unk478;   // 0x478
    void* unk480;   // 0x480
    void* unk488;   // 0x488
    void* unk490;   // 0x490
    void* unk498;   // 0x498
    void* unk4A0;   // 0x4A0
    void* unk4A8;   // 0x4A8
    void* unk4B0;   // 0x4B0
    void* unk4B8;   // 0x4B8
    void* unk4C0;   // 0x4C0
    void* unk4C8;   // 0x4C8
    void* unk4D0;   // 0x4D0
    void* unk4D8;   // 0x4D8
    void* unk4E0;   // 0x4E0
    void* unk4E8;   // 0x4E8
    void* unk4F0;   // 0x4F0
    void* unk4F8;   // 0x4F8
    void* unk500;   // 0x500
    void* unk508;   // 0x508
    void* unk510;   // 0x510
    void* unk518;   // 0x518
    void* unk520;   // 0x520
    void* unk528;   // 0x528
    void* unk530;   // 0x530
    void* unk538;   // 0x538
    void* unk540;   // 0x540
    void* unk548;   // 0x548
    void* unk550;   // 0x550
    void* unk558;   // 0x558
    void* unk560;   // 0x560
    void* unk568;   // 0x568
    void* unk570;   // 0x570
    void* unk578;   // 0x578
    void* unk580;   // 0x580
    void* unk588;   // 0x588
    void* unk590;   // 0x590
    void* unk598;   // 0x598
    void* unk5A0;   // 0x5A0
    void* unk5A8;   // 0x5A8
    void* unk5B0;   // 0x5B0
    void* unk5B8;   // 0x5B8
    void* unk5C0;   // 0x5C0
    void* unk5C8;   // 0x5C8
    void* unk5D0;   // 0x5D0
    void* unk5D8;   // 0x5D8
    void* unk5E0;   // 0x5E0
    void* unk5E8;   // 0x5E8
    void* unk5F0;   // 0x5F0
    void* unk5F8;   // 0x5F8
    void* unk600;   // 0x600
    void* unk608;   // 0x608
    void* unk610;   // 0x610
    void* unk618;   // 0x618
    void* unk620;   // 0x620
    void* unk628;   // 0x628
    void* unk630;   // 0x630
    void* unk638;   // 0x638
    void* unk640;   // 0x640
    void* unk648;   // 0x648
    void* unk650;   // 0x650
    void* unk658;   // 0x658
    void* unk660;   // 0x660
    void* unk668;   // 0x668
    void* unk670;   // 0x670
    void* unk678;   // 0x678
    void* unk680;   // 0x680
    void* unk688;   // 0x688
    void* unk690;   // 0x690
    void* unk698;   // 0x698
    void* unk6A0;   // 0x6A0
    void* unk6A8;   // 0x6A8
    void* unk6B0;   // 0x6B0
    void* unk6B8;   // 0x6B8
    void* unk6C0;   // 0x6C0
    void* unk6C8;   // 0x6C8
    void* unk6D0;   // 0x6D0
    void* unk6D8;   // 0x6D8
    void* unk6E0;   // 0x6E0
    void* unk6E8;   // 0x6E8
    void* unk6F0;   // 0x6F0
    void* unk6F8;   // 0x6F8
    void* unk700;   // 0x700
    void* unk708;   // 0x708
    void* unk710;   // 0x710
    void* unk718;   // 0x718
    void* unk720;   // 0x720
    void* unk728;   // 0x728
    void* unk730;   // 0x730
    void* unk738;   // 0x738
    void* unk740;   // 0x740
    void* unk748;   // 0x748
    void* unk750;   // 0x750
    void* unk758;   // 0x758
    void* unk760;   // 0x760
    void* unk768;   // 0x768
    void* unk770;   // 0x770
    void* unk778;   // 0x778
    void* unk780;   // 0x780
    void* unk788;   // 0x788
    void* unk790;   // 0x790
    void* unk798;   // 0x798
    void* unk7A0;   // 0x7A0
    void* unk7A8;   // 0x7A8
    void* unk7B0;   // 0x7B0
    void* unk7B8;   // 0x7B8
    void* unk7C0;   // 0x7C0
    void* unk7C8;   // 0x7C8
    void* unk7D0;   // 0x7D0
    void* unk7D8;   // 0x7D8
    void* unk7E0;   // 0x7E0
    void* unk7E8;   // 0x7E8
    PipboyMapData unk7F0;   // 0x7F0
};

// The keyword form the searches compare with (the raider keyword)
extern BGSKeyword* DAT_1459dd7f0;
// The pipboy data manager's single instance
extern PipboyDataManager* DAT_1458d0af0;
// The names of the marker's pipboy values
extern const BSFixedString DAT_145a69710;
extern const BSFixedString DAT_145a696f8;
extern const BSFixedString DAT_145a696d0;
// How far away two references can be to count as the same place
extern const float DAT_143730f28;

BSEventNotifyControl PipboyMapData::ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                                 BSTEventSource<TravelMarkerStateChange::Event>*)
{
    BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
    PipboyObject* pMarker = 0;
    TravelLocationsMarkers.GetValue(evt.pData, pMarker);
    if (pMarker)
    {
        PipboyPrimitiveValue<bool>* pTravel = pMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a69710);
        const bool bTravel = evt.pData->GetTravelLoc();
        SetPipboyValue(*pTravel, bTravel);

        NiPointer<TESObjectREFR> spmarkerRef(evt.hMarkerRef);
        PipboyPrimitiveValue<bool>* pVisible = pMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8);
        const bool bVisible = evt.pData->GetVisible() && !evt.pData->GetHidden()
                              && spmarkerRef.m_pObject && !(bool)((spmarkerRef.m_pObject->iFormFlags >> 11) & 1);
        SetPipboyValue(*pVisible, bVisible);

        PipboyPrimitiveValue<unsigned int>* pmarkerType = pMarker->GetMember<PipboyPrimitiveValue<unsigned int> >(DAT_145a696d0);
        if (BGSLocation* pLocation = spmarkerRef.m_pObject->GetEditorLocation())
        {
            bool bmarkerToUpdateIsWorkshop = false;
            bool bexcluded = false;
            BGSKeyword* raider = DAT_1459dd7f0;
            const WorkshopDataFunctor addWorkshopDataFunc(bmarkerToUpdateIsWorkshop, bexcluded, raider, pmarkerType, evt);
            FUN_140c2a250(pLocation, addWorkshopDataFunc);
            if (pmarkerType->value != 0x42 && pmarkerType->value != 0x43 && !bexcluded)
            {
                bool checkCurrent = false;
                if (evt.SelectedMarkerIndex)
                {
                    bool bcurrentMarkerIsWorkshop = false;
                    NiPointer<TESObjectREFR> spcurrentSelectedMapMarker(DAT_1458d0af0->unk7F0.GetTravelLocationRefr(evt.SelectedMarkerIndex));
                    if (spcurrentSelectedMapMarker.m_pObject)
                    {
                        if (BGSLocation* pCurrentLocation = spcurrentSelectedMapMarker.m_pObject->GetEditorLocation())
                        {
                            const WorkshopKeywordFunctor findKeywordFunctor(raider, bcurrentMarkerIsWorkshop);
                            FUN_140c2a430(pCurrentLocation, findKeywordFunctor);
                        }
                        if (bcurrentMarkerIsWorkshop && bmarkerToUpdateIsWorkshop
                            && spmarkerRef.m_pObject != spcurrentSelectedMapMarker.m_pObject)
                        {
                            // Q14: the difference of the two positions is kept in an aligned local that the length reads by reference
                            __declspec(align(16)) __m128 kDiff;
                            _mm_store_ps((float*)&kDiff, _mm_sub_ps((const __m128&)spmarkerRef.m_pObject->data.Location,
                                                                  (const __m128&)spcurrentSelectedMapMarker.m_pObject->data.Location));
                            const float fDistance = LengthOf(kDiff);
                            if (!(fDistance >= DAT_143730f28))
                            {
                                SetPipboyValue(*pmarkerType, 0x44);
                                checkCurrent = true;
                            }
                        }
                    }
                }
                if (!checkCurrent)
                {
                    const MARKER_TYPE eType = evt.pData->GetMarkerType();
                    SetPipboyValue(*pmarkerType, eType);
                }
            }
        }
        UpdateMarkerPositionFromRef(*pMarker, evt.hMarkerRef, MapMarker::MARKER_SCOPE_LOCAL, FLT_MAX);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c24390

// @f4 0x140c24cf0
namespace f4m_140c24cf0 {
// Names and layouts: src: PDB 1.10.155 unless noted.

enum MEM_CONTEXT {};
enum MARKER_TYPE {};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
        MS_WORLD = 0
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The thread's current memory context.
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// Switches the thread's memory context for its scope.
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aeContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias keeps the smart pointer it fills cached across the calls below, as in the game.
    __declspec(noalias) static bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer);
};

class BSFixedStringCS : public BSFixedString
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
};

class MapMarkerData
{
public:
    const char* GetLocationName() const;
    bool GetVisible() const;
    bool GetTravelLoc() const;
    bool GetHidden() const;
    MARKER_TYPE GetMarkerType() const;
};

class BGSKeyword;
class TBO_InstanceData;

// The keyword test the shared IKeywordFormBase does not name yet (slot 1).
struct IKeywordFormBase_vtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* apThis, const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

class BGSLocation : public TESForm
{
public:
    unsigned char pad20[0x18];          // TESFullName, BGSKeywordForm's component
    IKeywordFormBase keywords;          // 0x38
    unsigned char pad40[0xf4];
    bool bCleared;                      // 0x134
};

class BGSDefaultObjectManager
{
public:
    unsigned char pad00[0x20];
    TESForm* pObjectArray[256];         // 0x20
};

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The editor-location slot the shared TESObjectREFR does not name yet (slot 76).
struct TESObjectREFR_vtbl
{
    void* reserved[76];
    BGSLocation* (*GetEditorLocation)(TESObjectREFR* apThis);
};

class PipboyObject;
class PipboyMapData;

class PipboyValue
{
public:
    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    unsigned int GetId() const;

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiId;                  // 0x08
    PipboyValue* pParent;               // 0x10
};

template<class T> class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(const T& arValue, PipboyValue* apParent) : PipboyValue(apParent), value(arValue) {}
    virtual ~PipboyPrimitiveValue();

    T value;                            // 0x18
};

class PipboyObject : public PipboyValue
{
    friend class PipboyMapData;

public:
    template<class T> PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyArray : public PipboyValue
{
public:
    template<class T> T& CreateElement();
};
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// The scatter tables' default hash of a key.  // src: reasoned
inline unsigned int CalculateHash(const MapMarkerData* apKey)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)apKey, 0);
    return crc;
}

inline unsigned int CalculateHash(unsigned int auiKey)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiKey, 0);
    return crc;
}

// The map from a marker to its pipboy object, and from a pipboy id to its marker.  // src: reasoned
struct NoOpPreviousValueFunctor
{
};

struct MarkerObjectEntry;
struct MarkerObjectTable;
// BSTScatterTableKernel<...MapMarkerData const*, PipboyObject*...>::SetAt<NoOpPreviousValueFunctor>
// Q14: noalias keeps the key and value it reads cached in registers, as in the game.
__declspec(noalias) bool FUN_140c2acb0(MarkerObjectTable* apTable, MarkerObjectEntry* apEntries, unsigned int auiHash, const MapMarkerData* const& arKey, PipboyObject* const& arValue, NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...MapMarkerData const*, PipboyObject*...>::Rehash
void FUN_140c2f0c0(MarkerObjectTable* apTable);

struct MarkerObjectTable
{
    void SetAt(const MapMarkerData* const& arKey, PipboyObject* const& arValue)
    {
        unsigned int hash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_140c2acb0(this, pTable, hash, arKey, arValue, functor))
            FUN_140c2f0c0(this);
    }

    unsigned char pad00[0x20];
    MarkerObjectEntry* pTable;          // 0x20
};
struct MarkerObjectMap
{
    void* vtbl;
    MarkerObjectTable table;            // 0x08
};

struct MarkerHandleEntry;
struct MarkerHandleTable;
// BSTScatterTableKernel<...unsigned int, BSPointerHandle<TESObjectREFR>...>::SetAt<NoOpPreviousValueFunctor>
// Q14: noalias keeps the key it reads cached in registers, as in the game.
__declspec(noalias) bool FUN_14037bda0(MarkerHandleTable* apTable, MarkerHandleEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const ObjectRefHandle& arValue, NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...unsigned int, BSPointerHandle<TESObjectREFR>...>::Rehash
void FUN_14037ceb0(MarkerHandleTable* apTable);

struct MarkerHandleTable
{
    void SetAt(const unsigned int& arKey, const ObjectRefHandle& arValue)
    {
        unsigned int hash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_14037bda0(this, pTable, hash, arKey, arValue, functor))
            FUN_14037ceb0(this);
    }

    unsigned char pad00[0x20];
    MarkerHandleEntry* pTable;          // 0x20
};
struct MarkerHandleMap
{
    void* vtbl;
    MarkerHandleTable table;            // 0x08
};

// TESObjectREFR::GetMapMarkerData
MapMarkerData* FUN_14047fcc0(TESObjectREFR* apRef);

// Captures of the lambda that adds a location's workshop data to its pipboy object.
struct AddWorkshopDataFunc
{
    PipboyObject* rlocationObj;
};

// BGSLocation::ForEachSpecialRef<<lambda_dce3c2e47ac3a8c08604a10971c43ac9> >
void FUN_140c2a340(BGSLocation* apLocation, AddWorkshopDataFunc& arFunc);

// PipboyMapData's keys.
extern const BSFixedString DAT_145a696c8;   // MarkerNameKeySC
extern const BSFixedString DAT_145a696d0;   // MarkerIconTypeKeySC
extern const BSFixedString DAT_145a696d8;   // MarkerPositionXKeySC
extern const BSFixedString DAT_145a696e0;   // MarkerPositionYKeySC
extern const BSFixedString DAT_145a696f8;   // MarkerVisibleKeySC
extern const BSFixedString DAT_145a69700;   // LocationFormIdKeySC
extern const BSFixedString DAT_145a69708;   // LocationMarkerFormIdKeySC
extern const BSFixedString DAT_145a69710;   // LocationDiscoveredFlagKeySC
extern const BSFixedString DAT_145a69730;   // DungeonClearedStatusSC

class PipboyMapData
{
public:
    class AddTravelLocationFunctor
    {
    public:
        BSContainer::ForEachResult operator()(ObjectRefHandle& arMarker) const;

        PipboyArray& rTravelMarkerArray;                    // 0x00
        MarkerObjectMap* pTravelLocationMap;                // 0x08
        MarkerHandleMap* pTravelLocationRefrHandles;        // 0x10
    };

};

// PipboyMapData::UpdateMarkerPositionFromRef: takes the handle by value, which the game passes as the address of a copy.
void FUN_140c27660(PipboyObject& arObject, const ObjectRefHandle& ahRef, MapMarker::MARKER_SCOPE aeScope, float afMaxDistance);

// src: PC_PDB_2019 0x140c24cf0
BSContainer::ForEachResult PipboyMapData::AddTravelLocationFunctor::operator()(ObjectRefHandle& arMarker) const
{
    AutoMemContext memContext((MEM_CONTEXT)0x42);
    NiPointer<TESObjectREFR> spmarkerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arMarker, spmarkerRef);
    TESObjectREFR* markerRef = spmarkerRef.m_pObject;
    if (markerRef)
    {
        MapMarkerData* pmarkerData = FUN_14047fcc0(markerRef);
        if (pmarkerData)
        {
            PipboyObject& rlocationObj = rTravelMarkerArray.CreateElement<PipboyObject>();
            // Q14: the map's value is a separate pointer copy, stored as soon as the object exists, as in the game.
            PipboyObject* plocationObj = &rlocationObj;
            rlocationObj.CreateMember<BSFixedStringCS>(DAT_145a696c8, BSFixedStringCS(pmarkerData->GetLocationName()));
            unsigned int markerType = pmarkerData->GetMarkerType();
            rlocationObj.AddMember(DAT_145a696d0, new PipboyPrimitiveValue<unsigned int>(markerType, &rlocationObj));
            rlocationObj.AddMember(DAT_145a696d8, new PipboyPrimitiveValue<float>(0.0f, &rlocationObj));
            rlocationObj.AddMember(DAT_145a696e0, new PipboyPrimitiveValue<float>(0.0f, &rlocationObj));
            bool visible = pmarkerData->GetVisible() && !pmarkerData->GetHidden() && !((unsigned char)(markerRef->iFormFlags >> 11) & 1);
            rlocationObj.AddMember(DAT_145a696f8, new PipboyPrimitiveValue<bool>(visible, &rlocationObj));
            bool discovered = pmarkerData->GetTravelLoc();
            rlocationObj.AddMember(DAT_145a69710, new PipboyPrimitiveValue<bool>(discovered, &rlocationObj));
            unsigned int markerFormID = markerRef->iFormID;
            rlocationObj.AddMember(DAT_145a69708, new PipboyPrimitiveValue<unsigned int>(markerFormID, &rlocationObj));
            FUN_140c27660(rlocationObj, ObjectRefHandle(arMarker), MapMarker::MS_WORLD, FLT_MAX);

            BGSLocation* location = (*reinterpret_cast<TESObjectREFR_vtbl**>(markerRef))->GetEditorLocation(markerRef);
            if (location)
            {
                unsigned int locationFormID = location->iFormID;
                rlocationObj.AddMember(DAT_145a69700, new PipboyPrimitiveValue<unsigned int>(locationFormID, &rlocationObj));
                const BGSKeyword* clearableKeyword = reinterpret_cast<const BGSKeyword*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[255]);
                if (clearableKeyword && (*reinterpret_cast<IKeywordFormBase_vtbl* const*>(&location->keywords))->HasKeyword(&location->keywords, clearableKeyword, nullptr))
                {
                    bool cleared = location->bCleared;
                    rlocationObj.CreateMember<bool>(DAT_145a69730, cleared);
                }
                AddWorkshopDataFunc addWorkshopDataFunc;
                addWorkshopDataFunc.rlocationObj = &rlocationObj;
                FUN_140c2a340(location, addWorkshopDataFunc);
            }

            pTravelLocationMap->table.SetAt(pmarkerData, plocationObj);
            pTravelLocationRefrHandles->table.SetAt(rlocationObj.GetId(), arMarker);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c24cf0

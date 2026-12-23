// src/f4staging/f4blk_140c20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c24200
namespace f4m_140c24200 {
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
template <class E> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<E>* pSink) throw();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0x60 - 0x30];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) throw() : entry(entry) {}
        const T& operator*() const throw() { return *entry; }
        const_iterator& operator++() throw() { ++entry; return *this; }
        bool operator!=(const const_iterator& other) const throw() { return entry != other.entry; }
        const T* entry;
    };
    const_iterator begin() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const_iterator end() const throw() { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
namespace Workshop {
const BSTArray<ObjectRefHandle>& QAllWorkshopsArray() throw();
}

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent {
    static void UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw();
};
struct BGSActorCellEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;

extern void FUN_140e96df0(BSTEventSink<TravelMarkerStateChange::Event>* apSink) throw();
extern void FUN_1405d41c0(BSTEventSink<TESQuestEvent::Event>* apSink) throw();
extern void FUN_140e97340(BSTEventSink<PlayerCharacterQuestEvent::Event>* apSink) throw();
extern void FUN_140e95da0(BSTEventSink<CustomMarkerUpdate::Event>* apSink) throw();
extern void FUN_140e96610(BSTEventSink<LocationMarkerArrayUpdate::Event>* apSink) throw();
extern void FUN_140b85a60(BSTEventSink<LocalMapCameraUpdate::Event>* apSink) throw();
extern void FUN_140436680(BSTEventSink<TESLocationClearedEvent>* apSink) throw();

struct PlayerUpdateSourceHolder {
    char pad[0x10];
    BSTEventSource<PlayerUpdateEvent> source;
};
struct ActorCellSourceHolder {
    char pad[0x4c8];
    BSTEventSource<BGSActorCellEvent> source;
};
extern PlayerUpdateSourceHolder* DAT_145a697b0;
inline void PlayerUpdateEvent::UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink) throw()
{
    if (DAT_145a697b0)
        DAT_145a697b0->source.UnregisterSink(apSink);
}
extern ActorCellSourceHolder* DAT_145aa4388;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    virtual void DoClearSink();
    char pad[0x98 - 8];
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
    virtual void DoClearSink();
};

// src: PC_PDB_2019 0x140c24200
void PipboyMapData::DoClearSink()
{
    FUN_140e96df0(this);
    PlayerUpdateEvent::UnregisterSink(this);
    if (DAT_145aa4388)
        DAT_145aa4388->source.UnregisterSink(this);
    FUN_1405d41c0(this);
    FUN_140e97340(this);
    FUN_140e95da0(this);
    FUN_140e96610(this);
    FUN_140b85a60(this);
    FUN_140436680(this);
    const BSTArray<ObjectRefHandle>& workshops = Workshop::QAllWorkshopsArray();
    for (BSTArray<ObjectRefHandle>::const_iterator it = workshops.begin(), last = workshops.end(); it != last; ++it) {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*it, spworkshop);
        if (spworkshop)
            spworkshop->actorValueEvents.UnregisterSink(this);
    }
}
}   // namespace f4m_140c24200

// @f4 0x140c24730
namespace f4m_140c24730 {
uint8_t FUN_14124e7f0(char*, uint32_t);
void FUN_140c257e0(char*);
void FUN_140c25940(char*);
void FUN_140c269c0(char*);
void FUN_140c25a50(char*);
extern char* DAT_1458ceb28;
extern char* DAT_1458d0898;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c24730(char* arg0)
{
    char* value1 = DAT_1458d0898;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x1E0));
    if (value2 <= 0) {
        char* value3 = DAT_1458ceb28;
        uint8_t result4 = FUN_14124e7f0(value3, 1);
        if (result4 == 0) {
            FUN_140c257e0((arg0 - 0xA0));
            FUN_140c25940((arg0 - 0xA0));
            FUN_140c269c0((arg0 - 0xA0));
            FUN_140c25a50((arg0 - 0xA0));
        }
    }
    return 0;
}
}   // namespace f4m_140c24730

// @f4 0x140c247a0
namespace f4m_140c247a0 {
extern "C" void* FUN_140c2a880(void* self, void* name);
extern "C" void* FUN_140b99210(void* self, void* name);
extern "C" void FUN_140c25cf0(void* self, void* arg);
extern "C" void* DAT_145a69688;
extern "C" void* DAT_145a696a8;

extern "C" int32_t FUN_140c247a0(void* self, void* arg)
{
    if (*reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(arg) + 8) == 0) {
        void* a = FUN_140c2a880(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40), &DAT_145a69688);
        void* b = FUN_140b99210(a, &DAT_145a696a8);
        FUN_140c25cf0(reinterpret_cast<uint8_t*>(self) - 0xA8, b);
    }
    return 0;
}
}   // namespace f4m_140c247a0

// @f4 0x140c247f0
namespace f4m_140c247f0 {
void FUN_140c269c0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c247f0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    if (value1 != 0) {
        if (value1 == 3) {
            FUN_140c269c0((arg0 - 0xB0));
        }
        return 0;
    }
    FUN_140c269c0((arg0 - 0xB0));
    return 0;
}
}   // namespace f4m_140c247f0

// @f4 0x140c24820
namespace f4m_140c24820 {
void FUN_140c269c0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c24820(char* arg0)
{
    FUN_140c269c0((arg0 - 0xB8));
    return 0;
}
}   // namespace f4m_140c24820

// @f4 0x140c24840
namespace f4m_140c24840 {
void FUN_140c26e70(char*);
void FUN_140c27380(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c24840(char* arg0)
{
    FUN_140c26e70((arg0 - 0xC0));
    FUN_140c27380((arg0 - 0xC0));
    return 0;
}
}   // namespace f4m_140c24840

// @f4 0x140c24870
namespace f4m_140c24870 {
struct PipboyMapData;
struct PipboyObject;
struct PipboyArray;
struct FixedText;
struct ObjectWithValue28;

namespace LocationMarkerArrayUpdate {
    struct Event {
        uint8_t clear;
    };
}

template <class Event>
class BSTEventSource;

enum BSEventNotifyControl {
    kContinue = 0
};

struct Entry {
    uint32_t handle;
    uint8_t pad4[0x4];
    PipboyObject* marker;
    Entry* next;
};

extern uint64_t DAT_145a69690;
extern FixedText DAT_145a696a0;

void FUN_140c09fb0(const uint32_t&, PipboyObject* const&);
PipboyObject* FUN_140c2a880(PipboyObject*, const uint64_t&);
ObjectWithValue28* FUN_140b99210(PipboyObject*, FixedText*);
void FUN_140c25bb0(PipboyMapData*, PipboyArray*);
void FUN_140c27c90(PipboyMapData*);

struct Object {
    uint8_t pad0[0x20];
    PipboyObject* rMapObject;
    uint8_t pad28[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t pad40[0x10];
    Entry* entries;

    BSEventNotifyControl FUN_140c24870(
        const LocationMarkerArrayUpdate::Event& arEvent,
        BSTEventSource<LocationMarkerArrayUpdate::Event>*);
};

BSEventNotifyControl Object::FUN_140c24870(
    const LocationMarkerArrayUpdate::Event& arEvent,
    BSTEventSource<LocationMarkerArrayUpdate::Event>*)
{
    if (arEvent.clear != 0) {
        Entry* cursor = entries;
        if (cursor != 0) {
            uint32_t count = capacity;
            if (count == 0)
                goto done;
            do {
                --count;
                if (cursor->next != 0) {
                    FUN_140c09fb0(cursor->handle, cursor->marker);
                    cursor->next = 0;
                }
                ++cursor;
            } while (count != 0);
            goto done;
        }
        capacity = 0;

    done:
        uint32_t value = capacity;
        freeCount = value;
        freeIndex = value;
    }

    uint32_t size = capacity - freeCount;
    if (size == 0) {
        FUN_140c25bb0(
            reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8),
            reinterpret_cast<PipboyArray*>(
                FUN_140b99210(FUN_140c2a880(rMapObject, DAT_145a69690), &DAT_145a696a0)));
    }

    FUN_140c27c90(reinterpret_cast<PipboyMapData*>(reinterpret_cast<uint8_t*>(this) - 0xc8));
    return kContinue;
}
}   // namespace f4m_140c24870

// @f4 0x140c24930
namespace f4m_140c24930 {
void FUN_140c27d40(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c24930(char* arg0)
{
    FUN_140c27d40((arg0 - 0xD0));
    return 0;
}
}   // namespace f4m_140c24930

// @f4 0x140c24950
namespace f4m_140c24950 {
class BGSKeyword;
class TBO_InstanceData;
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};
class BGSLocation {
    char formData[0x38];
public:
    BGSKeywordForm keywords;
};
class BGSDefaultObjectManager {
    char precedingObjects[0x818];
public:
    BGSKeyword* clearableLocationKeyword;
};
template<class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};
struct TESLocationClearedEvent { const BGSLocation* pLoc; };
template<class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue, kStop };
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

class PipboyObject;
class MapMarkerData;
struct TravelMarkerTable {
    struct Entry {
        const MapMarkerData* marker;
        PipboyObject* object;
        Entry* next;
    };
    char allocator[12];
    unsigned capacity;
    char bookkeeping[24];
    Entry* entries;

    struct Iterator {
        Entry* current;
        Entry* limit;
        // Q14: Both iterator paths use the same empty-slot predicate.
        bool OnEmptySlot() const { return current < limit && !current->next; }
        Iterator(const TravelMarkerTable& table, bool atEnd) : current(0), limit(0) {
            if (table.entries) {
                limit = table.entries + table.capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = table.entries;
                    while (OnEmptySlot())
                        ++current;
                }
            }
        }
        void operator++() {
            do {
                ++current;
            } while (OnEmptySlot());
        }
    };
};

class PipboyDataGroup {
protected:
    virtual ~PipboyDataGroup();
    char data[0x90];
};
class PipboyMapEventSinks : public PipboyDataGroup {
    char otherSinks[0x40];
};
class PipboyMapData : public PipboyMapEventSinks, public BSTEventSink<TESLocationClearedEvent> {
    void* actorValueSink;
    PipboyObject& rMapObject;
    TravelMarkerTable TravelLocationsMarkers;
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
};

void FUN_140c05110(PipboyDataGroup*); // Locks the data group.
void FUN_140c05130(PipboyDataGroup*); // Unlocks the data group.
namespace BSContainer {
    enum ForEachResult { kStopIteration, kContinueIteration };
}
struct UpdateClearedMarker {
    PipboyMapData* map;
    const TESLocationClearedEvent& event;
    BSContainer::ForEachResult FUN_140c28430(const MapMarkerData*, PipboyObject*) const;
};

// src: PC_PDB_2019 0x140c24950
BSEventNotifyControl PipboyMapData::ProcessEvent(const TESLocationClearedEvent& arEvt, BSTEventSource<TESLocationClearedEvent>*)
{
    const BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().clearableLocationKeyword;
    if (keyword && arEvt.pLoc->keywords.HasKeyword(keyword, 0)) {
        FUN_140c05110(this);
        UpdateClearedMarker visit = { this, arEvt };
        TravelMarkerTable::Iterator iter(TravelLocationsMarkers, false);
        TravelMarkerTable::Iterator end(TravelLocationsMarkers, true);
        BSContainer::ForEachResult result = BSContainer::kContinueIteration;
        while (iter.current != end.current && result == BSContainer::kContinueIteration) {
            result = visit.FUN_140c28430(iter.current->marker, iter.current->object);
            ++iter;
        }
        FUN_140c05130(this);
    }
    return kContinue;
}
}   // namespace f4m_140c24950

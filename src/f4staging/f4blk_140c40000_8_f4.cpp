// src/f4staging/f4blk_140c40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"

// @f4 0x140c48880
namespace f4m_140c48880 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140c48880SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock lock;
    Unknown140c48880SinkArray sinks;
    Unknown140c48880SinkArray pendingRegisters;
    Unknown140c48880SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Walks the items of a const BSTArray.  src: PC_PDB_2019 BSTArrayConstIterator<T>
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        const T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const T*>(data);
        }
        return BSTArrayConstIterator<T>(first);
    }

    BSTArrayConstIterator<T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }
};

namespace Workshop {
// Sent when workshop mode starts or ends.  src: PC_PDB_2019 Workshop::WorkshopModeEvent
struct WorkshopModeEvent {
    NiPointer<TESObjectREFR> spWorkshop;
    bool Start;
};

// src: PC_PDB_2019 0x1401f65e0
const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// Workshop::UnregisterForWorkshopModeEvent (src: PC_PDB_2019 0x1401f41c0); the name is not in the symbol map yet.
void FUN_1401f41c0(BSTEventSink<Workshop::WorkshopModeEvent>* apSink);

// src: PC_PDB_2019 PipboyValueChangedEvent
struct PipboyValueChangedEvent;

// src: PC_PDB_2019 _RTL_CRITICAL_SECTION
struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

// src: PC_PDB_2019 BSCriticalSection
class BSCriticalSection {
public:
    _RTL_CRITICAL_SECTION CriticalSection;
};

class PipboyThrottleManager;
class PipboyValue;
class PipboyArray;

// A group of Pipboy data.  src: PC_PDB_2019 PipboyDataGroup
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    virtual ~PipboyDataGroup();

    BSCriticalSection PipboyDataMutex;
    PipboyThrottleManager& rThrottleManager;
    PipboyValue& rRootValue;
};

// The Pipboy's workshop data (first fields).  src: PC_PDB_2019 PipboyWorkshopData
class PipboyWorkshopData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                           public BSTEventSink<Workshop::WorkshopModeEvent> {
public:
    virtual void DoClearSink();

    PipboyArray& rWorkshopArray;
};

// Stops listening for workshop mode and for the actor values of every workshop.
// src: PC_PDB_2019 0x140c48880
void PipboyWorkshopData::DoClearSink()
{
    FUN_1401f41c0(this);
    for (const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhWorkshop : Workshop::QAllWorkshopsArray()) {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rhWorkshop, spworkshop);
        if (spworkshop) {
            spworkshop->UnregisterSink(this);
        }
    }
}
}   // namespace f4m_140c48880

// @f4 0x140c48c50
namespace f4m_140c48c50 {
// src: PC_PDB_2019 0x140c48c50

namespace BSCRC32 {
void GenerateCRC(unsigned int& aOut, unsigned int aValue, unsigned int aSeed);
void GenerateCRC(unsigned int& aOut, unsigned long long aValue, unsigned int aSeed);
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const BSFixedStringCS& arOther);
    BSFixedStringCS& operator=(BSFixedStringCS&& arOther);
    ~BSFixedStringCS();
    const char* pData;
};

template <class K, class V>
struct ScatterEntry
{
    K key;
    V value;
    ScatterEntry* next;
};

// Chained scatter table (BSTScatterTable layout: capacity at 0xc, chain end at 0x18, entries at 0x28)
template <class K, class V>
struct ScatterMap
{
    typedef ScatterEntry<K, V> Entry;
    char pad0[0xc];
    unsigned int capacity;
    char pad1[8];
    Entry* chainEnd;
    char pad2[8];
    Entry* entries;

    template <class H>
    Entry* Find(const K& key, const H& hashKey, unsigned int& hash)
    {
        Entry* result = 0;
        BSCRC32::GenerateCRC(hash, hashKey, 0);
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        return result;
    }

    template <class H>
    void Get(const K& key, const H& hashKey, unsigned int& hash, V& out)
    {
        Entry* e = Find(key, hashKey, hash);
        if (e) {
            out = e->value;
        }
    }

    template <class H>
    bool GetAt(const K& key, const H& hashKey, unsigned int& hash, V& out)
    {
        BSCRC32::GenerateCRC(hash, hashKey, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != chainEnd);
            }
        }
        bool found = (result != 0);
        if (found) {
            out = result->value;
        }
        return found;
    }
};

struct PipboyValue
{
    virtual ~PipboyValue();
    char pad[0x10];
};

struct PipboyStringValue : public PipboyValue
{
    BSFixedStringCS value;   // 0x18
};

struct PipboyUIntValue : public PipboyValue
{
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void MarkChanged();   // 0x28
    unsigned int value;           // 0x18 (after the base)
};

class PipboyObject;
struct PipboyArray
{
    char pad[0x18];
    PipboyObject** data;
};

class PipboyObject
{
public:
    char pad[0x18];
    ScatterMap<const char*, PipboyStringValue*> members;   // 0x18
};

extern "C" PipboyArray* FUN_140b99210(PipboyObject* apObject, const unsigned long long* apKey);
extern "C" unsigned int FUN_140c04260(PipboyArray* apArray);
extern "C" PipboyUIntValue* FUN_140b8acf0(PipboyObject* apObject, const unsigned long long* apKey);

extern "C" const unsigned long long DAT_145a69dc8;
extern "C" const unsigned long long DAT_145a69da8;
extern "C" const char* DAT_145a69da0;

namespace Workshop {
struct WorkshopModeEvent
{
    TESObjectREFR* rWorkshopRef;
    bool abOpening;
};
}

template <class T> class BSTEventSource;

template <class E>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const E& arEvent, BSTEventSource<E>* apSource) = 0;
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    char pad[0x90];
};

struct ActorValueChangedEvent;

class PipboyWorkshopData : public PipboyDataGroup, public BSTEventSink<ActorValueChangedEvent>, public BSTEventSink<Workshop::WorkshopModeEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent& arEvt, BSTEventSource<Workshop::WorkshopModeEvent>*);
private:
    void UpdateWorkshopRatings(PipboyObject& arObject, TESObjectREFR& arRef);

public:
    PipboyArray* rWorkshopArray;                                                       // 0xa8
    ScatterMap<unsigned int, PipboyObject*> WorkshopMap;                              // 0xb0
    char pad1[0x30];                                                                   // 0xe0
    ScatterMap<const char*, unsigned int (*)(const TESObjectREFR&)> GetValueFunctions;   // 0x110
};

BSEventNotifyControl PipboyWorkshopData::ProcessEvent(const Workshop::WorkshopModeEvent& arEvt, BSTEventSource<Workshop::WorkshopModeEvent>*)
{
    unsigned int hash1;
    unsigned int hash2;
    unsigned int hash3;
    if (!arEvt.abOpening) {
        TESObjectREFR* ref = arEvt.rWorkshopRef;
        if (ref) {
            unsigned int formID = ref->iFormID;
            ScatterEntry<unsigned int, PipboyObject*>* found = WorkshopMap.Find(formID, formID, hash1);
            if (found) {
                PipboyObject* workshop = found->value;
                if (workshop) {
                    PipboyArray* items = FUN_140b99210(workshop, &DAT_145a69dc8);
                    unsigned int count = FUN_140c04260(items);
                    BSFixedStringCS workshopItemName;
                    for (unsigned int i = 0; i < count; ++i) {
                        PipboyObject* item = items->data[i];
                        PipboyStringValue* nameValue = 0;
                        item->members.Get(DAT_145a69da0, (unsigned long long)DAT_145a69da0, hash2, nameValue);
                        {
                            BSFixedStringCS currentName(nameValue->value);
                            workshopItemName = static_cast<BSFixedStringCS&&>(currentName);
                        }
                        unsigned int (*fn)(const TESObjectREFR&);
                        bool hasGetter = GetValueFunctions.GetAt(workshopItemName.pData, (unsigned long long)workshopItemName.pData, hash3, fn);
                        if (hasGetter) {
                                                        PipboyUIntValue* prim = FUN_140b8acf0(item, &DAT_145a69da8);
                            unsigned int v = fn(*ref);
                            if (prim->value != v) {
                                prim->value = v;
                                prim->MarkChanged();
                            }
                        }
                    }
                    UpdateWorkshopRatings(*workshop, *ref);
                }
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140c48c50

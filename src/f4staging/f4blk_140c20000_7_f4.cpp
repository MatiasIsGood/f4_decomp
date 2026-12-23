// src/f4staging/f4blk_140c20000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x140c27380
namespace f4m_140c27380 {
// src: PC_PDB_2019 0x140c27380 (function name and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and template argument names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class HandleManager;
class TeleportPath;
class PipboyThrottleManager;
class BSBinarySerializer;
struct PipboyValueChangedEvent;
// src: PDB 1.10.155 (the event types the sinks name, with their nested Event types)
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

namespace Json
{
    class Value;
}

// src: PDB 1.10.155 (operator== over two BSFixedString, its parameters), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The kit's BSUntypedPointerHandle_21_5.h and BSPointerHandle.h are flag-only under Q5 and declare no members, so private
// stand-ins carry the PDB's members this function needs; BSPointerHandle's copy constructor makes a handle argument or
// result travel through memory, as in the game.
// src: PDB 1.10.155 (class template BSUntypedPointerHandle: iBits, the default constructor, operator== and operator!=
// with another handle, their parameter names); the default constructor as the game's own copy has it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (class template BSPointerHandleManagerInterface,
// GetSmartPointer's parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle and its parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// The kit's TESObjectREFR.h and Actor.h are flag-only under Q5 and include BSPointerHandle.h, so private layouts
// carry the PDB base sizes here.
// src: PDB 1.10.155 (classes TESObjectREFR, Actor and PlayerCharacter: bases and sizes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (class Actor: the primary base and the size)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class PlayerCharacter: primary base, QLastUsedPowerArmor (the handle by value) and
// QLastUsedPowerArmorMarkerPath, hLastUsedPowerArmor at +0xd90, pLastUsedPowerArmorMarkerPath at +0xd98; size 0xe10); the
// accessors as the game's own copies have them
class PlayerCharacter : public Actor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor() { return hLastUsedPowerArmor; }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }

    uint8_t unknown490[0x900];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    TeleportPath* pLastUsedPowerArmorMarkerPath;                                          // d98
    uint8_t unknownDA0[0x70];
};

// src: PC_PDB_2019 0x140af8790 (GetTrackingRef); src: PDB 1.10.155 (class MapMarker, MARKER_SCOPE, GetTrackingRef's
// parameter names)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
        const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope,
        bool abValidatePath);
};

// src: PDB 1.10.155 (class BSCriticalSection: CriticalSection, Lock and Unlock)
class BSCriticalSection
{
public:
    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4 and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, virtual slot 5 OnValueChanged, Value and operator= with
// its parameter name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PDB 1.10.155 (class PipboyDataGroup: base, virtual slots 0..3, PipboyDataMutex, members; size 0x98)
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent>
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;

    BSCriticalSection PipboyDataMutex;     // 60
    PipboyThrottleManager& rThrottleManager;  // 88
    PipboyValue& rRootValue;                  // 90
};

// src: PC_PDB_2019 0x140c27380 (UpdatePowerArmorMarker), 0x140c27660 (UpdateMarkerPositionFromRef)
// src: PDB 1.10.155 (class PipboyMapData: bases and members, UpdateMarkerPositionFromRef's parameter names; size 0x238)
class PipboyMapData : public PipboyDataGroup,
                      private BSTEventSink<TravelMarkerStateChange::Event>,
                      private BSTEventSink<PlayerUpdateEvent>,
                      private BSTEventSink<BGSActorCellEvent>,
                      private BSTEventSink<TESQuestEvent::Event>,
                      private BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      private BSTEventSink<CustomMarkerUpdate::Event>,
                      private BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      private BSTEventSink<LocalMapCameraUpdate::Event>,
                      private BSTEventSink<TESLocationClearedEvent>,
                      private BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
private:
    void UpdatePowerArmorMarker();
    static void UpdateMarkerPositionFromRef(
        PipboyObject& rMarker,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
        MapMarker::MARKER_SCOPE aeScope,
        float afHeightReference);

public:
    uint8_t unknown0E8[0xf8];
    NiPoint3 PlayerLastLocalPosition;    // 1e0
    NiPoint3 PlayerLastWorldPosition;    // 1ec
    uint8_t unknown1F8[0x20];
    PipboyObject* pLocalPowerArmorMarker;  // 218
    PipboyObject* pWorldPowerArmorMarker;  // 220
    uint8_t unknown228[0x10];
};

// Globals with no shared-map names, read through their placeholders (src: PDB 1.10.155).
extern NiPointer<PlayerCharacter> DAT_145aa4388;                   // pPlayer
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;            // BSUntypedPointerHandle<21, 5>::hNull
extern const BSFixedString DAT_145a696f8;                               // PipboyMapData::MarkerVisibleKeySC

void PipboyMapData::UpdatePowerArmorMarker()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > markerRefrHandle =
        DAT_145aa4388 ? DAT_145aa4388->QLastUsedPowerArmor() : DAT_1438cce04;
    // The PDB lists spmarkerRefrHandle as a local whose smart-pointer lifetime spans the updates below.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmarkerRefrHandle(markerRefrHandle);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > localMarker =
        (DAT_145aa4388->QLastUsedPowerArmor() == DAT_1438cce04)
            ? DAT_1438cce04
            : MapMarker::GetTrackingRef(
                  DAT_145aa4388->QLastUsedPowerArmor(),
                  DAT_145aa4388->QLastUsedPowerArmorMarkerPath(),
                  MapMarker::MS_LOCAL,
                  false);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > worldMarker =
        (DAT_145aa4388->QLastUsedPowerArmor() == DAT_1438cce04)
            ? DAT_1438cce04
            : MapMarker::GetTrackingRef(
                  DAT_145aa4388->QLastUsedPowerArmor(),
                  DAT_145aa4388->QLastUsedPowerArmorMarkerPath(),
                  MapMarker::MS_WORLD,
                  false);

    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        *pLocalPowerArmorMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8) = (localMarker != DAT_1438cce04);
        *pWorldPowerArmorMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8) = (worldMarker != DAT_1438cce04);
    }

    if (localMarker != DAT_1438cce04)
    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        UpdateMarkerPositionFromRef(*pLocalPowerArmorMarker, localMarker, MapMarker::MS_LOCAL, PlayerLastLocalPosition.z);
    }

    if (worldMarker != DAT_1438cce04)
    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        UpdateMarkerPositionFromRef(*pWorldPowerArmorMarker, worldMarker, MapMarker::MS_WORLD, PlayerLastWorldPosition.z);
    }
}
}   // namespace f4m_140c27380

// @f4 0x140c278f0
namespace f4m_140c278f0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldspace();

    // data.location (offset 0xd0) is not in the shared headers yet.
    const NiPoint3& QLocation() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0xd0); }
};

class TESWorldSpace
{
public:
    void AdjustMapMarkerCoord(NiPoint3& arPosition, bool abReverse);

    // The worldspace flags (offset 0x88) are not in the shared headers yet.
    unsigned char QFlags() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x88); }
};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_WORLD = 0
    };
}

class PipboyMapData
{
private:
    static NiPoint3 GetPositionFromRef(BSPointerHandle<TESObjectREFR> ahRef, MapMarker::MARKER_SCOPE aeScope);
};

// src: PC_PDB_2019 0x140c278f0
NiPoint3 PipboyMapData::GetPositionFromRef(BSPointerHandle<TESObjectREFR> ahRef, MapMarker::MARKER_SCOPE aeScope)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    NiPoint3 kPosition = spRef->QLocation();
    TESWorldSpace* pWorldSpace = spRef->GetWorldspace();
    if (pWorldSpace && (aeScope == MapMarker::MARKER_SCOPE_WORLD || !(pWorldSpace->QFlags() & 0x40)))
        pWorldSpace->AdjustMapMarkerCoord(kPosition, false);
    return kPosition;
}
}   // namespace f4m_140c278f0

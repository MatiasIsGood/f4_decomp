// src/f4staging/f4blk_140c20000_6_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140c26200
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c26200 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    uint32_t m_handle;          // 00
};

// src: PC_PDB_2019 0x140c26200 (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }


    long m_uiRefCount;          // 08
};

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08[3];          // not identified yet
};

// src: symbol map (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[20];         // not identified yet
    NiPoint3 kLocation;         // d0
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
     __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arSmartPointer);
};

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    uint64_t pData;             // 00
};

namespace BSCRC32
{
    // src: symbol map (BSCRC32::GenerateCRC)
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiData, uint32_t auiSeed);
}

// src: PC_PDB_2019 0x140c26200 (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    // src: reasoned name (slot 5, marks the value as changed)
    virtual void MarkDirty();

    uint64_t unk08[2];          // not identified yet
};

// src: symbol map (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    // src: reasoned name (stores a new value and reports the change)
    void SetValue(const T& arValue)
    {
        if (Value != arValue)
        {
            Value = arValue;
            MarkDirty();
        }
    }

    T Value;                    // 18
};

// src: PC_PDB_2019 0x140c26200 (BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable>)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key first;              // 00
        Value second;           // 08
        Entry* pNext;           // 10
    };

    Entry* Search(Entry* pEntry, Key aKey) const
    {
        do
        {
            if (pEntry->first == aKey)
                return pEntry;
            pEntry = pEntry->pNext;
            if (!pEntry)
                return nullptr;
        } while (pEntry != pSentinel);
        return nullptr;
    }

    Entry* Find(const Key& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.pData, 0);
        if (!pTable)
            return nullptr;
        Entry* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return nullptr;
        return Search(pEntry, arKey);
    }

    uint64_t unk00;             // not identified yet
    uint32_t unk08;             // not identified yet
    uint32_t uiCapacity;        // 0c
    uint64_t unk10;             // not identified yet
    Entry* pSentinel;           // 18
    uint64_t unk20;             // not identified yet
    Entry* pTable;              // 28
};

// src: PC_PDB_2019 0x140c26200 (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    // src: reasoned name (returns the member stored under the name, or null)
    template <class T>
    T* GetMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = nullptr;
        BSTHashMap<BSFixedString, PipboyValue*>::Entry* pEntry = MemberMap.Find(arName);
        if (pEntry)
            pValue = pEntry->second;
        return static_cast<T*>(pValue);

    }

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;  // 18
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Policy, class Allocator, int N>
struct BSTScatterTableTraits;

// src: symbol map (BSTScatterTableBase<...>)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class Policy, class Allocator, int N>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Policy, Allocator, N> >
{
protected:
    bool QContainsKeyImpl(const Key& arKey) const;

    uint64_t unk00[6];          // not identified yet
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 0x140c26200 (the map type of PipboyMapData::LocalQuestMarkers)
class QuestMarkerMap
    : public BSTScatterTableBase<BSTScatterTableTraits<
          ObjectRefHandle, PipboyObject*, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
          BSTScatterTableHeapAllocator<
              BSTScatterTableEntry<ObjectRefHandle, PipboyObject*, BSTScatterTableDefaultKVStorage> >,
          8> >
{
public:
    // src: reasoned name (true when the key is in the map)
    bool contains(const ObjectRefHandle& arKey) const { return QContainsKeyImpl(arKey); }
};

// src: symbol map (TESObjectCELL)
class TESObjectCELL
{
public:
    static int GetSeenValue(const NiPoint3& arLocation);
};

extern TESObjectREFR* DAT_145aa4388;
extern BSFixedString DAT_145a696e0;
extern BSFixedString DAT_145a696d8;
extern BSFixedString DAT_145a696f8;
extern float DAT_143730f10;

// src: PC_PDB_2019 0x140c26200 (PipboyMapData)
class PipboyMapData
{
public:
    uint64_t unk000[48];        // not identified yet
    uint64_t unk180;            // not identified yet
    QuestMarkerMap LocalQuestMarkers;   // 188

private:
    void UpdateDoorVisibility(PipboyObject& arDoorMarker, ObjectRefHandle aDoorRefrHandle);
};

// Shows a door marker on the local map only when its cell spot has been seen, it is not
// already a quest marker and the door is close to the player's height.
// src: PC_PDB_2019 0x140c26200
void PipboyMapData::UpdateDoorVisibility(PipboyObject& arDoorMarker, ObjectRefHandle aDoorRefrHandle)
{
    NiPointer<TESObjectREFR> spDoorObjectRefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aDoorRefrHandle,
                                                                                   spDoorObjectRefr);
    float fY = arDoorMarker.GetMember<PipboyPrimitiveValue<float> >(DAT_145a696e0)->Value;
    float fX = arDoorMarker.GetMember<PipboyPrimitiveValue<float> >(DAT_145a696d8)->Value;
    TESObjectREFR* pDoor = spDoorObjectRefr.m_pObject;
    NiPoint3 doorPosition(fX, fY, pDoor->kLocation.z);


    bool bIsQuestMarker = LocalQuestMarkers.contains(aDoorRefrHandle);
    bool bSeen = TESObjectCELL::GetSeenValue(doorPosition) > 0;
    bool bVisible = !bIsQuestMarker && bSeen &&
                    fabsf(doorPosition.z - DAT_145aa4388->kLocation.z) <= DAT_143730f10;
    arDoorMarker.GetMember<PipboyPrimitiveValue<bool> >(DAT_145a696f8)->SetValue(bVisible);
    pDoor->DecRefCount();
}
}   // namespace f4m_140c26200
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140c20000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c28430
namespace f4m_140c28430 {
class HandleManager;
class BSFixedString;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (BGSLocation: TESForm at 0, then TESFullName and BGSKeywordForm)
// src: reasoned name (cleared: the byte at 134 that BGSLocation::SetLocationCleared sets)
class BGSLocation : public TESForm
{
public:
    // src: RTTI (TESFullName and BGSKeywordForm base sub-objects, 20 to 50)
    void* fullNameComponent;    // 20
    void* fullName;             // 28
    void* keywordFormBase;      // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t unkd0;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t unke8;             // e8
    uint64_t unkf0;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t unk108;            // 108
    uint64_t unk110;            // 110
    uint64_t unk118;            // 118
    uint64_t unk120;            // 120
    uint64_t unk128;            // 128
    uint32_t unk130;            // 130
    bool cleared;               // 134
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetEditorLocation is slot 76, hexadecimal 4c, of the primary virtual table;
    // the slots before it, TESForm's and this class's own, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b();
    virtual BGSLocation* GetEditorLocation() const;             // 4c  src: PC_PDB_2019 0x14040f080
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

// src: modding-community layout (BSTHashMap: a scatter table; the capacity at 0c, the sentinel that ends every
// chain at 18 and the entry block of its allocator at 28)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;                // 00
        Value value;            // 04
        Entry* pNext;           // 08
    };

    // src: reasoned name (the position of an entry; a null entry when the key is not in the map)
    struct const_iterator
    {
        explicit const_iterator(Entry* apEntry) : pEntry(apEntry) {}

        Entry* pEntry;
    };

    // src: reasoned name (the position past the last entry)
    const_iterator end() const { return const_iterator(0); }

    // src: reasoned name (finds the entry of a key: the key's CRC picks the slot where its chain starts)
    const_iterator find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        if (pEntries == 0)
            return end();
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry == 0 || pEntry->pNext == 0)
            return end();
        do
        {
            if (pEntry->key == aKey)
                return const_iterator(pEntry);
            pEntry = pEntry->pNext;
        } while (pEntry != 0 && pEntry != pSentinel);
        return end();
    }

    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    Entry* pSentinel;           // 18
    uint64_t unk20;             // 20
    Entry* pEntries;            // 28
};

// src: PC_PDB_2019 (PipboyValue)
// src: modding-community layout (the id at 08, the parent at 10)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    // src: reasoned name (virtual slot 5: marks the value changed so the Pip-Boy is sent its new state)
    virtual void SetDirty();

    // src: PC_PDB_2019 0x140c47b10
    unsigned int GetId() const;

    uint32_t uiId;              // 08
    bool bDirty;                // 0c
    PipboyValue* pParent;       // 10
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<bool>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;                    // 18
};

// src: PC_PDB_2019 (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c171e0
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

// src: PC_PDB_2019 (PipboyMapData)
// src: reasoned name (the map from the id of a travel marker's Pip-Boy object to the handle of its map marker)
class PipboyMapData
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t unkd0;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t unke8;             // e8
    uint64_t unkf0;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t unk108;            // 108
    uint64_t unk110;            // 110
    uint64_t unk118;            // 118
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> > travelMarkerHandles;    // 120
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;
extern BSFixedString DAT_145a69730;

// src: PC_PDB_2019 (<lambda_9253dbdd273c40cc75df53d1acd9241a>, a lambda of Game/Interface/PipboyMapData.cpp)
// src: reasoned name (the closure: it captures the map data and, by reference, the location to show as cleared)
struct lambda_9253dbdd273c40cc75df53d1acd9241a
{
    PipboyMapData* pMapData;
    BGSLocation*& rpLocation;

    BSContainer::ForEachResult operator()(unsigned int, PipboyObject* apTravelLocationMarker) const;
};

// src: PC_PDB_2019 0x140c28430
// Brings the cleared flag of one travel marker on the Pip-Boy map up to date when its map marker belongs to the
// captured location.
BSContainer::ForEachResult lambda_9253dbdd273c40cc75df53d1acd9241a::operator()(unsigned int,
    PipboyObject* apTravelLocationMarker) const
{
    // The handle of the marker's map reference, or the null handle when the map does not know the marker.
    unsigned int uiId = apTravelLocationMarker->GetId();
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >& rMap = pMapData->travelMarkerHandles;
    BSPointerHandle<TESObjectREFR> hMarker = DAT_1438cce04;
    // Q14: the entry is taken out of the iterator at once; keeping the iterator and testing it.pEntry gives the
    // same search, but the compiler drops the second null test of the found entry and the code is 5 bytes shorter.
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >::Entry* pEntry = rMap.find(uiId).pEntry;
    if (pEntry != 0)
        hMarker = pEntry->value;

    // Look the map reference up by its handle.
    // Q14: the lookup fills a plain pointer, and the owning holder is made inside the branch where the reference
    // was found; one owning holder handed straight to the lookup reads the pointer back from the stack after the
    // calls and tests it again before the release (5 bytes longer).
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hMarker, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spmarkerRef(spfound);
        if (spmarkerRef->GetEditorLocation() == rpLocation) {
            // The marker belongs to the location: copy its cleared flag into the Pip-Boy value.
            bool bCleared = rpLocation->cleared;
            PipboyPrimitiveValue<bool>* pCleared =
                apTravelLocationMarker->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a69730);
            if (pCleared->value != bCleared) {
                pCleared->value = bCleared;
                pCleared->SetDirty();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c28430

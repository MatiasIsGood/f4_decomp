// src/f4staging/f4blk_140ea0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <new>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>

// @f4 0x140ea4040
namespace f4m_140ea4040 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kQuestMemoryContext = 0x66 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class Script {
public:
    static bool GetProcessScripts();
};

struct QUEST_DATA {
    uint32_t delay;
    union {
        unsigned short flags;
        struct {
            unsigned char runtimeFlags;
            unsigned char persistenceFlags;
        } flagBytes;
    };
    unsigned char priority;
    unsigned char type;
};

class TESQuest {
public:
    bool EnsureQuestStarted(bool& startDelayed, bool immediate);
    bool IsRunning() const { return (data.flagBytes.runtimeFlags & 1) != 0; }
    bool CanRepeatStages() const { return (static_cast<unsigned char>(data.flags >> 3) & 1) != 0; }

private:
    char questFormData[0xf0];
    QUEST_DATA data;
};

class TESQuestStageItem {
public:
    enum { kStartQuest = 1 };

    char conditions[8];
    TESQuest* nextQuest;
    uint32_t logEntry;
    unsigned char flags;
    TESQuest* owningQuest;
};

class PlayerCharacter {
public:
    bool AddQuestStageItem(TESQuestStageItem* stageItem);

private:
    typedef BSSimpleList<TESQuestStageItem*> QuestStageList;
    char playerData[0x7c8];
    QuestStageList questStageItems;
};

// src: PC_PDB_2019 0x140ea4040
bool PlayerCharacter::AddQuestStageItem(TESQuestStageItem* stageItem)
{
    AutoMemContext context(kQuestMemoryContext, false, __FILE__, __LINE__);
    if (!stageItem)
        return false;

    QuestStageList* head = &questStageItems;
    for (const QuestStageList* node = head; node;) {
        const TESQuestStageItem* item = node->m_item;
        if (!item)
            break;
        node = node->m_pkNext;
        if (item == stageItem && !item->owningQuest->CanRepeatStages())
            return false;
    }

    if (head->m_item) {
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(QuestStageList), 0, false);
        QuestStageList* node;
        if (storage) {
            const auto previousItem = head->m_item;
            node = new (storage) QuestStageList;
            node->m_pkNext = 0;
            node->m_item = previousItem;
        } else {
            node = nullptr;
        }
        node->m_pkNext = head->m_pkNext;
        head->m_pkNext = node;
        head->m_item = stageItem;
    } else {
        head->m_item = stageItem;
    }

    if (Script::GetProcessScripts() && (stageItem->flags & TESQuestStageItem::kStartQuest)) {
        TESQuest* nextQuest = stageItem->nextQuest;
        if (nextQuest && !nextQuest->IsRunning()) {
            bool startDelayed = false;
            nextQuest->EnsureQuestStarted(startDelayed, false);
        }
    }
    return true;
}
}   // namespace f4m_140ea4040

// @f4 0x140ea4b10
namespace f4m_140ea4b10 {
// src: PC_PDB_2019 0x140ea4b10 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TObject, TUntyped, Manager, TData, TLookup, TStored, TStorage, THashPolicy, TAllocator, CHUNK, TTraits, TTable) are ours; bytes no
// member names are gaps named by their offset)

class HandleManager;
class TeleportPath;
class MapMarkerData;
class TESQuest;
class QuestTargetArray;
class BGSStoryEvent;
class BGSPackageDataList;
namespace BGSMod { namespace Template { class Item; } }

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (base over the untyped handle, the copy constructor and its parameter)
template <class TObject, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : TUntyped(arOther) {}
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class TObject, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TObject*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TObject*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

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
    template <class TCRCData>
    unsigned int CRC(const TCRCData& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }
    template <class TCRCData>
    unsigned int CRC(const TCRCData& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(TCRCData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, the nested functor, members, HashToIndex, HashToEntry, GetAt, SetAt and their parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    struct NoOpPreviousValueFunctor
    {
    };
    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler);
    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }
    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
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
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl, SetAtImpl, ForEachImpl, Rehash and their parameters)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
protected:
    template <class TFunctor>
    void ForEachImpl(TFunctor& aFunctor) const;
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }
private:
    void Rehash();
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

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt, SetAt, ForEach and their parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    template <class TFunctor>
    void ForEach(TFunctor& aFunctor) const { this->ForEachImpl(aFunctor); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool BuildPathToTarget(TESObjectREFR* apTargetRef, TeleportPath* apOutResultPath, bool abIgnoreLocks, bool abUseStraightLinePathing);
    MapMarkerData* GetMapMarkerData();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown030[0x110 - 0x30];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (bases and the members used, at their offsets, the bit fields; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    unsigned char unknown490[0x630 - 0x490];
    BSSpinLock QuestTargetLock;
    unsigned char unknown638[0x7f0 - 0x638];
    BSTHashMap<TESQuest*, QuestTargetArray*, BSTDefaultScatterTable> QuestTargets;
    unsigned char unknown820[0xbc4 - 0x820];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned char unknownbd0[0xd90 - 0xbd0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;
    TeleportPath* pLastUsedPowerArmorMarkerPath;
    unsigned char unknownda0[0xdfc - 0xda0];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    unsigned char unknowne00[0xe10 - 0xe00];
    void CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef);
};

// src: PDB 1.10.155 (the player object global)
extern NiPointer<PlayerCharacter> pPlayer;

// src: PDB 1.10.155 (members, the default constructor; the size, 0x68)
struct ConditionCheckParams
{
    ConditionCheckParams();
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// src: PDB 1.10.155 (class template BSTEventSource: Notify and its parameter; the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent);
    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (namespace CustomMarkerUpdate: its nested Event)
namespace CustomMarkerUpdate
{
    // src: PDB 1.10.155 (the nested Event and its default constructor)
    struct Event
    {
        Event() {}
    };
    namespace
    {
        // src: PC_PDB_2019 0x140ec2880
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PDB 1.10.155 (namespace TravelMarkerStateChange: its nested Event, members, the constructor and its parameters)
namespace TravelMarkerStateChange
{
    // src: PDB 1.10.155 (the nested Event, its members and its constructor)
    struct Event
    {
        Event(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahMarkerRef, const MapMarkerData* apData, const unsigned int aSelectedMarkerIndex, const bool aDiscovered)
            : hMarkerRef(ahMarkerRef), pData(apData), SelectedMarkerIndex(aSelectedMarkerIndex), Discovered(aDiscovered)
        {
        }
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hMarkerRef;
        const MapMarkerData* pData;
        const unsigned int SelectedMarkerIndex;
        const bool Discovered;
    };
    namespace
    {
        // src: PC_PDB_2019 0x140ec3aa0
        BSTEventSource<Event>& QEventSource();
    }
    // src: PDB 1.10.155 (NotifyOfChange and its parameters)
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahMarkerRef, const MapMarkerData* apData, const unsigned int aSelectedMarkerIndex, const bool Discovered)
    {
        QEventSource().Notify(Event(ahMarkerRef, apData, aSelectedMarkerIndex, Discovered));
    }
}

namespace
{
    // src: PDB 1.10.155 (members pMovingRef, eResult and ParamData, the constructor and its parameter, the call operator and its parameters; the size, 0x78)
    class CheckForQuestTargetsUpdateFunctor
    {
    public:
        CheckForQuestTargetsUpdateFunctor(TESObjectREFR* apCheckRef);
        BSContainer::ForEachResult operator()(TESQuest* apQuest, QuestTargetArray* apTargetList);
        TESObjectREFR* pMovingRef;
        BSContainer::ForEachResult eResult;
        ConditionCheckParams ParamData;
    };
}

// @f4-second-body 0x140ed8660
CheckForQuestTargetsUpdateFunctor::CheckForQuestTargetsUpdateFunctor(TESObjectREFR* apCheckRef) : pMovingRef(apCheckRef), ParamData()
{
    eResult = pMovingRef ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140ea4b10
void PlayerCharacter::CheckForQuestTargetUpdate(TESObjectREFR* apMovingRef)
{
    if (apMovingRef == pPlayer)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplayerMapMarker(hPlayerMapMarker);
        if (spplayerMapMarker)
        {
            BuildPathToTarget(spplayerMapMarker, pPlayerMarkerPath, false, false);
            CustomMarkerUpdate::QEventSource().Notify(CustomMarkerUpdate::Event());
        }
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppowerArmorMapMarker(hLastUsedPowerArmor);
        if (sppowerArmorMapMarker)
        {
            BuildPathToTarget(sppowerArmorMapMarker, pLastUsedPowerArmorMarkerPath, false, false);
            CustomMarkerUpdate::QEventSource().Notify(CustomMarkerUpdate::Event());
        }
        bForceQuestTargetRepath = true;
    }
    else
    {
        BSAutoLock<BSSpinLock> lock(QuestTargetLock);
        CheckForQuestTargetsUpdateFunctor checkFunc(apMovingRef);
        QuestTargets.ForEach(checkFunc);
        if (apMovingRef)
        {
            MapMarkerData* pData = apMovingRef->GetMapMarkerData(); // the moving reference's map marker data, tested and then passed to the notification (the PDB lists no such local)
            if (pData)
                TravelMarkerStateChange::NotifyOfChange(apMovingRef->GetHandle(), pData, 0, false);
        }
    }
}
}   // namespace f4m_140ea4b10

// src/f4staging/f4blk_140e80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x140e8f300
namespace f4m_140e8f300 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

// BSTScatterTableKernel<...>::NoOpFunctor (empty; folded, no map name)
void FUN_14054f730(const BSFixedString& arKey, const BSFixedString& arValue);

// BSTSet<BSFixedString> storage: entry = {key, next}
template <class Key>
class BSTSetStandIn
{
public:
    struct Entry
    {
        Key kKey;
        Entry* pNext;
    };

    __forceinline void Free()
    {
        if (pEntries)
        {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    FUN_14054f730(pEntry->kKey, pEntry->kKey);
                    pEntry->pNext = 0;
                    pEntry->kKey.~Key();
                }
                ++pEntry;
            }
            Deallocate(pEntries);
            pEntries = 0;
            uiCapacity = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    static void Deallocate(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

// BSTSet<BSFixedString> statics cleared by the footstep manager
extern BSTSetStandIn<BSFixedString> DAT_143795270;
extern BSTSetStandIn<BSFixedString> DAT_1437952a0;

class BGSFootstepManager;
// the manager singleton pointer
extern BGSFootstepManager* DAT_145aa4718;

namespace MainStatus
{
    struct StageEvent;
}
struct BGSFootstepEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    ~BSTEventSource();

    char data[0x58];
};

template <class Event>
class BSTEventSink;

// MainStatus stage-event sink unregistration (null-checked)
void FUN_140d3e590(BSTEventSink<MainStatus::StageEvent>* sink);

class BGSFootstepManager : public BSTEventSource<BGSFootstepEvent>, public BSTEventSink<MainStatus::StageEvent>
{
public:
    virtual ~BGSFootstepManager();
};

// src: PC_PDB_2019 0x140e8f300
BGSFootstepManager::~BGSFootstepManager()
{
    FUN_140d3e590(this);
    DAT_143795270.Free();
    DAT_1437952a0.Free();
    DAT_145aa4718 = 0;
}
}   // namespace f4m_140e8f300

// @f4 0x140e8f510
namespace f4m_140e8f510 {
// src: PC_PDB_2019 (BSFixedString, the members used here)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    const char* pData;
};

// The per-thread memory context (TLS 0x9c0), set for the scope.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }
    unsigned int uiSaved;
};

void FUN_14054f730(const BSFixedString&, const BSFixedString&);   // the set's per-entry clear functor (not in the shared map)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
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

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Free the storage (all entries destroyed first).
    __forceinline void Free()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    FUN_14054f730(pEntry->kKey, pEntry->kKey);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
            entry_type* pData = pEntries;
            MemoryManager::Instance().Deallocate(pData, false);
            pEntries = 0;
            uiCapacity = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = 0;
        uiGood = 0;
    }

    // The set insert, written out (inlined where the game inlines it).
    __forceinline void InsertInline(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & uiMask];
                if (!pBucket->pNext)
                {
                    entry_type* pEnd = pSentinel;
                    new (&pBucket->kKey) key_type(kKey);
                    pBucket->pNext = pEnd;
                    --uiFree;
                    return;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                if (uiFree)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    --uiFree;

                    entry_type* pHome = &pTable[typename Traits::hash_policy()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        entry_type* pNext = pBucket->pNext;
                        new (&pFree->kKey) key_type(kKey);
                        pFree->pNext = pNext;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        entry_type* pEnd = pSentinel;
                        new (&pBucket->kKey) key_type(kKey);
                        pBucket->pNext = pEnd;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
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

    bool QContainsKeyImpl(const key_type& kKey) const;
    bool SetAtImpl(const key_type& kKey, const value_type& kValue);   // out of line (0x140551010)

private:
    void Rehash();   // 0x1405504b0

public:

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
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
    return pFound ? true : false;
}


template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::operator()(const BSFixedString& kKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
    return uiHash;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8> > FixedStringSetTable;

extern FixedStringSetTable DAT_143795270;   // the cached form names

class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    unsigned char cPad00[0x10];
    unsigned int iFormFlags;        // 10
    unsigned char cPad14[0x0c];
};

// The forms of one type, whose name string (+0x20) is cached.
class NamedForm : public TESForm
{
public:
    BSFixedString sName;            // 20
};

template <class T>
class FormArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (uiSize) p = pBuffer; return const_iterator(p); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pBuffer + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }

    T* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class TESDataHandler
{
public:
    unsigned char cPad000[0xb18];
    FormArray<NamedForm*> kNamedForms;   // b18 (FormArrayA[0x72])
};

// Reaches the table's protected insert.
class FixedStringSetAccess : public FixedStringSetTable
{
public:
    using FixedStringSetTable::SetAtImpl;
};

// The lambda: caches the name of each live form.
struct CacheFormNameLambda
{
    __forceinline bool operator()(NamedForm* apForm) const
    {
        if (!apForm->IsDeleted())
        {
            const BSFixedString& sName = apForm->sName;
            if (sName.QLength())
                static_cast<FixedStringSetAccess&>(DAT_143795270).SetAtImpl(sName, sName);
        }
        return true;
    }
};

extern TESDataHandler* DAT_1458cf080;
extern FixedStringSetTable DAT_1437952a0;   // the names from the setting
extern const char* DAT_1436eee10;           // the setting's comma-separated list
extern const char DAT_142c5aa80[];          // ","

namespace
{
// src: PC_PDB_2019 0x140e8f510
void InitCachedFormData()
{
    MemoryContextScope kScope(0x2e);

    DAT_143795270.Free();
    const FormArray<NamedForm*>& kForms = DAT_1458cf080->kNamedForms;
    for (FormArray<NamedForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
    {
        NamedForm* pForm = *it;
        if (pForm && !pForm->IsDeleted())
        {
            const BSFixedString& sName = pForm->sName;
            if (sName.QLength())
                static_cast<FixedStringSetAccess&>(DAT_143795270).SetAtImpl(sName, sName);
        }
    }

    DAT_1437952a0.Free();
    const char* pList = DAT_1436eee10;
    if (pList)
    {
        size_t uiLength = strlen(pList) + 1;
        if (uiLength > 1)
        {
            MemoryManager::AutoScrapBuffer kBuffer(uiLength, 8);
            char* pText = static_cast<char*>(kBuffer.pPtr);
            strcpy_s(pText, uiLength, pList);
            char* pContext = 0;
            char* pToken = strtok_s(pText, DAT_142c5aa80, &pContext);
            while (pToken)
            {
                BSFixedString sName(pToken);
                if (sName.QLength())
                    DAT_1437952a0.InsertInline(sName);
                pToken = strtok_s(0, DAT_142c5aa80, &pContext);
            }
        }
    }
}
}
}   // namespace f4m_140e8f510

// @f4 0x140e8ff20
namespace f4m_140e8ff20 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // src: f4decomp_symbols.json (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// The music interface of a music type.  src: PC_PDB_2019 BSIMusicType
class BSIMusicType {
public:
    virtual ~BSIMusicType();
};

// A music type form.  src: PC_PDB_2019 BGSMusicType (bases TESForm, BSIMusicType at 0x20)
class BGSMusicType : public TESForm, public BSIMusicType {
};

// A cell.  src: RTTI (TESObjectCELL); form type 0x3f
class TESObjectCELL : public TESForm {
public:
    // src: PC_PDB_2019 0x1403b50f0
    BGSMusicType* GetMusicType();
};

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

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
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

// Sent about an actor.  src: PC_PDB_2019 BGSActorEvent
struct BGSActorEvent {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
};

// Sent when an actor enters or leaves a cell.  src: PC_PDB_2019 BGSActorCellEvent
struct BGSActorCellEvent : public BGSActorEvent {
    // The value names are not known; 0 is the one that changes the music.
    enum CELL_EVENT_TYPE {
        CELL_EVENT_TYPE_0 = 0
    };

    unsigned int uiCellID;
    CELL_EVENT_TYPE eType;
};

struct BGSActorDeathEvent;

// A message to the music system.  src: PC_PDB_2019 BSMusicEvent
struct BSMusicEvent {
    // The value names are not known; 0 is sent for the new music, 1 for the music it replaces.
    enum MUSIC_MESSAGE_TYPE {
        MUSIC_MESSAGE_TYPE_0 = 0,
        MUSIC_MESSAGE_TYPE_1 = 1
    };

    BSMusicEvent(BSIMusicType* apMusicType, MUSIC_MESSAGE_TYPE aeMsgType, const char* apDebugMessage)
        : pMusicType(apMusicType), eMsgType(aeMsgType), pDebugMessage(apDebugMessage) {}

    // src: f4decomp_symbols.json (BSMusicEvent::ProcessEvent)
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    const MUSIC_MESSAGE_TYPE eMsgType;
    const char* pDebugMessage;
};

// src: PC_PDB_2019 BSTSingletonImplicit
template <class T>
struct BSTSingletonImplicit {
};

// Changes the music when the player enters a cell.  src: PC_PDB_2019 BGSPlayerMusicChanger
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>,
                              public BSTSingletonImplicit<BGSPlayerMusicChanger> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*);

    Actor* pPlayer;
    BGSMusicType* pLastCellMusic;
};

// When the player enters a cell with other music, stops the old music and starts the cell's.
// src: PC_PDB_2019 0x140e8ff20
BSEventNotifyControl BGSPlayerMusicChanger::ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aEvt.hActor, spactor);
    if (aEvt.eType == BGSActorCellEvent::CELL_EVENT_TYPE_0 && pPlayer && pPlayer == spactor) {
        TESForm* pForm = TESForm::GetFormByNumericID(aEvt.uiCellID);
        if (pForm && pForm->formType == 0x3f) {
            BGSMusicType* pMusic = static_cast<TESObjectCELL*>(pForm)->GetMusicType();
            if (pMusic != pLastCellMusic) {
                if (pLastCellMusic) {
                    BSMusicEvent::ProcessEvent(BSMusicEvent(pLastCellMusic, BSMusicEvent::MUSIC_MESSAGE_TYPE_1, ""));
                }
                if (pMusic) {
                    BSMusicEvent::ProcessEvent(BSMusicEvent(pMusic, BSMusicEvent::MUSIC_MESSAGE_TYPE_0, ""));
                }
                pLastCellMusic = pMusic;
            }
        }
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140e8ff20

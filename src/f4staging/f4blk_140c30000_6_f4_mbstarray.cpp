// src/f4staging/f4blk_140c30000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "BSTEventSource.h"
#include <windows.h>
#include <string.h>

// @f4 0x140c36de0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c36de0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
void GenerateCRC(unsigned int& auiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiStart);
}

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& a, const T2& b) : First(a), Second(b) {}
    BSTTuple(const BSTTuple& r) : First(r.First), Second(r.Second) {}
    bool operator==(const BSTTuple& r) const { return First == r.First && Second == r.Second; }

    T1 First;
    T2 Second;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& left, const BSFixedString& right) { return left.pData == right.pData; }
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};

template <class T1, class T2>
struct BSTScatterTableDefaultHashPolicy<BSTTuple<T1, T2> > {
    static bool Equal(const BSTTuple<T1, T2>& left, const BSTTuple<T1, T2>& right) { return left == right; }
    static unsigned int Hash(const BSTTuple<T1, T2>& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int BucketAlignment>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hasher {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = table + (hash & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (Traits::Hasher::Equal(entry->Key, key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    struct AlwaysMatchExtractValueFunctor {
        Value* pValueStore;
    };

    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key,
                             AlwaysMatchExtractValueFunctor& extractValue)
    {
        bool removed = false;
        if (table) {
            Entry* entry = table + (hash & (uiSize - 1));
            if (entry->pNext) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->Key, key)) {
                        Entry* next = entry->pNext;
                        *extractValue.pValueStore = entry->Value;
                        if (next == pTerminator) {
                            if (previous)
                                previous->pNext = pTerminator;
                            entry->pNext = 0;
                        } else {
                            entry->pNext = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->pNext = 0;
                        }
                        ++uiFree;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->pNext;
                } while (entry != pTerminator);
            }
        }
        return removed;
    }

    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        const typename Kernel::Entry* entry = Kernel::GetAt(pTable, hash, key);
        if (!entry)
            return false;
        value = entry->Value;
        return true;
    }
    typename Kernel::Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef K Key;
    typedef V Value;
};

template <class K, class V, class Table>
struct BSTHashMapTraits {
    typedef Table TableType;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::TableType {
public:
    typedef typename Traits::TableType TableType;
    typedef typename TableType::Key Key;
    typedef typename TableType::Value Value;

    bool RemoveAt(const Key& key, Value& value)
    {
        unsigned int hash = TableType::Hasher::Hash(key);
        typename TableType::AlwaysMatchExtractValueFunctor extractValue = {&value};
        return this->ConditionalRemoveAt(this->pTable, hash, key, extractValue);
    }

    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {};

class BGSInstancedQuestObjective;

template <>
class BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }
};

class PipboyValue {
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T uiUnknown18;  // meaning unknown
};

class PipboyObject : public PipboyValue {
public:
    // @f4-second-body 0x140b8acf0
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = 0;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;   // 18
};


class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    void RemoveElement(unsigned int auiIndex);

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;   // 18
};

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};

class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t uiUnknown20;  // meaning unknown
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString uiUnknown08;  // meaning unknown
};

struct QUEST_DATA {
    float fUnknown00;  // meaning unknown
    uint16_t uiUnknown04;  // meaning unknown
    uint8_t uiUnknown06;  // meaning unknown
    uint8_t uiUnknown07;  // meaning unknown
};

class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSLocation;
class TESGlobal;
class TESObjectREFR;
template <class T, int N> class BSTSmallArray;

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class BGSQuestObjective {
public:
    BGSLocalizedString strDisplayText;
    TESQuest* pOwnerQuest;
};

class BGSInstancedQuestObjective {
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
};

extern BSFixedString DAT_145a698e0;
extern BSFixedString DAT_145a698e8;
extern BSTTuple<TESQuest*, unsigned __int64> DAT_145a69940;

struct PipboyValueChangedEvent;
class PipboyThrottleManager;
namespace PlayerCharacterQuestEvent { struct Event; }
namespace TESQuestEvent { struct Event; }

class BSCriticalSection {
public:
    RTL_CRITICAL_SECTION uiUnknown00;  // meaning unknown
};

class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent> {
public:
    virtual ~PipboyDataGroup();
    BSCriticalSection uiUnknown60;  // meaning unknown
    PipboyThrottleManager& uiUnknown88;  // meaning unknown
    PipboyValue& uiUnknown90;  // meaning unknown
};

class PipboyQuestData : public PipboyDataGroup,
                        public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                        public BSTEventSink<TESQuestEvent::Event> {
public:
    unsigned int uiSortIndex;
    PipboyArray& rQuestArray;
    BSTHashMap<BSTTuple<TESQuest*, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>*,
        BSTDefaultScatterTable> ObjectivesByQuest;

private:
    void RemoveQuest(const BGSInstancedQuestObjective* apQuestObjective);
    // @f4-second-body 0x140c38180
    static BSTTuple<TESQuest*, unsigned __int64> GetQuestKey(const BGSInstancedQuestObjective* apQuestObjective)
    {
        return (apQuestObjective && apQuestObjective->pObjective->pOwnerQuest && apQuestObjective->pObjective->pOwnerQuest->data.uiUnknown07 == 6)
                   ? DAT_145a69940
                   : BSTTuple<TESQuest*, unsigned __int64>(apQuestObjective->pObjective->pOwnerQuest, apQuestObjective->uiInstanceID);
    }
};

// src: PC_PDB_2019 0x140c36de0
void PipboyQuestData::RemoveQuest(const BGSInstancedQuestObjective* apQuestObjective)
{
    const TESQuest* pQuest = apQuestObjective->pObjective->pOwnerQuest;
    // Miscellaneous objectives share a Pip-Boy quest entry.
    const bool bMisc = pQuest && pQuest->data.uiUnknown07 == 6;
    const unsigned int uiQuestID = bMisc ? 0 : pQuest->GetFormID();
    const unsigned int uiInstanceID = bMisc ? 0 : apQuestObjective->uiInstanceID;
    for (unsigned int i = 0; i < rQuestArray.GetSize(); ++i) {
        PipboyObject* pEntry = static_cast<PipboyObject*>(static_cast<PipboyValue**>(rQuestArray.Elements.data)[i]);
        const unsigned int uiEntryQuestID = pEntry->GetPrimitiveMember<unsigned int>(DAT_145a698e0)->uiUnknown18;
        const unsigned int uiEntryInstanceID = pEntry->GetPrimitiveMember<unsigned int>(DAT_145a698e8)->uiUnknown18;
        if (uiQuestID == uiEntryQuestID && uiInstanceID == uiEntryInstanceID)
            rQuestArray.RemoveElement(i);
    }

    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* pObjectives;
    if (ObjectivesByQuest.RemoveAt(GetQuestKey(apQuestObjective), pObjectives))
        delete pObjectives;
}
}   // namespace f4m_140c36de0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

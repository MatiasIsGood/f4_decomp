// src/f4staging/f4blk_140b80000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140b89cd0
namespace f4m_140b89cd0 {
// src: reasoned names for the captured movie and its values
namespace Scaleform {
namespace GFx {

class MovieRoot;

class Value {
public:
    class ObjectInterface {
    public:
        bool PushBack(void* object, const Value& value);
    };

    bool PushBack(const Value& value)
    {
        return objectInterface->PushBack(object, value);
    }

private:
    ObjectInterface* objectInterface;
    unsigned type;
    void* object;
};

} // namespace GFx
} // namespace Scaleform

// src: reasoned names for interned strings and the quest marker properties
struct BSFixedString {
    const char* data;
};

extern const BSFixedString DAT_145a69718;
extern const BSFixedString DAT_145a69720;
extern const BSFixedString DAT_145a696c8;

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}

// src: reasoned names for the Pip-Boy object member table
class PipboyValue {
    void* vtable;
    unsigned id;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyObject : public PipboyValue {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        PipboyValue* member = nullptr;
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        GetAt(entries, hash, key, member);
        return static_cast<const PipboyPrimitiveValue<T>*>(member);
    }

private:
    bool GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key, PipboyValue*& value) const
    {
        const Entry* entry = GetAt(buckets, hash, key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    const Entry* HashToEntry(const Entry* buckets, unsigned hash) const
    {
        if (!buckets) {
            return nullptr;
        }
        const unsigned bucket = hash & (capacity - 1);
        return &buckets[bucket];
    }

    const Entry* GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key) const
    {
        const Entry* entry = HashToEntry(buckets, hash);
        if (!entry || !entry->next) {
            return nullptr;
        }
        do {
            if (entry->key.data == key.data) {
                goto found;
            }
            entry = entry->next;
            if (!entry) {
                goto found;
            }
        } while (entry != end);

        return nullptr;

    found:
        return entry;
    }

    uint64_t tableGeneration;
    unsigned tableFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* end;
    void* allocator;
    Entry* entries;
};

// src: PC_PDB_2019 0x141b0f450
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern const char DAT_142c4bb83[];

class DynamicMemoryManagementPol {};

template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT {
public:
    BSStringT(const Char* text) : data(nullptr), length(0), capacity(0)
    {
        Set(text, 0);
    }

    Char* GetData() const
    {
        return data;
    }

    bool Set(const Char* text, size_t length);

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

// src: reasoned names for quest marker variants
enum MARKER_TYPE {
    QuestMarker = 82,
    SelectedQuestMarker = 83,
    AlternateQuestMarker = 84,
};

class PipboyMapMenu {
public:
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& questMarker,
                             const char* label, MARKER_TYPE type);
};

void FUN_1420ff480(Scaleform::GFx::MovieRoot* movie, Scaleform::GFx::Value* object,
                   const char* className, const Scaleform::GFx::Value* arguments, unsigned argumentCount);

// src: reasoned names for the map menu callback captures
struct QuestMarkerCallback {
    Scaleform::GFx::MovieRoot** movie;
    Scaleform::GFx::Value* marker;
    Scaleform::GFx::Value* markers;

    unsigned FUN_140b89cd0(unsigned index, const PipboyObject& questMarker) const;
};

// src: PC_PDB_2019 0x140b89cd0
unsigned QuestMarkerCallback::FUN_140b89cd0(unsigned, const PipboyObject& questMarker) const
{
    FUN_1420ff480(*movie, marker, nullptr, nullptr, 0);

    const bool alternate = questMarker.GetPrimitiveMember<bool>(DAT_145a69718)->value;
    const bool selected = questMarker.GetPrimitiveMember<bool>(DAT_145a69720)->value;
    const MARKER_TYPE type = selected ? SelectedQuestMarker : (alternate ? AlternateQuestMarker : QuestMarker);

    const char* label = questMarker.GetPrimitiveMember<BSFixedString>(DAT_145a696c8)->value.data;
    BSStringT<char, -1, DynamicMemoryManagementPol> markerLabel(label ? label : DAT_142c4bb83);
    char* const labelBuffer = markerLabel.GetData();
    PipboyMapMenu::UpdateMarker(*marker, questMarker, labelBuffer ? labelBuffer : DAT_142c4bb83, type);
    if (labelBuffer) {
        MemoryManager::GetSingleton()->Deallocate(labelBuffer, false);
    }

    markers->PushBack(*marker);
    return 1;
}
}   // namespace f4m_140b89cd0

// @f4 0x140b89f40
namespace f4m_140b89f40 {
// FUN_140b89f40: a Pip-Boy object visitor that searches the object's array member for an element matching a value and
// records the object's ID.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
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
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};


class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    unsigned int GetId() const;

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (aValue != Value)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    T Value;    // 18
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMemberAs(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    PipboyValue** pElements;    // 18
};

// the array member searched
extern BSFixedString DAT_145a69728;

struct SearchTarget
{
    char cPad00[0x50];
    unsigned int uiValue;   // 50
};

// Finds the object whose array holds an element matching the target.
class FindArrayElementFunctor
{
public:
    BSContainer::ForEachResult FUN_140b89f40(unsigned int auiIndex, PipboyObject* apObject);

    bool KeepSearching(const PipboyArray* apArray, unsigned int auiIndex) const
    {
        return *puiID == 0xFFFFFFFF && auiIndex < apArray->GetSize();
    }

    unsigned int* puiID;    // 00
    SearchTarget* pTarget;  // 08
};

BSContainer::ForEachResult FindArrayElementFunctor::FUN_140b89f40(unsigned int auiIndex, PipboyObject* apObject)
{
    PipboyArray* pArray = apObject->GetMemberAs<PipboyArray>(DAT_145a69728);
    unsigned int i = 0;
    if (pArray)
    {
        for (; KeepSearching(pArray, i); ++i)
        {
            if (static_cast<PipboyPrimitiveValue<unsigned int>*>(pArray->pElements[i])->Value == pTarget->uiValue)
                *puiID = apObject->GetId();
        }
    }
    return (BSContainer::ForEachResult)(*puiID == 0xFFFFFFFF);
}
}   // namespace f4m_140b89f40

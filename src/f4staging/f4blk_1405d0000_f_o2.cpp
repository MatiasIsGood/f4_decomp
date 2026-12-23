// src/f4staging/f4blk_1405d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "TESForm.h"

// @f4 0x1405df8a0
namespace f4m_1405df8a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

void* AllocateDefaultAlignedBytes(size_t auiSize);
// BSTArrayHeapAllocator constructor.  src: symbol map
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
// BSTArrayBase constructor.  src: symbol map
void FUN_141b10d00(BSTArrayBase* apThis);

class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }


    // Constructs an empty array in raw memory.  src: reasoned name
    static __forceinline BSTArray* Construct(void* apMemory)
    {
        BSTArray* parray = static_cast<BSTArray*>(apMemory);
        FUN_141b10fd0(parray);
        FUN_141b10d00(parray);
        return parray;
    }
};

// src: symbol map (body reconstructed from its out-of-line copy)
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiindex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && uiindex == (uint32_t)-1; ++i) {
        if (arArray[i] == arItem)
            uiindex = i;
    }
    if (uiindex != (uint32_t)-1)
        return uiindex;
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray);
    const uint32_t uinew = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
    if (uinew != (uint32_t)-1) {
        T* pitem = &arArray[uinew];
        if (pitem)
            *pitem = arItem;
    }
    return uinew;
}

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    uint8_t pad00[0x08];
    DIALOGUE_TYPE eType;        // 08
    uint8_t pad0c[0x28 - 0x0c];
};

extern DialogueSubtypeInfo DAT_143716430[];     // the dialogue subtype table

// src: PC_PDB_2019
class TESTopic
{
public:
    DIALOGUE_TYPE GetDialogueType() const { return DAT_143716430[m_Data.sSubtype].eType; }
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};


// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405df8a0
void TESQuest::AddTopic(TESTopic* apTopic)
{
    FormTypeScope scope(0x6c);
    if (apTopic) {
        const DIALOGUE_TYPE etype = apTopic->GetDialogueType();
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (etype < 2 && !ptopics && apTopic->pOwnerBranch) {
            void* pmemory = AllocateDefaultAlignedBytes(sizeof(BSTArray<TESTopic*, BSTArrayHeapAllocator>));
            ptopics = pmemory ? BSTArray<TESTopic*, BSTArrayHeapAllocator>::Construct(pmemory) : 0;
            BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, ptopics);
        }
        if (ptopics) {
            AddUnique(*ptopics, apTopic);
            apTopic->pOwnerQuest = this;
            data.sFlags |= 0x8000;
        } else if (apTopic->GetDialogueType() != 2) {
            apTopic->pOwnerQuest = 0;
        }
    }
    scope.Restore();
}
}   // namespace f4m_1405df8a0

// @f4 0x1405dfa80
namespace f4m_1405dfa80 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;
class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    // The scalar deleting destructor.  src: symbol map (BSTArray<TESTopic*>::`scalar deleting destructor')
    void* FUN_1405f0db0(uint32_t auiFlags);

    // Index of the first element equal to the item, or -1.  src: reasoned name
    int32_t GetItemIndex(const T& arItem) const
    {
        uint32_t uiindex = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && uiindex == (uint32_t)-1; ++i) {
            if ((*this)[i] == arItem)
                uiindex = i;
        }
        return uiindex;
    }
};

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// src: PC_PDB_2019
class TESTopic
{
public:
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    DIALOGUE_TYPE eType;        // 00
    uint8_t pad04[0x28 - 0x04];
};

extern DialogueSubtypeInfo DAT_143716438[];     // the dialogue subtype table

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void RemoveTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfa80
void TESQuest::RemoveTopic(TESTopic* apTopic)
{
    if (apTopic) {
        const DIALOGUE_TYPE etype = DAT_143716438[apTopic->m_Data.sSubtype].eType;
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (ptopics) {
            const int32_t iindex = ptopics->GetItemIndex(apTopic);
            if (iindex > -1)
                ptopics->Remove(iindex, 1);
            if (ptopics->size == 0 && etype < 2) {
                BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, 0);
                ptopics->FUN_1405f0db0(1);
            }
        }
    }
}
}   // namespace f4m_1405dfa80

// @f4 0x1405dfbe0
namespace f4m_1405dfbe0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class BGSDialogueBranch;

// src: symbol map
template <class T, class Allocator>
class BSTArray;

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfbe0
void TESQuest::AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    if (apBranch) {
        BranchTopicsHashMap& map = BranchedDialogueA[aeType];
        if (!map.m_table.Find(apBranch))
            map.m_table.SetAt(apBranch, 0);
        data.sFlags |= 0x8000;
    }
}
}   // namespace f4m_1405dfbe0

// @f4 0x1405dfd10
namespace f4m_1405dfd10 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b111f0(void* allocator) throw();   // frees an array's heap buffer
void FUN_141b10fc0(uint32_t* size) throw();    // the array base's destructor
void FUN_141b11250(void* allocator) throw();   // the heap allocator's destructor
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// A list filed in a map.
struct DFD10List {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~DFD10List()
    {
        if (data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(this);
    }
};

// One entry of a map (24 bytes): its key, list and chain link.
struct DFD10Entry {
    const void* key;        // 00
    DFD10List* list;        // 08
    DFD10Entry* next;       // 10
};

// A map of keys to lists (0x30 bytes).
struct DFD10Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    char unk0C[0x04];        // 0C
    DFD10Entry* sentinel;    // 10
    char unk18[0x08];        // 18
    DFD10Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the maps: one per kind at +0x1A8.
struct DFD10Owner {
    char unk000[0x1A8];      // 000
    DFD10Map maps[1];        // 1A8
};

// src: reasoned name (removes a key from one of the owner's maps; the real name is not known yet).
// Removes the key from the map of the given kind (keeping the chain intact) and destroys and frees its list.
void FUN_1405dfd10(DFD10Owner* owner, int32_t kind, const void* key)
{
    if (!key) {
        return;
    }
    DFD10Map* map = &owner->maps[kind];
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    DFD10Entry* entries = map->entries;
    if (!entries) {
        return;
    }
    DFD10Entry* entry = &entries[hash & (map->capacity - 1)];
    if (!entry->next) {
        return;
    }
    DFD10Entry* previous = NULL;
    do {
        if (entry->key == key) {
            goto found;
        }
        previous = entry;
        entry = entry->next;
    } while (entry != map->sentinel);
    return;
found:
    DFD10List* list = entry->list;
    DFD10Entry* next = entry->next;
    if (next == map->sentinel) {
        if (previous) {
            previous->next = map->sentinel;
        }
        entry->next = NULL;
    } else {
        entry->next = NULL;
        memcpy_s(entry, sizeof(DFD10Entry), next, sizeof(DFD10Entry));
        next->next = NULL;
    }
    ++map->freeCount;
    if (list) {
        list->~DFD10List();
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.FUN_141b0f2e0(list, false);
    }
}
}   // namespace f4m_1405dfd10

// @f4 0x1405dfe60
namespace f4m_1405dfe60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class BGSDialogueBranch;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }


};

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    typedef BSTScatterTable<BranchTopicsTraits>::Entry Entry;

    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];     // 200
};

// src: PC_PDB_2019 0x1405dfe60
BSTArray<TESTopic*, BSTArrayHeapAllocator>* TESQuest::GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = 0;
    if (aeType < 2) {
        const BranchTopicsHashMap::Entry* pentry = BranchedDialogueA[aeType].m_table.Find(apBranch);
        if (pentry)
            ptopics = pentry->value;
    } else {
        ptopics = &TopicsA[aeType - 2];
    }
    return ptopics;
}
}   // namespace f4m_1405dfe60

// @f4 0x1405dff20
namespace f4m_1405dff20 {
struct FormLookupCapture {
  void *result;
  void *context;
  uint32_t index;
};
extern void FUN_1405eacb0(void *owner, FormLookupCapture *const *capture);
// src: reasoned — returns a lookup result collected through an indexed context.
void *FindFormWithIndexedContext(void *owner, uint32_t index, void *context) {
  FormLookupCapture capture = {0, context, index};
  FormLookupCapture *argument = &capture;
  FUN_1405eacb0(owner, &argument);
  return capture.result;
}
}   // namespace f4m_1405dff20

// @f4 0x1405dff60
namespace f4m_1405dff60 {
struct FoundItem;
struct ItemContainer;

// What the search visitor fills in.
struct FindContext {
    FoundItem* result;
    void* key;
    void* filter;
};

// The visitor handed to the container walk.
struct FindVisitor {
    FindContext* context;
};

void FUN_1405ead80(ItemContainer* container, FindVisitor& visitor);

// Walks container for the item matching key and filter; null when none does.
FoundItem* FUN_1405dff60(ItemContainer* container, void* key, void* filter) {
    FindContext context;
    context.result = 0;
    context.key = key;
    context.filter = filter;
    FindVisitor visitor = { &context };
    FUN_1405ead80(container, visitor);
    return context.result;
}
}   // namespace f4m_1405dff60

// @f4 0x1405dffa0
namespace f4m_1405dffa0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAtE0Offset30(const float* const* pointers) {
    const float* values = pointers[28];
    if (values) {
        return values[12];
    }
    return 0.0f;
}
}   // namespace f4m_1405dffa0

// @f4 0x1405dffc0
namespace f4m_1405dffc0 {
template <unsigned, unsigned> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &other) : value(other.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BGSScene;
class TESObjectREFR : public TESForm {
public:
  RefHandle GetHandle();
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const throw();
  virtual void SetCurrentScene(BGSScene *scene) throw();
};

class BGSBaseAlias {
public:
  char nameAndQuest[24];
  unsigned uiAliasID, uiFlags;
};
class BGSRefAlias : public BGSBaseAlias {
public:
  void RemoveFromRef(RefHandle) const;
};
class TESQuest;
class BGSScene {
public:
  char sceneData[0xa8];
  TESQuest *pParentQuest;
  unsigned GetReferencesSceneID(const TESObjectREFR *) const;
};
class BGSDynamicPersistenceManager;
template <class T> struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (items()[i].value == value.value)
        found = i;
    return found;
  }
  T *items() const { return static_cast<T *>(data); }
};
struct IsRefInOtherAliasFunctor {
  bool &bfound;
  RefHandle href;
  const BGSRefAlias &alias;
};
class TESQuest : public TESForm {
public:
  char questData[0x2d8 - sizeof(TESForm)];
  QuestArray<RefHandle> PromotedRefsArray;

public:
  template <class F> void ForEachAliasedRef(const F &) const;

protected:
  void ClearAliasFromRef(const BGSRefAlias &, TESObjectREFR &);
};
extern BGSDynamicPersistenceManager *DAT_1458d0888;
struct AliasCountMap {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Lookup(unsigned hash, unsigned id) const {
    Entry *match = 0;
    if (entries) {
      AliasCountMap::Entry *entry = &entries[(capacity - 1) & hash];
      if (entry && entry->next) {

        do {
          if (entry->key == id) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
};
extern AliasCountMap DAT_143715a28;
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
extern bool FUN_1400345a0(AliasCountMap *, AliasCountMap::Entry *, unsigned,
                          const unsigned &, const unsigned &, void *);
extern void FUN_1400363d0(AliasCountMap *);
extern void FUN_140029ba0(QuestArray<RefHandle> *, unsigned, unsigned);
class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
// src: PC_PDB_2019 0x1405dffc0
void TESQuest::ClearAliasFromRef(const BGSRefAlias &arAlias,
                                 TESObjectREFR &arRef) {
  BGSScene *scene = arRef.GetCurrentScene();
  if (scene && scene->pParentQuest == this) {
    unsigned aliasID = arAlias.uiAliasID;
    if (scene->GetReferencesSceneID(&arRef) == aliasID)
      arRef.SetCurrentScene(0);
  }
  RefHandle href = arRef.GetHandle();
  arAlias.RemoveFromRef(href);
  if (arAlias.uiFlags & 1) {
    AliasCountMap &map = DAT_143715a28;
    AliasCountMap::Entry *entry;
    {
      unsigned key = arRef.iFormID, hash;
      FUN_141b107a0(hash, key, 0);
      entry = map.Lookup(hash, key);
    }
    bool found = entry != 0;
    unsigned uicount;
    if (found)
      uicount = entry->value;
    if (found && uicount) {
      if (--uicount) {
        unsigned insertKey = arRef.iFormID, insertHash;
        FUN_141b107a0(insertHash, insertKey, 0);
        unsigned hashValue = insertHash;
        struct NoOpPreviousValueFunctor {
        } previous;
        while (!FUN_1400345a0(&map, map.entries, hashValue, insertKey, uicount,
                              &previous))
          FUN_1400363d0(&map);
      } else {
        unsigned removeKey = arRef.iFormID, removeHash;
        FUN_141b107a0(removeHash, removeKey, 0);
        if (map.entries) {
          AliasCountMap::Entry *current =
              &map.entries[(map.capacity - 1) & removeHash];
          if (current->next) {
            AliasCountMap::Entry *previous = 0;
            do {
              if (current->key == removeKey) {
                AliasCountMap::Entry *next = current->next;
                if (next == map.sentinel) {
                  if (previous)
                    previous->next = map.sentinel;
                  current->next = 0;
                } else {
                  current->next = 0;
                  memcpy_s(current, sizeof(*current), next, sizeof(*next));
                  next->next = 0;
                }
                ++map.freeCount;
                break;
              }
              previous = current;
              current = current->next;
            } while (current != map.sentinel);
          }
        }
      }
    }
  }
  bool bfound = false;
  IsRefInOtherAliasFunctor check = {bfound, href, arAlias};
  ForEachAliasedRef(check);
  if (!bfound) {
    unsigned index = PromotedRefsArray.Find(href);
    if (index != ~0u)
      FUN_140029ba0(&PromotedRefsArray, index, 1);
    DAT_1458d0888->DemoteReference(&arRef, this, false);
  }
}
}   // namespace f4m_1405dffc0

// src/f4staging/f4blk_1402d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESFileContainer.h"

// @f4 0x1402db780
namespace f4m_1402db780 {
class TESFile;
class BGSKeyword;
class BGSSoundDescriptorForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiOutCRC, unsigned int auiData, unsigned int auiInit);
}

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

// TESForm: the shared header's layout, with the members this function calls
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    void SetInitialized(bool abInitialized);
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char unused001B[0x5];
};

// The engine's hash table (BSTScatterTable). The shared headers do not carry it yet, so this is the part
// InitItemImpl uses; the constructors, the destructor, Kernel::SetAt and Rehash are the game's own functions.
struct BSTScatterTableDefaultKVStorage {};
struct BSTSetKeyValuePolicy {};

template <class K, class V, class S> struct BSTScatterTableEntry;

// A set entry is its key; next stays null while the slot is empty
template <class K, class V> struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy>
{
    K key;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key (InitItemImpl makes that call itself)
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class T> inline void SwapValues(T& a_left, T& a_right)
{
    T temp = a_left;
    a_left = a_right;
    a_right = temp;
}

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type Entry;

    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct iterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        iterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        iterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        Entry& operator*() const { return *m_entry; }
        Entry* operator->() const { return m_entry; }
        bool operator!=(const iterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    iterator begin()
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return iterator(pEntry, pBufferEnd);
    }

    iterator end()
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return iterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

    // Exchange the entries of two tables
    static void Swap(BSTScatterTableBase& a_tableA, BSTScatterTableBase& a_tableB)
    {
        SwapValues(a_tableA.m_size, a_tableB.m_size);
        SwapValues(a_tableA.m_freeCount, a_tableB.m_freeCount);
        SwapValues(a_tableA.m_growThreshold, a_tableB.m_growThreshold);
        SwapValues(a_tableA.m_chainEnd, a_tableB.m_chainEnd);
        SwapValues(a_tableA.m_table, a_tableB.m_table);
    }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();

public:
    // Store the pair under a hash the caller has already computed; grow and try again while the table has no room
    bool SetAt(const key_type& a_key, const value_type& a_value, NoOpPreviousValueFunctor& a_functor, unsigned int auiHash)
    {
        while (!Kernel::SetAt(m_table, auiHash, a_key, a_value, a_functor))
            Rehash();
        return true;
    }
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

// The table a set keeps: every entry is its key, once
template <class K, class H>
struct BSTSetScatterTable
{
    typedef BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> Entry;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, H, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;
    typedef typename Base::iterator iterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    bool SetAt(const key_type& a_key, const value_type& a_value, NoOpPreviousValueFunctor& a_functor, unsigned int auiHash) { return Base::SetAt(a_key, a_value, a_functor, auiHash); }
    unsigned int size() const { return Base::size(); }

    static void Swap(BSTHashMap& a_mapA, BSTHashMap& a_mapB) { Base::Swap(a_mapA, a_mapB); }
};

template <class K, class H = BSTScatterTableDefaultHashPolicy<K> >
class BSTSet : public BSTScatterTablePrefix, public BSTScatterTableBase<typename BSTSetScatterTable<K, H>::Traits>
{
    typedef BSTScatterTableBase<typename BSTSetScatterTable<K, H>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::iterator iterator;

    BSTSet(unsigned int auiSize) : Base(auiSize) {}

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    unsigned int size() const { return Base::size(); }

    static void Swap(BSTSet& a_setA, BSTSet& a_setB) { Base::Swap(a_setA, a_setB); }
};

class BGSSoundKeywordMapping : public TESForm
{
public:
    virtual void InitItemImpl();

    BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>> KeywordSet;   // 0x20
    BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable> ReverbDescMap;   // 0x50
    BGSSoundDescriptorForm* pDescriptor;         // 0x80
    BGSSoundDescriptorForm* pExteriorTail;       // 0x88
    BGSSoundDescriptorForm* pVATSDescriptor;     // 0x90
    float fVATSDescThreshold;                    // 0x98
};

// The keyword functor whose call operator is at 0x1402dbbf0
struct BGSKeywordInitFunctor
{
    BGSSoundKeywordMapping* pMapping;
    BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>>* pInitializedSet;
};

int FUN_1402dbbf0(BGSKeywordInitFunctor* a_functor, BGSKeyword* a_keyword);

// Until InitItem resolves them, the sound descriptor fields hold the form id in place of the pointer
static inline unsigned int GetPendingFormID(BGSSoundDescriptorForm* apForm)
{
    return reinterpret_cast<const unsigned int&>(apForm);
}

// src: PC_PDB_2019 0x1402db780
void BGSSoundKeywordMapping::InitItemImpl()
{
    if (!IsInitialized())
    {
        uint32_t uitempID = GetPendingFormID(pDescriptor);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pDescriptor = BGSAudio::GetSoundDescriptor(uitempID);
        }

        uitempID = GetPendingFormID(pExteriorTail);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pExteriorTail = BGSAudio::GetSoundDescriptor(uitempID);
        }

        uitempID = GetPendingFormID(pVATSDescriptor);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pVATSDescriptor = BGSAudio::GetSoundDescriptor(uitempID);
        }

        BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>> initializedSet(KeywordSet.size());
        {
            BGSKeywordInitFunctor functor = { this, &initializedSet };
            auto iter = KeywordSet.begin();
            auto iterEnd = KeywordSet.end();
            int iResult = 1;
            while (iter != iterEnd && iResult == 1)
            {
                iResult = FUN_1402dbbf0(&functor, iter->key);
                ++iter;
            }
        }
        BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>>::Swap(this->KeywordSet, initializedSet);

        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable> initMap(ReverbDescMap.size());
        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable>::NoOpPreviousValueFunctor noOpFunctor;
        for (auto iter = ReverbDescMap.begin(), iterEnd = ReverbDescMap.end(); iter != iterEnd; ++iter)
        {
            BGSSoundDescriptorForm* pValue = iter->value;
            unsigned int uiKey = iter->key;
            unsigned int uiStoredKey = uiKey;
            uitempID = GetPendingFormID(pValue);
            if (uitempID)
            {
                TESFile* pFile = GetFile(-1);
                AddCompileIndex(uitempID, pFile);
                pValue = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pValue)
                    continue;
            }
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, uiKey, 0);
            initMap.SetAt(uiStoredKey, pValue, noOpFunctor, uiHash);
        }
        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable>::Swap(this->ReverbDescMap, initMap);

        SetInitialized(true);
    }
}
}   // namespace f4m_1402db780

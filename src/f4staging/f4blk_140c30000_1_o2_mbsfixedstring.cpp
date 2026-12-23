// src/f4staging/f4blk_140c30000_1_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x140c31a60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140c31a60 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSIntToType and BSCRC32::CRC)
template <int N>
struct BSIntToType {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<4>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned int&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

// src: PC_PDB_2019 (scatter table types). Field names follow their use.
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    inline unsigned int operator()(const Key& key) const
    {
        return BSCRC32::CRC(key);
    }
};

struct BSTScatterTableDefaultKVStorage {};
struct BSTSetKeyValuePolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* aNext, const Key& aKey, const Value& aValue)
        : key(aKey), value(aValue), next(aNext)
    {}

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(BSTScatterTableEntry* aNext, const Key& aKey, const Key&)
        : key(aKey), next(aNext)
    {}

    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t reserved;
    Entry* entries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits> class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

    void Rehash();

protected:
    typedef typename Traits::entry_type entry_type;

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeCursor;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

public:
    struct NoOpPreviousValueFunctor
    {
        void operator()(const value_type&) {}
    };

    static void ConstructEntry(entry_type* entry, entry_type* next, const key_type& key, const value_type& value)
    {
        new (entry) entry_type(next, key, value);
    }

    // src: PC_PDB_2019 (the corresponding map kernel method)
    entry_type* GetNewEntry(entry_type* entries)
    {
        entry_type* freeEntry = nullptr;
        if (this->freeCount)
        {
            do
            {
                this->freeCursor = (this->freeCursor - 1) & (this->capacity - 1);
                entry_type* candidate = &entries[this->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --this->freeCount;
        }
        return freeEntry;
    }

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* entries, unsigned int hash, const key_type& key, const value_type& value,
        PreviousValueFunctor& previousValue)
    {
        if (!entries)
            return false;

        entry_type* bucket = &entries[hash & (this->capacity - 1)];
        if (!bucket->next)
        {
            ConstructEntry(bucket, this->sentinel, key, value);
            --this->freeCount;
            return true;
        }

        entry_type* entry = bucket;
        do
        {
            if (entry->key.pData == key.pData)
            {
                previousValue(entry->value);
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != this->sentinel);

        entry_type* freeEntry = GetNewEntry(entries);
        if (!freeEntry)
            return false;

        const unsigned int homeHash = typename Traits::hash_policy()(bucket->key);
        entry_type* home = &entries[homeHash & (this->capacity - 1)];
        if (bucket == home)
        {
            ConstructEntry(freeEntry, bucket->next, key, value);
            bucket->next = freeEntry;
        }
        else
        {
            entry_type* previous = home;
            while (previous->next != bucket)
                previous = previous->next;
            memcpy_s(freeEntry, sizeof(entry_type), bucket, sizeof(entry_type));
            previous->next = freeEntry;
            ConstructEntry(bucket, this->sentinel, key, value);
        }
        return true;
    }

    __forceinline void Insert(const key_type& key, const value_type& value)
    {
        unsigned int hash = typename Traits::hash_policy()(key);
        NoOpPreviousValueFunctor previousValue;
        while (!SetAt(this->allocator.entries, hash, key, value, previousValue))
            this->Rehash();
    }

    __forceinline bool InsertKeyAt(entry_type* entries, unsigned int hash, const key_type& key)
    {
        if (!entries)
            return false;

        entry_type* bucket = &entries[hash & (this->capacity - 1)];
        if (!bucket->next)
        {
            bucket->next = this->sentinel;
            bucket->key = key;
            --this->freeCount;
            return true;
        }

        entry_type* entry = bucket;
        do
        {
            if (entry->key == key)
                return true;
            entry = entry->next;
        } while (entry != this->sentinel);

        entry_type* freeEntry = GetNewEntry(entries);
        if (!freeEntry)
            return false;

        const unsigned int homeHash = typename Traits::hash_policy()(bucket->key);
        entry_type* home = &entries[homeHash & (this->capacity - 1)];
        if (bucket == home)
        {
            freeEntry->next = bucket->next;
            freeEntry->key = key;
            bucket->next = freeEntry;
        }
        else
        {
            entry_type* previous = home;
            while (previous->next != bucket)
                previous = previous->next;
            memcpy_s(freeEntry, sizeof(entry_type), bucket, sizeof(entry_type));
            previous->next = freeEntry;
            bucket->next = this->sentinel;
            bucket->key = key;
        }
        return true;
    }

    __forceinline void Insert(const key_type& key)
    {
        unsigned int hash = typename Traits::hash_policy()(key);
        while (!InsertKeyAt(this->allocator.entries, hash, key))
            this->Rehash();
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy,
    public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> >
{};

// src: PC_PDB_2019 (class layout and members)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    unsigned int GetId() const;

protected:
    void SetDirty();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PC_PDB_2019 (class layout and members)
class PipboyObject : public PipboyValue
{
public:
    void RemoveMember(const BSFixedString& arName);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apMember);

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedMemberIds;
    BSTArray<unsigned int, BSTArrayHeapAllocator> RemovedMemberIds;
    bool bNewlyCreated;
};

static_assert(sizeof(PipboyValue) == 24, "PipboyValue layout");
static_assert(sizeof(PipboyObject) == 152, "PipboyObject layout");

// src: PC_PDB_2019 0x140c31a60
void PipboyObject::AddMember(const BSFixedString& arName, PipboyValue* apMember)
{
    RemoveMember(arName);
    MemberMap.Insert(arName, apMember);
    AddedMemberIds.Insert(apMember->GetId());
    SetDirty();
}
}   // namespace f4m_140c31a60
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

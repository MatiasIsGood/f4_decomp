// src/f4staging/f4blk_142760000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x142762ab0
namespace f4m_142762ab0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static __forceinline unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    __forceinline void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

class Key_142762ab0;
class Value_142762ab0;

typedef BSTScatterTableEntry<Key_142762ab0*, Value_142762ab0*, BSTScatterTableDefaultKVStorage> ChildEntry_142762ab0;
typedef BSTScatterTableTraits<Key_142762ab0*, Value_142762ab0*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<Key_142762ab0*>,
                              BSTScatterTableHeapAllocator<ChildEntry_142762ab0>, 8> ChildTraits_142762ab0;
typedef BSTScatterTableBase<ChildTraits_142762ab0> ChildTable_142762ab0;

struct Owner_142762ab0
{
    unsigned char cData00[0xc0];
    BSSpinLock kLock;
    unsigned char cData0c8[0x170 - 0xc8];
    ChildTable_142762ab0 kTable;
};

struct ChildMap_142762ab0;

struct lambda_142762ab0
{
    ChildMap_142762ab0* pMap;

    BSContainer::ForEachResult FUN_14275dfa0(Key_142762ab0* const& arKey, Value_142762ab0* const& arValue) const;
};

struct BuildReloadListFunctor_142762ab0
{
    Owner_142762ab0* pOwner;
    unsigned char cData08[0x30];
    ChildMap_142762ab0* pChildMapStorage;

    void FUN_142762ab0();
};

// src: PC_PDB_2019 0x142762ab0
void BuildReloadListFunctor_142762ab0::FUN_142762ab0()
{
    Owner_142762ab0* pObject = pOwner;
    lambda_142762ab0 kFunctor = { reinterpret_cast<ChildMap_142762ab0*>(&pChildMapStorage) };
    BSAutoLock<BSSpinLock> kLocker(pObject->kLock);
    ChildTable_142762ab0::iterator it = pObject->kTable.begin();
    const ChildTable_142762ab0::iterator itEnd = pObject->kTable.end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = kFunctor.FUN_14275dfa0((*it).key, (*it).value);
}
}   // namespace f4m_142762ab0

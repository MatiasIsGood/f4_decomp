// src/f4staging/f4blk_140030000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140039a00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140039a00 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* apText);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};

template <class T, unsigned int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT& operator+=(const char* apText);
    const char* c_str() const { return pString ? pString : pEmpty; }

    static const char* pEmpty;

    char cData[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class FixedLengthMemoryManagementPol {};

template <unsigned int N>
class __declspec(align(16)) BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

extern const char DAT_142c4bb83[];
extern const char DAT_142c4bc50[];

namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arDir, BSStaticStringT<260>& arFilename);
}

namespace BSResource {
    struct FileID {
        unsigned int uiFile;
        unsigned int uiExt;
    };
    struct ID : FileID {
        ID(const char* apPath);
        unsigned int uiDir;
    };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140038800
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    uint32_t Find(const T& item) const
    {
        uint32_t result = 0xffffffff;
        for (uint32_t i = 0; i < size && result == 0xffffffff; ++i) {
            if (static_cast<const T*>(data)[i] == item)
                result = i;
        }
        return result;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* p = static_cast<T*>(this->data) + index;
            if (p)
                new (p) T(item);
        }
        return index;
    }
};

class DynamicIdleDataSingletonHelper {
public:
    struct FileInfo {
        FileInfo(const BSFixedString& arPath, const char* apName) : FilePath(arPath), Filename(apName) {}
        bool operator==(const FileInfo& arOther) const { return FilePath == arOther.FilePath; }
        BSFixedString FilePath;
        BSFixedString Filename;
    };

    void AddFileToLookup(const BSFixedString& arFileToAdd);

    uint64_t unk00[3];
    BSTHashMap<unsigned int, BSTArray<FileInfo, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> DirectoryToFileLookup;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140039a00
void DynamicIdleDataSingletonHelper::AddFileToLookup(const BSFixedString& arFileToAdd)
{
    BSStaticStringT<260> dir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(arFileToAdd.QString(), dir, filename);
    dir += DAT_142c4bc50;
    BSResource::ID idToGetDirCRC(dir.pString ? dir.pString : DAT_142c4bb83);
    BSTArray<FileInfo, BSTArrayHeapAllocator>* pfileA = 0;
    if (!DirectoryToFileLookup.GetAt(idToGetDirCRC.uiDir, pfileA)) {
        pfileA = new BSTArray<FileInfo, BSTArrayHeapAllocator>();
        DirectoryToFileLookup.SetAt(idToGetDirCRC.uiDir, pfileA);
    }
    {
        FileInfo info(arFileToAdd, filename.pString ? filename.pString : DAT_142c4bb83);
        if (pfileA->Find(info) == 0xffffffff)
            pfileA->Add(info);
    }
}
}   // namespace f4m_140039a00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

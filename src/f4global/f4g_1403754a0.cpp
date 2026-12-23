#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    unsigned int DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
        return count;
    }

    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            T* object = other.m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1403769a0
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

        Entry* fresh = GetNewEntry();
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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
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
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

void* AllocateDefaultAlignedBytes(size_t size);

class TESObjectCELL;
class ExtraDataList;

class ExtraDataList {
public:
    void AddLargeRefOwnerCell(TESObjectCELL* apCell);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetFlag3() const { return (iFormFlags >> 3) & 1; }
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    TESObjectCELL* pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    ExtraDataList* pExtraList;
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetSkyCell();

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    unsigned char cFlags;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
    bool GetFlag13() const { return (iFormFlags >> 13) & 1; }
    bool IsInterior() const { return sCellFlags & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    TESWorldSpace* pWorldSpace;
};

class BGSDynamicPersistenceManager {
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;
TESForm* FUN_140152c90(unsigned int auiFormID);

struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), unk04(0), unk08(0x7fff7fff) {}

    unsigned int iRefID;
    unsigned int unk04;
    unsigned int unk08;
};

class QueuedPromoteReferencesTask {
public:
    virtual ~QueuedPromoteReferencesTask();

    void AddReference(const UnloadedRefData& arData);
    void FUN_14018b790();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    long iRefCount;
};

class QueuedPromoteLargeReferencesTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteLargeReferencesTask(TESObjectCELL* apCell);

    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
};

class BGSLargeRefData {
public:
    struct REF_CELL_DATA {
        unsigned int uiRefID;
        unsigned int uiCellKey;
    };
    typedef BSTArray<REF_CELL_DATA, BSTArrayHeapAllocator> RefCellArray;

    void PromoteLargeRefsForCell(TESObjectCELL* apCell);

    BSTHashMap<unsigned int, RefCellArray*, BSTDefaultScatterTable> CellOverlappingRefMap;
    BSTHashMap<unsigned int, NiPointer<QueuedPromoteLargeReferencesTask>, BSTDefaultScatterTable> CellPromoteTaskMap;
};

// src: PC_PDB_2019 0x1403754a0
void BGSLargeRefData::PromoteLargeRefsForCell(TESObjectCELL* apCell)
{
    AutoMemContext context(0x68);

    if (apCell && !apCell->IsInterior() && !apCell->GetFlag13() && !(apCell->GetWorldSpace()->cFlags & 0x40)) {
        int icellX;
        int icellY;
        apCell->GetDataXandY(icellX, icellY);
        unsigned int uicellkey = ((short)icellX << 16) | (unsigned short)icellY;

        RefCellArray* data;
        if (CellOverlappingRefMap.GetAt(uicellkey, data) && data) {
            QueuedPromoteLargeReferencesTask* ptask = new QueuedPromoteLargeReferencesTask(apCell);
            TESWorldSpace* pworld = apCell->GetWorldSpace();
            TESObjectCELL* pskycell = pworld->GetSkyCell();

            UnloadedRefData refdata;
            refdata.unk04 = pworld->iFormID;

            unsigned int count = data->size;
            for (unsigned int i = 0; i < count; ++i) {
                unsigned int uirefid = (*data)[i].uiRefID;
                TESForm* pform = FUN_140152c90(uirefid);
                NiPointer<TESObjectREFR> spref(pform ? const_cast<TESForm*>(pform)->IsReference() : 0);
                if (spref && spref->GetFlag3() && spref->GetParentCell() == pskycell) {
                    DAT_1458d0888->PromoteReference(spref.m_pObject, apCell);
                    spref->pExtraList->AddLargeRefOwnerCell(apCell);
                } else {
                    refdata.iRefID = uirefid;
                    refdata.unk08 = (*data)[i].uiCellKey;
                    ptask->AddReference(refdata);
                }
            }

            CellPromoteTaskMap.SetAt(uicellkey, ptask);
            ptask->FUN_14018b790();
        }
    }
}

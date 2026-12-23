// src/f4staging/f4blk_1412d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1412d83c0
namespace f4m_1412d83c0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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
    void FUN_1412dc130();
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

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da1e0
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

// @f4-second-body 0x1412d9320
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->FUN_1412dc130();
                        } else {
                            entry->FUN_1412dc130();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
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

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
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
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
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
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript>, BSTDefaultScatterTable> kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};
}

// src: PC_PDB_2019 0x1412d83c0
void GameScript::FragmentSystem::SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript)
{
    BSAutoLock<BSSpinLock> lock(kBindInfoSpinLock);
    if (akBoundScript)
        kBoundScripts.SetAt(auiFormID, akBoundScript);
    else
        kBoundScripts.RemoveAt(auiFormID);
}
}   // namespace f4m_1412d83c0

// @f4 0x1412d8830
namespace f4m_1412d8830 {
// src: PC_PDB_2019 0x1412d8830

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b25c[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class QuestStageFragments {};
    class QuestFragments;
private:
    void GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage> >, 8> StageMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage> >, 8> QuestMapTraits;

extern "C" void FUN_1412df4f0(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>&);
extern "C" bool FUN_1412da870(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::QuestFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<StageMapTraits> kStages;

    __forceinline QuestFragments() : iRefCount(0) {
        (&kStages.pSentinel)[0] = DAT_14380b25c;
        kStages.uiSize = 0;
        kStages.uiFreeCount = 0;
        kStages.uiLastFree = 0;
        kStages.pEntries = 0;
    }
    __forceinline void Destroy() {
        kStages.ClearTable(FUN_1412df4f0, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = uiNew; }
    __forceinline ~BSAutoMemContext() { DAT_146a8c9c0 = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& arspFragments) {
    BSTScatterTableBase<QuestMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<QuestMapTraits>*>(reinterpret_cast<char*>(this) + 8);
    if (!pMap->GetAt(auiQuestFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new QuestFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiQuestFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!FUN_1412da870(pMap, pMap->pEntries, uiH, &auiQuestFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d8830

// @f4 0x1412d8ed0
namespace f4m_1412d8ed0 {
// src: PC_PDB_2019 0x1412d8ed0

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b258[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class PerkFragments;
private:
    void GetOrCreatePerkFragments(uint32_t auiFormID, BSTSmartPointer<PerkFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void FUN_1412df4e0(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool FUN_1412da6e0(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::PerkFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline PerkFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = DAT_14380b258;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(FUN_1412df4e0, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = uiNew; }
    __forceinline ~BSAutoMemContext() { DAT_146a8c9c0 = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreatePerkFragments(uint32_t auiFormID, BSTSmartPointer<PerkFragments>& arspFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(reinterpret_cast<char*>(this) + 0xe8);
    if (!pMap->GetAt(auiFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new PerkFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!FUN_1412da6e0(pMap, pMap->pEntries, uiH, &auiFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d8ed0

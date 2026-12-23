// src/f4staging/f4blk_140cc0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140cc57a0
namespace f4m_140cc57a0 {
// src: PC_PDB_2019 0x140cc57a0
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class TESObjectREFR;

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    void* allocUnk;
};

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , unk18(0)
        , unk20(0)
        , unk28(0)
        , unk30(0)
        , uiCount(0)
    {}
    ~BSTObjectArena();

    void* pHead;
    void** ppTail;
    void* unk18;
    long long unk20;
    long long unk28;
    void* unk30;
    unsigned int uiCount;
};

class TESObjectCELL {
public:
    char unk00[0x40];
    unsigned char flags40;

    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& list);
};

struct ArenaWrapper {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* list;
};

extern void* DAT_145a6be30;
extern BSReadWriteLock DAT_145a6d678;
extern char DAT_1437895d8;
extern "C" void FUN_140cca3e0(void* target, ArenaWrapper* wrapper);

void UpdateInteriorReception(TESObjectCELL* cell) {
    if ((cell->flags40 & 1) == 0 || !DAT_145a6be30) {
        return;
    }

    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> list;
    cell->BuildTeleportDoorList(list);
    DAT_145a6d678.LockForWrite();
    ArenaWrapper wrapper;
    wrapper.list = &list;
    FUN_140cca3e0(&DAT_1437895d8, &wrapper);
    DAT_145a6d678.UnlockWrite();
}
}   // namespace f4m_140cc57a0

// @f4 0x140cc5860
namespace f4m_140cc5860 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), fRange(0), unk0C(false) {}

    float fFrequency;
    float fUnk04;
    float fRange;
    bool unk0C;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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

// @f4-second-body 0x140ccc570
template <class Traits>
template <class F>
inline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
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
            FUN_140cd3e60();
    }

private:
    void FUN_140cd3e60(); // Rehash
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSAudio {
float FUN_14082fa90(); // QPipboyRadioMinFrequency
float FUN_14082faa0(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ReceiverArena;

float FUN_140cc5700(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float afRange); // RadioPathSearch

namespace {
struct RangeInfo {
    uint8_t unk00[0x3f];
    bool bInRange;
};
}

namespace A0xa30a2e76 {
struct TransmitterData;

struct ReceiverData {
    BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> map;
};

struct RangeInfoCache {
    RangeInfo* FUN_140cd01a0(); // Acquire
};
}

extern A0xa30a2e76::ReceiverData* DAT_145a6be30; // pPipboyReceiver
extern A0xa30a2e76::RangeInfoCache DAT_145a6d680; // RangeInfoCache

namespace {

// the receiver range visitor of RadioManager (a lambda capturing the receivers)
struct RangeVisitor {
    BSContainer::ForEachResult FUN_140cc5860(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const;

    ReceiverArena& rReceivers;
};

// src: PC_PDB_2019 0x140cc5860
BSContainer::ForEachResult RangeVisitor::FUN_140cc5860(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const
{
    NiPointer<TESObjectREFR> sptrans;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTransRef, sptrans);
    RADIO_DATA radioData;
    if (sptrans) {
        bool bhasData = false;
        {
            NiPointer<TESObjectREFR> sptransRef;
            ObjectRefHandle htransRef(ahTransRef);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
            if (sptransRef)
                bhasData = sptransRef->GetTransmitterData(radioData);
        }
        if (bhasData && !radioData.unk0C) {
            float ffrequency = radioData.fFrequency;
            if (ffrequency >= BGSAudio::FUN_14082fa90() && !(ffrequency > BGSAudio::FUN_14082faa0())) {
                bool binRange = false;
                for (TESObjectREFR* preceiver : rReceivers) {
                    if (!preceiver->IsDisabled() && !(FUN_140cc5700(*sptrans, *preceiver, radioData.fRange) > radioData.fRange)) {
                        binRange = true;
                        break;
                    }
                }
                RangeInfo* prangeInfo;
                if (!DAT_145a6be30->map.GetAt(ahTransRef, prangeInfo)) {
                    prangeInfo = DAT_145a6d680.FUN_140cd01a0();
                    DAT_145a6be30->map.SetAt(ahTransRef, prangeInfo);
                }
                prangeInfo->bInRange = binRange;
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc5860

// @f4 0x140cc5ba0
namespace f4m_140cc5ba0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), unk08(0), unk0C(false) {}

    float fFrequency;
    float fUnk04;
    uint32_t unk08;
    bool unk0C;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSAudio {
float FUN_14082fa90(); // QPipboyRadioMinFrequency
float FUN_14082faa0(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x34];
    ObjectRefHandle unk34;
    uint8_t unk38[0x06];
    bool bDetected;
};

struct RangeInfo {
    uint8_t unk00[0x3c];
    bool bDetected;
};

struct ReceiverSlot {
    uint8_t unk00[0x20];
    uint32_t unk20;
    uint8_t unk24[0x0c];
    uint32_t unk30;
};

struct ReceiverData {
    RangeInfo* FUN_140cc3b60(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

void FUN_140cc4510(TransmitterData* apTransData); // AddDetectedTransmitter
}

extern uint32_t DAT_145a6be38; // uiPathSearchesThisFrame
extern A0xa30a2e76::ReceiverData* DAT_145a6be30; // pPipboyReceiver

namespace {

// the transmitter visitor of RadioManager (a lambda without captures)
struct TransmitterVisitor {
    BSContainer::ForEachResult FUN_140cc5ba0(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const;
};

// src: PC_PDB_2019 0x140cc5ba0
BSContainer::ForEachResult TransmitterVisitor::FUN_140cc5ba0(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const
{
    DAT_145a6be38 = 0;
    RADIO_DATA radioData;
    bool bhasData = false;
    {
        NiPointer<TESObjectREFR> sptransRef;
        ObjectRefHandle htransRef(ahTransRef);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
        if (sptransRef)
            bhasData = sptransRef->GetTransmitterData(radioData);
    }
    if (bhasData) {
        float ffrequency = radioData.fFrequency;
        if (ffrequency >= BGSAudio::FUN_14082fa90() && !(ffrequency > BGSAudio::FUN_14082faa0())) {
            A0xa30a2e76::ReceiverData* preceiver = DAT_145a6be30;
            A0xa30a2e76::ReceiverSlot* pslot = 0;
            if (preceiver->map.GetAt(ahTransRef, pslot)) {
                pslot->unk30 = 0;
                pslot->unk20 = 0;
            }
            if (DAT_145a6be30->FUN_140cc3b60(ahTransRef, radioData, apTransData->unk34, pslot)->bDetected) {
                apTransData->bDetected = true;
                A0xa30a2e76::FUN_140cc4510(apTransData);
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc5ba0

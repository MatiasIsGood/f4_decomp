// src/f4staging/f4blk_140cc0000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include <string.h>

// @f4 0x140cc2340
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cc2340 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc2340

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPrevious; }

    unsigned int uiPrevious;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->handle = arOther.handle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->handle == arOther.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;
};
}

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();
};

class BGSSoundOutputBase {
public:
    virtual ~BGSSoundOutputBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSSoundOutput : public BGSSoundOutputBase, public BSISoundOutputModel {
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

class BGSSoundCategoryBase {
public:
    virtual ~BGSSoundCategoryBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSSoundCategory : public BGSSoundCategoryBase, public BSISoundCategory {
};

class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    void Clear() { iSoundID = 0xffffffff; bAssumeSuccess = false; eState = 0; }
    bool FUN_141ac81f0() const;
    bool FadeOutAndRelease(unsigned short ausFadeTimeMS);
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausFlags);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, unsigned int auiFlags, unsigned char aePriority, const char* apDebugName);
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arHandle, BSSoundHandle& arSyncHandle, unsigned int auiFlags);
};

BSAudioManager* FUN_141ac9a70();

namespace BGSAudio {
unsigned short QRadioStaticAttackTimeMS();
}

BGSSoundOutput* FUN_14082fe60();
BGSSoundCategory* FUN_14082fb30();
BGSSoundCategory* FUN_14082fb50();

void FUN_140cc4880(BSSoundHandle& arHandle, ObjectRefHandle ahReceiver);

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCapacity, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& o) : ptr(o.ptr) {}
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
    };
    iterator begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return iterator(p);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int auiCapacity) : BSTArray<T, BSScrapArrayAllocator>(auiCapacity) {}
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle> {
    static bool Equal(const ObjectRefHandle& left, const ObjectRefHandle& right) { return left == right; }
    static unsigned int Hash(const ObjectRefHandle& key)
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

    bool FUN_140ccc160(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);
    bool FUN_140cccb30(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140ccc160
template <class Traits>
bool BSTScatterTableKernel<Traits>::FUN_140ccc160(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

// @f4-second-body 0x140cccb30
template <class Traits>
bool BSTScatterTableKernel<Traits>::FUN_140cccb30(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

    __forceinline void SetAtCh(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::FUN_140ccc160(this->entries, hash, key, value, functor))
            FUN_140cd3b30();
    }

    __forceinline void SetAtHd(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::FUN_140cccb30(this->entries, hash, key, value, functor))
            FUN_140cd42a0();
    }

    void FUN_140cd3b30();
    void FUN_140cd42a0();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<Traits> table;
};

struct ReceiverData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ObjectRefHandle hReceiver;
    uint32_t unk3c;
    BGSSoundOutput* pOutputModel;
};

struct SceneChannel {
    struct Handles {
        BSSoundHandle First;
        BSSoundHandle Second;
    };

    typedef BSTHashMap<ObjectRefHandle, Handles, BSTDefaultScatterTable> HandlesMap;

    HandlesMap handlesMap;
    ObjectRefHandle hPrimaryReceiver;
};

struct TransmitterData {
    typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> ChannelMap;

    ChannelMap channels;
};

struct CollectActiveReceivers {
    CollectActiveReceivers(TransmitterData* apTransmitter, BSScrapArray<ReceiverData*>& arActive)
        : pTransmitter(apTransmitter), activeReceiversA(arActive) {}

    TransmitterData* pTransmitter;
    BSScrapArray<ReceiverData*>& activeReceiversA;
};

struct ActiveReceiverTable {
    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;

    uint32_t GetSize() const { return size - freeCount; }

    void FUN_140cca770(const CollectActiveReceivers& arFunctor) const;
};

struct SceneChannelCache {
    SceneChannel* FUN_140cd0560();
};

extern BSReadWriteLock DAT_145a6d678;
extern BSTHashMap<ObjectRefHandle, TransmitterData*, BSTDefaultScatterTable> DAT_1437895d0;
extern ActiveReceiverTable DAT_143789608;
extern SceneChannelCache DAT_145a6ce70;
extern ReceiverData* DAT_145a6be30;

namespace RadioManager {

// src: PC_PDB_2019 0x140cc2340
void RadioFile(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, BSSoundHandle& ahOutHandle, const BSResource::ID& arFile, const char* apDebugName)
{
    AutoMemContext memContext(47);
    ahOutHandle.Clear();
    BSAutoWriteLock lock(DAT_145a6d678);

    BSScrapArray<ReceiverData*> activeReceiversA(DAT_143789608.GetSize());
    ObjectRefHandle htransRef = arTransmitterRef.GetHandle();

    TransmitterData* ptransmitter = 0;
    DAT_1437895d0.GetAt(htransRef, ptransmitter);
    if (ptransmitter) {
        DAT_143789608.FUN_140cca770(CollectActiveReceivers(ptransmitter, activeReceiversA));

        if (activeReceiversA.QSize() > 0) {
            SceneChannel* pchannel = 0;
            if (!ptransmitter->channels.GetAt(auiSceneID, pchannel)) {
                pchannel = DAT_145a6ce70.FUN_140cd0560();
                ptransmitter->channels.table.SetAtCh(auiSceneID, pchannel);
            }

            for (BSScrapArray<ReceiverData*>::iterator it = activeReceiversA.begin(), end = activeReceiversA.end(); it != end; ++it) {
                SceneChannel::Handles receiverHandles;
                pchannel->handlesMap.GetAt((*it)->hReceiver, receiverHandles);

                if (receiverHandles.First.FUN_141ac81f0())
                    receiverHandles.First.FadeOutAndRelease(BGSAudio::QRadioStaticAttackTimeMS());

                if (ahOutHandle.iSoundID == 0xffffffff) {
                    FUN_141ac9a70()->GetSoundHandleByFile(receiverHandles.First, arFile, 0x90, 0x80, apDebugName);
                    ahOutHandle = receiverHandles.First;
                    pchannel->hPrimaryReceiver = (*it)->hReceiver;
                } else {
                    FUN_141ac9a70()->GetSyncedPlaybackSoundHandle(receiverHandles.First, ahOutHandle, 0x90);
                }

                bool bpipboy = (*it == DAT_145a6be30);
                BGSSoundOutput* poutputModel;
                if (!bpipboy) {
                    ObjectRefHandle hrec = (*it)->hReceiver;
                    FUN_140cc4880(receiverHandles.First, hrec);
                    poutputModel = (*it)->pOutputModel;
                } else {
                    poutputModel = FUN_14082fe60();
                }
                receiverHandles.First.SetOutputModel(poutputModel);

                BGSSoundCategory* pcategory = bpipboy ? FUN_14082fb30() : FUN_14082fb50();
                receiverHandles.First.SetSoundCategory(pcategory, 0);
                receiverHandles.First.Play();

                pchannel->handlesMap.table.SetAtHd((*it)->hReceiver, receiverHandles);
            }
        }
    }
}

}
}   // namespace f4m_140cc2340
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

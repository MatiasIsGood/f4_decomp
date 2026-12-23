#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include <new>

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BGSAudio {
float QDefaultSpeedOfSound();
}

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    static const BSUntypedPointerHandle hNull;

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& other) { this->handle = other.handle; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
    bool operator!=(const BSPointerHandle& other) const { return this->handle != other.handle; }
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

static const float kInvalidFreq = 0.0f;

struct RADIO_DATA {
    RADIO_DATA()
    {
        fFrequency = kInvalidFreq;
        unk04 = kInvalidFreq;
        unk08 = 0;
        unk0c = false;
    }

    float fFrequency;
    float unk04;
    uint32_t unk08;
    bool unk0c;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList {
public:
    bool HasType(unsigned char type)
    {
        BSAutoReadLock locker(kLock);
        return kExtraData.HasExtra(type);
    }

    uint64_t unk00;
    BaseExtraList kExtraData;
    BSReadWriteLock kLock;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
    ObjectRefHandle GetHandle();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

struct BSTScatterTableDefaultKVStorage {
};

struct BSTSetKeyValuePolicy {
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        new (&first) K(key);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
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

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator() : entry(0), last(0) {}
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    BSTScatterTableIterator(E* apTable, uint32_t size, bool) { entry = apTable ? apTable + size : 0; last = entry; }

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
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

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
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

    // Q14: GetAt with the empty result set on both paths
    Entry* Lookup(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found;
        if (table)
            found = 0;
        else
            found = 0;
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
    bool Lookup(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = Lookup(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                Entry* entry = &table[lastFree = (lastFree - 1) & (size - 1)];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    bool FUN_140ccc850(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);
    bool FUN_140ccc9c0(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);

    template <class F>
    __forceinline bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
    {
        bool removed = false;
        if (table != 0) {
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
                                entry->~Entry();
                            } else {
                                entry->~Entry();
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

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
__forceinline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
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
                current->SetValue(value);
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        uint32_t mask = size - 1;
        Entry* fresh = 0;
        uint32_t fc = freeCount;
        if (fc) {
            do {
                lastFree = (lastFree - 1) & mask;
                Entry* cand = &table[lastFree];
                if (cand->IsEmpty())
                    fresh = cand;
            } while (!fresh);
            freeCount = fc - 1;
        }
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

// @f4-second-body 0x140ccc850
template <class Traits>
bool BSTScatterTableKernel<Traits>::FUN_140ccc850(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
{
    return SetAt(table, hash, key, value, functor);
}

// @f4-second-body 0x140ccc9c0
template <class Traits>
bool BSTScatterTableKernel<Traits>::FUN_140ccc9c0(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
{
    return SetAt(table, hash, key, value, functor);
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries, this->size, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }
    bool LookupImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::Lookup(this->entries, hash, key, value);
    }
    template <class F>
    __forceinline void ForEach(F& functor, const void* apOwner) const
    {
        iterator it = begin();
        typename Kernel::Entry* pTable = this->entries;
        uint32_t uiCount = this->size;
        typename Kernel::Entry* pEnd;
        // Q14: equal arms, kept for register allocation
        if (pTable) {
            if (apOwner)
                pEnd = pTable + uiCount;
            else
                pEnd = pTable + uiCount;
        } else
            pEnd = 0;
        for (; it.entry != pEnd; ++it)
            functor(it->first, it->second);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    __forceinline void SetAtRepeater(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::FUN_140ccc850(this->entries, hash, key, value, functor))
            FUN_140cd4080();
    }

    __forceinline void SetAtTransmitter(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::FUN_140ccc9c0(this->entries, hash, key, value, functor))
            FUN_140cd4190();
    }

    void FUN_140cd4080();
    void FUN_140cd4190();

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
    typedef typename TableType::iterator iterator;

    iterator begin() const { return table.begin(); }
    iterator end() const { return table.end(); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool Lookup(const K& key, V& value) const { return table.LookupImpl(key, value); }
    template <class F>
    __forceinline void ForEach(F& functor, const void* apOwner) const { table.ForEach(functor, apOwner); }
    __forceinline void SetAtRepeater(const K& key, const V& value) { table.SetAtRepeater(key, value); }
    __forceinline void SetAtTransmitter(const K& key, const V& value) { table.SetAtTransmitter(key, value); }

    uint64_t unk00;
    TableType table;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class F>
struct SetForEachConstShimFunctor {
    SetForEachConstShimFunctor(const F& functor) : pFunctor(&functor) {}

    const F* pFunctor;
};

// the walk over the repeater's transmitters: re-registers each of them
struct RegisterRepeatedLambda {
    TESObjectREFR& arTransmitterRef;
};

template <class K>
class BSTSet {
public:
    template <class F>
    void ForEach(const F& functor) const
    {
        SetForEachConstShimFunctor<F> shim(functor);
        table.FUN_140ccadc0(shim);
    }

    __forceinline bool Insert(const K& key) { table.SetAt(key, key); return true; }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    struct Table : BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
        void FUN_140ccadc0(SetForEachConstShimFunctor<RegisterRepeatedLambda>& shim) const;
    } table;
};

namespace A0xa30a2e76 {

struct RangeInfo {
    float fTransPosX;
    float fTransPosY;
    float fTransPosZ;
    float fRecvPosX;
    float fRecvPosY;
    float fRecvPosZ;
    void* pDeferredRequest;
    unsigned int uiTransSpace;
    unsigned int uiRecvSpace;
    float fDistance;
    float fStrength;
    float fTimeToUpdate;
    float fLastDistance;
    float fLastStrength;
    bool bInRange;
};

struct RepeaterData {
    BSTSet<ObjectRefHandle> kTransmitters;
    ~RepeaterData() {}
};

struct TransmitterData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float fMinRange;
    float fMaxRange;
    ObjectRefHandle hTransRef;
    ObjectRefHandle hSourceRef;
    float fFrequency;
    uint16_t usRefCount;
    bool bDetected;
};

struct ReceiverData {
    const RangeInfo& FUN_140cc3b60(ObjectRefHandle ahTransmitter, const RADIO_DATA& arData, ObjectRefHandle ahSource, RangeInfo* apInfo);
    void FUN_140cc38c0(float afFrequency);

    BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float fTunedFrequency;
    float fFrequency;
    uint64_t unk50;
    uint32_t unk58;
    bool bActive;
};


struct ReceiverUpdateFunctor {
    const ObjectRefHandle& hNewTrans;
    const RADIO_DATA* pRadioData;
    ObjectRefHandle hRepeat;
    float ffreq;
    __forceinline void operator()(const ObjectRefHandle& key, ReceiverData*& value) const
    {
        (void)key;
        ReceiverData* preceiver = value;
        if (preceiver->bActive) {
            float fdelta = preceiver->fFrequency - ffreq;
            float fdistance;
            // Q14: the arms of the tests below are equal; the split is kept for register allocation
            if ((__int64)preceiver < 0) {
                fdistance = fabsf(fdelta);
            } else {
                fdistance = fabsf(fdelta);
            }
            if (fdistance <= BGSAudio::QDefaultSpeedOfSound()) {
                if ((__int64)preceiver < 0) {
                    float fcurrent;
                    if (preceiver->fTunedFrequency == kInvalidFreq) {
                        if ((int)hRepeat.handle < 0) {
                            if (preceiver->bActive) {
                                fcurrent = FLT_MAX;
                            } else {
                                fcurrent = FLT_MAX;
                            }
                        } else {
                            if (preceiver->bActive) {
                                fcurrent = FLT_MAX;
                            } else {
                                fcurrent = FLT_MAX;
                            }
                        }
                    } else {
                        fcurrent = fabsf(preceiver->fFrequency - preceiver->fTunedFrequency);
                    }
                    if (fdistance < fcurrent) {
                        if ((int)hRepeat.handle < 0) {
                            if (preceiver->bActive) {
                                if (preceiver->FUN_140cc3b60(hNewTrans, *pRadioData, hRepeat, 0).bInRange)
                                    preceiver->FUN_140cc38c0(ffreq);
                            } else {
                                if (preceiver->FUN_140cc3b60(hNewTrans, *pRadioData, hRepeat, 0).bInRange)
                                    preceiver->FUN_140cc38c0(ffreq);
                            }
                        } else {
                            if (preceiver->FUN_140cc3b60(hNewTrans, *pRadioData, hRepeat, 0).bInRange)
                                preceiver->FUN_140cc38c0(ffreq);
                        }
                    }
                } else {
                    float fcurrent;
                    if (preceiver->fTunedFrequency == kInvalidFreq) {
                        fcurrent = FLT_MAX;
                    } else {
                        fcurrent = fabsf(preceiver->fFrequency - preceiver->fTunedFrequency);
                    }
                    if (fdistance < fcurrent) {
                        if ((int)hRepeat.handle < 0) {
                            if (preceiver->FUN_140cc3b60(hNewTrans, *pRadioData, hRepeat, 0).bInRange)
                                preceiver->FUN_140cc38c0(ffreq);
                        } else {
                            if (preceiver->FUN_140cc3b60(hNewTrans, *pRadioData, hRepeat, 0).bInRange)
                                preceiver->FUN_140cc38c0(ffreq);
                        }
                    }
                }
            }
        }
    }
};

template <class T, unsigned int N>
struct StaticObjectCache {
    T* FUN_140cd0480();
    T* FUN_140cd0670();
};

}

using namespace A0xa30a2e76;

extern BSTHashMap<ObjectRefHandle, TransmitterData*, BSTDefaultScatterTable> DAT_1437895d0; // TransmitterMap
extern BSTHashMap<ObjectRefHandle, ReceiverData*, BSTDefaultScatterTable> DAT_143789600; // ReceiverMap
extern BSTHashMap<ObjectRefHandle, RepeaterData*, BSTDefaultScatterTable> DAT_143789660; // RepeaterMap
extern ReceiverData* DAT_145a6be30; // pPipboyReceiver
extern StaticObjectCache<TransmitterData, 64> DAT_145a6be60; // TransmitterDataCache
extern BSReadWriteLock DAT_145a6d678; // RadioStateLock
extern StaticObjectCache<RepeaterData, 16> DAT_145a72ec0; // RepeaterDataCache

// src: PC_PDB_2019 0x140cc7010
void RegisterRadioTransmitterImpl(TESObjectREFR& arTransmitterRef, unsigned int auiQuestID, TESObjectREFR* apTransmitterToRepeat, bool aUpdateReceivers)
{
    AutoMemContext kContext(0x2f);
    RADIO_DATA radioData;
    if (!arTransmitterRef.GetTransmitterData(radioData))
        return;
    if (apTransmitterToRepeat && !apTransmitterToRepeat->spExtraList.pPtr->HasType(0x64))
        return;
    if (!(radioData.fFrequency > 0.0f))
        return;

    ObjectRefHandle hnewTransRef = arTransmitterRef.GetHandle();
    BSUntypedPointerHandle<21, 5> hrepeatRef = apTransmitterToRepeat ? apTransmitterToRepeat->GetHandle() : BSUntypedPointerHandle<21, 5>::hNull;
    BSAutoWriteLock kLocker(DAT_145a6d678);
    if (apTransmitterToRepeat) {
        {
          RepeaterData* pnewRepeaterData;
          if (!DAT_143789660.GetAt(hrepeatRef, pnewRepeaterData)) {
              pnewRepeaterData = DAT_145a72ec0.FUN_140cd0480();
              DAT_143789660.SetAtRepeater(hrepeatRef, pnewRepeaterData);
          }
          pnewRepeaterData->kTransmitters.Insert(hnewTransRef);
        }
        TransmitterData* prepeatTransData;
        if (!DAT_1437895d0.GetAt(hrepeatRef, prepeatTransData))
            return;
    }

    const float ffrequency = radioData.fFrequency;
    TransmitterData* pnewTransData = 0;
    DAT_1437895d0.GetAt(hnewTransRef, pnewTransData);
    if (pnewTransData) {
        if (pnewTransData->hSourceRef.handle && pnewTransData->hSourceRef != hrepeatRef) {
            RepeaterData* poldRepeaterData;
            if (DAT_143789660.GetAt(pnewTransData->hSourceRef, poldRepeaterData))
                poldRepeaterData->kTransmitters.RemoveAt(hnewTransRef);
        }
    } else {
        pnewTransData = DAT_145a6be60.FUN_140cd0670();
        pnewTransData->hTransRef = hnewTransRef;
        pnewTransData->fFrequency = ffrequency;
        DAT_1437895d0.SetAtTransmitter(hnewTransRef, pnewTransData);
    }
    pnewTransData->hSourceRef = hrepeatRef;
    // Q14: equal arms, kept for register allocation
    if ((int)hrepeatRef.handle < 0)
        pnewTransData->usRefCount = apTransmitterToRepeat ? 1 : pnewTransData->usRefCount + 1;
    else
        pnewTransData->usRefCount = apTransmitterToRepeat ? 1 : pnewTransData->usRefCount + 1;

    RepeaterData* prepeaterData;
    if (DAT_143789660.Lookup(hnewTransRef, prepeaterData)) {
        RegisterRepeatedLambda kRegister = { arTransmitterRef };
        prepeaterData->kTransmitters.ForEach(kRegister);
    } else if (apTransmitterToRepeat && DAT_145a6be30) {
        RangeInfo* pinfo;
        if (DAT_145a6be30->RangeMap.GetAt(hrepeatRef, pinfo)) {
            pinfo->fTimeToUpdate = 0.0f;
            pinfo->uiTransSpace = 0;
        }
    }

    if (aUpdateReceivers) {
        ReceiverUpdateFunctor kUpdate = { hnewTransRef, &radioData, hrepeatRef, ffrequency };
        DAT_143789600.ForEach(kUpdate, apTransmitterToRepeat);
    }
}

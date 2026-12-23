// src/f4staging/f4blk_140cc0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140cc4510
namespace f4m_140cc4510 {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const char* GetDisplayFullName();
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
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

struct BSTSetKeyValuePolicy {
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
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<float> {
    static bool Equal(const float& left, const float& right) { return left == right; }
    static unsigned int Hash(const float& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned int*>(&key), 0);
        return hash;
    }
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

// @f4-second-body 0x140ccc2d0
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
            Rehash();
    }

    bool Insert(const typename Kernel::Key& key) { return SetAtIfNotPresentImpl(key, key); }

protected:
    bool SetAtIfNotPresentImpl(const typename Kernel::Key& key, const typename Kernel::Value& value);

private:
    void Rehash();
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

template <class K>
class BSTSet {
public:
    bool Insert(const K& key) { return table.Insert(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SendHUDMessage {
void ShowRadioMessage(const char* apMessage);
}

namespace RadioManager {
struct PipboyFrequencyDetectionEvent {
    float fFrequency;
    bool bDetected;
};

struct PipboyTransmitterDetectionEvent {
    TESObjectREFR* pTransmitter;
    bool bDetected;
};

void EnablePlayerRadio(bool abEnable, bool abAuto);
}

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    ObjectRefHandle hTransRef;
    ObjectRefHandle hSourceRef;
    float fFrequency;
    uint8_t unk3c[2];
    bool bDetected;
};

struct ReceiverData {
    uint8_t unk00[0x4c];
    float fFrequency;
    uint8_t unk50[0x0c];
    bool bUnk5c;
};
}

extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioStationDefaultName;

extern BSTHashMap<float, int, BSTDefaultScatterTable> DAT_143789630; // detected frequency counts
extern BSTSet<float> DAT_143789690; // detected frequencies
extern bool DAT_1437894e8; // bFirstUpdate
extern A0xa30a2e76::ReceiverData* DAT_145a6be30; // pPipboyReceiver
extern bool DAT_145a6be3c; // LastDeactivateWasAuto
extern BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent> DAT_145a731d0; // PipboyFrequencyDetectionEventSource
extern BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent> DAT_145a73230; // PipboyTransmitterDetectionEventSource

namespace {

bool FUN_140cc5ea0(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource); // IsAnyOtherDetected

// src: PC_PDB_2019 0x140cc4510
void AddDetectedTransmitter(const A0xa30a2e76::TransmitterData& arTransData)
{
    NiPointer<TESObjectREFR> sptransRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arTransData.hTransRef, sptransRef);
    NiPointer<TESObjectREFR> spsourceRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arTransData.hSourceRef, spsourceRef);

    int itransCount = 0;
    if (!DAT_143789630.GetAt(arTransData.fFrequency, itransCount) || !itransCount) {
        TESObjectREFR* pref = arTransData.hSourceRef.handle ? spsourceRef : sptransRef;
        if (!DAT_1437894e8) {
            const char* pname = 0;
            if (pref)
                pname = pref->GetDisplayFullName();
            if (!pname || !*pname)
                pname = sRadioStationDefaultName.uValue.str;
            char buffer[1024];
            BSsprintf(buffer, 1024, sRadioStationDiscovered.uValue.str, pname);
            SendHUDMessage::ShowRadioMessage(buffer);
        }
        DAT_143789690.Insert(arTransData.fFrequency);
        RadioManager::PipboyFrequencyDetectionEvent frequencyEvent = { arTransData.fFrequency, true };
        DAT_145a731d0.Notify(frequencyEvent);
        if (DAT_145a6be3c && DAT_145a6be30 && !DAT_145a6be30->bUnk5c && DAT_145a6be30->fFrequency == arTransData.fFrequency)
            RadioManager::EnablePlayerRadio(true, true);
    }
    ++itransCount;
    DAT_143789630.SetAt(arTransData.fFrequency, itransCount);

    if (sptransRef) {
        RadioManager::PipboyTransmitterDetectionEvent transEvent = { sptransRef, true };
        DAT_145a73230.Notify(transEvent);
    }
    if (spsourceRef) {
        if (!FUN_140cc5ea0(arTransData.hTransRef, arTransData.hSourceRef)) {
            RadioManager::PipboyTransmitterDetectionEvent sourceEvent = { spsourceRef, false };
            DAT_145a73230.Notify(sourceEvent);
        }
    }
}

}
}   // namespace f4m_140cc4510

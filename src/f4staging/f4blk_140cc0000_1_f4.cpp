// src/f4staging/f4blk_140cc0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140cc10d0
namespace f4m_140cc10d0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSReadWriteLock {
public:
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145a6d678;
void FUN_141b109b0(BSReadWriteLock *);
void FUN_141b107a0(unsigned *, unsigned, unsigned);
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { FUN_141b109b0(lock); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
class TESObjectREFR;
struct ReferenceHandle {
  unsigned value;
};
ReferenceHandle *FUN_140411410(TESObjectREFR *, ReferenceHandle *);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
  } storage;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
  }
  bool get(const unsigned &key, unsigned hash, T &out) const {
    Entry *found = 0;
    if (storage.entries) {
      Entry *e = &storage.entries[hash & (storage.capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != storage.sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  void erase(const unsigned &key, unsigned hash) {
    if (storage.entries) {
      Entry *cursor = storage.entries + (hash & (storage.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {

            Entry *next = cursor->next;
            if (next == storage.sentinel) {
              if (previous)
                previous->next = storage.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }

            ++storage.freeCount;
            return;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != storage.sentinel);
      }
    }
  }
};

struct TransmitterData {
  char stationData[0x34];
  unsigned parentHandle;
  float frequency;
  unsigned short users;
  bool detected;
};
struct RadioState {
  char stationData[0x20];
  unsigned current;
  char playbackData[12];
  unsigned queued;
};
struct Station {
  RadioMap<unsigned> transmitters;
};
struct UnregisterChild {
  int operator()(const ReferenceHandle &) const;
};
template <class F> struct RemoveVisitor {
  const F &callback;
};
struct FrequencyVisitor {
  const float &frequency;
  FrequencyVisitor(const float &f) : frequency(f) {}
};
struct TransmitterCache;
struct FrequencyMap;
extern RadioMap<TransmitterData *> DAT_1437895d0;
extern RadioMap<Station *> DAT_143789660;
extern RadioMap<RadioState *> *DAT_145a6be30;
extern TransmitterCache DAT_145a6be60;
extern FrequencyMap DAT_143789608;
void FUN_140ccad10(RadioMap<unsigned>::Storage *,
                   const RemoveVisitor<UnregisterChild> &);
template <class F> void ForEachChild(Station &station, const F &f) {
  RemoveVisitor<F> visit = {f};
  FUN_140ccad10(&station.transmitters.storage, visit);
}
void FUN_140cc60a0(const TransmitterData &);
void FUN_140cd4720(TransmitterCache *, TransmitterData *);
void FUN_140cc9e10(FrequencyMap *, const FrequencyVisitor &);
namespace RadioManager {
// src: PC_PDB_2019 0x140cc10d0
void UnregisterRadioTransmitter(TESObjectREFR &arTransmitterRef,
                                unsigned auiQuestID) {
  MemoryContext context(47);
  ReferenceHandle htransRef;
  FUN_140411410(&arTransmitterRef, &htransRef);
  {
    WriteGuard guard(DAT_145a6d678);
    TransmitterData *data;
    if (DAT_1437895d0.get(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value), data) &&
        --data->users == 0) {
      float foldTransFreq = data->frequency;
      Station *station;
      if (DAT_143789660.get(htransRef.value,
                            RadioMap<unsigned>::Hash(htransRef.value),
                            station)) {
        ForEachChild(*station, UnregisterChild());
      } else if (data->parentHandle &&
                 DAT_143789660.get(data->parentHandle,
                                   RadioMap<unsigned>::Hash(data->parentHandle),
                                   station)) {
        RadioMap<unsigned> &table = station->transmitters;

        unsigned hash = RadioMap<unsigned>::Hash(htransRef.value);
        if (table.storage.entries) {
          RadioMap<unsigned>::Entry *cursor =
              table.storage.entries + (hash & (table.storage.capacity - 1));
          if (cursor->next) {
            RadioMap<unsigned>::Entry *previous = 0;
            do {
              if (cursor->key == htransRef.value) {

                RadioMap<unsigned>::Entry *next = cursor->next;
                if (next == table.storage.sentinel) {
                  if (previous)
                    previous->next = table.storage.sentinel;
                  cursor->next = 0;
                } else {
                  cursor->next = 0;
                  memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                  next->next = 0;
                }

                ++table.storage.freeCount;
                break;
              }
              previous = cursor;
              cursor = cursor->next;
            } while (cursor != table.storage.sentinel);
          }
        }
        RadioState *state;
        RadioMap<RadioState *> *radio = DAT_145a6be30;
        if (radio &&
            radio->get(data->parentHandle,
                       RadioMap<unsigned>::Hash(data->parentHandle), state)) {
          state->queued = 0;
          state->current = 0;
        }
      }
      if (data->detected)
        FUN_140cc60a0(*data);
      DAT_1437895d0.erase(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value));
      FUN_140cd4720(&DAT_145a6be60, data);
      FUN_140cc9e10(&DAT_143789608, FrequencyVisitor(foldTransFreq));
    }
  }
}
} // namespace RadioManager
}   // namespace f4m_140cc10d0

// @f4 0x140cc14c0
namespace f4m_140cc14c0 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes)
class BSSoundHandle
{
public:
    bool Release(bool abUnknown);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool FUN_141ac81f0(BSSoundHandle* apHandle);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    // BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> (pdb name; the symbol map binds only its address).
    bool FUN_140ccc6e0(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
                       NoOpPreviousValueFunctor& arFunctor);
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
               NoOpPreviousValueFunctor& arFunctor)
    {
        return FUN_140ccc6e0(apTable, auiHash, aKey, aValue, arFunctor);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = kernel_type::GetAt(pTable, uiHash, aKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    entry_type* Find(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        return kernel_type::GetAt(pTable, uiHash, aKey);
    }

    void SetAt(const key_type& aKey, value_type aValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey.uiHandle, 0);
        const unsigned int uiHash = uiCRC;
        typename kernel_type::NoOpPreviousValueFunctor kFunctor;

        while (!kernel_type::SetAt(pTable, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    // BSTScatterTableBase<...>::Rehash (pdb name; the symbol map binds only its address).
    void FUN_140cd3f70();
    void Rehash() { FUN_140cd3f70(); }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

class BGSSoundOutput;

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abUnknown);
};

namespace TESObjectACTIDefs
{
    // src: PC_PDB_2019 (struct TESObjectACTIDefs::RadioReceiverData, 24 bytes)
    struct RadioReceiverData
    {
        BGSSoundOutput* pOutputOverride;
        float fFrequency;
        float fVolume;
        bool bActive;
        bool NoStatic;
    };
}

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        BSPointerHandle<TESObjectREFR> hReceiver;
        BGSSoundOutput* pOutput;
        uint64_t uiUnknown48;  // meaning unknown
        float fVolume;
        uint32_t uiUnknown54;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
        bool bNoStatic;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* FUN_140cd0320();
        T* Acquire() { return FUN_140cd0320(); }
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void FUN_140cc38c0(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::SetCurrFreq
void FUN_140cc3980(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void FUN_140cc3a00(ReceiverData* apReceiver);
// BGSAudio::QWorldRadioOutputModel
BGSSoundOutput* FUN_14082fe20();

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock DAT_145a6d678;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> DAT_143789608;
extern StaticObjectCache<ReceiverData, 64> DAT_145a716b0;   // ReceiverDataCache

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData);
}

// src: PC_PDB_2019 0x140cc14c0
void RadioManager::RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverHandle hreceiver = arReceiver.GetHandle();
    bool bWasActive = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(DAT_145a6d678);

    ReceiverData* preceiverData = 0;
    BSTDefaultScatterTable<ReceiverHandle, ReceiverData*>::entry_type* pEntry = DAT_143789608.Find(hreceiver);
    if (pEntry)
        preceiverData = pEntry->value;
    if (pEntry && preceiverData)
    {

        bWasActive = preceiverData->bActive;
    }
    else
    {
        preceiverData = DAT_145a716b0.Acquire();
        preceiverData->hReceiver = hreceiver;
        DAT_143789608.SetAt(hreceiver, preceiverData);
    }

    FUN_140cc3980(preceiverData, arReceiverData.fFrequency);
    preceiverData->fVolume = arReceiverData.fVolume;
    preceiverData->bActive = arReceiverData.bActive;
    preceiverData->bNoStatic = arReceiverData.NoStatic;
    preceiverData->pOutput = arReceiverData.pOutputOverride ? arReceiverData.pOutputOverride : FUN_14082fe20();
    BGSOpenCloseForm::SetOpenState(&arReceiver, arReceiverData.bActive, true);

    if (arReceiverData.bActive)
    {
        FUN_140cc3a00(preceiverData);
    }
    else if (bWasActive)
    {
        if (FUN_141ac81f0(&preceiverData->staticSound))
            preceiverData->staticSound.Release(false);
        FUN_140cc38c0(preceiverData, 0.0f);
    }
}
}   // namespace f4m_140cc14c0

// @f4 0x140cc1720
namespace f4m_140cc1720 {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned QHandle() const { return value; }

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
extern "C" BSReadWriteLock DAT_145a6d678;

struct ReceiverData;
class ReceiverPool;
extern "C" ReceiverPool DAT_145a716b0;
extern "C" void FUN_140cc4b40(ReceiverData* receiver, bool releaseSound);
extern "C" void FUN_140cd4490(ReceiverPool* pool, ReceiverData* receiver);

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

struct ReceiverEntry {
    ObjectRefHandle key;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;

    bool Remove(const ObjectRefHandle& handle, ReceiverData*& value) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.QHandle(), 0);
        if (!entries)
            return false;

        ReceiverEntry* entry = &entries[crc & (size - 1)];
        if (!entry->next)
            return false;

        ReceiverEntry* previous = nullptr;
        do {
            if (entry->key.QHandle() == handle.QHandle()) {
                value = entry->value;
                ReceiverEntry* next = entry->next;
                if (next == terminator) {
                    if (previous)
                        previous->next = terminator;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return true;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != terminator);
        return false;
    }
};
extern "C" ReceiverTable DAT_143789608;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc1720
void UnregisterRadioReceiver(TESObjectREFR& receiverRef) {
    AutoMemContext memoryContext(kRadioContext);
    const ObjectRefHandle handle = receiverRef.GetHandle();
    DAT_145a6d678.LockForWrite();
    ReceiverData* receiver;
    if (DAT_143789608.Remove(handle, receiver)) {
        FUN_140cc4b40(receiver, true);
        FUN_140cd4490(&DAT_145a716b0, receiver);
    }
    DAT_145a6d678.UnlockWrite();
}
}
}   // namespace f4m_140cc1720

// @f4 0x140cc1b90
namespace f4m_140cc1b90 {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSIMusicType {
public:
    virtual ~BSIMusicType();
};

class TESForm {
public:
    virtual ~TESForm();

private:
    char formData[0x18];
};

class BGSMusicType : public TESForm, public BSIMusicType {};

struct BSMusicEvent {
    enum Action { Add, Remove };

    BSMusicEvent(const BSIMusicType* type, const char* eventName) : musicType(type), name(eventName) {}
    void Send() const { ProcessEvent(*this); }

    const BSIMusicType* musicType;
    Action action;
    const char* name;

    static void ProcessEvent(const BSMusicEvent& event);
};

struct ReceiverData {
    char tuningState[0x5c];
    bool active;
};

namespace BGSAudio {
BGSMusicType* QRadioMusicTypeOverride();
}

namespace UIUtils {
void PlayMenuSound(const char* name);
}

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

namespace RadioManager {
struct PipboyRadioTuningEvent {
    float frequency;
    bool scanning;
};

bool SetReceiverActive(ObjectRefHandle receiver, bool active);
float QCurrentPlayerFreq();
void EnablePlayerRadio(bool enable, bool playMenuSound);
}

extern "C" BSReadWriteLock DAT_145a6d678;
extern "C" ReceiverData* DAT_145a6be30;
extern "C" bool DAT_145a6be3c;
extern "C" TESObjectREFR* DAT_145aa4388;
extern "C" BSTEventSource<RadioManager::PipboyRadioTuningEvent> DAT_145a73290;
extern "C" const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x140cc1b90
void RadioManager::EnablePlayerRadio(bool enable, bool playMenuSound)
{
    AutoMemContext memoryContext(kRadioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(DAT_145a6d678);
    if (DAT_145a6be30 && DAT_145a6be30->active != enable) {
        SetReceiverActive(DAT_145aa4388->GetHandle(), enable);
        if (playMenuSound)
            UIUtils::PlayMenuSound(enable ? "UIPipboyRadioOn" : "UIPipboyRadioOff");

        BSMusicEvent musicEvent(BGSAudio::QRadioMusicTypeOverride(), DAT_142c4bb83);
        if (enable) {
            musicEvent.action = BSMusicEvent::Add;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { QCurrentPlayerFreq(), false };
            DAT_145a73290.Notify(tuningEvent);
        } else {
            musicEvent.action = BSMusicEvent::Remove;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { 0.0f, false };
            DAT_145a73290.Notify(tuningEvent);
            DAT_145a6be3c = false;
        }
    }
}
}   // namespace f4m_140cc1b90

// @f4 0x140cc1d40
namespace f4m_140cc1d40 {
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& o) : H(o) {}
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    volatile long data[2];
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int start);
}

struct RangeInfo_140cc1d40
{
    char pad[0x34];
    float fRange;
};

struct RangeEntry_140cc1d40
{
    uint32_t key;
    RangeInfo_140cc1d40* value;
    RangeEntry_140cc1d40* next;
};

struct RangeMap_140cc1d40
{
    char pad0[0xc];
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    RangeEntry_140cc1d40* sentinel;
    void* alloc;
    RangeEntry_140cc1d40* entries;

    __forceinline RangeEntry_140cc1d40* Find(const uint32_t& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        RangeEntry_140cc1d40* pResult = 0;
        if (entries)
        {
            RangeEntry_140cc1d40* e = &entries[crc & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                    {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct ReadGuard_140cc1d40
{
    BSReadWriteLock* lock;
    __forceinline ReadGuard_140cc1d40(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    __forceinline ~ReadGuard_140cc1d40() { lock->UnlockRead(); }
};

struct RangeIter_140cc1d40
{
    RangeEntry_140cc1d40* p;
    __forceinline RangeIter_140cc1d40(RangeEntry_140cc1d40* e) : p(e) {}
};

extern BSReadWriteLock DAT_145a6d678;
extern RangeMap_140cc1d40* DAT_145a6be30;
extern const float DAT_142c48d68;

namespace RadioManager
{
    float GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef);
}

// src: PC_PDB_2019 0x140cc1d40
float RadioManager::GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef)
{
    ReadGuard_140cc1d40 guard(&DAT_145a6d678);
    RangeMap_140cc1d40* map = DAT_145a6be30;
    float fDistance = DAT_142c48d68;
    if (map)
    {
        RangeIter_140cc1d40 it(map->Find(aTransmitterRef.iBits));
        bool bFound = it.p != 0;
        if (bFound)
            if (bFound) fDistance = it.p->value->fRange;
    }
    return fDistance;
}
}   // namespace f4m_140cc1d40

// src/f4staging/f4blk_140cc0000_1_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140cc1e00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140cc1e00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern BSReadWriteLock DAT_145a6d678;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForWrite(); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The member writes its result through a second argument after the reference.
extern ReferenceHandle *FUN_140411410(TESObjectREFR *self, ReferenceHandle *result);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    void init(const unsigned &id, T const &data, Entry *chain) {
      key = id;
      value = data;
      next = chain;
    }
    bool matches(const unsigned &value) const { return key == value; }
  };
  char allocator[8];
  struct NoOpPreviousValueHandler {};
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline Entry *find(const unsigned &key) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
      Entry *found = 0;
      if (entries) {
        Entry *e = &entries[hash & (capacity - 1)];
        if (e && e->next) {
          do {
            if (e->matches(key)) {
              found = e;
              break;
            }
            e = e->next;
          } while (e && e != sentinel);
        }
      }
      return found;
    }
    __forceinline bool get(const unsigned &key, T &out) const {
      Entry *found = find(key);
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  } storage;
  static unsigned Hash(const unsigned &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
};

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  void *vtable;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle {
public:
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
class SceneChannel : public RadioMap<SoundPair> {
public:
  unsigned current, soundID;
  float remaining;
  bool active;
};
struct TransmitterData {
  RadioMap<SceneChannel *> channels;
};
struct BSISoundOutputModel {
  void *vtable;
};
struct BSISoundCategory {
  void *vtable;
};
struct BGSSoundOutput : TESForm, BSISoundOutputModel {};
struct CategoryForm : TESForm {
  char categoryData[0x10];
};
struct BGSSoundCategory : CategoryForm, BSISoundCategory {};
struct Receiver {
  char stationData[0x38];
  ReferenceHandle handle;
  BGSSoundOutput *output;
};
extern Receiver *DAT_145a6be30;
extern RadioMap<TransmitterData *> DAT_1437895d0;
extern RadioMap<Receiver *> DAT_143789600;
extern char DAT_145a6ce70[];
extern SceneChannel *FUN_140cd0560(void *);
typedef RadioMap<SceneChannel *> ChannelMap;
typedef ChannelMap::Entry ChannelEntry;
extern ChannelEntry *FUN_140cd1ea0(ChannelMap::Storage *, ChannelEntry *);
// Both table operations receive the storage object in the first argument.
// @f4-second-body 0x140ccc160
bool FUN_140ccc160(ChannelMap::Storage *self, ChannelEntry *apTable, unsigned auiHashValue,
                   const unsigned &aKey, SceneChannel *const &aValue,
                   ChannelMap::NoOpPreviousValueHandler &arPreviousValueHandler) {
  bool inserted = false;
  if (apTable) {
    ChannelEntry *slot = apTable + (size_t(auiHashValue) & (self->capacity - 1));
    if (!slot->next) {
      slot->init(aKey, aValue, self->sentinel);
      --self->freeCount;
      inserted = true;
    } else {
      ChannelEntry *e = slot;
      do {
        if (e->key == aKey) {
          e->value = aValue;
          inserted = true;
          break;
        }
        e = e->next;
      } while (e != self->sentinel);
      if (!inserted) {
        ChannelEntry *fresh = FUN_140cd1ea0(self, apTable);
        if (fresh) {
          unsigned hash = ChannelMap::Hash(slot->key);
          ChannelEntry *home = apTable + (size_t(hash) & (self->capacity - 1));
          if (slot == home) {
            fresh->init(aKey, aValue, slot->next);
            slot->next = fresh;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
            home->next = fresh;
            slot->init(aKey, aValue, self->sentinel);
          }
          inserted = true;
        }
      }
    }
  }
  return inserted;
}

extern void FUN_140cd3b30(RadioMap<SceneChannel *>::Storage *);
extern bool FUN_140cccb30(RadioMap<SoundPair>::Storage *,
                          RadioMap<SoundPair>::Entry *, unsigned,
                          const ReferenceHandle &, const SoundPair &,
                          RadioMap<SoundPair>::NoOpPreviousValueHandler &);
extern void FUN_140cd42a0(RadioMap<SoundPair>::Storage *);
extern unsigned FUN_141ac81f0(const BSSoundHandle *);
extern unsigned short FUN_14082fa80();
extern bool FUN_141ac8a60(BSSoundHandle *, unsigned short);
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
extern BSAudio &FUN_141ac9a70();
extern bool FUN_141aca5d0(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor &, float, unsigned,
                          BSISoundDescriptor::ExtraResolutionData *);
extern void FUN_141aca860(BSAudioManager *, BSSoundHandle &, BSSoundHandle &,
                          unsigned);
// The receiver argument is passed indirectly using a fresh handle copy.
extern void FUN_140cc4880(BSSoundHandle &, const ReferenceHandle &);
extern BGSSoundCategory *FUN_14082fb30();
extern BGSSoundCategory *FUN_14082fb50();
extern void FUN_141ac8360(BSSoundHandle *, const BSISoundOutputModel *);
extern void FUN_141ac8310(BSSoundHandle *, const BSISoundCategory *,
                          unsigned short);
extern bool FUN_141ac8040(BSSoundHandle *);
struct ReceiverArray : BSScrapArrayAllocator, BSTArrayBase {
  explicit ReceiverArray(unsigned n) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, n, sizeof(Receiver *));
  }
  ~ReceiverArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  struct Iterator {
    Receiver **p;
    Iterator(Receiver **at) : p(at) {}
    Receiver *const &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Receiver **buffer() const { return static_cast<Receiver **>(data); }
  Iterator begin() const {
    return Iterator(size == 0 ? nullptr : buffer());
  }
  Iterator end() const {
    return Iterator(size == 0 ? nullptr : buffer() + size);
  }
};
struct CollectReceivers {
  TransmitterData *transmitter;
  ReceiverArray &active;
};
extern void FUN_140cca770(void *, const CollectReceivers &);

namespace RadioManager {
static __forceinline void Set(RadioMap<SoundPair>::Storage &table,
                       const ReferenceHandle &key, SoundPair const &value) {
  RadioMap<SoundPair>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SoundPair>::Hash(key.iBits);
  while (!FUN_140cccb30(&table, table.entries, hash, key, value, previous))
    FUN_140cd42a0(&table);
}

static __forceinline void Set(RadioMap<SceneChannel *>::Storage &table,
                       const unsigned &key, SceneChannel *value) {
  RadioMap<SceneChannel *>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SceneChannel *>::Hash(key);
  while (!FUN_140ccc160(&table, table.entries, hash, key, value, previous))
    FUN_140cd3b30(&table);
}

// src: PC_PDB_2019 0x140cc1e00
unsigned RadioSound(unsigned auiSceneID, TESObjectREFR &arTransmitterRef,
                    BGSSoundDescriptorForm &arSound, float afDurationRemaining) {
  unsigned result = ~0u;
  MemoryContext context(47);
  WriteGuard guard(DAT_145a6d678);
  ReceiverArray activeReceiversA(DAT_143789600.storage.capacity -
                                 DAT_143789600.storage.freeCount);
  ReferenceHandle htransRef;
  FUN_140411410(&arTransmitterRef, &htransRef);
  TransmitterData *transmitter;
  if (!DAT_1437895d0.storage.get(htransRef.iBits, transmitter))
    return result;
  {
    CollectReceivers collect = {transmitter, activeReceiversA};
    FUN_140cca770(&DAT_143789600.storage, collect);
  }
  if (activeReceiversA.size > 0u) {
    SceneChannel *pchannel;
    RadioMap<SceneChannel *>::Storage &channels = transmitter->channels.storage;
    bool present;
    {
      auto *entry = channels.find(auiSceneID);
      present = entry != 0;
      if (present)
        pchannel = entry->value;
    }
    if (!present) {
      pchannel = FUN_140cd0560(DAT_145a6ce70);
      Set(channels, auiSceneID, pchannel);
    }
    BSSoundHandle hfirstOne;
    for (Receiver *const &receiver : activeReceiversA) {
      SoundPair receiverHandles;
      RadioMap<SoundPair>::Entry *entry =
          pchannel->storage.find(receiver->handle.iBits);
      if (entry)
        receiverHandles = entry->value;
      if (static_cast<unsigned char>(FUN_141ac81f0(&receiverHandles.second)))
        FUN_141ac8a60(&receiverHandles.second, FUN_14082fa80());
      if (hfirstOne.instance == ~0u) {
        FUN_141aca5d0(&FUN_141ac9a70(), receiverHandles.second, arSound,
                      0.0f, 0x8090, 0);
        hfirstOne = receiverHandles.second;
        pchannel->current = receiver->handle.iBits;
      } else
        FUN_141aca860(&FUN_141ac9a70(), receiverHandles.second, hfirstOne,
                      0x8090);
      if (receiver != DAT_145a6be30)
        FUN_140cc4880(receiverHandles.second, ReferenceHandle(receiver->handle));
      FUN_141ac8360(&receiverHandles.second, receiver->output);
      BGSSoundCategory *category =
          receiver == DAT_145a6be30 ? FUN_14082fb30() : FUN_14082fb50();
      FUN_141ac8310(&receiverHandles.second, category, 0);
      FUN_141ac8040(&receiverHandles.second);
      Set(pchannel->storage, receiver->handle, receiverHandles);
    }
    pchannel->active = true;
    pchannel->remaining = afDurationRemaining > 0 ? afDurationRemaining : 0;
    pchannel->soundID = result = arSound.iFormID;
  }
  return result;
}
} // namespace RadioManager
}   // namespace f4m_140cc1e00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

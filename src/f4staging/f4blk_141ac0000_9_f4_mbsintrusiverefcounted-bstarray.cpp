// src/f4staging/f4blk_141ac0000_9_f4_mbsintrusiverefcounted-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141ac96b0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ac96b0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSGameSound;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct SyncedSeekInfo : BSIntrusiveRefCounted {
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  BSTArray<unsigned, BSTArrayHeapAllocator> soundIDs;
  ~SyncedSeekInfo() {
    if (soundIDs.data) {
      soundIDs.Deallocate();
      soundIDs.size = 0;
    }
  }
};

struct SyncedSeekPtr {
  SyncedSeekInfo *ptr;
};

template <class T> struct SoundIndex {
  struct Entry {
    unsigned key;
    T *value;
    Entry *next;
  };
  unsigned allocatorState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *find(const unsigned &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *e = 0;
    if (entries) {
      Entry *p = entries + ((capacity - 1) & hash);
      if (p && p->next) {
        do {
          if (p->key == key) {
            e = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return e;
  }
  bool get(const unsigned &key, T *&out) const {
    Entry *e = find(key);
    bool found = e != 0;
    if (!found)
      return false;
    out = e->value;
    return found;
  }
};
extern SoundIndex<SyncedSeekInfo> DAT_143841b58;
struct SoundGroup;
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  void *pMessages[2], *pFreeMessages, *pGarbageMessages;
  struct {
    void *tableTraits;
    SoundIndex<BSGameSound> table;
  } SoundMap;
  class SyncedPlaybackManager {
    BSTArray<SoundGroup *, BSTArrayHeapAllocator> SyncFamilies;
    BSGameSound *GetSoundForID(unsigned auiSoundID);
  public:
    bool HandleSeek(BSGameSound &arSound, unsigned auiSeekMS);
  };
};
class BSGameSound {
public:
  struct Methods {
    void *soundOperations[15];
    void (*seek)(BSGameSound *, unsigned);
    void (*pause)(BSGameSound *);
  } *methods;
  char properties[0x88];
  unsigned soundID;
};
struct SoundGroup {
  unsigned capacity;
  union Buffer {
    unsigned inlineIDs[2];
    unsigned *heapIDs;
  } data;
  unsigned count;
};
struct FindGroup {
  SoundGroup *&result;
  unsigned id;
};
extern void FUN_141ad7260(void *, FindGroup *);
extern SyncedSeekInfo *FUN_141add440(void *, unsigned);
// The insertion call passes the table and the empty previous-value handler by address.
extern bool FUN_141ada0b0(void *, void *, unsigned, const unsigned &, const SyncedSeekPtr &,
                          void *);
extern void FUN_141ae6cb0(void *);
extern BSAudioManager *DAT_145b0d208;

// src: PC_PDB_2019 0x141ac96b0
bool BSAudioManager::SyncedPlaybackManager::HandleSeek(BSGameSound &arSound,
                                                       unsigned auiSeekMS) {
  SoundGroup *group = 0;
  FindGroup find = {group, arSound.soundID};
  FUN_141ad7260(&SyncFamilies, &find);
  SoundGroup *active = group;
  if (active) {
    const SoundGroup::Buffer &buffer = active->data;
    unsigned uibossID = (active->capacity & 0x80000000 ? buffer.inlineIDs : buffer.heapIDs)[0];
    unsigned bossKey = uibossID;
    BSGameSound *boss = GetSoundForID(bossKey);
    SyncedSeekPtr info;
    SyncedSeekPtr held;
    info.ptr = held.ptr = 0;
    const unsigned &count = active->count;
    if (count > 1) {
      SyncedSeekInfo *value = 0;
      if (DAT_143841b58.get(bossKey, value)) {
        if (value) {
          held.ptr = value;
          held.ptr->IncRef();
          active = group;
          info.ptr = held.ptr;
        }
      } else {
        void *storage = MemoryManager::Instance().Allocate(sizeof(SyncedSeekInfo), 0, false);
        if (storage)
          value = FUN_141add440(storage, count - 1);
        if (value) {
          value->IncRef();
          held.ptr = value;
          bossKey = uibossID;
          active = group;
          info.ptr = value;
        }
        unsigned crc;
        BSCRC32::GenerateCRC(crc, bossKey, 0);
        unsigned hash = crc;
        struct NoOpPreviousValueFunctor {} previous;
        while (!FUN_141ada0b0(&DAT_143841b58, DAT_143841b58.entries, hash,
                              uibossID, info, &previous))
          FUN_141ae6cb0(&DAT_143841b58);
      }
    }

    for (unsigned i = 1; i < count; ++i) {
      unsigned id = (active->capacity & 0x80000000 ? buffer.inlineIDs : buffer.heapIDs)[i];
      BSGameSound *sound = 0;
      SoundIndex<BSGameSound>::Entry *entry = DAT_145b0d208->SoundMap.table.find(id);
      if (entry)
        sound = entry->value;
      sound->methods->pause(sound);
      auto &ids = held.ptr->soundIDs;
      unsigned capacity = ids.capacity;
      unsigned index = ids.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ids), capacity, sizeof(unsigned));
      if (index != ~0u) {
        unsigned *dest = static_cast<unsigned *>(ids.data) + index;
        if (dest)
          *dest = id;
      }
    }
    boss->methods->seek(boss, auiSeekMS);
    if (held.ptr && !held.ptr->DecRef()) {
      held.ptr = info.ptr;
      held.ptr->~SyncedSeekInfo();
      MemoryManager::Instance().Deallocate(held.ptr, false);
    }
    return true;
  }
  return false;
}
}   // namespace f4m_141ac96b0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

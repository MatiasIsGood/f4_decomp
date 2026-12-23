// src/f4staging/f4blk_141ac0000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141acdbd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141acdbd0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct AudioAllocation {
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
class SoundMessageStack : public AudioAllocation {
public:
  ~SoundMessageStack();
};
class SoundMessageList : public AudioAllocation {};
struct SoundInfoPool : AudioAllocation {};
extern void FUN_141aee560(SoundMessageList *);
extern void FUN_141adf120(SoundInfoPool *);
extern SoundInfoPool *DAT_145b0d200;
extern void FUN_141b41e60(BSFixedString *);

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  unsigned capacity;
  union {
    void *data;
    char localData[8];
  };
};
struct PlaybackGroup : AudioAllocation,
                       BSTSmallArrayHeapAllocatorCore,
                       BSTArrayBase {
  ~PlaybackGroup() {
    if ((capacity & 0x80000000) ? localData : data) {
      Deallocate();
      size = 0;
    }
  }
};
struct PlaybackGroups : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  struct IteratorBase {};
  struct Iterator : IteratorBase {
    PlaybackGroup **cursor;
    explicit Iterator(PlaybackGroup **p) : cursor(p) {}
    PlaybackGroup *&operator*() const { return *cursor; }
    bool operator!=(const Iterator &other) const {
      return cursor != other.cursor;
    }
    void operator++() { ++cursor; }
  };
  Iterator begin() {
    return Iterator(empty() ? 0 : static_cast<PlaybackGroup **>(data));
  }
  Iterator end() {
    return Iterator(empty() ? 0 : static_cast<PlaybackGroup **>(data) + size);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~PlaybackGroups() { Clear(); }
};
struct SyncedPlaybackManager {
  PlaybackGroups groups;
};
struct CachedSoundNode {
  CachedSoundNode *next, *prev;
  void *sound;
};
struct CachedSoundListType {
  CachedSoundNode *head;
};

class NiAVObject;
class BSISoundOutputModel;
class BSGameSound;
class BSSoundInfo;
class BSMultisound;
template <class T> class NiPointer;
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class Storage, class Hash, class Allocator,
          unsigned Minimum>
struct BSTScatterTableTraits {};
template <class Traits> class BSTScatterTableBase {
protected:
  ~BSTScatterTableBase();
  char tableState[40];
};
template <class K, class V> struct AudioMap {
  typedef BSTScatterTableDefaultKVStorage Storage;
  typedef BSTScatterTableEntry<K, V, Storage> Entry;
  typedef BSTScatterTableTraits<K, V, Storage,
                                BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  void *allocatorState;
  struct Table : BSTScatterTableBase<Traits> {
  } table;
};
class BSAudioManager {
protected:
  ~BSAudioManager() throw();
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  AudioMap<unsigned, BSGameSound *> SoundMap;
  AudioMap<unsigned, BSSoundInfo *> SoundStateMap;
  AudioMap<unsigned, NiPointer<NiAVObject>> MovingRefrMap;
  AudioMap<const NiAVObject *, const BSISoundOutputModel *> OutputOverrideMap;
  AudioMap<const BSISoundOutputModel *, float> OPMFrequencyOverrideMap;
  AudioMap<unsigned, BSMultisound *> MultisoundMap;
  AudioMap<const NiAVObject *, NiPoint3> LocationOverrideMap;
  SyncedPlaybackManager SyncManager;
  CachedSoundListType CachedSoundList;
  unsigned uiCurrentCacheSize, uiAudioThreadID;
  void *pUpdateThread;
  unsigned uiAudioThreadSleepTime, uiAudioHWThread;
  struct {
    char settings[24];
    BSFixedString device, output;
  } InitSettings;
};

// src: PC_PDB_2019 0x141acdbd0
BSAudioManager::~BSAudioManager() throw() {
  if (SoundInfoPool *owner = DAT_145b0d200) {
    FUN_141adf120(owner);
    AudioAllocation::operator delete(owner);
  }
  for (unsigned i = 0; i < 2; ++i) {
    if (SoundMessageList *messages = pMessages[i]) {
      FUN_141aee560(messages);
      AudioAllocation::operator delete(messages);
    }
  }
  delete pFreeMessages;
  delete pGarbageMessages;
  FUN_141b41e60(&InitSettings.output);
  FUN_141b41e60(&InitSettings.device);

  if (CachedSoundList.head) {
    CachedSoundNode *node = CachedSoundList.head->next;
    while (node != CachedSoundList.head) {
      CachedSoundNode *next = node->next;
      MemoryManager::Instance().Deallocate(node, false);
      node = next;
    }
    CachedSoundList.head->prev = CachedSoundList.head;
    CachedSoundList.head->next = CachedSoundList.head;
    if (CachedSoundNode *sentinel = CachedSoundList.head) {
      MemoryManager::Instance().Deallocate(sentinel, false);
      CachedSoundList.head = 0;
    }
  }

  PlaybackGroups &groups = SyncManager.groups;
  for (PlaybackGroup *group : groups)
    delete group;
  groups.Clear();
}
}   // namespace f4m_141acdbd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_141ad0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ad0b20
namespace f4m_141ad0b20 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x2f; }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  ~BSTObjectArena() throw();
  void Add(const T &value) {
    T *entry = static_cast<T *>(Reserve());
    if (entry)
      *entry = value;
  }

private:
  void *Reserve() throw();

public:
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
};

class BSAudioDataSrcBase {
public:
  virtual ~BSAudioDataSrcBase();
  virtual unsigned GetStorageSize() const;
  virtual unsigned GetDurationMS() const;
  unsigned state, flags;
};
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  char playbackState[0x60];
  BSAudioDataSrcBase *spSource;
  char categoryAndOutput[0x20];
  unsigned uiSoundID, uiSoundTypeFlags, uiStateFlags;
  char fadeState[8];
  float fCurrentVolume;
  char attenuationState[0x14];
  unsigned char ucFreqBase;
  unsigned GetDurationMS() const {
    return spSource && (spSource->flags & 0x3000000) ? spSource->GetDurationMS() : 0;
  }
  bool flagClear(unsigned n) const { return ((~(uiStateFlags >> n)) & 1) != 0; }
  bool HasFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
struct BSSoundInfo {
  BSSoundInfo *next;
  unsigned __int64 durationMS;
  float baseFrequency, currentVolume;
  unsigned soundKey, typeFlags, playbackPosition;
  bool looping, paused;
  void update(unsigned position, unsigned soundID, float pitch, float level, unsigned type,
              unsigned duration, bool loopValue, bool pauseValue) {
    typeFlags = type;
    soundKey = soundID;
    baseFrequency = pitch;
    currentVolume = level;
    durationMS = duration;
    playbackPosition = position;
    looping = loopValue;
    paused = pauseValue;
  }
};
struct AudioSystem {
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Update();
  void *listener;
};
extern AudioSystem *DAT_145b0d210;
struct SoundInfoPool {
  BSSoundInfo *head;
  void put(BSSoundInfo *p) {
    p->soundKey = 0;
    p->next = head;
    head = p;
  }
};
extern SoundInfoPool *DAT_145b0d200;
class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
extern BSReadWriteLock DAT_145b0d280;
extern void FUN_141b107a0(unsigned &, unsigned, unsigned) throw();
template <class T> struct SoundTable {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
  struct Iterator {
    Entry *current;
    Entry *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const { return current != other.current; }
    static bool empty(Entry *p, Entry *lim) { return p < lim && !p->next; }
    void operator++() {
      do {
        ++current;
      } while (empty(current, limit));
    }
  };
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      while (Iterator::empty(it.current, it.limit))
        ++it.current;
    }
    return it;
  }
  Iterator finish() const {
    Entry *last = end();
    Iterator it = {last, last};
    return it;
  }
  __forceinline bool find(unsigned key, Entry *&found) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(unsigned key, T &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline T remove(unsigned key) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    if (!entries)
      return 0;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return 0;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        T value = e->value;
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return value;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
    return 0;
  }
};
class BSAudioManager {
public:
  char messageLists[0x28];
  SoundTable<BSGameSound *> SoundMap;
  SoundTable<BSSoundInfo *> SoundStateMap;
  struct {
    void *allocator;
    char buckets[40];
  } MovingRefrMap;

protected:
  bool UpdateSound(BSGameSound &) throw();
  void DeleteSound(unsigned) throw();
  void UpdateMultisounds() throw();
  void ProcessSoundUpdates();
};
extern void FUN_141ad65d0(void *, BSAudioManager **) throw();
typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32> KeyArena;
typedef BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32> UpdateArena;

// src: PC_PDB_2019 0x141ad0b20
void BSAudioManager::ProcessSoundUpdates() {
  MemoryContextScope context;
  KeyArena forDeletionA;
  UpdateArena forStateUpdateA;
  typedef SoundTable<BSGameSound *>::Iterator SoundIter;
  for (SoundIter cur = SoundMap.begin(), end = SoundMap.finish(); cur != end; ++cur) {
    SoundTable<BSGameSound *>::Entry *it = cur.current;
    BSGameSound *sound = it->value;
    unsigned key = it->key;
    bool update = sound->flagClear(0);
    if (!update && sound->HasFlag(1) && sound->TestAsyncOpenReady() && sound->FinishAsyncOpen()) {
      if (sound->spSource && (sound->spSource->flags & 0x3000000))
        sound->spSource->GetStorageSize();
      update = true;
    }
    if (!update)
      continue;
    if (UpdateSound(*sound)) {
      forStateUpdateA.Add(sound);
    } else {
      forDeletionA.Add(key);
    }
  }
  DAT_145b0d280.LockForWrite();
  for (UpdateArena::Iterator i = forStateUpdateA.begin(), e = forStateUpdateA.end();
       i.value != e.value; i.advance()) {
    BSSoundInfo *info;
    if (SoundStateMap.get((*i.value)->uiSoundID, info)) {
      BSGameSound *&sound = *i.value;
      info->update(sound->GetCurrentPlaybackPosition(), sound->uiSoundID, sound->ucFreqBase * 0.01f,
                   sound->fCurrentVolume, sound->uiSoundTypeFlags, sound->GetDurationMS(),
                   sound->HasFlag(7), sound->HasFlag(9));
    }
  }
  DAT_145b0d280.UnlockWrite();
  DAT_145b0d210->Update();
  if (forDeletionA.size) {
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance())
      DeleteSound(*i.value);
    DAT_145b0d280.LockForWrite();
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance()) {
      BSSoundInfo *removed = SoundStateMap.remove(*i.value);
      if (removed) {
        DAT_145b0d200->put(removed);
      }
    }
    DAT_145b0d280.UnlockWrite();
  }
  {
    MemoryContextScope nested;
    if (DAT_145b0d210->listener) {
      BSAudioManager *manager = this;
      FUN_141ad65d0(MovingRefrMap.buckets, &manager);
    }
  }
  UpdateMultisounds();
}
}   // namespace f4m_141ad0b20

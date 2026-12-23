// src/f4staging/f4blk_141ad0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ad43e0
namespace f4m_141ad43e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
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

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }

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
                } while (IsValid(entry));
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
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSGameSound;

template <class K>
struct BSTScrapSet {
    struct Entry {
        K key;
    };
};

struct BSTObjectArenaScrapAlloc {
    void* heap;
};

template <class K, class V, class E, class Alloc, unsigned int NodeBytes, unsigned int Flags>
class BSTBTreePolicy : private Alloc {
public:
    bool SetAtImpl(const K& key, const V& value);
};

class BSAudioManager {
public:
    uint64_t unk00[5];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> soundMap;
};

struct CrossfadeDesc {
    uint64_t unk00[3];
    float elapsed;
    float limit;
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
};

struct Lambda_141ad43e0 {
    const uint64_t* pDeltaTicks;
    BSAudioManager* pManager;
    BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* pRemoveSet;
};

// src: PC_PDB_2019 0x141ad43e0
int FUN_141ad43e0(const Lambda_141ad43e0* self, unsigned int auiSoundID, BSTSmartPointer<CrossfadeDesc>& arspCrossfade, bool& arbRemove)
{
    CrossfadeDesc* cf = arspCrossfade.ptr;
    cf->elapsed += static_cast<float>(*self->pDeltaTicks);
    BSGameSound* psound = 0;
    if (self->pManager->soundMap.GetAt(auiSoundID, psound))
        self->pRemoveSet->SetAtImpl(psound, psound);
    arbRemove = !psound || arspCrossfade.ptr->elapsed >= arspCrossfade.ptr->limit;
    return 1;
}
}   // namespace f4m_141ad43e0

// @f4 0x141ad4580
namespace f4m_141ad4580 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

struct AudioFade {
  long references;
  float start, target, elapsed, duration;
  unsigned type;
  bool volume() const { return type == 1 || type == 4; }
  bool frequency() const { return type == 2 || type == 5; }
  void release() {
    if (!_InterlockedDecrement(&references)) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
  }
};
struct Voice;
struct VoiceMethods {
  void *operations[7];
  void (*setValue)(Voice *, unsigned, unsigned);
  void *update;
  void (*setVolumeState)(Voice *, bool, bool);
  void *pause;
  void (*setFrequencyState)(Voice *, bool, bool);
};
struct Voice {
  VoiceMethods *methods;
};
struct FadeVisit {
  Voice **voice;
  bool *immediate, *starting;
  void *output;
  bool *ending;
};
struct AudioManager {
  char audioState[0x30];
  char voices;
};
extern void FUN_141ad78d0(void *, FadeVisit *);
struct AudioUpdate {
  size_t *delta;
  Voice **voice;
  AudioManager **manager;
  void *output;
};
int FUN_141ad4580(AudioUpdate *update, unsigned index, AudioFade *&fade,
                  bool &finished) {
  bool immediate = index <= 2;
  AudioFade *active = fade;
  bool startVolume =
      active->elapsed == 0 && active->target == 0 && active->volume();
  bool startFrequency =
      active->elapsed == 0 && active->target == 0 && active->frequency();
  fade->elapsed += static_cast<float>(*update->delta);
  bool endVolume = active->elapsed >= active->duration && active->target != 0 &&
                   active->volume();
  bool endFrequency = active->elapsed >= active->duration &&
                      active->target != 0 && active->frequency();
  if (startVolume)
    (*update->voice)->methods->setVolumeState(*update->voice, false, immediate);
  else if (startFrequency)
    (*update->voice)
        ->methods->setFrequencyState(*update->voice, false, immediate);
  else if (endVolume)
    (*update->voice)->methods->setVolumeState(*update->voice, true, immediate);
  else if (endFrequency)
    (*update->voice)
        ->methods->setFrequencyState(*update->voice, true, immediate);
  unsigned value = fade->elapsed < fade->duration
                       ? static_cast<unsigned>(
                             fade->start + (fade->target - fade->start) *
                                               (fade->elapsed / fade->duration))
                       : static_cast<unsigned>(fade->target);
  (*update->voice)->methods->setValue(*update->voice, fade->type, value);
  FadeVisit visit = {update->voice, &immediate, &startVolume, update->output,
                     &endVolume};
  FUN_141ad78d0(&(*update->manager)->voices, &visit);
  finished = fade->elapsed >= fade->duration;
  if (fade)
    fade->release();
  return 1;
}
}   // namespace f4m_141ad4580

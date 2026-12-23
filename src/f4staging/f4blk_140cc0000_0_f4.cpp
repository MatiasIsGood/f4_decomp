// src/f4staging/f4blk_140cc0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140cc0bc0
namespace f4m_140cc0bc0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145a6d678;
class BSIMusicType {
public:
  virtual ~BSIMusicType();
};

class BGSMusicType : public TESForm, public BSIMusicType {};

namespace BGSAudio {
BGSMusicType *QRadioMusicTypeOverride();
}

extern const char DAT_142c4bb83[];

struct BSMusicEvent {
  BSMusicEvent(BSIMusicType *apMusicType, unsigned int auiEventType)
      : pMusicType(apMusicType), uiEventType(auiEventType),
        pName(DAT_142c4bb83) {}
  BSIMusicType *pMusicType;
  unsigned int uiEventType;
  const char *pName;
  static void ProcessEvent(const BSMusicEvent &arEvt);
};

struct BSSoundHandle {
  unsigned id;
  unsigned char success, state;
  bool Release(bool);
};
unsigned FUN_141ac81f0(const BSSoundHandle *);
struct TransmitterData;
struct RepeaterData;
struct ReceiverData {
  char receiverState[0x30];
  BSSoundHandle sound;
};
struct TransmitterCache;
struct ReceiverCache;
struct RepeaterCache;
extern TransmitterCache DAT_145a6be60;
extern ReceiverCache DAT_145a716b0;
extern RepeaterCache DAT_145a72ec0;
void FUN_140cd4720(TransmitterCache *, TransmitterData *);
void FUN_140cd4490(ReceiverCache *, ReceiverData *);
void FUN_140cd4570(RepeaterCache *, RepeaterData *);
void FUN_140cd27d0(const float &, const int &);
void FUN_140c4c720(const float &, const float &);
void FUN_140cc5600();
extern bool DAT_1437894e8;

template <class T> struct ObjectEntry {
  unsigned handle;
  T *value;
  ObjectEntry *next;
};
struct CountEntry {
  float frequency;
  int count;
  CountEntry *next;
};
struct FrequencyEntry {
  float frequency;
  FrequencyEntry *next;
};
inline void ReleaseEntry(ObjectEntry<TransmitterData> &e) {
  FUN_140cd4720(&DAT_145a6be60, e.value);
}
inline void ReleaseEntry(ObjectEntry<ReceiverData> &e) {
  ReceiverData *receiver = e.value;
  if (static_cast<unsigned char>(FUN_141ac81f0(&receiver->sound)))
    receiver->sound.Release(false);
  FUN_140cd4490(&DAT_145a716b0, receiver);
}
inline void ReleaseEntry(ObjectEntry<RepeaterData> &e) {
  FUN_140cd4570(&DAT_145a72ec0, e.value);
}
inline void ReleaseEntry(CountEntry &e) { FUN_140cd27d0(e.frequency, e.count); }
inline void ReleaseEntry(FrequencyEntry &e) {
  FUN_140c4c720(e.frequency, e.frequency);
}
template <class Entry> struct RadioTable {
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  void Clear() {
    if (Entry *entry = entries) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
};
extern RadioTable<ObjectEntry<TransmitterData>> DAT_1437895d0;
extern RadioTable<ObjectEntry<ReceiverData>> DAT_143789600;
extern RadioTable<CountEntry> DAT_143789630;
extern RadioTable<FrequencyEntry> DAT_143789690;
extern RadioTable<ObjectEntry<RepeaterData>> DAT_143789660;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned n) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = n;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace RadioManager {
// src: PC_PDB_2019 0x140cc0bc0
void Reset(bool aShuttingDown) {
  MemoryContext context(47);
  DAT_145a6d678.LockForWrite();
  BGSMusicType *type = BGSAudio::QRadioMusicTypeOverride();
  BSMusicEvent event(type, 1);
  BSMusicEvent::ProcessEvent(event);
  DAT_1437895d0.Clear();
  {
    RadioTable<ObjectEntry<ReceiverData>> &table = DAT_143789600;
    if (ObjectEntry<ReceiverData> *entry = table.entries) {
      for (unsigned remaining = table.capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeCount = table.capacity;
    table.lastFree = table.capacity;
  }
  DAT_143789630.Clear();
  DAT_143789690.Clear();
  DAT_143789660.Clear();
  if (!aShuttingDown) {
    FUN_140cc5600();
    DAT_1437894e8 = true;
  }
  DAT_145a6d678.UnlockWrite();
}
} // namespace RadioManager
}   // namespace f4m_140cc0bc0

// src/f4staging/f4blk_1407f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407f93c0
namespace f4m_1407f93c0 {
// The global manager queried before the deferred reset.  src: data reference
extern "C" void* DAT_1458d32f8;
// Toggles around the per-object reset callback.  src: data reference
extern "C" bool DAT_14374b0a0;

extern "C" void FUN_1407eebb0(void* manager);
extern "C" void FUN_1405d9650();
extern "C" void* FUN_14038ad70();
extern "C" void FUN_1407ed610(void* value);
extern "C" void FUN_1407f8e10(void* self);

// Layout stand-in: only the fields the function reads are given real names.
struct ResetOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

// FUN_1407f93c0: 79 bytes. Runs the deferred reset when the owner is marked.
void FUN_1407f93c0(ResetOwner* self)
{
    if (self->unk20 != 0 || self->unk38 != 0)
    {
        FUN_1407eebb0(DAT_1458d32f8);
        FUN_1405d9650();
        void* value = FUN_14038ad70();
        FUN_1407ed610(value);
        DAT_14374b0a0 = false;
        FUN_1407f8e10(self);
        DAT_14374b0a0 = true;
    }
}
}   // namespace f4m_1407f93c0

// @f4 0x1407f9420
namespace f4m_1407f9420 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct ScopedStatePointerArgument {
  void *value;
};
extern void FUN_1407fc350(void *component,
                          const ScopedStatePointerArgument *argument);
// src: reasoned — forwards a pointer under a temporary thread-local operation
// state.
void ForwardPointerInThreadState(void *owner, void *value) {
  uint32_t previous = DAT_146a8c9c0;
  DAT_146a8c9c0 = 0x72;
  ScopedStatePointerArgument argument = {value};
  FUN_1407fc350(static_cast<uint8_t *>(owner) + 0x58, &argument);
  DAT_146a8c9c0 = previous;
}
}   // namespace f4m_1407f9420

// @f4 0x1407f9d40
namespace f4m_1407f9d40 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void FUN_140d09eb0(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      FUN_140d09eb0(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedRecord {
  char state[0x38];
};
struct TESForm;
extern void FUN_1407ec760(SavedRecord *, BGSSaveFormBuffer *);
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm *, bool);
extern void FUN_140d09c70(BGSSaveGameBuffer *, unsigned);
template <class T> struct SaveArray {
  T *data;
  unsigned capacity, allocatorState, count;
};
struct Entry {
  unsigned key;
  void *value;
  Entry *next;
};
struct SaveVisitor {
  BGSSaveFormBuffer **output;
  int FUN_1407fb570(const unsigned &, void *const &);
};
struct RecordCollection;
struct Iterator {
  enum Position { First, End };
  Iterator(const RecordCollection &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct RecordCollection {
  char header[0x10];
  SaveArray<SavedRecord> records, previousRecords;
  SaveArray<TESForm *> forms, added, removed;
  char details[0xd0 - 0x88];
  unsigned char flags;
  char mapState[0xe4 - 0xd1];
  unsigned capacity, freeCount;
  char allocator[0x100 - 0xec];
  Entry *entries;
};
inline Iterator::Iterator(const RecordCollection &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

void FUN_1407f9d40(RecordCollection *records, BGSSaveFormBuffer *output) {
  unsigned count = records->records.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    FUN_1407ec760(&records->records.data[i], output);
  count = records->previousRecords.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    FUN_1407ec760(&records->previousRecords.data[i], output);
  count = records->forms.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    FUN_140d09aa0(output, records->forms.data[i], false);
  count = records->added.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    FUN_140d09aa0(output, records->added.data[i], false);
  count = records->removed.count;
  output->SaveData(&count, sizeof(count));
  for (unsigned i = 0; i < count; ++i)
    FUN_140d09aa0(output, records->removed.data[i], false);
  FUN_140d09c70(output, records->capacity - records->freeCount);
  SaveVisitor visitor = {&output};
  Iterator it(*records, Iterator::First);
  Iterator last(*records, Iterator::End);
  int action = 1;
  while (it != last && action == 1) {
    action = visitor.FUN_1407fb570(it->key, it->value);
    ++it;
  }
  output->SaveData(&records->flags, sizeof(records->flags));
}
}   // namespace f4m_1407f9d40

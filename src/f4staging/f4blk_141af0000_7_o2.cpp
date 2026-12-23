// src/f4staging/f4blk_141af0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x141af7050
namespace f4m_141af7050 {
struct Local8;
struct Object;
class Type2_10;

struct Local8
{
	char pad00[0x8];
};

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

class Type2_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual unsigned int V11(void*, unsigned int);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;

unsigned char FUN_141af7050(Object* apThis)
{
	Local8 kLocal8;
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x30;
	unsigned int r0 = apThis->p10->V11(&kLocal8, 0);
	DAT_146a8c9c0 = v0;
	return !(unsigned int)r0;
}
}   // namespace f4m_141af7050

// @f4 0x141af70b0
namespace f4m_141af70b0 {
// src: reasoned; a range (count at +4, start at +8)
struct Range_141af70b0 {
    unsigned int unk00;  // 00
    unsigned int count;  // 04
    unsigned int start;  // 08
};

struct Buffer_141af70b0 {
    char unk00[0x10];
    void* data;          // 10
    char unk18[0x64];
    unsigned int limit;  // 7c
};

// src: reasoned; true when the buffer has data and the range ends at or past the limit. Name unknown.
bool FUN_141af70b0(const Buffer_141af70b0* buffer, const Range_141af70b0* range)
{
    return buffer->data && range->start + range->count >= buffer->limit;
}
}   // namespace f4m_141af70b0

// @f4 0x141af70d0
namespace f4m_141af70d0 {
extern "C" void FUN_141af9bf0(void* self, void* arg);

struct Cls_141af70d0 {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint32_t unk80;
    uint8_t unk84[4];
    uint32_t unk88;
    uint32_t unk8c;
    volatile long refCount;
    uint8_t unk94;
};

struct Cls_141af70d0_arg {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void FUN_141af70d0(Cls_141af70d0* self, Cls_141af70d0_arg* arg)
{
    _InterlockedIncrement(&self->refCount);
    uint32_t eax = static_cast<uint32_t>(self->refCount);
    arg->unk14 = eax;
    struct Local {
        Cls_141af70d0_arg* ptr;
        uint32_t count;
    } local;
    local.ptr = arg;
    local.count = 1;
    FUN_141af9bf0(&self->unk08, &local);
    uint32_t edx = self->unk80;
    uint32_t ecx = arg->unk04 + edx;
    if (self->unk94 == 0) {
        uint32_t eax2 = self->unk88;
        if (edx <= eax2 && ecx > eax2) {
            self->unk94 = 1;
        }
    }
    if (self->unk94 == 1) {
        uint32_t eax3 = self->unk8c;
        if (edx < eax3 && ecx >= eax3) {
            self->unk80 = self->unk88;
            return;
        }
    }
    self->unk80 = ecx;
}
}   // namespace f4m_141af70d0

// @f4 0x141af7180
namespace f4m_141af7180 {
struct SoundBuffer;
extern SoundBuffer *FUN_141af5950();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);

struct AudioQueue {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase entries;
  AudioQueue() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&entries);
  }
};

enum WaveEncoding { Pcm = 1, Wma = 0x161, Xma2 = 0x166 };

struct WaveData {
  char resource[0x20];
  unsigned short format, channels;
  unsigned sampleRate, bytesPerSecond;
  unsigned short blockAlign, bitsPerSample;
  char extendedFormat[0x18];
  unsigned xmaLoopBegin, xmaLoopLength;
  char sampleInfo[0x2c];
  unsigned dataSize;
  unsigned packetPosition, packets;
  unsigned loopBegin, loopEnd, flags;
  char streamInfo[0x2c];
  const unsigned *packetEnds;

  bool hasLoop() const { return ((flags >> 3) & 1) != 0; }
  void loop(unsigned &begin, unsigned &end) const {
    end = begin = 0;
    switch (format) {
    case Pcm:
      if (hasLoop()) {
        begin = loopBegin;
        end = loopEnd;
      } else {
        begin = 0;
        end = dataSize / blockAlign;
      }
      break;
    case Xma2:
      begin = xmaLoopBegin;
      end = begin + xmaLoopLength;
      break;
    }
  }

  unsigned byteOffset(unsigned sample) const {
    unsigned result = 0;
    switch (format) {
    case Pcm:
      result = sample * blockAlign;
      break;
    case Wma: {
      const unsigned offset = sample * ((bitsPerSample * channels) >> 3);
      unsigned i = 0;
      while (i < packets - 1 && packetEnds[i] <= offset)
        ++i;
      result = i * blockAlign;
      break;
    }
    }
    return result;
  }
};

struct StreamEvents {
  struct LockState {
    volatile BSSpinLock lock;
    LockState() {
      lock.owningThread = 0;
      lock.lockCount = 0;
    }
  };
  LockState state;
  AudioQueue listeners, pendingAdds, pendingRemovals;
  bool notifying;
  StreamEvents() : notifying(false) {}
};

// src: the XAudio2 game sound constructs and retains this stream data source.
struct BSXAudio2DataSrc {
  unsigned refs;
  StreamEvents events;
  SoundBuffer *buffers[3];
  WaveData *wave;
  unsigned streamOffset, packetIndex, loopStart, loopEnd, bytesRead;
  unsigned char current, previous, finished, enabled;

  BSXAudio2DataSrc(WaveData *source, bool useLoop);
};

BSXAudio2DataSrc::BSXAudio2DataSrc(WaveData *source, bool useLoop)
    : refs(0), wave(source), streamOffset(0), packetIndex(-1), loopStart(-1),
      loopEnd(-1), bytesRead(0), current(0), previous(255), finished(0),
      enabled(1) {
  for (unsigned i = 0; i < 3; ++i)
    buffers[i] = FUN_141af5950();
  if (useLoop) {
    unsigned begin, end;
    wave->loop(begin, end);
    loopStart = wave->byteOffset(begin);
    loopEnd = wave->byteOffset(end);
  }
}
}   // namespace f4m_141af7180

// @f4 0x141af7390
namespace f4m_141af7390 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class Provider {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual int Fetch(void* out, int flags);
};

struct ProviderHolder {
    uint64_t unk00;
    uint64_t unk08;
    Provider* provider;
};

struct Counter {
    long refs;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;
    uint32_t count;
};

void FUN_141af5810(Counter* counter);

class BaseState {
public:
    void FUN_141af8c80();
    uint64_t unk00;
};

class StateOwner {
public:
    void FUN_141af7390();

    uint64_t unk00;
    BaseState base;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Counter* counters[3];
    ProviderHolder* holder;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint8_t unk94;
    int8_t slot;
};

void StateOwner::FUN_141af7390()
{
    if (slot >= 0) {
        ProviderHolder* source = holder;
        ContextSave context(0x30);
        uint32_t scratch;
        int result = source->provider->Fetch(&scratch, 0);
        context.Restore();
        if (result == 0) {
            _InterlockedDecrement(&counters[slot]->refs);
            slot = -1;
        }
    }
    Counter** it = counters;
    Counter** end = it + 3;
    while (it != end) {
        Counter* counter = *it;
        uint32_t count = counter->count;
        if (count) {
            uint64_t n = count;
            do {
                _InterlockedDecrement(&counter->refs);
                _InterlockedDecrement((long*)&counter->count);
                --n;
            } while (n);
            if (counter->refs == 0)
                counter->flags &= 0xfffffffd;
        }
        FUN_141af5810(counter);
        ++it;
    }
    base.FUN_141af8c80();
}
}   // namespace f4m_141af7390

// @f4 0x141af7460
namespace f4m_141af7460 {
struct Cls_141af7460 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x18];
};

struct Elem_141af7460 {
    uint8_t unk00[0xc];
    uint32_t flags;
};

extern "C" uint32_t FUN_141af7460(Cls_141af7460* self)
{
    uint8_t* begin = self->unk60;
    uint8_t* end = begin + 0x18;
    uint32_t count = 0;
    if (begin != end) {
        do {
            Elem_141af7460* elem = *reinterpret_cast<Elem_141af7460**>(begin);
            uint32_t v = elem->flags;
            v = v >> 1;
            if (static_cast<uint8_t>(v) & 1) {
                ++count;
            }
            begin += 8;
        } while (begin != end);
    }
    return count;
}
}   // namespace f4m_141af7460

// @f4 0x141af7620
namespace f4m_141af7620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141afa1f0(void*);

void FUN_141af7620(Object* apArg1)
{
    FUN_141afa1f0(&apArg1->m8);
}
}   // namespace f4m_141af7620

// @f4 0x141af7630
namespace f4m_141af7630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141afa8d0(void*);

void FUN_141af7630(Object* apArg1)
{
    FUN_141afa8d0(&apArg1->m8);
}
}   // namespace f4m_141af7630

// @f4 0x141af7640
namespace f4m_141af7640 {
struct AudioBuffer {
  long users;
  unsigned length, offset, flags;
  long completed;
  char bufferState[0x11c];
  unsigned char data[0x10000];
  char ioState[0x20];
  unsigned char *samples;
};
struct BufferEvent {
  AudioBuffer *buffer;
  unsigned kind;
};
struct EventQueue {
  char queueState[0x58];
};
void FUN_141af9bf0(EventQueue *, const BufferEvent &);
struct StreamIO {
  struct Methods {
    void *base[11];
    int (*poll)(StreamIO *, unsigned *, bool);
  } *methods;
};
struct AudioStream {
  void *streamState[2];
  StreamIO *io;
  char format[0x14];
  unsigned short blockAlign;
  char waveState[0x4e];
  unsigned length;
  char sampleInfo[0x48];
  unsigned memoryLength;
  const unsigned char *memory;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct BufferPump {
  void *engine;
  EventQueue events;
  AudioBuffer *buffers[3];
  AudioStream *stream;
  unsigned position;
  int seekPosition;
  unsigned loopStart, loopEnd, sequence;
  bool loop;
  signed char active;
  bool refillFromMemory, stopping;
};
void FUN_141af70d0(BufferPump *, AudioBuffer *);
bool FUN_141af6f60(AudioStream *, AudioBuffer *);
// src: the three streaming buffers, completion callbacks and queued audio reads
void UpdateAudioStreamBuffers(BufferPump *pump) {
  if (pump->active >= 0) {
    AudioStream *stream = pump->stream;
    unsigned saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x30;
    unsigned read;
    int status = stream->io->methods->poll(stream->io, &read, false);
    DAT_146a8c9c0 = saved;
    if (status == 0) {
      AudioBuffer *b = pump->buffers[pump->active];
      if (!pump->stopping && !pump->refillFromMemory && pump->seekPosition < 0)
        FUN_141af70d0(pump, b);
      _InterlockedDecrement(&b->users);
      pump->active = -1;
    }
  }
  for (AudioBuffer *b : pump->buffers) {
    unsigned completed = b->completed;
    if (completed) {
      size_t left = completed;
      do {
        _InterlockedDecrement(&b->users);
        _InterlockedDecrement(&b->completed);
      } while (--left);
      if (!b->users) {
        b->flags &= ~2u;
        BufferEvent event = {b, 2};
        FUN_141af9bf0(&pump->events, event);
      }
    }
  }
  if (pump->refillFromMemory) {
    if (pump->active >= 0)
      return;
    pump->position = 0;
    pump->refillFromMemory = false;
    const unsigned char *source = pump->stream->memory;
    unsigned length = pump->stream->memoryLength;
    unsigned chunk = 0x10000 - 0x10000u % pump->stream->blockAlign;
    for (AudioBuffer *b : pump->buffers) {
      if (!b->users && pump->position < length) {
        unsigned available = length - pump->position;
        unsigned count = chunk < available ? chunk : available;
        b->length = count;
        memcpy_s(b->data, sizeof(b->data), source + pump->position, count);
        b->samples = b->data;
        b->offset = pump->position;
        FUN_141af70d0(pump, b);
      }
    }
  } else if (!pump->stopping) {
    for (unsigned i = 0; pump->active < 0 && i < 3; ++i) {
      AudioBuffer *b = pump->buffers[i];
      unsigned offset = pump->seekPosition < 0
                            ? pump->position
                            : static_cast<unsigned>(pump->seekPosition);
      if (!b->users && offset < pump->stream->length) {
        b->offset = offset;
        if (FUN_141af6f60(pump->stream, b)) {
          BufferEvent event = {b, 0};
          FUN_141af9bf0(&pump->events, event);
          if (pump->seekPosition >= 0) {
            pump->position = offset;
            pump->seekPosition = -1;
          }
          pump->active = static_cast<signed char>(i);
          _InterlockedIncrement(&b->users);
        }
      }
    }
  }
}
}   // namespace f4m_141af7640

// @f4 0x141af78f0
namespace f4m_141af78f0 {
// src: reasoned layout from this function
struct Voice_141af78f0 {
    char unk00[0x84];
    int index;        // 84
    char unk88[0xe];
    bool pending;     // 96
};

// src: reasoned; marks the voice pending with no index. Name unknown.
void FUN_141af78f0(Voice_141af78f0* voice)
{
    voice->pending = true;
    voice->index = -1;
}
}   // namespace f4m_141af78f0

// @f4 0x141af7910
namespace f4m_141af7910 {
struct Item
{
    uint8_t unknown000[0xc];
    uint32_t flags;
};

struct Source
{
    uint8_t unknown000[0x7c];
    uint32_t count;
};

class Container
{
public:
    void FUN_141af7910(uint32_t index);

    uint8_t unknown000[0x60];
    Item* items[3];
    Source* source;
    uint8_t unknown080[0x4];
    uint32_t selectedIndex;
    uint8_t unknown088[0xe];
    uint8_t unknown096;
};

void Container::FUN_141af7910(uint32_t index)
{
    if (index >= source->count)
        return;
    Item** begin = items;
    selectedIndex = index;
    unknown096 = 0;
    Item** end = begin + 3;
    for (; begin != end; ++begin)
        (*begin)->flags &= ~1u;
}
}   // namespace f4m_141af7910

// @f4 0x141af7960
namespace f4m_141af7960 {
// Does nothing (an empty override or callback).
void FUN_141af7960()
{
}
}   // namespace f4m_141af7960

// @f4 0x141af7970
namespace f4m_141af7970 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

inline void Free_141af7970(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Block_141af7970
{
    char pad00[0x10];
    void* data;     // 0x10
};

void FUN_141af7970(void* a, void* b, Block_141af7970* block)
{
    void* data = block->data;
    Free_141af7970(data);
    Free_141af7970(block);
}
}   // namespace f4m_141af7970

// @f4 0x141af7a50
namespace f4m_141af7a50 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_141af7a50: hash a 64-bit value with the supplied seed.
uint32_t FUN_141af7a50(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_141af7a50

// @f4 0x141af7a70
namespace f4m_141af7a70 {
void FUN_141b10830(uint32_t*,const void*,uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_141af7a70(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, (const void*)(*source), scale);
    return value;
}
}   // namespace f4m_141af7a70

// @f4 0x141af7ab0
namespace f4m_141af7ab0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_141af7ab0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141af7ab0

// @f4 0x141af7c70
namespace f4m_141af7c70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141af7c70(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141af7c70

// @f4 0x141af7cc0
namespace f4m_141af7cc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141af7cc0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141af7cc0

// @f4 0x141af7d10
namespace f4m_141af7d10 {
struct SortedRecord {
    std::aligned_storage<0x14, 4>::type recordState;
    uint32_t key;
};

struct SortedRecords {
    void* allocator;
    SortedRecord** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    int32_t count;
    int32_t FUN_141af7d10(SortedRecord* const& target) const;
};

int32_t SortedRecords::FUN_141af7d10(SortedRecord* const& target) const
{
    int32_t found = -1;
    int32_t lower = 0;
    if (count) {
        int32_t upper = count - 1;
        while (lower <= upper) {
            if (found != -1)
                return found;
            int32_t middle = lower + ((upper - lower) >> 1);
            int32_t order = static_cast<int32_t>(target->key - entries[static_cast<uint32_t>(middle)]->key);
            if (order > 0)
                lower = middle + 1;
            else if (order < 0)
                upper = middle - 1;
            else
                found = middle;
        }
        if (found != -1)
            return found;
    }
    return lower;
}
}   // namespace f4m_141af7d10

// @f4 0x141af7da0
namespace f4m_141af7da0 {
// src: PC_PDB_2019 0x141af7da0
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x141af7da0
class BSXAudio2DataSrc
{
public:
    struct StreamPacket : BSIntrusiveRefCounted
    {
        unsigned int uiPlaybackBufferUtilization;
        unsigned int uiDataOffset;
        unsigned int uiFlags;
        unsigned int uiReleasesQueued;
        unsigned int uiSubmitOrdinal;
    };
};

// src: PC_PDB_2019 0x141af7da0
struct lambda_a15649cd3bd64d96caa58509ada9ff45
{
    int operator()(const BSXAudio2DataSrc::StreamPacket* packet,
                   const BSXAudio2DataSrc::StreamPacket* value) const
    {
        return static_cast<int>(value->uiSubmitOrdinal - packet->uiSubmitOrdinal);
    }
};

template <class T, class Compare, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Compare& arFunctor,
                                         bool& arbFoundExact);

// src: PC_PDB_2019 0x141af7da0
template <>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSXAudio2DataSrc::StreamPacket*, BSScrapArrayAllocator>& arArray,
    BSXAudio2DataSrc::StreamPacket* const& arValue,
    const lambda_a15649cd3bd64d96caa58509ada9ff45& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    const auto count = arArray.size;
    const int noMatch = -1;
    int found = noMatch;
    unsigned int insertionPoint;
    if (count != 0) {
        int upper = static_cast<int>(count - 1);
        if (upper >= 0) {
            int lower = 0;
            do {
                if (found != noMatch) {
                    return static_cast<unsigned int>(found);
                }
                const auto items = static_cast<BSXAudio2DataSrc::StreamPacket* const*>(arArray.data);
                const unsigned int middle = lower + ((upper - lower) >> 1);
                const int order = arFunctor(items[middle], arValue);
                if (order > 0) {
                    lower = middle + 1;
                } else if (order < 0) {
                    upper = middle - 1;
                } else {
                    found = middle;
                    arbFoundExact = true;
                }
            } while (lower <= upper);
            if (found != noMatch) {
                return static_cast<unsigned int>(found);
            }
            insertionPoint = static_cast<unsigned int>(lower);
        } else {
            insertionPoint = 0;
        }
    } else {
        insertionPoint = 0;
    }
    return insertionPoint;
}
}   // namespace f4m_141af7da0

// @f4 0x141af7e40
namespace f4m_141af7e40 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// A heap block with room for N bytes in place: the top bit of the capacity word says the data is the local buffer.
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum {
        kLocal = 0x80000000
    };

    void* GetData() const { return (uiCapacity & kLocal) ? const_cast<char*>(kLocalData) : pHeapData; }

    unsigned int uiCapacity;
    union {
        void* pHeapData;
        char kLocalData[N];
    };
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()));
    }
    BSTArrayIterator<const T> end() const
    {
        return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->GetData()) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

namespace BSResource {
    enum ErrorCode {
        RE_NONE = 0
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned fields: file name and extension hashes.
    struct FileID {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PC_PDB_2019 (class and member names)
    struct ID : public FileID {
        ID(unsigned int auiFile, unsigned int auiExt, unsigned int auiDir) : FileID(auiFile, auiExt), uiDir(auiDir) {}

        unsigned int uiDir;
    };

    class AsyncStream;
}

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSResource {
    ErrorCode GetAsyncStream(const ID& arID, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& arspStream);
}

class BSXAudio2DataSrc;

// src: PC_PDB_2019 (class names)
template <class T>
class BSAudioDataSrc {
public:
    // Opens the first of a sound's candidate files that exists.  src: PC_PDB_2019 (class name).  Reasoned fields.
    class AsyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& arID)
        {
            BSContainer::ForEachResult result = BSContainer::Continue;
            const BSResource::ID kCandidate(pBaseID->uiFile, arID.uiExt, pBaseID->uiDir);
            eResult = BSResource::GetAsyncStream(kCandidate, rspStream);
            if (eResult == BSResource::RE_NONE && rspStream.pPtr) {
                uiFoundExt = arID.uiExt;
                result = BSContainer::Stop;
            }
            return result;
        }

        BSResource::ErrorCode eResult;
        const BSResource::ID* pBaseID;
        BSTSmartPointer<BSResource::AsyncStream, BSTSmartPointerIntrusiveRefCount>& rspStream;
        unsigned int uiFoundExt;
    };
};

// src: PC_PDB_2019 0x141af7e40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36> >::ForEach(
    BSAudioDataSrc<BSXAudio2DataSrc>::AsyncStreamFinder&) const;
}   // namespace f4m_141af7e40

// @f4 0x141af7f40
namespace f4m_141af7f40 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }

private:
    T* pointer;
};

namespace BSResource {
class Stream;
enum ErrorCode { kSuccess = 0 };

class FileID {
public:
    FileID(unsigned file, unsigned extension);

    unsigned file;
    unsigned extension;
};

struct ID : FileID {
    ID(unsigned file, unsigned extension, unsigned directory) : FileID(file, extension), directory(directory) {}

    unsigned directory;
};

typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
ErrorCode GetStream(const ID& id, StreamPtr& stream);
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSXAudio2DataSrc;
template <class T> class BSAudioDataSrc {
public:
    class SyncStreamFinder {
    public:
        BSContainer::ForEachResult operator()(const BSResource::ID& alternative)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSResource::ID id(source.file, alternative.extension, source.directory);
            error = BSResource::GetStream(id, stream);
            if (error == BSResource::kSuccess && stream) {
                result = BSContainer::kStop;
                extension = alternative.extension;
            }
            return result;
        }

    private:
        BSResource::ErrorCode error;
        const BSResource::ID& source;
        BSResource::StreamPtr& stream;
        unsigned extension;
    };
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return capacityAndLocalFlag & 0x80000000 ? local : heap; }
private:
    unsigned capacityAndLocalFlag;
    union {
        const void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    const T* begin() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData());
    }
    const T* end() const
    {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->GetData()) + size;
    }

public:
    template <class Visitor> BSContainer::ForEachResult ForEach(Visitor& visitor) const;
};

typedef BSAudioDataSrc<BSXAudio2DataSrc>::SyncStreamFinder SyncStreamFinder;

// src: PC_PDB_2019 0x141af7f40
template <>
template <>
BSContainer::ForEachResult BSTArray<BSResource::ID, BSTSmallArrayHeapAllocator<36>>::ForEach<SyncStreamFinder>(
    SyncStreamFinder& visitor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const BSResource::ID* entry = begin(), *last = end(); entry != last; ++entry) {
        result = visitor(*entry);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_141af7f40

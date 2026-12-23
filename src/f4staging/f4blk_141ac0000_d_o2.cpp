// src/f4staging/f4blk_141ac0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141acd050
namespace f4m_141acd050 {
extern uint8_t DAT_145b0d390[]; // the shared table

void FUN_141ae65b0(void* table, void* item);
void FUN_141aeb410(void* table, void* item);

// src: reasoned
struct Owner_141acd050
{
    void FUN_141acd050(bool add, void* item);
};

// Adds the item to the shared table, or removes it.
void Owner_141acd050::FUN_141acd050(bool add, void* item)
{
    if (add)
        FUN_141ae65b0(DAT_145b0d390, item);
    else
        FUN_141aeb410(DAT_145b0d390, item);
}
}   // namespace f4m_141acd050

// @f4 0x141acd070
namespace f4m_141acd070 {
extern "C" void FUN_141ad2d50(void* self);

struct FUN_141acd070_Struct {
    uint8_t unk000[0x200];
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
};

extern "C" void FUN_141acd070(FUN_141acd070_Struct* self, uint32_t value)
{
    if (value == 0) {
        self->unk20c &= 0xFFFFFFF7;
        FUN_141ad2d50(self);
    }
    uint32_t limit = self->unk204;
    self->unk200 = (value <= limit) ? value : limit;
}
}   // namespace f4m_141acd070

// @f4 0x141acd0d0
namespace f4m_141acd0d0 {
// src: reasoned layout: flag word at +0x20c
struct Object_141acd0d0 {
    char unk000[0x20c];
    unsigned int flags;  // 20c
};

void FUN_141ad2d50(Object_141acd0d0* object);

// src: reasoned; sets flag 8, or clears it and calls FUN_141ad2d50. Name unknown.
void FUN_141acd0d0(Object_141acd0d0* object, bool set)
{
    if (set) {
        object->flags |= 8;
        return;
    }
    object->flags &= ~8u;
    FUN_141ad2d50(object);
}
}   // namespace f4m_141acd0d0

// @f4 0x141acd0f0
namespace f4m_141acd0f0 {
// An object with packed flags at +0x20c.  src: reasoned name
struct Flags {
    char unknown000[0x20c];
    uint32_t bits;

    uint32_t FUN_141acd0f0() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::FUN_141acd0f0() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_141acd0f0

// @f4 0x141acd110
namespace f4m_141acd110 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
extern "C" void* FUN_141ad2080(void* self, int a, uint32_t b, void* c, void* d, void* e, void* f);
extern "C" void FUN_141aee650(void* self, void* cmd);
extern "C" BSSpinLock DAT_145b0d300;
extern "C" volatile long DAT_145b0d304;

struct Cls_141acd110 {
    uint8_t unk00[0x20c];
    uint8_t unk20c;
};

extern "C" void FUN_141acd110(Cls_141acd110* self, int a, uint32_t b, void* c, void* d, void* e, void* f)
{
    if ((self->unk20c & 1) != 0 || (uint32_t)(a - 1) <= 1U) {
        FUN_1400244d0(&DAT_145b0d300, 0);
        void* cmd = FUN_141ad2080(self, a, b, c, d, e, f);
        int32_t idx = *reinterpret_cast<int32_t*>(self);
        void* list = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + idx * 8 + 8);
        FUN_141aee650(list, cmd);
        long val = DAT_145b0d304;
        long next = val - 1;
        if (next == 0) {
            DAT_145b0d300.owningThread = (uint32_t)next;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_145b0d304, next, val);
        } else {
            _InterlockedDecrement(&DAT_145b0d304);
        }
    }
}
}   // namespace f4m_141acd110

// @f4 0x141acd450
namespace f4m_141acd450 {
extern BSSpinLock DAT_145b0d380;

// Holds the spin lock for its scope.
struct BSAutoLock_141acd450
{
    explicit BSAutoLock_141acd450(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_141acd450() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key_141acd450
{
    uint64_t Id() const { return ((uint64_t)high << 32) | low; }

    char pad00[0x48];
    uint32_t low;               // 0x48
    char pad4c[4];
    uint32_t high;              // 0x50
};

struct Node_141acd450
{
    Node_141acd450* next;       // 0x00
    Node_141acd450* prev;       // 0x08
    Key_141acd450* key;         // 0x10
};

// Circular list with a sentinel node.
struct List_141acd450
{
    struct iterator
    {
        iterator(Node_141acd450* n) throw() : node(n) {}
        Key_141acd450* operator*() const throw() { return node->key; }
        iterator& operator++() throw() { node = node->next; return *this; }
        bool operator!=(const iterator& other) const throw() { return node != other.node; }

        Node_141acd450* node;
    };

    iterator begin() const throw() { return iterator(sentinel ? sentinel->next : 0); }
    iterator end() const throw() { return iterator(sentinel); }

    Node_141acd450* sentinel;
};

struct Owner_141acd450
{
    char pad000[0x190];
    List_141acd450 list;        // 0x190
    char pad198[0x20c - 0x198];
    uint32_t flags;             // 0x20c

    bool IsX() const { return (flags >> 3) & 1; }

    bool FUN_141acd450(uint64_t id);
};

// Under the global lock, reports whether the list holds an entry with this id.
bool Owner_141acd450::FUN_141acd450(uint64_t id)
{
    bool found = false;
    if (id && IsX())
    {
        BSAutoLock_141acd450 guard(&DAT_145b0d380);
        List_141acd450::iterator last = list.end();
        for (List_141acd450::iterator it = list.begin(); it != last; ++it)
        {
            if (id == (*it)->Id())
            {
                found = true;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_141acd450

// @f4 0x141acd530
namespace f4m_141acd530 {
extern BSSpinLock DAT_145b0d300;
extern const float DAT_142c54438;        // 1000.0f
extern const NiPoint3 DAT_145c08da0;     // zero point

void FUN_1400244d0(BSSpinLock* lock, uint32_t unused);   // BSSpinLock lock

struct CommandBuffer {
    void FUN_141aee650(void* command);
};

struct CommandState {
    uint32_t flags;        // 0x00 (+0x20c)
    uint32_t unk04;        // 0x04
    uint32_t unk08;        // 0x08
    float frameTime;       // 0x0C (+0x218)
};

struct CommandQueue {
    int32_t current;                // 0x00
    CommandBuffer* buffers[2];      // 0x08

    CommandState& GetState() { return *reinterpret_cast<CommandState*>(reinterpret_cast<uint8_t*>(this) + 0x20c); }
    void* FUN_141ad2080(uint32_t type, uint32_t flags, int64_t value, void* data, void* extra, const NiPoint3* point);
    void FUN_141acd530(float rate);
};

// Stores the frame time for a rate above 1000 and queues a rate command.
void CommandQueue::FUN_141acd530(float rate)
{
    if (rate > DAT_142c54438) {
        CommandState& state = GetState();
        state.frameTime = DAT_142c54438 / rate;
        if (state.flags & 1) {
            FUN_1400244d0(&DAT_145b0d300, 0);
            void* command = FUN_141ad2080(0x29, 0, static_cast<int>(rate), 0, 0, &DAT_145c08da0);
            buffers[current]->FUN_141aee650(command);
            DAT_145b0d300.Unlock();
        }
    }
}
}   // namespace f4m_141acd530

// @f4 0x141acd610
namespace f4m_141acd610 {
extern unsigned int DAT_145b0d21c;
unsigned int FUN_141acd610()
{
    return DAT_145b0d21c;
}
}   // namespace f4m_141acd610

// @f4 0x141acd8b0
namespace f4m_141acd8b0 {
struct MemoryManager {
  void FUN_141b0f450(int *);
  void *FUN_141b0efd0(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
struct AudioAllocation {
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    return DAT_1438cc980.FUN_141b0efd0(size, 0, false);
  }
};
struct MessagePool : AudioAllocation {
  void *free;
  MessagePool *FUN_141add1d0(unsigned);
};
extern MessagePool *DAT_145b0d200;
struct SoundMessageList : AudioAllocation {
  void *head;
  void *tail;
  SoundMessageList() : head(0), tail(0) {}
};
struct SoundMessageStack : AudioAllocation {
  void *head;
  void *tail;
  unsigned count;
  bool active;
  SoundMessageStack() : head(0), tail(0), count(0), active(false) {}
};
extern unsigned DAT_143841bb0, DAT_143841bb4, DAT_143841bb8, DAT_143841bbc;
extern unsigned DAT_143841bc0, DAT_143841bc4, DAT_143841bc8;
struct SoundMap {
  unsigned long long storage;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  SoundMap(void *end)
      : capacity(0), freeCount(0), freeIndex(0), sentinel(end), entries(0) {}
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct SyncFamilies {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  SyncFamilies() {
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&count);
  }
};
struct BSFixedString {
  const char *text;
  void FUN_141b41ca0();
};
extern void DAT_140d4ce70();
struct BSAudioCallbacks {
  void *byID;
  void *byName;
  void (*postProcess)();
  BSAudioCallbacks() : byID(0), byName(0), postProcess(DAT_140d4ce70) {}
};
struct BSAudioInit {
  BSAudioCallbacks callbacks;
  BSFixedString systemName, missingAssetSoundFile;
  void *io;
  unsigned initialCacheSize, maxAudioCacheSize, maxSizeForCachedSound,
      audioHWThread, streamingThreshold;
  float defaultMasterVolume;
  bool runDisabled, enableAudioCache, enableAsyncLoads;
  BSAudioInit() {
    systemName.FUN_141b41ca0();
    missingAssetSoundFile.FUN_141b41ca0();
    io = 0;
    initialCacheSize = 0;
    maxAudioCacheSize = 0;
    maxSizeForCachedSound = 0;
    audioHWThread = 0;
    streamingThreshold = ~0u;
    defaultMasterVolume = 1;
    runDisabled = false;
    enableAudioCache = false;
    enableAsyncLoads = false;
  }
};
class BSAudioManager {
  int messageListIndex, messageProcessingListIndex;
  SoundMessageList *messages[2];
  SoundMessageStack *freeMessages;
  SoundMessageStack *garbageMessages;
  SoundMap soundMap, soundStateMap, movingRefrMap, outputOverrideMap,
      opmFrequencyOverrideMap, multisoundMap, locationOverrideMap;
  SyncFamilies syncManager;
  void *cachedSoundList;
  unsigned currentCacheSize, audioThreadID;
  void *updateThread;
  unsigned audioThreadSleepTime, audioHWThread;
  BSAudioInit initSettings;
  unsigned audioCacheSize, maxAudioCacheSize, maxSizeForCachedSound, stateFlags;
  float masterVolume;
  unsigned char asyncPriorityThreshold;
  float invSpeedInUnitsPerMS;
  BSAudioCallbacks audioCallbacks;

public:
  BSAudioManager();
};

// src: BSAudioManager member layout and audio initialization caller
BSAudioManager::BSAudioManager()
    : messageListIndex(0), messageProcessingListIndex(1),
      soundMap(&DAT_143841bb0), soundStateMap(&DAT_143841bb4),
      movingRefrMap(&DAT_143841bb8), outputOverrideMap(&DAT_143841bbc),
      opmFrequencyOverrideMap(&DAT_143841bc0), multisoundMap(&DAT_143841bc4),
      locationOverrideMap(&DAT_143841bc8), cachedSoundList(0),
      currentCacheSize(0), audioThreadID(0), updateThread(0),
      audioThreadSleepTime(1), audioHWThread(0), audioCacheSize(0),
      maxAudioCacheSize(0), maxSizeForCachedSound(0), stateFlags(0),
      masterVolume(0), asyncPriorityThreshold(64),
      invSpeedInUnitsPerMS(1.0f / 24.0f) {
  void *buffer = AudioAllocation::operator new(sizeof(MessagePool));
  DAT_145b0d200 =
      buffer ? static_cast<MessagePool *>(buffer)->FUN_141add1d0(256) : 0;
  for (unsigned i = 0; i < 2; ++i)
    messages[i] = new SoundMessageList;
  freeMessages = new SoundMessageStack;
  garbageMessages = new SoundMessageStack;
}
}   // namespace f4m_141acd8b0

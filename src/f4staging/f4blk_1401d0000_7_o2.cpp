// src/f4staging/f4blk_1401d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1401d7210
namespace f4m_1401d7210 {
struct SoundResource;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

struct RelativeSoundPath
{
    char buffer[260];
    const char* path;
};

const char* FUN_141b7cd40(char* buffer, uint32_t capacity, const char* path, const char* prefix);
ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
uint32_t FUN_1401d7010(const ResourceId* id, SoundResource* resource);

uint32_t FUN_1401d7210(const char* filename, SoundResource* resource)
{
    RelativeSoundPath relative;
    relative.path = FUN_141b7cd40(relative.buffer, sizeof(relative.buffer), filename, "sound\\");
    ResourceId id;
    FUN_141b6f0e0(&id, relative.path);
    return FUN_1401d7010(&id, resource);
}
}   // namespace f4m_1401d7210

// @f4 0x1401d7330
namespace f4m_1401d7330 {
// src: reasoned name

extern unsigned char DAT_1436da0e8[];

void* FUN_1401d7330()
{
    return DAT_1436da0e8;
}
}   // namespace f4m_1401d7330

// @f4 0x1401d7340
namespace f4m_1401d7340 {
extern const char* const DAT_1436d9c90[2][43];

// src: rows contain IY through FLAP and FemaleIY through FemaleFLAP.
const char* GetLipSyncPhonemeName(int voiceSet, int phoneme)
{
    const char* name = 0;
    if (phoneme >= 0 && phoneme <= 42)
        name = DAT_1436d9c90[voiceSet][phoneme];
    return name;
}
}   // namespace f4m_1401d7340

// @f4 0x1401d7370
namespace f4m_1401d7370 {
// src: PC_PDB_2019 0x1401d7370
// Shared/Misc/LipSynchAnim.cpp

enum SEX {
    SEX_FEMALE = 0,
    SEX_MALE = 1
};

extern float DAT_1458d5640[2][43][54];

namespace LipSynchUtility {
    void TranslateFrameFromOldLipToNewMorphs(
        float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex);
}

void LipSynchUtility::TranslateFrameFromOldLipToNewMorphs(
    float const* apSourcePhonemes, float* apDestMorphs, unsigned int auiTargetCount, SEX aeSex)
{
    memset(apDestMorphs, 0, auiTargetCount * sizeof(float));

    for (unsigned int phoneme = 0; phoneme < 43; ++phoneme) {
        float weight = apSourcePhonemes[phoneme];
        if (weight > 0.0f) {
            const float* apMorphs = DAT_1458d5640[aeSex][phoneme];
            for (unsigned int morph = 0; morph < auiTargetCount; ++morph)
                apDestMorphs[morph] += weight * apMorphs[morph];
        }
    }
}
}   // namespace f4m_1401d7370

// @f4 0x1401d74d0
namespace f4m_1401d74d0 {
enum SEX
{
	SEX_MALE = 0,
	SEX_FEMALE = 1
};

extern const float DAT_1458d9ed0[2][17][54];

struct LipSynchUtility
{
	static void TranslateFrameFromOldLipModifierToNewMorphs(
		float const* apSourceModifiers,
		float* apDestMorphs,
		unsigned int auiTargetCount,
		SEX aeSex);
};

// src: PC_PDB_2019 0x1401d74d0
void LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs(
	float const* apSourceModifiers,
	float* apDestMorphs,
	unsigned int auiTargetCount,
	SEX aeSex)
{
	for (unsigned int i = 0; i < 8; ++i)
	{
		float modifier = apSourceModifiers[i];
		if (modifier > 0.0f)
		{
			float const* weights = DAT_1458d9ed0[aeSex][i];
			for (unsigned int j = 0; j < auiTargetCount; ++j)
			{
				apDestMorphs[j] += modifier * weights[j];
			}
		}
	}
}
}   // namespace f4m_1401d74d0

// @f4 0x1401d7620
namespace f4m_1401d7620 {
extern unsigned DAT_1458dbb94;

// Resource name used to build the WAV stream ID.
struct WavNameID {
    unsigned int uiFile;  // 0x00
    unsigned int uiExt;   // 0x04
    unsigned int uiDir;   // 0x08
};

struct Stream;

// Slot 0 of the stream's vtable is its ref-count release.
struct StreamVTable {
    void (__fastcall *release)(Stream* self, __int64 flags);
};

struct Stream {
    StreamVTable* vtable;   // 0x00
    char pad0008[4];        // 0x08
    unsigned int uiFlags;   // 0x0C
};

struct StreamHandle {
    Stream* pPtr;  // 0x00
};

void FUN_141b6efb0(WavNameID* out, unsigned int file, unsigned int ext);
unsigned int FUN_141b7d3f0(const WavNameID* id, StreamHandle* out);

// Returns whether the equivalent WAV stream opened successfully.
// src: PDB 1.10.155 - LipSynchAnimDB::`anonymous namespace'::WavEquivExists
bool FUN_1401d7620(const WavNameID* arNameID)
{
    unsigned int uiDir = arNameID->uiDir;
    WavNameID wavID;
    FUN_141b6efb0(&wavID, arNameID->uiFile, DAT_1458dbb94);
    wavID.uiDir = uiDir;

    StreamHandle handle;
    handle.pPtr = nullptr;
    unsigned int status = FUN_141b7d3f0(&wavID, &handle);
    Stream* pPtr = handle.pPtr;
    bool clean = (status == 0);

    if (pPtr != nullptr) {
        unsigned int flags = pPtr->uiFlags;
        unsigned int expected;
        unsigned int desired;
        do {
            expected = flags;
            desired = flags - 0x1000u;
            flags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pPtr->uiFlags, (long)desired, (long)expected);
        } while (flags != expected);

        if ((desired & 0xFFFFF000u) == 0)
            pPtr->vtable->release(pPtr, 1);
    }

    return clean;
}
}   // namespace f4m_1401d7620

// @f4 0x1401d76f0
namespace f4m_1401d76f0 {
namespace BSResource {

struct FileID_1401d76f0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_1401d76f0 : public FileID_1401d76f0 {
    uint32_t uiDir;
};

struct Entry_1401d76f0 {
    ID_1401d76f0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_1401d76f0 {
    volatile long v;
    explicit VolInt_1401d76f0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436cb704;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_1401d76f0* FUN_1401d9e90(void* self, const BSResource::ID_1401d76f0& arID);
extern void FUN_1401db6f0(void* self);
extern BSResource::Entry_1401d76f0** FUN_1401dc370(void* self, const BSResource::ID_1401d76f0& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_1401d76f0& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_1401d76f0 {
    volatile long lock;
    uint32_t pad04;
    Entry_1401d76f0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_1401d76f0 expected(cur);
        VolInt_1401d76f0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_1401d76f0 exp2(cur);
            VolInt_1401d76f0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_1401d76f0 desired((long)0x80000000);
        VolInt_1401d76f0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_1401d76f0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_1401d76f0** table, uint32_t cap, Entry_1401d76f0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_1401d76f0* Acquire(const ID_1401d76f0& arID, void (&arFunctor)(const Entry_1401d76f0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1401d76f0
Entry_1401d76f0* REntryCache_1401d76f0::Acquire(const ID_1401d76f0& arID, void (&arFunctor)(const Entry_1401d76f0&)) {
    Entry_1401d76f0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_1401d76f0** ppSlot = FUN_1401dc370(this, arID, &DAT_1436cb704);
        if (ppSlot) {
            Entry_1401d76f0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_1401d76f0*)&DAT_1436cb704);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_1401d9e90(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_1401db6f0(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_1401d76f0** newTable = (Entry_1401d76f0**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_1401d76f0* e = pTable[i];
                if (e && e != (Entry_1401d76f0*)&DAT_1436cb704) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_1401d76f0* e = (Entry_1401d76f0*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_1401d76f0), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_1401d76f0

// @f4 0x1401d7a80
namespace f4m_1401d7a80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool FUN_141b71b00(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class LipSynchAnim;
namespace LipSynchAnimDB {
struct DBTraits;
} // namespace LipSynchAnimDB
namespace BSResource {
typedef EntryCacheTraits<
    LipSynchAnim *,
    EntryDBTraits<LipSynchAnimDB::DBTraits,
                  EntryDB<LipSynchAnimDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::FUN_141b71b00(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436cb704;
ResourceEntry **FUN_1401dc370(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_1401d9e90(Cache *, const ID &);
void FUN_1401db6f0(Cache *);

// src: PC_PDB_2019 0x1401d7a80
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_1401dc370(this, arID, &DAT_1436cb704);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb704;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_1401d9e90(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_1401db6f0(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436cb704)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1401d7a80

// @f4 0x1401d7e40
namespace f4m_1401d7e40 {
struct TreeNode
{
    uint64_t unk00;
    uint64_t unk08;
    TreeNode* left;           // 10
    TreeNode* right;          // 18
    uint64_t unk20;
    uintptr_t parentAndColor; // 28 low bit is the color
};

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* FUN_1401d7e40(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d7e40

// @f4 0x1401d7eb0
namespace f4m_1401d7eb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WorkItem
{
    void* handler;
    void* payload;
    uintptr_t state;
    WorkItem* next;
};

struct SpinLock
{
    volatile long state;

    void Acquire()
    {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct WorkQueue
{
    SpinLock lock;
    WorkItem* head;
    WorkItem** tailLink;

    bool TryPop(WorkItem*& item)
    {
        lock.Acquire();
        WorkItem* headItem = head;
        bool found;
        if (headItem)
        {
            item = headItem;
            head = headItem->next;
            headItem->next = 0;

            found = true;
            if (!head)
                tailLink = &head;
        }
        else
        {
            found = false;
        }
        lock.Release();
        return found;
    }
};

struct DoubleBufferedQueue
{
    WorkQueue buffers[2];
    volatile long active;
};

struct WorkConsumer;

void FUN_1400124f0(WorkConsumer* consumer, WorkItem* item, uint32_t bufferIndex);

void FUN_1401d7eb0(DoubleBufferedQueue* queue, WorkConsumer** consumer)
{

    uint32_t current;
    do
    {
        current = queue->active;
    } while (_InterlockedCompareExchange(&queue->active, (current - 1) & 1, current) != static_cast<long>(current));

    WorkQueue& previous = queue->buffers[current];
    WorkItem* item = 0;
    while (previous.TryPop(item))
        FUN_1400124f0(*consumer, item, current);
}
}   // namespace f4m_1401d7eb0

// @f4 0x1401d7fc0
namespace f4m_1401d7fc0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void FUN_1401d8550(TreeNode** root, TreeNode* node);
extern void FUN_1401d84e0(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool FUN_1401d7fc0(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            FUN_1401d8550(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        FUN_1401d84e0(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_1401d7fc0

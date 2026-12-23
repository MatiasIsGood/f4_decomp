// src/f4staging/f4blk_141ad0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x141ad31a0
namespace f4m_141ad31a0 {
// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (namespace and function names)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pBuffer;          // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    void clear()
    {
        if (pBuffer) {
            Deallocate();
            uiSize = 0;
        }
    }

    unsigned int uiSize;    // 18
};

// src: PC_PDB_2019 (class and member names)
class BSMultisound {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: capacity +0x0c, end sentinel +0x18, entries +0x28.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 08
        Entry* pNext;   // 10
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        Entry* pEntry = Find(akKey);
        const bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiCapacity;  // 0C
    uint8_t pad10[0x18 - 0x10];
    Entry* pSentinel;         // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* pEntries;          // 28
};

extern BSReadWriteLock DAT_145b0d480;  // the multisound map lock

// src: PC_PDB_2019 (class and member names)
class BSAudioManager {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;

    uint8_t pad000[0x118];
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;  // 118
};

// src: PC_PDB_2019 0x141ad31a0
void BSAudioManager::GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const
{
    arListToFill.clear();
    BSAutoReadLock kLock(&DAT_145b0d480);
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiSoundID, pMultisound) && pMultisound) {
        pMultisound->GetForwardingList(auiSoundID, arListToFill);
    }
}
}   // namespace f4m_141ad31a0

// @f4 0x141ad3330
namespace f4m_141ad3330 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void LockForWrite();
  void UnlockWrite();
};
extern BSReadWriteLock DAT_145b0d480;

class BSMultisound;
class BSAudioManager;

struct MultisoundEntry {
  unsigned int key;
  BSMultisound *value;
  MultisoundEntry *next;
};

struct MultisoundMapType {
  unsigned int pad00, capacity, freeList, freeCount;
  void *sentinel;
  void *allocator;
  MultisoundEntry *entries;
};

struct MultisoundCollector {
  BSAudioManager *pManager;
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *pDeadKeys;
};
struct MultisoundRemover {
  BSAudioManager *pManager;
};
extern int FUN_141ad4b60(MultisoundCollector *self, unsigned int key,
                         BSMultisound *value);
extern void FUN_141ad7350(
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *self,
    MultisoundRemover *arFunctor);

static inline bool IsEmptySlot(const MultisoundEntry *cur, const MultisoundEntry *end) {
  return cur < end && cur->next == 0;
}

class BSAudioManager {
public:
  void UpdateMultisounds();

  char pad00[0x120];
  MultisoundMapType MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3330
void BSAudioManager::UpdateMultisounds() {
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> deadKeys;
  DAT_145b0d480.LockForRead();
  MultisoundCollector collector = {this, &deadKeys};
  MultisoundEntry *pEnd = 0;
  MultisoundEntry *pEntry = 0;
  MultisoundEntry *pLast = 0;
  if (MultisoundMap.entries) {
    pEntry = MultisoundMap.entries;
    pLast = MultisoundMap.entries + MultisoundMap.capacity;
    while (IsEmptySlot(pEntry, pLast))
      ++pEntry;
  }
  if (MultisoundMap.entries)
    pEnd = MultisoundMap.entries + MultisoundMap.capacity;
  int eResult = 1;
  while (pEntry != pEnd && eResult == 1) {
    eResult = FUN_141ad4b60(&collector, pEntry->key, pEntry->value);
    do {
      ++pEntry;
    } while (pEntry < pLast && !pEntry->next);
  }
  DAT_145b0d480.UnlockRead();
  DAT_145b0d480.LockForWrite();
  MultisoundRemover remover = {this};
  FUN_141ad7350(&deadKeys, &remover);
  DAT_145b0d480.UnlockWrite();
}
}   // namespace f4m_141ad3330

// @f4 0x141ad37a0
namespace f4m_141ad37a0 {
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  void *GetData() { return ExtendedBuffer.allocator.GetBuffer(); }
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

extern void FUN_141b11be0(void *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline T *beginN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData();
  }
  __forceinline T *endN(unsigned n) {
    if (!n)
      return 0;
    return (T *)this->GetData() + n;
  }
  ~BSTArray() {
    if (this->GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

class BSGameSound {
public:
  unsigned char prefix[0x48];
  struct FileID {
    unsigned uiFile, uiExt, uiDir;
  } File;
  unsigned char playback[0x48];
  unsigned uiSourceID;
};

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, const void *, unsigned,
                          unsigned) throw();
extern void FUN_141adb6f0(void *, const void *) throw();
extern char DAT_142c62ea8[], DAT_142c496c8[], DAT_142c4a948[];
struct AllocatorRef {
  const void *table;
  void *allocator;
  BSTArrayBase::IAllocatorFunctor &get() {
    return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
  }
};
namespace {
struct PendingAudioIO {
  unsigned long long key;
  unsigned handle;
  unsigned pad;
  PendingAudioIO(unsigned long long id, unsigned source)
      : key(id), handle(source) {}
  BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> sounds;
};
} // namespace

class PendingIterBase {
public:
  ~PendingIterBase() {}
};

struct PendingIter : PendingIterBase {
  PendingAudioIO *ptr;
  PendingIter(PendingAudioIO *p) : ptr(p) {}
  PendingAudioIO *operator->() const { return ptr; }
  PendingIter &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const PendingIter &o) const { return ptr != o.ptr; }
};

struct PendingList : public BSTArrayHeapAllocator, public BSTArrayBase {
  __forceinline PendingIter begin() {
    if (!size)
      return PendingIter(0);
    return PendingIter(static_cast<PendingAudioIO *>(data));
  }
  __forceinline PendingIter end() {
    return PendingIter(!size ? 0 : static_cast<PendingAudioIO *>(data) + size);
  }
};

extern PendingList DAT_145b0d288;

// src: PC_PDB_2019 0x141ad37a0
bool TrackPendingIO(BSGameSound *apSound) {
  PendingList &list = DAT_145b0d288;
  unsigned handle = apSound->uiSourceID;
  unsigned idHigh = apSound->File.uiDir;
  unsigned idLow = apSound->File.uiFile;
  bool found = false;
  PendingIter it = list.begin();
  while (!found && it != list.end()) {
    if ((((unsigned long long)idHigh << 32) | idLow) == it->key ||
        (handle && it->handle == handle))
      found = true;
    else
      ++it;
  }
  if (found) {
    BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> &sounds =
        it->sounds;
    const unsigned capacity = it->sounds.ExtendedBuffer.allocator.uiAllocSize;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(&sounds);
    unsigned index =
        sounds.AddUninitialized(functor, capacity, sizeof(apSound));
    if (index != ~0u)
      new (static_cast<BSGameSound **>(sounds.GetData()) + index)
          BSGameSound *(apSound);
  } else {
    PendingAudioIO entry(
        (static_cast<unsigned long long>(idHigh) << 32) | idLow, handle);

    FUN_141b10d00(&entry.sounds);
    AllocatorRef initial = {DAT_142c62ea8, &entry.sounds};
    FUN_141b10d50(&entry.sounds, &initial, 4, sizeof(apSound));
    initial.table = DAT_142c496c8;
    unsigned index;
    {
      AllocatorRef outer = {DAT_142c4a948, &list};
      index = list.AddUninitialized(outer.get(), list.capacity, sizeof(entry));
      outer.table = DAT_142c496c8;
    }
    PendingAudioIO *dest = static_cast<PendingAudioIO *>(list.data) + index;
    if (dest) {
      dest->key = entry.key;
      dest->handle = entry.handle;
      FUN_141adb6f0(&dest->sounds, &entry.sounds);
    }
  }
  return found;
}
}   // namespace f4m_141ad37a0

// @f4 0x141ad39d0
namespace f4m_141ad39d0 {
// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;  // 00
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : item(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

void FUN_141b10fc0(BSTArrayBase* base);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    typedef BSTArrayIterator<T> iterator;

    T* GetItems() { return static_cast<T*>(this->GetData()); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(data); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        T* items = GetItems();
        for (uint32_t i = 0; i < count; ++i) {
            items[index + i].~T();
        }
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

class SoundParams
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(void* source, bool immediate);  // 58
};

struct SoundRequest;

class BSGameSound
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Apply(SoundParams* params, bool immediate);  // 58

protected:
    bool OpenResult(bool success);

    friend void FUN_141ad39d0(SoundRequest* request, bool apply);
};

struct SoundPoolKey;

class SoundParamsPool
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual SoundParams* Acquire(SoundPoolKey* key);  // 18
    virtual void Release(SoundParams* params);        // 20
};

struct SoundEntry
{
    uint64_t key;                           // 00
    uint32_t id;                            // 08
    BSTSmallArray<BSGameSound*, 4> sounds;  // 10
};

struct SoundRequest
{
    char pad00[0x48];
    uint32_t keyLow;  // 48
    uint32_t pad4C;
    uint32_t keyHigh;  // 50
    char pad54[0x9C - 0x54];
    uint32_t id;  // 9C
};

extern SoundParamsPool* DAT_145b0d210;
extern SoundPoolKey DAT_145b0d248;
extern BSTArray<SoundEntry> DAT_145b0d288;

void FUN_141ad3560(BSGameSound* sound, SoundParams* params);

void FUN_141ad39d0(SoundRequest* request, bool apply)
{
    BSTArray<SoundEntry>& entries = DAT_145b0d288;
    uint32_t id = request->id;
    uint32_t keyHigh = request->keyHigh;
    uint32_t keyLow = request->keyLow;
    bool found = false;
    BSTArray<SoundEntry>::iterator it = entries.begin();
    while (!found && it != entries.end()) {
        if (((static_cast<uint64_t>(keyHigh) << 32) | keyLow) == it->key || (id && it->id == id)) {
            found = true;
        } else {
            ++it;
        }
    }
    if (found) {
        SoundEntry& entry = *it;
        if (apply) {
            for (BSGameSound* sound : entry.sounds) {
                SoundParams* params = DAT_145b0d210->Acquire(&DAT_145b0d248);
                params->Apply(request, false);
                FUN_141ad3560(sound, params);
                sound->Apply(params, false);
                DAT_145b0d210->Release(params);
            }
        } else {
            for (BSGameSound* sound : entry.sounds) {
                sound->OpenResult(false);
            }
        }
        entries.RemoveFast(static_cast<uint32_t>(it.item - entries.GetItems()), 1);
    }
}
}   // namespace f4m_141ad39d0

// @f4 0x141ad3ed0
namespace f4m_141ad3ed0 {
// src: engine TLS memory-context slot (allocations made in this scope are tagged with the context)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

class NiAVObject;
class NiPoint3;

// src: PC_PDB_2019 (BSAudio stream the sound streams from; only what this function touches)
class BSAudioStreamSource
{
public:
    virtual ~BSAudioStreamSource();
    virtual void Open() throw();

    uint32_t uiRefCount;                    // 08
    uint32_t uiFlags;                       // 0C
};

// src: PC_PDB_2019 (BSGameSound)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void Func1();
    virtual void Func2();
    virtual void Func3();
    virtual void Func4();
    virtual bool CanCache() throw();

    uint8_t aBaseData[0x48 - 8];
    uint32_t uiFileID;                      // 48
    uint32_t uiPad4C;
    uint32_t uiDirID;                       // 50
    uint8_t aMiddleData[0x68 - 0x54];
    BSAudioStreamSource* pStream;           // 68
};

class BSSoundMessage;

enum SOUND_MSG
{
    SOUND_MSG_LOAD_TO_CACHE = 0x1b
};

// src: PC_PDB_2019 (SoundMessageList)
class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage) throw();
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiID) const throw();

    int iCurrentList;                       // 000
    SoundMessageList* pMessageLists[2];     // 008
    uint8_t aData[0x20c - 0x18];
    uint8_t ucFlags;                        // 20C

protected:
    void AddToCache(BSGameSound* apSound) throw();
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiParam, void* apData, NiAVObject* apObject, const NiPoint3& arPos) throw();

    friend class AudioLoadToCacheTask;
};

extern BSAudioManager* DAT_145b0d208;
extern BSSpinLock DAT_145b0d300;
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 (`anonymous-namespace'::AudioLoadTask, base of the audio loader tasks)
class AudioLoadTaskBase
{
public:
    virtual ~AudioLoadTaskBase();
    virtual void Func1();
    virtual void Run() = 0;

    uint8_t aTaskData[0x60 - 8];
};

// src: PC_PDB_2019 (AudioLoadToCacheTask)
class AudioLoadToCacheTask : public AudioLoadTaskBase
{
public:
    virtual void Run();

    BSGameSound* pSound;                    // 60
};

// src: PC_PDB_2019 0x141ad3ed0
void AudioLoadToCacheTask::Run()
{
    MemoryContextScope kScope(0x2f);
    if (DAT_145b0d208->ucFlags & 1)
    {
        if (!DAT_145b0d208->IsInCache(((unsigned __int64)pSound->uiDirID << 32) | pSound->uiFileID) && pSound->CanCache())
        {
            BSAudioStreamSource* pStream = pSound->pStream;
            if (pStream && (pStream->uiFlags & 0x3000000))
                pStream->Open();
            DAT_145b0d208->AddToCache(pSound);
        }
    }
    BSAudioManager* pManager = DAT_145b0d208;
    BSGameSound* pLoaded = pSound;
    if (pManager->ucFlags & 1)
    {
        DAT_145b0d300.Lock();
        BSSoundMessage* pMessage = pManager->AcquireMessage(SOUND_MSG_LOAD_TO_CACHE, 0, 0, pLoaded, 0, DAT_145c08da0);
        pManager->pMessageLists[pManager->iCurrentList]->AddTail(pMessage);
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141ad3ed0

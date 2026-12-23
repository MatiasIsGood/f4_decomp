// src/f4staging/f4blk_141ad0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x141ad2190
namespace f4m_141ad2190 {
struct AudioThread {
    uint8_t unk00[0x40];
    uint32_t threadID;
    uint8_t unk44[0xc];
    HANDLE semaphore;
    uint8_t unk58[9];
    bool signal;
};
void FUN_141b15a30(AudioThread* thread, uint32_t stackSize, const char* name);
void FUN_141b15b90(AudioThread* thread, uint32_t affinity);
void FUN_141b15bc0(AudioThread* thread, const char* name);
void FUN_141b15ba0(AudioThread* thread, uint32_t priority);

struct AudioSystem {
    void FUN_141ad2190();

    uint8_t unk00[0x19c];
    uint32_t threadID;
    AudioThread* thread;
    uint32_t unk1a8;
    uint32_t affinity;
};

// Starts the audio update thread on first use and signals it.
void AudioSystem::FUN_141ad2190() {
    if (!thread) {
        return;
    }
    if (thread->threadID == 0) {
        FUN_141b15a30(thread, 0x8000, "LibAudioUpdate");
        threadID = thread->threadID;
        FUN_141b15b90(thread, affinity);
        FUN_141b15bc0(thread, "LibAudioUpdate");
        FUN_141b15ba0(thread, 2);
    }
    if (thread->signal) {
        ReleaseSemaphore(thread->semaphore, 1, 0);
    }
}
}   // namespace f4m_141ad2190

// @f4 0x141ad23b0
namespace f4m_141ad23b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *instance, unsigned *fence);
extern void FUN_141b0f2e0(MemoryManager *self, void *mem, bool aligned);
extern void FUN_141add660(void *array);
extern void FUN_141ae57b0(unsigned const &key, void const *value);
extern void FUN_141ae57f0(unsigned const &key, void const *value);
extern void FUN_141ae5820(void const *const &key, void const *const &value);
extern void FUN_141ae5810(void const *const &key, float const &value);
extern void FUN_141ae5830(void const *const &key, void const *value);

static __forceinline void FreeMemory(void *mem) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, mem, false);
}

class SoundReleaser {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void Release(void *sound);
};
extern SoundReleaser *DAT_145b0d210;

class NiAVObject {
public:
  virtual void v0();
  virtual void DeleteThis();
  long refCount;
};

struct BSMultisound {
  void *components[3];
  ~BSMultisound() { FUN_141add660(this); }
  static void operator delete(void *mem) { FreeMemory(mem); }
};

struct SoundEntry {
  unsigned key;
  void *value;
  SoundEntry *next;
  __forceinline void Visit() { DAT_145b0d210->Release(value);
    next = 0;
  }
};
struct StateEntry {
  unsigned key;
  void *value;
  StateEntry *next;
  __forceinline void Visit() {
    FreeMemory(value);
    next = 0;
  }
};
struct MultisoundEntry {
  unsigned key;
  BSMultisound *value;
  MultisoundEntry *next;
  __forceinline void Visit() {
    if (value)
      delete value;
    next = 0;
  }
};
struct CallbackEntry {
  unsigned key;
  void *value[2];
  CallbackEntry *next;
  __forceinline void Visit() { FUN_141ae57b0(key, &value); 
    next = 0;
  }
};
struct MovingEntry {
  unsigned key;
  NiAVObject *value;
  MovingEntry *next;
  __forceinline void Visit() {
    FUN_141ae57f0(key, &value);
    NiAVObject *old = value;
    next = 0;
    if (old) {
      unsigned count = _InterlockedDecrement(&old->refCount);
      if (count == 0)
        old->DeleteThis();
    }
  }
};
struct OutputEntry {
  const void *key;
  const void *value;
  OutputEntry *next;
  __forceinline void Visit() { FUN_141ae5820(key, value); 
    next = 0;
  }
};
struct FrequencyEntry {
  const void *key;
  float value;
  FrequencyEntry *next;
  __forceinline void Visit() { FUN_141ae5810(key, value); 
    next = 0;
  }
};
struct LocationEntry {
  const void *key;
  float value[3];
  LocationEntry *next;
  __forceinline void Visit() { FUN_141ae5830(key, &value); 
    next = 0;
  }
};

template <class E> struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  void *sentinel, *allocator;
  E *entries;
  __forceinline void Clear() {
    if (entries) {
      E *entry = entries;
      unsigned n = capacity;
      if (n)
        do {
          --n;
          if (entry->next)
            entry->Visit();
          ++entry;
        } while (n);
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }
};
template <class E> struct ScatterTable {
  void *pad00;
  ScatterBase<E> table;
};

struct CallbackTable {
  void *pad00;
  unsigned pad08, capacity;
  unsigned long long freeSlots;
  void *sentinel, *allocator;
  CallbackEntry *entries;
};
extern CallbackTable DAT_143841b80;

class BSAudioManager {
  char pad00[0x28];
  ScatterTable<SoundEntry> SoundMap;
  ScatterTable<StateEntry> SoundStateMap;
  ScatterTable<MovingEntry> MovingRefrMap;
  ScatterTable<OutputEntry> OutputOverrideMap;
  ScatterTable<FrequencyEntry> OPMFrequencyOverrideMap;
  ScatterTable<MultisoundEntry> MultisoundMap;
  ScatterTable<LocationEntry> LocationOverrideMap;

protected:
  void ClearMaps();
};

// src: PC_PDB_2019 0x141ad23b0
void BSAudioManager::ClearMaps() {
  SoundMap.table.Clear();
  SoundStateMap.table.Clear();
  MultisoundMap.table.Clear();
  CallbackTable &global = DAT_143841b80;
  if (global.entries) {
    CallbackEntry *entry = global.entries;
    unsigned n = global.capacity;
    if (n)
      do {
        --n;
        if (entry->next)
          entry->Visit();
        ++entry;
      } while (n);
    FreeMemory(global.entries);
    global.entries = 0;
  }
  global.capacity = 0;
  global.freeSlots = 0;
  MovingRefrMap.table.Clear();
  OutputOverrideMap.table.Clear();
  OPMFrequencyOverrideMap.table.Clear();
  LocationOverrideMap.table.Clear();
}
}   // namespace f4m_141ad23b0

// @f4 0x141ad2700
namespace f4m_141ad2700 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apInstance, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSTListHeapAllocator
{
};

template <class T, class Allocator>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    __declspec(noalias) bool AddFront(const T& arItem);

    bool IsEmpty() const { return !pSentinel || pSentinel->pNext == pSentinel; }

    void RemoveNode(Node* apNode)
    {
        apNode->pPrev->pNext = apNode->pNext;
        apNode->pNext->pPrev = apNode->pPrev;
        apNode->pPrev = 0;
        apNode->pNext = 0;
        GetMemoryManager().Deallocate(apNode, false);
    }

    Node* pSentinel;
};

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetDataSize() const;

    unsigned int uiRefCount;
    unsigned int uiStateFlags;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BSResource
{
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}


class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot10();
    virtual void CopyFrom(BSGameSound* apSource, bool abFull);

    unsigned int GetCachedSize() const
    {
        if (spSource && (spSource->uiStateFlags & 0x3000000))
            return spSource->GetDataSize();
        return 0;
    }

    void* pMonitors;
    unsigned int uiMonitorCapacity;
    unsigned int uiMonitorSize;
    void* pMonitorBuffer[3];
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    void* pQueuedMessagesHead;
    void* pQueuedMessagesTail;
    BSTSmartPointer<BSAudioDataSrcBase> spSource;
    const void* pCategory;
    const void* pOutputModel;
    const void* pEffectChain;
    unsigned __int64 uiLastPositionSetTime;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    unsigned short usStaticAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usFaderAttenuation;
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;
    unsigned char ucPriority;
    unsigned char ucMaxDistCoeff;
    unsigned char ucReverbIndex;
};

class BSGameSoundFactory
{
public:
    virtual ~BSGameSoundFactory();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual BSGameSound* Create(const void* apType);
    virtual void Destroy(BSGameSound* apSound);
};

extern BSGameSoundFactory* DAT_145b0d210;
extern volatile long DAT_145b0d218;
extern const char DAT_145b0d248;
extern BSSpinLock DAT_145b0d380;

struct ScatterTableStorage
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned int uiReserved0c;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    void* pReserved28;
};

struct BSAudioInitStorage
{
    void* pReserved[10];
};

class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiFileKey) const;
    void AddToCache(BSGameSound* apToCache);

    void AddCachedSound(BSGameSound* apSound) { CachedSoundList.AddFront(apSound); }

    bool QStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    void* pMessages[2];
    void* pFreeMessages;
    void* pGarbageMessages;
    ScatterTableStorage SoundMap;
    ScatterTableStorage SoundStateMap;
    ScatterTableStorage MovingRefrMap;
    ScatterTableStorage OutputOverrideMap;
    ScatterTableStorage OPMFrequencyOverrideMap;
    ScatterTableStorage MultisoundMap;
    ScatterTableStorage LocationOverrideMap;
    void* SyncManager[3];
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
    unsigned int uiAudioThreadID;
    void* pUpdateThread;
    unsigned int uiAudioThreadSleepTime;
    unsigned int uiAudioHWThread;
    BSAudioInitStorage InitSettings;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiStateFlags;
};

void BSAudioManager::AddToCache(BSGameSound* apToCache)
{
    if (QStateFlag(3))
    {
        const unsigned int uiMaxSize = uiMaxSizeForCachedSound;
        if (apToCache && apToCache->GetCachedSize() <= uiMaxSize &&
            !(apToCache->uiSoundTypeFlags & 0x80) && apToCache->ucPriority <= 0x80)
        {
            DAT_145b0d380.Lock();
            if (!IsInCache((static_cast<unsigned __int64>(apToCache->File.uiDir) << 32) | apToCache->File.uiFile))
            {
                BSGameSound* pnewCopy = DAT_145b0d210->Create(&DAT_145b0d248);
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags;
                pnewCopy->CopyFrom(apToCache, false);
                pnewCopy->uiSoundID = _InterlockedIncrement(&DAT_145b0d218);
                BSGameSound* pCopy = pnewCopy;
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags | 0x40;
                CachedSoundList.AddFront(pnewCopy);
                uiCurrentCacheSize += pCopy->GetCachedSize();
                while (uiCurrentCacheSize > uiAudioCacheSize && !CachedSoundList.IsEmpty())
                {
                    BSTList<BSGameSound*, BSTListHeapAllocator>::Node* pNode = CachedSoundList.pSentinel->pPrev;
                    if (pCopy == pNode->Item)
                        break;
                    BSGameSound* poldCachedSound = pNode->Item;
                    pNode->pPrev->pNext = pNode->pNext;
                    pNode->pNext->pPrev = pNode->pPrev;
                    pNode->pPrev = 0;
                    pNode->pNext = 0;
                    GetMemoryManager().Deallocate(pNode, false);
                    if (poldCachedSound->uiSoundTypeFlags & 0x200)
                    {
                        CachedSoundList.AddFront(poldCachedSound);
                    }
                    else
                    {
                        uiCurrentCacheSize -= poldCachedSound->GetCachedSize();
                        DAT_145b0d210->Destroy(poldCachedSound);
                    }
                }
            }
            DAT_145b0d380.Unlock();
        }
    }
}
}   // namespace f4m_141ad2700

// @f4 0x141ad2eb0
namespace f4m_141ad2eb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141ad2eb0
{
    explicit ScopedMemoryContext_141ad2eb0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141ad2eb0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Node_141ad2eb0
{
    char pad00[0x48];
    uint32_t idLow;         // 0x48
    uint32_t idHigh;        // 0x4c? placeholder
    uint32_t idHigh2;       // 0x50
    char pad54[0x94 - 0x54];
    uint32_t flags94;       // 0x94
    uint32_t flags98;       // 0x98
};

struct Owner_141ad2eb0
{
    char pad00[0x208];
    uint32_t key;           // 0x208
    bool FUN_141ad2eb0(Node_141ad2eb0* node);
};

struct Queue_141ad2eb0;
extern Queue_141ad2eb0* DAT_145fff088;

bool FUN_141b48030() throw();
bool FUN_141aeb330(Node_141ad2eb0* node, uint32_t key) throw();
bool FUN_141acd450(Owner_141ad2eb0* owner, uint64_t id) throw();
void* AllocateDefaultAlignedBytes(size_t size) throw();
void* FUN_141adce40(void* memory, Node_141ad2eb0* node) throw();
void FUN_141ca3220(Queue_141ad2eb0* queue, void* item) throw();

bool Owner_141ad2eb0::FUN_141ad2eb0(Node_141ad2eb0* node)
{
    ScopedMemoryContext_141ad2eb0 context(0x2f);
    bool result = false;
    if (!FUN_141b48030() && DAT_145fff088 && FUN_141aeb330(node, key)
        && !FUN_141acd450(this, ((uint64_t)node->idHigh2 << 32) | node->idLow))
    {
        node->flags94 |= 0x40;
        void* memory = AllocateDefaultAlignedBytes(0x68);
        void* item = memory ? FUN_141adce40(memory, node) : 0;
        node->flags98 |= 1;
        FUN_141ca3220(DAT_145fff088, item);
        result = true;
    }
    return result;
}
}   // namespace f4m_141ad2eb0

// src/f4staging/f4blk_141ac0000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141aca190
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141aca190 {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// The block of a small array: the items live inside the object until they outgrow it.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapItems;
        void* localItems[4];
    };
};

template <class T>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() { Clear(); }

    T* Items() { return static_cast<T*>(isLocal ? static_cast<void*>(localItems) : heapItems); }

    void Clear()
    {
        if (Items()) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void DestructItems(uint32_t first, uint32_t count)
    {
        T* items = static_cast<T*>(data) + first;
        for (uint32_t index = 0; index < count; ++index) {
            items[index].~T();
        }
    }

    void Clear()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};

class BSGameSound;

// The sounds waiting on one loading request.
struct PendingSoundRequest {
    uint64_t requestKey;
    uint64_t requestData;
    BSTSmallArray<BSGameSound*> sounds;
};

extern int32_t DAT_145b0d21c;                         // audio requests still being served
extern BSTArray<PendingSoundRequest> DAT_145b0d288;   // requests waiting for their sounds

class SoundMessageList {
public:
    void Clear();
};

class SoundMessageStack {
public:
    void Clear();
};

class BSAudioManagerThread {
public:
    virtual ~BSAudioManagerThread();
};

// A hash map's table header.
struct SoundHashMap {
    uint64_t hashPolicy;
    uint32_t reserved;
    uint32_t tableSize;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

struct SyncedPlaybackManager {
    void* families;
    uint32_t familyCapacity;
    uint32_t familyCount;
    uint64_t lock;
};

class BSAudioManager {
public:
    void Shutdown();

    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    SoundHashMap SoundMap;
    SoundHashMap SoundStateMap;
    SoundHashMap MovingRefrMap;
    SoundHashMap OutputOverrideMap;
    SoundHashMap OPMFrequencyOverrideMap;
    SoundHashMap MultisoundMap;
    SoundHashMap LocationOverrideMap;
    SyncedPlaybackManager SyncManager;
    void* CachedSoundList;
    uint32_t uiCurrentCacheSize;
    uint32_t uiAudioThreadID;
    BSAudioManagerThread* pUpdateThread;
    uint32_t uiAudioThreadSleepTime;
    uint32_t uiAudioHWThread;
    uint64_t InitSettings[10];
    uint32_t uiAudioCacheSize;
    uint32_t uiMaxAudioCacheSize;
    uint32_t uiMaxSizeForCachedSound;
    uint32_t uiStateFlags;

protected:
    void StopAudioThread();
};

// Stops the audio system: waits for requests in flight, drops the pending ones, stops and frees the update
// thread and empties the message queues.
// src: PC_PDB_2019 0x141aca190
void BSAudioManager::Shutdown()
{
    AllocationContextScope scope;
    scope.Enter(0x2e);

    uiStateFlags &= ~1u;
    while (DAT_145b0d21c != 0) {
        Sleep(1);
    }
    DAT_145b0d288.Clear();

    StopAudioThread();
    delete pUpdateThread;
    pUpdateThread = 0;

    for (uint32_t index = 0; index < 2; ++index) {
        pMessages[index]->Clear();
    }
    pFreeMessages->Clear();
    pGarbageMessages->Clear();

    scope.Leave();
}
}   // namespace f4m_141aca190
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

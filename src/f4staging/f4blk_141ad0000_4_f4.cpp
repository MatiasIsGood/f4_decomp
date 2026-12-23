// src/f4staging/f4blk_141ad0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x141ad4020
namespace f4m_141ad4020 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            FUN_1400244d0(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern NiPoint3 DAT_145c08da0;
extern BSSpinLock DAT_145b0d300;

struct Sound;
struct SoundList;
void FUN_141aeeaf0(Sound* sound, uint64_t flags);
void* FUN_141ad2080(struct AudioManager* manager, uint32_t type, uint64_t a, uint64_t b, Sound* sound, uint64_t c, const NiPoint3* position);
void FUN_141aee650(SoundList* list, void* message);

struct AudioManager {
    int32_t current;
    uint32_t unk04;
    SoundList* lists[0x40];
    uint8_t unk208[4];
    uint8_t flags;
};

extern AudioManager* DAT_145b0d208;

struct AudioLoadToCacheTask {
    void FUN_141ad4020();

    uint8_t unk00[0x60];
    Sound* sound;
};

// Loads the sound into the cache and queues a notification when the manager is running.
void AudioLoadToCacheTask::FUN_141ad4020() {
    FUN_141aeeaf0(sound, 0);
    Sound* current = sound;
    AudioManager* manager = DAT_145b0d208;
    if (manager->flags & 1) {
        BSAutoLock lock(&DAT_145b0d300);
        void* message = FUN_141ad2080(manager, 0x1b, 0, 0, current, 0, &DAT_145c08da0);
        FUN_141aee650(manager->lists[manager->current], message);
    }
}
}   // namespace f4m_141ad4020

// @f4 0x141ad41e0
namespace f4m_141ad41e0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const K& key) const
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const K& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    bool GetAt(const K& key, V& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return GetAt(entries, hash, key, value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class BSISoundCategory;
class BSISoundOutputModel;
class BSIAudioEffectChain;

class BSGameSound {
public:
    virtual ~BSGameSound();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    uint32_t fileId0;
    uint32_t fileId1;
    uint32_t fileId2;
    uint32_t fileId3;
    void* pQueuedMessagesHead;
    void* pQueuedMessagesTail;
    void* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;

    void SetVolume(float afVolume);
    bool GetStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
};

namespace {
class VolumeFadeDesc : public BSIntrusiveRefCounted {
public:
    uint32_t uiPad04;
    uint64_t uiElapsed;
    float fStartVolume;
    float fTargetVolume;
    float fEndVolume;
    uint32_t uiFadeInTime;
    uint32_t uiHoldEndTime;
    uint32_t uiTotalEndTime;

    float CalcCurrentVolume();
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            MemoryManager::Instance().Deallocate(apObject, false);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSAudioManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSTHashMap<unsigned int, BSGameSound*> soundMap;
};

// Functor representing BSAudioManager's volume-fade update lambda.
// src: PC_PDB_2019 0x141ad41e0
struct lambda_1c3be51a521af226b955b19dcd9141ec {
    BSAudioManager* pThis;
    uint64_t* pElapsed;

    BSContainer::ForEachResult operator()(unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x141ad41e0
BSContainer::ForEachResult lambda_1c3be51a521af226b955b19dcd9141ec::operator()(
    unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const
{
    uint64_t bRemove = 0; // Q14: 64-bit flag with low-byte test keeps the zeroed register live in edi/dil across the volume calls
    BSGameSound* pSound = 0;
    if (pThis->soundMap.GetAt(auiSoundID, pSound)) {
        if (pSound->GetStateFlag(7)) {
            aspFadeDesc->uiElapsed += *pElapsed;
            pSound->SetVolume(aspFadeDesc->CalcCurrentVolume());
            if (aspFadeDesc->uiHoldEndTime > 0)
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiTotalEndTime;
            else
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiFadeInTime;
        }
    } else {
        bRemove = 1;
    }
    if (!static_cast<uint8_t>(bRemove)) // Q14: low-byte test matches test dil, dil and restores r8 for the table pointer
        return BSContainer::kContinue;
    arbRemove = true;
    return BSContainer::kContinue;
}
}   // namespace f4m_141ad41e0

// src/f4staging/f4blk_141ac0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141acc0a0
namespace f4m_141acc0a0 {
class NiAVObject;
class BSSoundMessage;
enum SOUND_MSG { SOUND_MSG_DUMMY };

extern NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO
extern float DAT_142c54438;     // 1000.0f
extern BSSpinLock DAT_145b0d300;    // MessageSpinLock

class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage);
};

class BSAudioManager
{
public:
    void SetFrequency(unsigned int auiSoundID, float afNewFrequency);
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeType, unsigned int auiSoundID, __int64 aiData, void* apData, NiAVObject* apObject, const NiPoint3& arLocation);

public:
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[16];
    char pad88[0x20c - 0x88];
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 0x141acc0a0
void BSAudioManager::SetFrequency(unsigned int auiSoundID, float afNewFrequency)
{
    if (uiStateFlags & 1)
    {
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        afNewFrequency *= DAT_142c54438;
        BSSoundMessage* msg = AcquireMessage((SOUND_MSG)15, auiSoundID, (int)afNewFrequency, 0, 0, DAT_145c08da0);
        pMessages[iMessageListIndex]->AddTail(msg);
    }
}
}   // namespace f4m_141acc0a0

// @f4 0x141acca00
namespace f4m_141acca00 {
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

struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_145b0d300;
extern uint8_t DAT_145c08da0[];

struct MessageQueue;
void FUN_141aee650(MessageQueue* queue, void* message);

struct AudioSystem {
    void* FUN_141ad2080(uint32_t type, uint32_t id, uint32_t flag, void* a, void* b, void* context);
    void FUN_141acca00(uint32_t id, bool flag);

    int32_t current;
    uint32_t pad04;
    MessageQueue* queues[0x40];
    uint32_t unk208;
    uint32_t flags;
};

// Posts message 0x26 for the id when the system is running.
void AudioSystem::FUN_141acca00(uint32_t id, bool flag) {
    if (flags & 1) {
        LockGuard guard(&DAT_145b0d300);
        void* message = FUN_141ad2080(0x26, id, flag, 0, 0, DAT_145c08da0);
        FUN_141aee650(queues[current], message);
    }
}
}   // namespace f4m_141acca00

// @f4 0x141accc40
namespace f4m_141accc40 {
class NiAVObject;
enum SOUND_MSG {};
struct RenderCommand {};
class BSSoundMessage : public RenderCommand {};

class RenderCommandList {
public:
    void PushBack(RenderCommand* a_command);
};

extern BSSpinLock DAT_145b0d300;
extern NiPoint3 DAT_145c08da0;

class BSAudioManager {
public:
    void CloneSound(unsigned int auiSourceID, unsigned int auiDestID);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG a_type, uint32_t a_id, int64_t a_value, void* a_data, NiAVObject* a_object, const NiPoint3& a_position);

public:
    int32_t current;                    // +0x00
    uint32_t unk04;
    RenderCommandList* lists[0x40];     // +0x08
    uint32_t unk208;
    uint32_t flags;                     // +0x20c
};

// src: PC_PDB_2019 0x141accc40
// When the manager is running: queues a clone message (type 0x30) from the source sound to the destination.
void BSAudioManager::CloneSound(unsigned int auiSourceID, unsigned int auiDestID)
{
    if (flags & 1) {
        BSAutoLock<BSSpinLock> guard(DAT_145b0d300);
        BSSoundMessage* message = AcquireMessage(static_cast<SOUND_MSG>(0x30), auiSourceID, auiDestID, 0, 0, DAT_145c08da0);
        lists[current]->PushBack(message);
    }
}
}   // namespace f4m_141accc40

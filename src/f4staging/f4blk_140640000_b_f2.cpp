// src/f4staging/f4blk_140640000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14064bf20
namespace f4m_14064bf20 {
class BF20SoundObject;
class BF20AudioManager;

// A sound handle as this code uses it: the sound object at +0x10 and its state at +0x18.
struct BF20SoundHandle {
    char unk00[0x10];             // 00
    BF20SoundObject* object;      // 10
    uint32_t state;               // 18
};

// The settings that can silence sounds: a count at +0x1E0.
struct BF20SoundSettings {
    char unk000[0x1E0];   // 000
    uint32_t muteCount;   // 1E0
};

extern BF20SoundSettings* DAT_1458d0898;  // the sound settings
extern bool DAT_1458d08b3;                // whether sounds are off

bool FUN_141ac81f0(BF20SoundHandle* handle);                     // whether the handle's sound is ready
BF20AudioManager* FUN_141ac9a70();                               // the audio manager
void FUN_141aca5d0(BF20AudioManager* manager, BF20SoundHandle* handle, void* source, float delay, uint32_t flags,
                   void* unk);                                   // starts the sound
bool FUN_14064bec0(BF20SoundHandle* handle, uint32_t timeout);   // waits for the sound
bool FUN_141ac8150(BF20SoundHandle* handle);                     // whether the sound is playing
void FUN_141ac8040(BF20SoundHandle* handle);                     // plays the sound
float FUN_141ac8420(BF20SoundHandle* handle);                    // the sound's volume
void FUN_141ac8450(BF20SoundHandle* handle, float volume);       // sets the sound's volume

// src: reasoned name (plays a sound at a volume; the real name is not known yet).
// Unless sounds are muted or off: makes sure the handle's sound is started and playing, then sets its volume when it
// differs by more than 0.01.
void FUN_14064bf20(BF20SoundHandle* handle, float volume)
{
    if (DAT_1458d0898->muteCount > 0 || DAT_1458d08b3) {
        return;
    }
    const bool notReady = handle->state != 3;
    if (handle->object && !FUN_141ac81f0(handle)) {
        void* source = handle->object ? reinterpret_cast<char*>(handle->object) + 0x20 : NULL;
        const uint32_t flags = notReady ? 0x800 : 0;
        FUN_141aca5d0(FUN_141ac9a70(), handle, source, 0.0f, flags, NULL);
    }
    if (!notReady || FUN_14064bec0(handle, 1000)) {
        if (!FUN_141ac8150(handle)) {
            FUN_141ac8040(handle);
        }
    }
    if (fabsf(FUN_141ac8420(handle) - volume) > 0.01f) {
        FUN_141ac8450(handle, volume);
    }
}
}   // namespace f4m_14064bf20

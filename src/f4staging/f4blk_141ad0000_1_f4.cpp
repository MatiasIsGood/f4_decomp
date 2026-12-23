// src/f4staging/f4blk_141ad0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x141ad1eb0
namespace f4m_141ad1eb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141ad1eb0 {
    explicit MemoryContextScope_141ad1eb0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141ad1eb0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSSoundMessage {
public:
    const BSSoundMessage& operator=(const BSSoundMessage& a_other);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* apInitializer);

public:
    uint8_t unk00[0x18];
    SoundMessageStack* stack;   // +0x18
};

extern BSSpinLock DAT_145b0d300;

// src: PC_PDB_2019 0x141ad1eb0
// Takes a free message off the stack under the global lock (memory context 0x2e) and copies the initializer into it.
BSSoundMessage* BSAudioManager::GetFreeMessage(BSSoundMessage* apInitializer)
{
    MemoryContextScope_141ad1eb0 context(0x2e);
    BSAutoLock<BSSpinLock> guard(DAT_145b0d300);
    BSSoundMessage* message = stack->Pop();
    if (apInitializer) {
        *message = *apInitializer;
    }
    return message;
}
}   // namespace f4m_141ad1eb0

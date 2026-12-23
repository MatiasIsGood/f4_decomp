// src/f4staging/f4blk_140de0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140de9e40
namespace f4m_140de9e40 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

class PlayerCommandTypeEvent;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    __forceinline void SetValue(const uint32_t& a_value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = !(value == a_value);
        if (changed & changed) {
            value = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<uint32_t> value;   // +0x08
    BSSpinLock lock;                    // +0x10
};

class PlayerCharacter {
public:
    void ClearCommandType();

    uint8_t unk000[0xb20];
    BSTValueEventSource<PlayerCommandTypeEvent> source;   // +0xb20
};

// src: PC_PDB_2019 0x140de9e40
// Sets the command type event source's value to none and broadcasts it when it changed.
void PlayerCharacter::ClearCommandType()
{
    source.SetValue(0);
}
}   // namespace f4m_140de9e40

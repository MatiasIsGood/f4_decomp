// src/f4staging/f4blk_140a10000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140a1b500
namespace f4m_140a1b500 {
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

class PlayerAmmoCountEvent;

struct PlayerAmmoCounts {
    bool operator==(const PlayerAmmoCounts& a_rhs) const { return ClipAmmo == a_rhs.ClipAmmo && ReserveAmmo == a_rhs.ReserveAmmo; }

    uint32_t ClipAmmo;      // +0x00
    uint32_t ReserveAmmo;   // +0x04
};

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    bool SetValueIfDifferent(const PlayerAmmoCounts& arValue);

    uint64_t unk00;
    BSTValueOptional<PlayerAmmoCounts> value;   // +0x08
    BSSpinLock lock;                            // +0x14
};

// src: PC_PDB_2019 0x140a1b500
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<PlayerAmmoCountEvent>::SetValueIfDifferent(const PlayerAmmoCounts& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace f4m_140a1b500

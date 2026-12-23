// src/f4staging/f4blk_140a00000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x140a09490
namespace f4m_140a09490 {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& rhs);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.bHasValue) {
                if (bHasValue) {
                    value = rhs.value;
                } else {
                    ::new (&value) T(rhs.value);
                    bHasValue = true;
                }
            } else if (bHasValue) {
                bHasValue = false;
            }
        }
        return *this;
    }
    T value;          // 00
    bool bHasValue;   // 20
};
struct PlayerActiveEffectIconsEvent {};
template <class Evt>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
private:
    void OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS);
public:
    BSTOptional<PlayerActiveEffectIcons> optValue;   // 08
    bool bChanged;                                   // 30
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock kLock;                                // 38
};

// src: PC_PDB_2019 0x140a09490
template <>
void BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS) {
    BSAutoLock<BSSpinLock> kLocker(kLock);
    optValue = arRHS;
    bChanged = true;
}
}   // namespace f4m_140a09490

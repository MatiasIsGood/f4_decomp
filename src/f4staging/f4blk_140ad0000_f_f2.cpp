// src/f4staging/f4blk_140ad0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140adfe90
namespace f4m_140adfe90 {
// BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent
// src: PC_PDB_2019 0x140adfe90
// Original unit: Game/Interface/HUD/HUDTargetHealthModel.cpp (HUDTargetHealthModel.obj)

// ---------------------------------------------------------------------------
// Support types.  None of these live in the shared include/ headers yet, so they are
// declared here with the layouts the 2019-10-20 PC development build reports.
// ---------------------------------------------------------------------------

// A reference-counted, interned string handle.  src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString {
public:
    // Two handles compare by their interned pointer, not by the characters they spell.
    bool operator==(const BSFixedString& arOther) const { return m_psz == arOther.m_psz; }

    const char* m_psz;
};

// The payload the enemy health bar displays.  src: PC_PDB_2019 (struct HUDEnemyHealthDisplayData, 24 bytes)
struct HUDEnemyHealthDisplayData {
    // Field-by-field equality, in the order the engine weighs them: the warning colour
    // decides the bar's look, the two health values drive its fill, and the three
    // icons sit on top of it.
    int operator==(const HUDEnemyHealthDisplayData& arOther) const
    {
        return UseHUDWarningColor == arOther.UseHUDWarningColor &&
               BackgroundHealth == arOther.BackgroundHealth &&
               EnemyHealth == arOther.EnemyHealth &&
               TargetName == arOther.TargetName &&
               ShowLegendaryIcon == arOther.ShowLegendaryIcon &&
               ShowSkullIcon == arOther.ShowSkullIcon;
    }

    BSFixedString TargetName;
    float EnemyHealth;
    float BackgroundHealth;
    bool UseHUDWarningColor;
    bool ShowLegendaryIcon;
    bool ShowSkullIcon;
};

// A value that may or may not be present.  src: PC_PDB_2019 (class BSTOptional<T>, 32 bytes:
// the aligned value storage at +0, the presence flag at +24)
template <class T>
class BSTOptional {
public:
    void SetValue(const T& arValue);  // 0x140a2dc30

    bool SetValueIfDifferent(const T& arValue);

    T value;
    bool hasValue;
};

// ---------------------------------------------------------------------------

// Publish the payload only when it actually changed, so the HUD is not rebuilt on every
// frame that reports the same enemy.  Returns whether a new value was stored.
bool BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent(const HUDEnemyHealthDisplayData& arValue)
{
    // An absent value never matches, so the first report always publishes.
    const int nSame = hasValue && (value == arValue);
    const unsigned char cSame = static_cast<unsigned char>(nSame);
    const bool bDifferent = (cSame == 0);
    if (bDifferent) {
        SetValue(arValue);
    }
    return bDifferent;
}
}   // namespace f4m_140adfe90

// @f4 0x140adff50
namespace f4m_140adff50 {
struct Data_adff50 {
    uint64_t q00;
    float f08;
    float f0c;
    uint8_t b10;
    uint8_t b11;
    uint8_t b12;
    uint8_t unk13[5];
    uint8_t b18;
    uint8_t unk19[7];

    bool Equals(const Data_adff50* rhs) const {
        return b18 &&
               b10 == rhs->b10 &&
               f0c == rhs->f0c &&
               f08 == rhs->f08 &&
               q00 == rhs->q00 &&
               b11 == rhs->b11 &&
               b12 == rhs->b12;
    }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_140adff50 {
    uint8_t unk00[0x8];
    Data_adff50 opt8;
    BSSpinLock lock28;

    bool TargetFunc(const Data_adff50* rhs);
};

extern "C" void FUN_140a2dc30(Data_adff50*, const Data_adff50*);
extern "C" void FUN_140a5c250(void*);

bool Obj_140adff50::TargetFunc(const Data_adff50* rhs) {
    LockGuard guard(&lock28);
    bool diff = !opt8.Equals(rhs);
    if (diff) {
        FUN_140a2dc30(&opt8, rhs);
        FUN_140a5c250(this);
    }
    return diff;
}
}   // namespace f4m_140adff50

// src/f4staging/f4blk_140a90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140a90fb0
namespace f4m_140a90fb0 {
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

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    void ClearValue();
    __forceinline void SetValue(const bool& a_value)
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        const bool changed = !(OptionalValue == a_value);
        if (changed & changed) {
            OptionalValue = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<bool> OptionalValue;   // +0x08
    BSSpinLock DataLock;                    // +0x0c
};

class InputEvent {
public:
    uint8_t unk00[0x18];
    InputEvent* next;   // +0x18
};

class BSInputEventUser {
public:
    void HandleInputEvent(const InputEvent* a_event);

    uint8_t unk00[0x10];
};

struct HUDModes {
    uint8_t ValidHUDModesA[0x18];           // BSTArray<HUDModeType>
    uint32_t ePowerArmorHUDVisibilityRule;  // +0x18
    bool bCanBeVisible;                     // +0x1c
};

class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class BlockPipboyOpeningEvent;

class HUDQuickContainerDataModel : public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    void UpdateRolloverSuppressed();
    void BeforeOpeningAnotherMenu();
    void ResetQuickContainerModelData();

public:

    uint8_t unk010[0x30];
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;   // +0x40
    uint8_t unk058[0xb8];
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;     // +0x110
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;     // +0x128
    uint8_t unk140[0xf0];
    HUDModes ValidHUDModes;                                              // +0x230
    uint8_t unk250[0x2c];
    int ExcludingMenusOpenCounter;                                       // +0x27c
};

// src: PC_PDB_2019 0x140a90fb0
// Lets the Pip-Boy open again, then hands every queued input event to the input user.
void HUDQuickContainerDataModel::ProcessInputEventQueue(const InputEvent* apQueueHead)
{
    BlockPipboyOpening.SetValue(false);
    for (const InputEvent* event = apQueueHead; event; event = event->next) {
        HandleInputEvent(event);
    }
}
}   // namespace f4m_140a90fb0

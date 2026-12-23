// src/f4staging/f4blk_141280000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14128ba20
namespace f4m_14128ba20 {
class NiPoint2 {
public:
    float x;
    float y;

    NiPoint2(float x, float y) : x(x), y(y) {}
    bool operator==(const NiPoint2& rhs) const { return x == rhs.x && y == rhs.y; }
    bool operator!=(const NiPoint2& rhs) const { return !(*this == rhs); }
};

extern "C" const NiPoint2 DAT_145c08fd8;
extern "C" const float DAT_143807d50;
extern "C" float DAT_145b5b6d4;
extern "C" bool DAT_14379a678;
extern "C" const float DAT_142c4b1f0;

class InputEvent {
    unsigned char eventState[0x24];
    enum Handling : unsigned { kHandled = 2 };
    mutable Handling handling;

public:
    void MarkHandled() const { handling = kHandled; }
};

class MouseMoveEvent : public InputEvent {
    unsigned char mouseState[0x10];

public:
    int mouseX;
    int mouseY;
};

class PlayerControls {
public:
    void ProcessLookInput(NiPoint2& look, NiPoint2* rawLook);
};

extern "C" PlayerControls* DAT_1459da218;

class Inventory3DManager {
public:
    virtual void HandleEvent(const MouseMoveEvent* event);
    void RotateModel(const NiPoint2& rotation);

private:
    enum Flags : unsigned char { kLookInputActive = 8 };
    unsigned char inputState[0x08];
    unsigned char flags;
    unsigned char modelState[0x8f];
    NiPoint2 previousLook;
    unsigned char rotationState[0x91];
    bool mouseRotationEnabled;
};

// src: PC_PDB_2019 0x14128ba20
void Inventory3DManager::HandleEvent(const MouseMoveEvent* event)
{
    NiPoint2 look(static_cast<float>(event->mouseX), static_cast<float>(event->mouseY));
    if (look != DAT_145c08fd8 && previousLook == DAT_145c08fd8)
        flags |= kLookInputActive;
    if (previousLook != DAT_145c08fd8 && look == DAT_145c08fd8)
        flags &= ~kLookInputActive;
    previousLook = look;

    if (mouseRotationEnabled) {
        look.x = -look.x;
        const float scale = DAT_145b5b6d4 * DAT_143807d50;
        look.x *= scale;
        look.y *= scale;
        DAT_1459da218->ProcessLookInput(look, nullptr);
        if (DAT_14379a678)
            look.y *= DAT_142c4b1f0;
        RotateModel(look);
        event->MarkHandled();
    }
}
}   // namespace f4m_14128ba20

// @f4 0x14128bf20
namespace f4m_14128bf20 {
extern "C" void FUN_14128bf60(void* self, void* value);

struct FUN_14128bf20_Struct {
    uint8_t unk00[0x120];
    float unk120;
};

extern "C" void FUN_14128bf20(FUN_14128bf20_Struct* self)
{
    float value = self->unk120;
    if (value != 0.0f) {
        struct { float f; uint32_t pad; } local;
        local.f = value;
        local.pad = 0;
        FUN_14128bf60(self, &local);
    }
}
}   // namespace f4m_14128bf20

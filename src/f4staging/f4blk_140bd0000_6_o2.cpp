// src/f4staging/f4blk_140bd0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bd6ce0
namespace f4m_140bd6ce0 {
namespace VATSMenuPrivate { class VatsMenuObj; }

class PlayerCamera {
    friend class VATSMenuPrivate::VatsMenuObj;
    bool QCameraEquals(unsigned int uiCamera) const;
public:
    void UpdateCameraHeading();
};

extern PlayerCamera* DAT_1458ceb28;

class VatsEffectControl {
public:
    static void Update();
};

namespace VATSCamera {
struct StateOutput {
    uint32_t ui0; float f0x, f0y, f0z;
    uint32_t ui1; float f1x, f1y, f1z;
    uint32_t ui2; float f2x, f2y, f2z;
};

struct BaseCamera {
    void Update(float afTimeDelta);
    StateOutput kOutput;
};

struct Camera : BaseCamera {
    uint8_t aucPadding[0xc0 - sizeof(StateOutput)];
};
}

namespace VATSMenuPrivate {
class VatsMenuObj {
public:
    // src: PC_PDB_2019 0x140bd6ce0
    void Update(float afTimeDelta);
private:
    void UpdateState(float afTimeDelta);

    uint8_t aucPadding0[0x120];
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    uint8_t aucPadding1[5600 - 0x120 - 0xc0 - 0x30];
};
}

void VATSMenuPrivate::VatsMenuObj::Update(float afTimeDelta)
{
    VatsEffectControl::Update();
    if (!DAT_1458ceb28->QCameraEquals(3))
        Camera.Update(afTimeDelta);
    UpdateState(afTimeDelta);
    VATSCamera::StateOutput& kSrc = Camera.kOutput;
    VATSCamera::StateOutput& kDst = SavedCameraState;
    {
        uint32_t u = kSrc.ui0;
        float z = kSrc.f0z, y = kSrc.f0y, x = kSrc.f0x;
        kDst.ui0 = u; kDst.f0x = x; kDst.f0y = y; kDst.f0z = z;
    }
    {
        uint32_t u = kSrc.ui1;
        float x = kSrc.f1x, y = kSrc.f1y, z = kSrc.f1z;
        kDst.ui1 = u; kDst.f1x = x; kDst.f1y = y; kDst.f1z = z;
    }
    {
        uint32_t u = kSrc.ui2;
        float x = kSrc.f2x, y = kSrc.f2y, z = kSrc.f2z;
        kDst.ui2 = u; kDst.f2x = x; kDst.f2y = y; kDst.f2z = z;
    }
    DAT_1458ceb28->UpdateCameraHeading();
}
}   // namespace f4m_140bd6ce0

// @f4 0x140bd6e00
namespace f4m_140bd6e00 {
// Scaleform key event: type 5 is a key press, keyCode follows the Windows arrow-key codes.
struct KeyEvent {
    int type;
    int unk04;
    int keyCode;
};

struct UIMessageData {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    KeyEvent* scaleformEvent;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual UIMessageData* QData();
    virtual const UIMessageData* QDataConst();

    uint64_t menu;
    int type;
};

extern float DAT_1436db8d0;
extern float DAT_1436db8e8;
extern float DAT_1458df584;
extern float DAT_1458df588;

struct SelectionMenu {
    int FUN_140bdabc0(int forward);
    void FUN_140bd8680(int index);
    void FUN_140bd78c0(int mode);
    void FUN_140bd6e00(UIMessage* message);

    int GetState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const uint8_t*>(this) + 0x1238); }
};

// Moves the selection when an arrow key press arrives while the menu is in state 3 or 4.
void SelectionMenu::FUN_140bd6e00(UIMessage* message)
{
    if (message->QDataConst() && message->type == 5) {
        const UIMessageData* data = message->QDataConst();
        if (GetState() == 3 || GetState() == 4) {
            KeyEvent* key = data->scaleformEvent;
            if (key && key->type == 5) {
                int forward;
                switch (key->keyCode) {
                case 0x25:
                case 0x28:
                    forward = 1;
                    break;
                case 0x26:
                case 0x27:
                    forward = 0;
                    break;
                default:
                    return;
                }
                int index = FUN_140bdabc0(forward);
                if (index != -1) {
                    FUN_140bd8680(index);
                    FUN_140bd78c0(3);
                    DAT_1458df584 = DAT_1436db8d0;
                    DAT_1458df588 = DAT_1436db8e8;
                }
            }
        }
    }
}
}   // namespace f4m_140bd6e00

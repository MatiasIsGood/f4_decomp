#include "f4_common.h"

class BSInputEnableManager;
class ControlMap;
class DialogueMenu;
class PlayerCamera;
class PlayerControls;
class UI;
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
enum SENDER_ID {};
}
class BSInputEnableManager {
    friend class ::DialogueMenu;
private:
    void EnableUserEvent(unsigned int, unsigned int, bool, ::UserEvents::SENDER_ID);
};
class ControlMap {
public:
    void PushInputContext(::UserEvents::INPUT_CONTEXT_ID);
    bool PopInputContext(::UserEvents::INPUT_CONTEXT_ID);
};
class DialogueMenu {
protected:
    void UpdateInputContext();
};
class PlayerCamera {
    friend class ::DialogueMenu;
private:
    bool QCameraEquals(unsigned int) const;
};
class PlayerControls {
public:
    void SetupHeldStatesForForceRelease();
    void ForceReleaseHeldStateHandlers();
};
class UI {
public:
    void RefreshCursor();
};

extern char DAT_143805f68;
extern uint8_t * DAT_1458ceb28;
extern uint8_t * DAT_1458d0780;
extern uint8_t * DAT_1458d0898;
extern uint8_t * DAT_1459da210;
extern uint8_t * DAT_1459da218;
extern uint64_t DAT_145a5f668;

char FUN_141b2bf40(uint64_t);

// src: PC_PDB_2019 0x14126be00
void DialogueMenu::UpdateInputContext()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    char v2;
    uint32_t IVar3;

    if (self[0x164] == (uint8_t)0x0) {
        v1 = ((::PlayerCamera *)(DAT_1458ceb28))->QCameraEquals(0xc);
        if (v1) goto LAB_14126be30;
        IVar3 = 0x22;
    }
    else {
LAB_14126be30:
        IVar3 = 0xf;
    }
    if (IVar3 != *(uint32_t *)(self + 0x160)) {
        ((::ControlMap *)(DAT_1459da210))->PopInputContext((::UserEvents::INPUT_CONTEXT_ID)(*(uint32_t *)(self + 0x160)));
        ((::ControlMap *)(DAT_1459da210))->PushInputContext((::UserEvents::INPUT_CONTEXT_ID)(IVar3));
        *(uint32_t *)(self + 0x160) = IVar3;
        if (*(uint32_t **)(self + 0x158) != (uint32_t *)0x0) {
            ((::BSInputEnableManager *)(DAT_1458d0780))->EnableUserEvent(**(uint32_t **)(self + 0x158), 0x940, IVar3 != 0xf, (::UserEvents::SENDER_ID)(2));
        }
        if (IVar3 == 0xf) {
            ((::PlayerControls *)(DAT_1459da218))->SetupHeldStatesForForceRelease();
            ((::PlayerControls *)(DAT_1459da218))->ForceReleaseHeldStateHandlers();
        }
    }
    if (self[0x165] != (uint8_t)0x0) {
        v2 = FUN_141b2bf40(DAT_145a5f668);
        if ((v2 == '\0') && (DAT_143805f68 != '\0')) {
            *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) | 4;
            goto LAB_14126bed6;
        }
    }
    *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) & 0xfffffffb;
LAB_14126bed6:
    ((::UI *)(DAT_1458d0898))->RefreshCursor();
    return;
}

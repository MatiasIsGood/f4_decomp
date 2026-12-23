// src/f4staging/f4blk_140b90000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b9b250
namespace f4m_140b9b250 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

enum DEFAULT_OBJECT {
    kRadioModeOff = 0x85,
    kRadioModeOn = 0x86
};

namespace ActionInput {
enum ACTIONPRIORITY {
    kPriorityMedium = 2
};
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

namespace RadioManager {
float QCurrentPlayerFreq();
float QInvalidStation();
}

class PipboyRadioController {
public:
    void SetRadioStation(float frequency, bool force);
};

class PipboyManager {
public:
    uint64_t m000, m008, m010, m018, m020, m028, m030, m038;
    uint64_t m040, m048, m050, m058, m060, m068, m070, m078;
    uint64_t m080, m088, m090, m098, m0A0, m0A8, m0B0, m0B8;
    uint64_t m0C0, m0C8, m0D0, m0D8, m0E0, m0E8, m0F0, m0F8;
    uint64_t m100, m108, m110, m118, m120, m128, m130, m138;
    uint64_t m140, m148, m150, m158, m160, m168, m170, m178;
    uint64_t m180, m188, m190, m198, m1A0;
    uint32_t m1A8;
    PipboyRadioController radioController;
};

class BGSNote;

class PlayerCharacter {
public:
    void StopHolotape(BGSNote* note);
};

extern PlayerControls* DAT_1459da218;
extern PipboyManager* DAT_1459d9dd0;
extern PlayerCharacter* DAT_145aa4388;

float FUN_14082fa90();
float FUN_14082faa0();

class PipboySubMenu {
public:
    void* vftable;
    void* menuData;
    void* displayObject;
};

class PipboyRadioMenu : public PipboySubMenu {
public:
    bool bRadioModeOn;

    void ToggleRadioMode();
};

// src: PC_PDB_2019 0x140b9b250
void PipboyRadioMenu::ToggleRadioMode()
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    if (bRadioModeOn) {
        DAT_1459da218->DoAction(kRadioModeOn, ActionInput::kPriorityMedium);
    } else {
        DAT_1459da218->DoAction(kRadioModeOff, ActionInput::kPriorityMedium);
        if (RadioManager::QCurrentPlayerFreq() == RadioManager::QInvalidStation()) {
            PipboyRadioController& controller = DAT_1459d9dd0->radioController;
            float offset = (FUN_14082faa0() - FUN_14082fa90()) * 0.5f;
            float freq = FUN_14082fa90() + offset;
            controller.SetRadioStation(freq, false);
        }
        DAT_145aa4388->StopHolotape(0);
    }

    bRadioModeOn = !bRadioModeOn;
    scope.Leave();
}
}   // namespace f4m_140b9b250

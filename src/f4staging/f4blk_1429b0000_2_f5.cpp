// src/f4staging/f4blk_1429b0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2520
namespace f4m_1429b2520 {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace f4m_1429b2520

// @f4 0x1429b2590
namespace f4m_1429b2590 {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace f4m_1429b2590

// @f4 0x1429b2600
namespace f4m_1429b2600 {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace f4m_1429b2600

// @f4 0x1429b2670
namespace f4m_1429b2670 {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace f4m_1429b2670

// @f4 0x1429b26e0
namespace f4m_1429b26e0 {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace f4m_1429b26e0

// @f4 0x1429b2750
namespace f4m_1429b2750 {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace f4m_1429b2750

// @f4 0x1429b2910
namespace f4m_1429b2910 {
struct SettingMgr_1429b2910 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429b2910* DAT_145edb528;
extern uint8_t DAT_1436da0a0;
void FUN_140024120();
void FUN_142b5ad40();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429b2910() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1436da0a0);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b5ad40);
}
}   // namespace f4m_1429b2910

// src/f4staging/f4blk_1429c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c9030
namespace f4m_1429c9030 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5c10[];
void FUN_1400240b0();
void FUN_142b66e50();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelConeSneakMultiplier; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelConeSneakMultiplier() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5c10);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66e50);
}
}   // namespace f4m_1429c9030

// @f4 0x1429c9090
namespace f4m_1429c9090 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5b50[];
void FUN_1400240b0();
void FUN_142b66e90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelMaxConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMaxConeDegrees() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5b50);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66e90);
}
}   // namespace f4m_1429c9090

// @f4 0x1429c90f0
namespace f4m_1429c90f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5b20[];
void FUN_1400240b0();
void FUN_142b66ed0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelMinConeDegrees; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelMinConeDegrees() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5b20);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66ed0);
}
}   // namespace f4m_1429c90f0

// @f4 0x1429c9150
namespace f4m_1429c9150 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5d60[];
void FUN_1400240b0();
void FUN_142b66f10();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcDeg() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5d60);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66f10);
}
}   // namespace f4m_1429c9150

// @f4 0x1429c91b0
namespace f4m_1429c91b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5d90[];
void FUN_1400240b0();
void FUN_142b66f50();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilArcRotateDeg; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilArcRotateDeg() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5d90);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66f50);
}
}   // namespace f4m_1429c91b0

// @f4 0x1429c9210
namespace f4m_1429c9210 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5c70[];
void FUN_1400240b0();
void FUN_142b66f90();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSightsMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSightsMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5c70);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66f90);
}
}   // namespace f4m_1429c9210

// @f4 0x1429c9270
namespace f4m_1429c9270 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5c40[];
void FUN_1400240b0();
void FUN_142b66fd0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilDiminishSpringForce; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilDiminishSpringForce() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5c40);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b66fd0);
}
}   // namespace f4m_1429c9270

// @f4 0x1429c92d0
namespace f4m_1429c92d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5d00[];
void FUN_1400240b0();
void FUN_142b67010();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilHipMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilHipMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5d00);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67010);
}
}   // namespace f4m_1429c92d0

// @f4 0x1429c9330
namespace f4m_1429c9330 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5ca0[];
void FUN_1400240b0();
void FUN_142b67050();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMaxDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMaxDegPerShot() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5ca0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67050);
}
}   // namespace f4m_1429c9330

// @f4 0x1429c9390
namespace f4m_1429c9390 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5cd0[];
void FUN_1400240b0();
void FUN_142b67090();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAimModelRecoilMinDegPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAimModelRecoilMinDegPerShot() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5cd0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67090);
}
}   // namespace f4m_1429c9390

// @f4 0x1429c93f0
namespace f4m_1429c93f0 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* DAT_1458e1030;
extern Registration DAT_1436e6228;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400240b0();
void FUN_142b670d0();
void FUN_142936bcc(void (*cleanup)());

void FUN_1429c93f0()
{
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e6228);
    DAT_146a8c9c0 = previousContext;
    FUN_142936bcc(FUN_142b670d0);
}
}   // namespace f4m_1429c93f0

// @f4 0x1429c9450
namespace f4m_1429c9450 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e58b0[];
void FUN_1400240b0();
void FUN_142b67110();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAttackDelaySec; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackDelaySec() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e58b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67110);
}
}   // namespace f4m_1429c9450

// @f4 0x1429c94b0
namespace f4m_1429c94b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e61f8[];
void FUN_1400240b0();
void FUN_142b67150();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfAttackSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfAttackSeconds() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e61f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67150);
}
}   // namespace f4m_1429c94b0

// @f4 0x1429c9510
namespace f4m_1429c9510 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e62e8[];
void FUN_1400240b0();
void FUN_142b67190();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfColorRemappingIndex; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfColorRemappingIndex() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e62e8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67190);
}
}   // namespace f4m_1429c9510

// @f4 0x1429c9570
namespace f4m_1429c9570 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5970[];
void FUN_1400240b0();
void FUN_142b671d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfCriticalChargeBonus; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalChargeBonus() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5970);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b671d0);
}
}   // namespace f4m_1429c9570

// @f4 0x1429c95d0
namespace f4m_1429c95d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5a30[];
void FUN_1400240b0();
void FUN_142b67210();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfCriticalDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfCriticalDamageMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5a30);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67210);
}
}   // namespace f4m_1429c95d0

// @f4 0x1429c9630
namespace f4m_1429c9630 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e58e0[];
void FUN_1400240b0();
void FUN_142b67250();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfDamageToWeaponMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfDamageToWeaponMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e58e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67250);
}
}   // namespace f4m_1429c9630

// @f4 0x1429c9690
namespace f4m_1429c9690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5e20[];
void FUN_1400240b0();
void FUN_142b67290();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfFOVMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFOVMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5e20);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67290);
}
}   // namespace f4m_1429c9690

// @f4 0x1429c96f0
namespace f4m_1429c96f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5e50[];
void FUN_1400240b0();
void FUN_142b672d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfFireSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFireSeconds() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5e50);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b672d0);
}
}   // namespace f4m_1429c96f0

// @f4 0x1429c9750
namespace f4m_1429c9750 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6258[];
void FUN_1400240b0();
void FUN_142b67310();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfFullPowerSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfFullPowerSeconds() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6258);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67310);
}
}   // namespace f4m_1429c9750

// @f4 0x1429c97b0
namespace f4m_1429c97b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5880[];
void FUN_1400240b0();
void FUN_142b67350();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfMaxRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMaxRange() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5880);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67350);
}
}   // namespace f4m_1429c97b0

// @f4 0x1429c9810
namespace f4m_1429c9810 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6288[];
void FUN_1400240b0();
void FUN_142b67390();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfMinPowerPerShot; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinPowerPerShot() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6288);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67390);
}
}   // namespace f4m_1429c9810

// @f4 0x1429c9870
namespace f4m_1429c9870 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5850[];
void FUN_1400240b0();
void FUN_142b673d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfMinRange; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfMinRange() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5850);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b673d0);
}
}   // namespace f4m_1429c9870

// @f4 0x1429c98d0
namespace f4m_1429c98d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5910[];
void FUN_1400240b0();
void FUN_142b67410();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfOutOfRangeDamageMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfOutOfRangeDamageMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5910);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67410);
}
}   // namespace f4m_1429c98d0

// @f4 0x1429c9930
namespace f4m_1429c9930 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5820[];
void FUN_1400240b0();
void FUN_142b67450();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfReach; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReach() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5820);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67450);
}
}   // namespace f4m_1429c9930

// @f4 0x1429c9990
namespace f4m_1429c9990 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e57f0[];
void FUN_1400240b0();
void FUN_142b67490();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfReloadSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfReloadSpeed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e57f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67490);
}
}   // namespace f4m_1429c9990

// @f4 0x1429c99f0
namespace f4m_1429c99f0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_1436e5940;   // GameSetting "sPropModNameWeapfSecondaryDamage"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142b674d0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sPropModNameWeapfSecondaryDamage": registers it with the GameSettingCollection.
// src: STRING "sPropModNameWeapfSecondaryDamage" (the key of the setting at DAT_1436e5940)
void InitGameSetting_sPropModNameWeapfSecondaryDamage()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436e5940);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b674d0);
}
}   // namespace f4m_1429c99f0

// @f4 0x1429c9a50
namespace f4m_1429c9a50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5e80[];
void FUN_1400240b0();
void FUN_142b67510();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfSightedTransitionSeconds; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSightedTransitionSeconds() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5e80);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67510);
}
}   // namespace f4m_1429c9a50

// @f4 0x1429c9ab0
namespace f4m_1429c9ab0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6198[];
void FUN_1400240b0();
void FUN_142b67550();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfSoundLevelMult; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSoundLevelMult() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6198);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67550);
}
}   // namespace f4m_1429c9ab0

// @f4 0x1429c9b10
namespace f4m_1429c9b10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e57c0[];
void FUN_1400240b0();
void FUN_142b67590();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfSpeed; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfSpeed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e57c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67590);
}
}   // namespace f4m_1429c9b10

// @f4 0x1429c9b70
namespace f4m_1429c9b70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5af0[];
void FUN_1400240b0();
void FUN_142b675d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeapfWeight; registers the game setting and its exit handler.
int RegisterSPropModNameWeapfWeight() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5af0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b675d0);
}
}   // namespace f4m_1429c9b70

// @f4 0x1429c9bd0
namespace f4m_1429c9bd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6090[];
void FUN_1400240b0();
void FUN_142b67610();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappAmmo; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAmmo() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6090);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67610);
}
}   // namespace f4m_1429c9bd0

// @f4 0x1429c9c30
namespace f4m_1429c9c30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5f70[];
void FUN_1400240b0();
void FUN_142b67650();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappAttackFailSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackFailSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5f70);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67650);
}
}   // namespace f4m_1429c9c30

// @f4 0x1429c9c90
namespace f4m_1429c9c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5f40[];
void FUN_1400240b0();
void FUN_142b67690();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappAttackLoop; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackLoop() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5f40);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67690);
}
}   // namespace f4m_1429c9c90

// @f4 0x1429c9cf0
namespace f4m_1429c9cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5f10[];
void FUN_1400240b0();
void FUN_142b676d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappAttackSound2D; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound2D() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5f10);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b676d0);
}
}   // namespace f4m_1429c9cf0

// @f4 0x1429c9d50
namespace f4m_1429c9d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5ee0[];
void FUN_1400240b0();
void FUN_142b67710();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappAttackSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappAttackSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5ee0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67710);
}
}   // namespace f4m_1429c9d50

// @f4 0x1429c9db0
namespace f4m_1429c9db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6120[];
void FUN_1400240b0();
void FUN_142b67750();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappEffect; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEffect() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6120);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67750);
}
}   // namespace f4m_1429c9db0

// @f4 0x1429c9e10
namespace f4m_1429c9e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e60f0[];
void FUN_1400240b0();
void FUN_142b67790();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappEquipSlot; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSlot() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e60f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67790);
}
}   // namespace f4m_1429c9e10

// @f4 0x1429c9e70
namespace f4m_1429c9e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5fd0[];
void FUN_1400240b0();
void FUN_142b677d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappEquipSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5fd0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b677d0);
}
}   // namespace f4m_1429c9e70

// @f4 0x1429c9ed0
namespace f4m_1429c9ed0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6030[];
void FUN_1400240b0();
void FUN_142b67810();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappFastEquipSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappFastEquipSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6030);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67810);
}
}   // namespace f4m_1429c9ed0

// @f4 0x1429c9f30
namespace f4m_1429c9f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e5fa0[];
void FUN_1400240b0();
void FUN_142b67850();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappIdleSound; registers the game setting and its exit handler.
int RegisterSPropModNameWeappIdleSound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e5fa0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67850);
}
}   // namespace f4m_1429c9f30

// @f4 0x1429c9f90
namespace f4m_1429c9f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e6060[];
void FUN_1400240b0();
void FUN_142b67890();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappImpactDataSet; registers the game setting and its exit handler.
int RegisterSPropModNameWeappImpactDataSet() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e6060);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b67890);
}
}   // namespace f4m_1429c9f90

// @f4 0x1429c9ff0
namespace f4m_1429c9ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436e60c0[];
void FUN_1400240b0();
void FUN_142b678d0();
int FUN_142936bcc(void (*callback)());

// src: string sPropModNameWeappNPCAddAmmoList; registers the game setting and its exit handler.
int RegisterSPropModNameWeappNPCAddAmmoList() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436e60c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b678d0);
}
}   // namespace f4m_1429c9ff0

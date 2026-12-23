// src/f4staging/f4blk_1429b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429b6030
namespace f4m_1429b6030 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db5a8[];
void FUN_1400240b0();
void FUN_142b5cc20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFourLeafClovers; registers the game setting and its exit handler.
int RegisterSMiscStatFourLeafClovers() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db5a8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cc20);
}
}   // namespace f4m_1429b6030

// @f4 0x1429b6090
namespace f4m_1429b6090 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db1a0[];
void FUN_1400240b0();
void FUN_142b5cc60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFusionCoresConsumed; registers the game setting and its exit handler.
int RegisterSMiscStatFusionCoresConsumed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db1a0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cc60);
}
}   // namespace f4m_1429b6090

// @f4 0x1429b60f0
namespace f4m_1429b60f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db548[];
void FUN_1400240b0();
void FUN_142b5cca0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatGrandSlams; registers the game setting and its exit handler.
int RegisterSMiscStatGrandSlams() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db548);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cca0);
}
}   // namespace f4m_1429b60f0

// @f4 0x1429b6150
namespace f4m_1429b6150 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db590[];
void FUN_1400240b0();
void FUN_142b5cce0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatGrimReaperSprints; registers the game setting and its exit handler.
int RegisterSMiscStatGrimReaperSprints() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db590);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cce0);
}
}   // namespace f4m_1429b6150

// @f4 0x1429b61b0
namespace f4m_1429b61b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db7e8[];
void FUN_1400240b0();
void FUN_142b5cd20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatHappiness; registers the game setting and its exit handler.
int RegisterSMiscStatHappiness() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db7e8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cd20);
}
}   // namespace f4m_1429b61b0

// @f4 0x1429b6210
namespace f4m_1429b6210 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db080[];
void FUN_1400240b0();
void FUN_142b5cd60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatHoursSlept; registers the game setting and its exit handler.
int RegisterSMiscStatHoursSlept() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db080);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cd60);
}
}   // namespace f4m_1429b6210

// @f4 0x1429b6270
namespace f4m_1429b6270 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db098[];
void FUN_1400240b0();
void FUN_142b5cda0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatHoursWaiting; registers the game setting and its exit handler.
int RegisterSMiscStatHoursWaiting() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db098);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cda0);
}
}   // namespace f4m_1429b6270

// @f4 0x1429b62d0
namespace f4m_1429b62d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db3e0[];
void FUN_1400240b0();
void FUN_142b5cde0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatInstQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatInstQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db3e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cde0);
}
}   // namespace f4m_1429b62d0

// @f4 0x1429b6330
namespace f4m_1429b6330 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db2f0[];
void FUN_1400240b0();
void FUN_142b5ce20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatIntimidations; registers the game setting and its exit handler.
int RegisterSMiscStatIntimidations() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db2f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5ce20);
}
}   // namespace f4m_1429b6330

// @f4 0x1429b6390
namespace f4m_1429b6390 {
struct Registry;
struct Registration;
struct Registry
{
    virtual ~Registry();
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern Registry* DAT_1458e1030;
extern Registration DAT_1436db2a8;

void FUN_1400240b0();
void FUN_142b5ce60();
int FUN_142936bcc(void (*cleanup)());

int FUN_1429b6390()
{
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436db2a8);
    DAT_146a8c9c0 = previousContext;
    return FUN_142936bcc(FUN_142b5ce60);
}
}   // namespace f4m_1429b6390

// @f4 0x1429b63f0
namespace f4m_1429b63f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db668[];
void FUN_1400240b0();
void FUN_142b5cea0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatItemsScrapped; registers the game setting and its exit handler.
int RegisterSMiscStatItemsScrapped() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db668);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cea0);
}
}   // namespace f4m_1429b63f0

// @f4 0x1429b6450
namespace f4m_1429b6450 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db6f8[];
void FUN_1400240b0();
void FUN_142b5cee0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatItemsStolen; registers the game setting and its exit handler.
int RegisterSMiscStatItemsStolen() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db6f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cee0);
}
}   // namespace f4m_1429b6450

// @f4 0x1429b64b0
namespace f4m_1429b64b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db0e0[];
void FUN_1400240b0();
void FUN_142b5cf20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatJunkCollected; registers the game setting and its exit handler.
int RegisterSMiscStatJunkCollected() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db0e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cf20);
}
}   // namespace f4m_1429b64b0

// @f4 0x1429b6510
namespace f4m_1429b6510 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db4d0[];
void FUN_1400240b0();
void FUN_142b5cf60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatLegendaryEnemiesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatLegendaryEnemiesKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db4d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cf60);
}
}   // namespace f4m_1429b6510

// @f4 0x1429b6570
namespace f4m_1429b6570 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db038[];
void FUN_1400240b0();
void FUN_142b5cfa0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatLocationsDiscovered; registers the game setting and its exit handler.
int RegisterSMiscStatLocationsDiscovered() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db038);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cfa0);
}
}   // namespace f4m_1429b6570

// @f4 0x1429b65d0
namespace f4m_1429b65d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db6b0[];
void FUN_1400240b0();
void FUN_142b5cfe0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatLocksPicked; registers the game setting and its exit handler.
int RegisterSMiscStatLocksPicked() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db6b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cfe0);
}
}   // namespace f4m_1429b65d0

// @f4 0x1429b6630
namespace f4m_1429b6630 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db3f8[];
void FUN_1400240b0();
void FUN_142b5d020();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMMQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMMQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db3f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d020);
}
}   // namespace f4m_1429b6630

// @f4 0x1429b6690
namespace f4m_1429b6690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db398[];
void FUN_1400240b0();
void FUN_142b5d060();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMainQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMainQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db398);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d060);
}
}   // namespace f4m_1429b6690

// @f4 0x1429b66f0
namespace f4m_1429b66f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db1d0[];
void FUN_1400240b0();
void FUN_142b5d0a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinesDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatMinesDisarmed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db1d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d0a0);
}
}   // namespace f4m_1429b66f0

// @f4 0x1429b6750
namespace f4m_1429b6750 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db818[];
void FUN_1400240b0();
void FUN_142b5d0e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigameAtomicCommand; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameAtomicCommand() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db818);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d0e0);
}
}   // namespace f4m_1429b6750

// @f4 0x1429b67b0
namespace f4m_1429b67b0 {
struct Registration;
extern Registration DAT_1436db890;

struct RegistrationList
{
    virtual ~RegistrationList();
    virtual void Add(Registration* entry);
};

extern RegistrationList* DAT_1458e1030;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400240b0();
void FUN_142b5d120();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_1429b67b0()
{
    AllocationContext context;
    context.Enter(0x63);
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436db890);
    context.Leave();
    FUN_142936bcc(FUN_142b5d120);
}
}   // namespace f4m_1429b67b0

// @f4 0x1429b6810
namespace f4m_1429b6810 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db878[];
void FUN_1400240b0();
void FUN_142b5d160();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigameGrognak; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameGrognak() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db878);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d160);
}
}   // namespace f4m_1429b6810

// @f4 0x1429b6870
namespace f4m_1429b6870 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db860[];
void FUN_1400240b0();
void FUN_142b5d1a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigameJangles; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameJangles() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db860);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d1a0);
}
}   // namespace f4m_1429b6870

// @f4 0x1429b68d0
namespace f4m_1429b68d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db848[];
void FUN_1400240b0();
void FUN_142b5d1e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigamePipfall; registers the game setting and its exit handler.
int RegisterSMiscStatMinigamePipfall() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db848);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d1e0);
}
}   // namespace f4m_1429b68d0

// @f4 0x1429b6930
namespace f4m_1429b6930 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db800[];
void FUN_1400240b0();
void FUN_142b5d220();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigameRedMenace; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameRedMenace() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db800);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d220);
}
}   // namespace f4m_1429b6930

// @f4 0x1429b6990
namespace f4m_1429b6990 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db830[];
void FUN_1400240b0();
void FUN_142b5d260();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMinigameZetaInvaders; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameZetaInvaders() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db830);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d260);
}
}   // namespace f4m_1429b6990

// @f4 0x1429b69f0
namespace f4m_1429b69f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db380[];
void FUN_1400240b0();
void FUN_142b5d2a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMiscObjectivesCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMiscObjectivesCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db380);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d2a0);
}
}   // namespace f4m_1429b69f0

// @f4 0x1429b6a50
namespace f4m_1429b6a50 {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Register(GameSetting* setting);
};

extern GameSetting DAT_1436db578;
extern GameSettingCollection* DAT_1458e1030;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400240b0();
void FUN_142b5d2e0();
void FUN_142936bcc(void (*cleanup)());

void FUN_1429b6a50()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    *context = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436db578);
    *context = previous;
    return FUN_142936bcc(FUN_142b5d2e0);
}
}   // namespace f4m_1429b6a50

// @f4 0x1429b6ab0
namespace f4m_1429b6ab0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db0c8[];
void FUN_1400240b0();
void FUN_142b5d320();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMostCapsCarried; registers the game setting and its exit handler.
int RegisterSMiscStatMostCapsCarried() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db0c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d320);
}
}   // namespace f4m_1429b6ab0

// @f4 0x1429b6b10
namespace f4m_1429b6b10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db728[];
void FUN_1400240b0();
void FUN_142b5d360();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMurders; registers the game setting and its exit handler.
int RegisterSMiscStatMurders() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db728);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d360);
}
}   // namespace f4m_1429b6b10

// @f4 0x1429b6b70
namespace f4m_1429b6b70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db290[];
void FUN_1400240b0();
void FUN_142b5d3a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatMysteriousStrangerVisits; registers the game setting and its exit handler.
int RegisterSMiscStatMysteriousStrangerVisits() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db290);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d3a0);
}
}   // namespace f4m_1429b6b70

// @f4 0x1429b6bd0
namespace f4m_1429b6bd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db680[];
void FUN_1400240b0();
void FUN_142b5d3e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatObjectsBuilt; registers the game setting and its exit handler.
int RegisterSMiscStatObjectsBuilt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db680);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d3e0);
}
}   // namespace f4m_1429b6bd0

// @f4 0x1429b6c30
namespace f4m_1429b6c30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db1e8[];
void FUN_1400240b0();
void FUN_142b5d420();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPantsExploded; registers the game setting and its exit handler.
int RegisterSMiscStatPantsExploded() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db1e8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d420);
}
}   // namespace f4m_1429b6c30

// @f4 0x1429b6c90
namespace f4m_1429b6c90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db260[];
void FUN_1400240b0();
void FUN_142b5d460();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatParalyzingPunches; registers the game setting and its exit handler.
int RegisterSMiscStatParalyzingPunches() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db260);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d460);
}
}   // namespace f4m_1429b6c90

// @f4 0x1429b6cf0
namespace f4m_1429b6cf0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db770[];
void FUN_1400240b0();
void FUN_142b5d4a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPeople; registers the game setting and its exit handler.
int RegisterSMiscStatPeople() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db770);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d4a0);
}
}   // namespace f4m_1429b6cf0

// @f4 0x1429b6d50
namespace f4m_1429b6d50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db440[];
void FUN_1400240b0();
void FUN_142b5d4e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPeopleKilled; registers the game setting and its exit handler.
int RegisterSMiscStatPeopleKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db440);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d4e0);
}
}   // namespace f4m_1429b6d50

// @f4 0x1429b6db0
namespace f4m_1429b6db0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db608[];
void FUN_1400240b0();
void FUN_142b5d520();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPlantsHarvested; registers the game setting and its exit handler.
int RegisterSMiscStatPlantsHarvested() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db608);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d520);
}
}   // namespace f4m_1429b6db0

// @f4 0x1429b6e10
namespace f4m_1429b6e10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db6c8[];
void FUN_1400240b0();
void FUN_142b5d560();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPocketsPicked; registers the game setting and its exit handler.
int RegisterSMiscStatPocketsPicked() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db6c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d560);
}
}   // namespace f4m_1429b6e10

// @f4 0x1429b6e70
namespace f4m_1429b6e70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db7a0[];
void FUN_1400240b0();
void FUN_142b5d5a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatPower; registers the game setting and its exit handler.
int RegisterSMiscStatPower() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db7a0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d5a0);
}
}   // namespace f4m_1429b6e70

// @f4 0x1429b6ed0
namespace f4m_1429b6ed0 {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* DAT_1458e1030;
extern Registration DAT_1436db368;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400240b0();
void FUN_142b5d5e0();
void FUN_142936bcc(void (*cleanup)());

void FUN_1429b6ed0()
{
    const int32_t previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436db368);
    DAT_146a8c9c0 = previousContext;
    FUN_142936bcc(FUN_142b5d5e0);
}
}   // namespace f4m_1429b6ed0

// @f4 0x1429b6f30
namespace f4m_1429b6f30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db410[];
void FUN_1400240b0();
void FUN_142b5d620();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRRQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatRRQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db410);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d620);
}
}   // namespace f4m_1429b6f30

// @f4 0x1429b6f90
namespace f4m_1429b6f90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db170[];
void FUN_1400240b0();
void FUN_142b5d660();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRadAwayTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadAwayTaken() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db170);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d660);
}
}   // namespace f4m_1429b6f90

// @f4 0x1429b6ff0
namespace f4m_1429b6ff0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db158[];
void FUN_1400240b0();
void FUN_142b5d6a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatRadXTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadXTaken() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db158);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5d6a0);
}
}   // namespace f4m_1429b6ff0

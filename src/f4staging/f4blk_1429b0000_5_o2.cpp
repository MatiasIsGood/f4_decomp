// src/f4staging/f4blk_1429b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429b55b0
namespace f4m_1429b55b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436daf28[];
void FUN_1400240b0();
void FUN_142b5c520();
int FUN_142936bcc(void (*callback)());

// src: string sTimeSpanSunset; registers the game setting and its exit handler.
int RegisterSTimeSpanSunset() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436daf28);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c520);
}
}   // namespace f4m_1429b55b0

// @f4 0x1429b5610
namespace f4m_1429b5610 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db2c0[];
void FUN_1400240b0();
void FUN_142b5c560();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatAnimalsFriended; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsFriended() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db2c0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c560);
}
}   // namespace f4m_1429b5610

// @f4 0x1429b5670
namespace f4m_1429b5670 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db458[];
void FUN_1400240b0();
void FUN_142b5c5a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatAnimalsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db458);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c5a0);
}
}   // namespace f4m_1429b5670

// @f4 0x1429b56d0
namespace f4m_1429b56d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db5f0[];
void FUN_1400240b0();
void FUN_142b5c5e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatArmorImproved; registers the game setting and its exit handler.
int RegisterSMiscStatArmorImproved() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db5f0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c5e0);
}
}   // namespace f4m_1429b56d0

// @f4 0x1429b5730
namespace f4m_1429b5730 {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern GameSettings* DAT_1458e1030;
extern GameSetting DAT_1436db710;

void FUN_1400240b0();
void FUN_142b5c620();
int FUN_142936bcc(void (*cleanup)());

int FUN_1429b5730()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436db710);
    *context = previous;

    return FUN_142936bcc(FUN_142b5c620);
}
}   // namespace f4m_1429b5730

// @f4 0x1429b5790
namespace f4m_1429b5790 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db518[];
void FUN_1400240b0();
void FUN_142b5c660();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatBackstabs; registers the game setting and its exit handler.
int RegisterSMiscStatBackstabs() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db518);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c660);
}
}   // namespace f4m_1429b5790

// @f4 0x1429b57f0
namespace f4m_1429b57f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db3c8[];
void FUN_1400240b0();
void FUN_142b5c6a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatBoSQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatBoSQuestsCompleted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db3c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c6a0);
}
}   // namespace f4m_1429b57f0

// @f4 0x1429b5850
namespace f4m_1429b5850 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db230[];
void FUN_1400240b0();
void FUN_142b5c6e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatBobbleheadsCollected; registers the game setting and its exit handler.
int RegisterSMiscStatBobbleheadsCollected() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db230);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c6e0);
}
}   // namespace f4m_1429b5850

// @f4 0x1429b58b0
namespace f4m_1429b58b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db320[];
void FUN_1400240b0();
void FUN_142b5c720();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatBrightIdeas; registers the game setting and its exit handler.
int RegisterSMiscStatBrightIdeas() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db320);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c720);
}
}   // namespace f4m_1429b58b0

// @f4 0x1429b5910
namespace f4m_1429b5910 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db788[];
void FUN_1400240b0();
void FUN_142b5c760();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatBuildings; registers the game setting and its exit handler.
int RegisterSMiscStatBuildings() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db788);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c760);
}
}   // namespace f4m_1429b5910

// @f4 0x1429b5970
namespace f4m_1429b5970 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db0b0[];
void FUN_1400240b0();
void FUN_142b5c7a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatCapsFound; registers the game setting and its exit handler.
int RegisterSMiscStatCapsFound() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db0b0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c7a0);
}
}   // namespace f4m_1429b5970

// @f4 0x1429b59d0
namespace f4m_1429b59d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db620[];
void FUN_1400240b0();
void FUN_142b5c7e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatChemsCrafted; registers the game setting and its exit handler.
int RegisterSMiscStatChemsCrafted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db620);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c7e0);
}
}   // namespace f4m_1429b59d0

// @f4 0x1429b5a30
namespace f4m_1429b5a30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db188[];
void FUN_1400240b0();
void FUN_142b5c820();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatChemsTaken; registers the game setting and its exit handler.
int RegisterSMiscStatChemsTaken() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db188);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c820);
}
}   // namespace f4m_1429b5a30

// @f4 0x1429b5a90
namespace f4m_1429b5a90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db0f8[];
void FUN_1400240b0();
void FUN_142b5c860();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatChestsLooted; registers the game setting and its exit handler.
int RegisterSMiscStatChestsLooted() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db0f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c860);
}
}   // namespace f4m_1429b5a90

// @f4 0x1429b5af0
namespace f4m_1429b5af0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db6e0[];
void FUN_1400240b0();
void FUN_142b5c8a0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatComputersHacked; registers the game setting and its exit handler.
int RegisterSMiscStatComputersHacked() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db6e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c8a0);
}
}   // namespace f4m_1429b5af0

// @f4 0x1429b5b50
namespace f4m_1429b5b50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db308[];
void FUN_1400240b0();
void FUN_142b5c8e0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatCoresEjected; registers the game setting and its exit handler.
int RegisterSMiscStatCoresEjected() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db308);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c8e0);
}
}   // namespace f4m_1429b5b50

// @f4 0x1429b5bb0
namespace f4m_1429b5bb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db200[];
void FUN_1400240b0();
void FUN_142b5c920();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatCorpsesEaten; registers the game setting and its exit handler.
int RegisterSMiscStatCorpsesEaten() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db200);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c920);
}
}   // namespace f4m_1429b5bb0

// @f4 0x1429b5c10
namespace f4m_1429b5c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db470[];
void FUN_1400240b0();
void FUN_142b5c960();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatCreaturesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatCreaturesKilled() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db470);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5c960);
}
}   // namespace f4m_1429b5c10

// @f4 0x1429b5c70
namespace f4m_1429b5c70 {
struct GameSetting;

struct GameSettings {
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern GameSettings* DAT_1458e1030;
extern GameSetting DAT_1436db4e8;

extern void FUN_1400240b0();
extern void FUN_142b5c9a0();
extern int FUN_142936bcc(void (*cleanup)());

int FUN_1429b5c70() {
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436db4e8);
    *context = previous;
    return FUN_142936bcc(FUN_142b5c9a0);
}
}   // namespace f4m_1429b5c70

// @f4 0x1429b5cd0
namespace f4m_1429b5cd0 {
struct RegistrationEntry;

struct RegistrationList
{
    virtual void Clear();
    virtual void Add(RegistrationEntry* entry);
};

extern RegistrationList* DAT_1458e1030;
extern RegistrationEntry DAT_1436db428;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_1400240b0();
void FUN_142b5c9e0();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContextScope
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

int FUN_1429b5cd0()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436db428);
    scope.Leave();
    return FUN_142936bcc(FUN_142b5c9e0);
}
}   // namespace f4m_1429b5cd0

// @f4 0x1429b5d30
namespace f4m_1429b5d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db068[];
void FUN_1400240b0();
void FUN_142b5ca20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatDaysPassed; registers the game setting and its exit handler.
int RegisterSMiscStatDaysPassed() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db068);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5ca20);
}
}   // namespace f4m_1429b5d30

// @f4 0x1429b5d90
namespace f4m_1429b5d90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class StaticRegistry
{
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* DAT_1458e1030;
extern char DAT_1436db350[];
void FUN_1400240b0();
void FUN_142b5ca60();
int FUN_142936bcc(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry_1436db350()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db350);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142b5ca60);
}
}   // namespace f4m_1429b5d90

// @f4 0x1429b5df0
namespace f4m_1429b5df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db050[];
void FUN_1400240b0();
void FUN_142b5caa0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatDungeonsCleared; registers the game setting and its exit handler.
int RegisterSMiscStatDungeonsCleared() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db050);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5caa0);
}
}   // namespace f4m_1429b5df0

// @f4 0x1429b5e50
namespace f4m_1429b5e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db758[];
void FUN_1400240b0();
void FUN_142b5cae0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFatmanDeaths; registers the game setting and its exit handler.
int RegisterSMiscStatFatmanDeaths() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db758);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cae0);
}
}   // namespace f4m_1429b5e50

// @f4 0x1429b5eb0
namespace f4m_1429b5eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db560[];
void FUN_1400240b0();
void FUN_142b5cb20();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFitsOfRage; registers the game setting and its exit handler.
int RegisterSMiscStatFitsOfRage() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db560);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cb20);
}
}   // namespace f4m_1429b5eb0

// @f4 0x1429b5f10
namespace f4m_1429b5f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db7b8[];
void FUN_1400240b0();
void FUN_142b5cb60();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFood; registers the game setting and its exit handler.
int RegisterSMiscStatFood() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db7b8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cb60);
}
}   // namespace f4m_1429b5f10

// @f4 0x1429b5f70
namespace f4m_1429b5f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db638[];
void FUN_1400240b0();
void FUN_142b5cba0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFoodCooked; registers the game setting and its exit handler.
int RegisterSMiscStatFoodCooked() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db638);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cba0);
}
}   // namespace f4m_1429b5f70

// @f4 0x1429b5fd0
namespace f4m_1429b5fd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436db128[];
void FUN_1400240b0();
void FUN_142b5cbe0();
int FUN_142936bcc(void (*callback)());

// src: string sMiscStatFoodEaten; registers the game setting and its exit handler.
int RegisterSMiscStatFoodEaten() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436db128);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b5cbe0);
}
}   // namespace f4m_1429b5fd0

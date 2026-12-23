// src/f4staging/f4blk_142aa0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142aa03f0
namespace f4m_142aa03f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_14378e628;   // INISetting "bPauseOnAltTab:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bda2e0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPauseOnAltTab:General": registers it with the INISettingCollection.
// src: STRING "bPauseOnAltTab:General" (the key of the setting at DAT_14378e628)
void InitINISetting_bPauseOnAltTab_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14378e628);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bda2e0);
}
}   // namespace f4m_142aa03f0

// @f4 0x142aa0b10
namespace f4m_142aa0b10 {
void DAT_142bda7a0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378f2d0 is statically initialised with the CharacterCollisionMessagePlayerAdapter vtable)
// Registers the exit-time destructor of that CharacterCollisionMessagePlayerAdapter object.
int RegisterExitDestructor_CharacterCollisionMessagePlayerAdapter()
{
    return FUN_142936bcc(DAT_142bda7a0);
}
}   // namespace f4m_142aa0b10

// @f4 0x142aa0b20
namespace f4m_142aa0b20 {
struct FileListEventQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

union FileListEventLock
{
    BSSpinLock fields;
    volatile uint64_t state;
};

struct FileListEventSource
{
    FileListEventLock lock;
    FileListEventQueue sinks;
    FileListEventQueue pendingRegistrations;
    FileListEventQueue pendingRemovals;
    uint8_t notifyDepth;
};

extern FileListEventSource DAT_145aa4300;
extern FileListEventSource* DAT_1458d32e8;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);
void FUN_142bda7c0();
void FUN_142936bcc(void (*destroy)());

// src: PC_PDB_2019 0x142aa0b20
void InitDataHandlerPostBuildFileListSource()
{
    FileListEventSource& source = DAT_145aa4300;
    source.lock.fields.lockCount = 0;
    source.lock.state;
    FUN_141b10fd0(&source.sinks.allocator);
    FUN_141b10d00(&source.sinks.array);
    FUN_141b10fd0(&source.pendingRegistrations.allocator);
    FUN_141b10d00(&source.pendingRegistrations.array);
    FUN_141b10fd0(&source.pendingRemovals.allocator);
    FUN_141b10d00(&source.pendingRemovals.array);
    DAT_1458d32e8 = &source;
    source.notifyDepth = 0;
    FUN_142936bcc(FUN_142bda7c0);
}
}   // namespace f4m_142aa0b20

// @f4 0x142aa0bb0
namespace f4m_142aa0bb0 {
void DAT_142bda7e0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378f300 is statically initialised with the DoorObstacleAdapter vtable)
// Registers the exit-time destructor of that DoorObstacleAdapter object.
int RegisterExitDestructor_DoorObstacleAdapter()
{
    return FUN_142936bcc(DAT_142bda7e0);
}
}   // namespace f4m_142aa0bb0

// @f4 0x142aa0c30
namespace f4m_142aa0c30 {
extern float DAT_14378e438;
extern float DAT_145aa42b8;

float FUN_142aa0c30()
{
    DAT_145aa42b8 = 1.0f / DAT_14378e438;
    return 1.0f / DAT_14378e438;
}
}   // namespace f4m_142aa0c30

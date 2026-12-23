// src/f4staging/f4blk_140d30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140d3f900
namespace f4m_140d3f900 {
struct NiPoint3_140d3f900
{
    float x;
    float y;
    float z;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x40];
    unsigned char cCellState;
    uint8_t pad41[0x87];
    void* unkc8;
};

struct GridCell_140d3f900
{
    TESObjectCELL* cell;
};

struct GridCellArray
{
};

struct TES_140d3f900
{
    uint8_t pad00[0x18];
    GridCellArray* gridCells;
    uint8_t pad20[0x38];
    TESObjectCELL* cell;
};

struct BGSDefaultObjectManager
{
    uint8_t pad00[0x6e0];
    TESObjectCELL* defaultCell;
};

struct PLAYER_TARGET_LOC
{
    void* unk00;
    void* unk08;
    void* unk10;
    NiPoint3_140d3f900 pos18;
    NiPoint3_140d3f900 pos24;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    float unk50;
    uint32_t unk54;
    uint8_t unk58;
};

struct PlayerCharacter
{
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& loc);
};

struct ScopedInventoryChangeMessageContext
{
    uint8_t data[8];
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_1436d9b50;
extern uint32_t DAT_1438cce04;
extern TES_140d3f900* DAT_145aa4288;
extern PlayerCharacter* DAT_145aa4388;
extern void* DAT_145fff088;

BGSDefaultObjectManager& FUN_14006b2a0();
void FUN_1400f7d50(TES_140d3f900* tes, TESObjectCELL* cell, const NiPoint3_140d3f900* pos);
GridCell_140d3f900* FUN_1401d2d00(GridCellArray* array, uint32_t a, uint32_t b);
void FUN_1403bafb0(TESObjectCELL* cell, NiPoint3_140d3f900* pos, NiPoint3_140d3f900* rot, bool update);
void FUN_1403df920(TESObjectCELL* cell, PlayerCharacter* player, bool a);
void FUN_1403fda00(PlayerCharacter* player);
bool FUN_140d40db0();
void FUN_140ec2130(ScopedInventoryChangeMessageContext* ctx, bool a, bool b);
void FUN_140ec2180(ScopedInventoryChangeMessageContext* ctx);
void FUN_141ca3a10(void* io, int priority);

namespace
{

// src: PC_PDB_2019 0x140d3f900
void Main_InitPlayerStart(TESObjectCELL* apStartCell)
{
    ScopedInventoryChangeMessageContext scopedMessageContext;
    FUN_140ec2130(&scopedMessageContext, true, false);

    NiPoint3_140d3f900 pos;
    pos.x = DAT_145c08da0;
    pos.y = DAT_145c08da4;
    pos.z = DAT_145c08da8;

    NiPoint3_140d3f900 rot;
    rot.x = DAT_145c08da0;
    rot.y = DAT_145c08da4;
    rot.z = DAT_145c08da8;

    TESObjectCELL* startloc = apStartCell;
    if (!startloc)
    {
        TES_140d3f900* tes = DAT_145aa4288;
        startloc = tes->cell;
        if (!startloc)
        {
            uint32_t index = DAT_1436d9b50 >> 1;
            startloc = FUN_1401d2d00(tes->gridCells, index, index)->cell;
            if (!startloc)
                goto interior;
        }
    }

    FUN_1403bafb0(startloc, &pos, &rot, true);
    if (!startloc)
        goto interior;

    if (startloc != FUN_14006b2a0().defaultCell)
    {
        PLAYER_TARGET_LOC loc;
        loc.unk50 = 0.0f;
        loc.unk54 = 0x100;
        loc.unk58 = 1;
        loc.unk10 = nullptr;
        loc.unk00 = nullptr;
        loc.unk08 = nullptr;
        loc.unk30 = 0;
        loc.unk38 = 0;
        loc.unk40 = 0;
        loc.unk48 = DAT_1438cce04;
        loc.unk4c = DAT_1438cce04;
        loc.pos24.x = rot.x;
        loc.pos24.y = rot.y;
        loc.pos24.z = rot.z;
        loc.pos18.x = pos.x;
        loc.pos18.y = pos.y;
        loc.pos18.z = pos.z;

        unsigned char flags = startloc->cCellState;
        if (flags & 1)
            loc.unk00 = nullptr;
        else
            loc.unk00 = startloc->unkc8;
        if (flags & 1)
            loc.unk08 = startloc;
        else
            loc.unk08 = nullptr;

        DAT_145aa4388->RequestPositionPlayer(loc);
        FUN_140d40db0();
        goto finish;
    }

interior:
    if (!startloc)
    {
        startloc = FUN_14006b2a0().defaultCell;
        if (!startloc)
            goto finish;
    }
    if ((startloc->cCellState & 1) == 0)
        goto finish;

    FUN_1400f7d50(DAT_145aa4288, startloc, &pos);
    FUN_1403df920(startloc, DAT_145aa4388, false);
    FUN_141ca3a10(DAT_145fff088, 5);

finish:
    FUN_1403fda00(DAT_145aa4388);
    FUN_140ec2180(&scopedMessageContext);
}

}
}   // namespace f4m_140d3f900

// @f4 0x140d3faf0
namespace f4m_140d3faf0 {
extern uint8_t DAT_14378e510;
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void FUN_1409fd0c0();
void FUN_141b09dd0();
void FUN_141b670b0();

void FUN_140d3faf0()
{
    if (DAT_14378e510 != 0) {
        FUN_141b670b0();
        if (DAT_14378e510 != 0) {
            if (DAT_145aa46f0 == 0) {
                FUN_141b09dd0();
            }
            if (DAT_145a5fe10 == 0) {
                FUN_1409fd0c0();
                return;
            }
        }
    }
}
}   // namespace f4m_140d3faf0

// @f4 0x140d3fb40
namespace f4m_140d3fb40 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void FUN_1409fd0c0();
void FUN_141b09dd0();

void FUN_140d3fb40()
{
    if (DAT_145aa46f0 == 0) {
        FUN_141b09dd0();
    }
    if (DAT_145a5fe10 == 0) {
        FUN_1409fd0c0();
    }
}
}   // namespace f4m_140d3fb40

// @f4 0x140d3fb80
namespace f4m_140d3fb80 {
extern void* DAT_145a5fe10;
extern void* DAT_145aa46f0;

void FUN_1409fd130();
void FUN_141b09e50();
void FUN_141b670e0();

void FUN_140d3fb80()
{
    if (DAT_145aa46f0 != 0) {
        FUN_141b09e50();
    }
    if (DAT_145a5fe10 != 0) {
        FUN_141b670e0();
        FUN_1409fd130();
    }
}
}   // namespace f4m_140d3fb80

// @f4 0x140d3fbc0
namespace f4m_140d3fbc0 {
extern "C" void FUN_141b09e50();
extern "C" void FUN_141b670e0();
extern "C" void FUN_1409fd130();
extern "C" void* DAT_145aa46f0;
extern "C" void* DAT_145a5fe10;

extern "C" void FUN_140d3fbc0(void* self)
{
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (DAT_145aa46f0 != nullptr) {
        FUN_141b09e50();
    }
    if (DAT_145a5fe10 != nullptr) {
        FUN_141b670e0();
        FUN_1409fd130();
    }
}
}   // namespace f4m_140d3fbc0

// @f4 0x140d3fc00
namespace f4m_140d3fc00 {
void FUN_140d379e0(char*, char*);
void FUN_141b15b70(char*, uint32_t);
void FUN_141d14cb0(char*, uint32_t);
extern char DAT_1461e0900[];
extern char* DAT_145aa4278;
extern char* DAT_145aa4358;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d3fc00(char* arg0)
{
    FUN_141d14cb0(DAT_1461e0900, 0);
    char* value2 = DAT_145aa4358;
    char* value3 = DAT_145aa4278;
    FUN_140d379e0(value3, value2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x48)) = 0x0;
    FUN_141b15b70(arg0, 0);
    return 0;
}
}   // namespace f4m_140d3fc00

// @f4 0x140d3fc50
namespace f4m_140d3fc50 {
extern bool DAT_14378e3ac;

struct MessagePump {
    void FUN_140d3fc50();

    uint8_t unk00[0x48];
    volatile bool running;
};

// Pumps window messages while the pump is running.
void MessagePump::FUN_140d3fc50() {
    while (running) {
        Sleep(0);
        MSG message;
        memset(&message, 0, sizeof(message));
        DAT_14378e3ac = false;
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
        DAT_14378e3ac = true;
    }
}
}   // namespace f4m_140d3fc50

// @f4 0x140d3fd10
namespace f4m_140d3fd10 {
// ShutdownModelLoaderAndIOManager  // src: PDB 1.10.155
extern unsigned __int64 DAT_1458cee90; // ModelLoader singleton instance  // src: PDB 1.10.155
extern unsigned __int64 DAT_145fff088; // IOManager instance  // src: PDB 1.10.155

void FUN_1400e4c70(unsigned __int64); // ModelLoader::Shutdown
void FUN_141ca3080(unsigned __int64); // IOManager::Shutdown
void FUN_141ca40a0(unsigned __int64); // IOManager::Pause

void ShutdownModelLoaderAndIOManager()
{
    unsigned __int64 ioManager = DAT_145fff088;
    if (ioManager != 0)
    {
        FUN_141ca40a0(ioManager);
        ioManager = DAT_145fff088;
    }

    unsigned __int64 modelLoader = DAT_1458cee90;
    if (modelLoader != 0)
    {
        FUN_1400e4c70(modelLoader);
        ioManager = DAT_145fff088;
    }

    if (ioManager != 0)
        FUN_141ca3080(ioManager);
}
}   // namespace f4m_140d3fd10

// @f4 0x140d3fd60
namespace f4m_140d3fd60 {
class Main {
public:
    char mainState[0x1d3];
    bool bSignOutPending;
};
class BSSystemUtility {
public:
    enum EVENT_NOTIFICATION { SignOut, FocusChanged, UserChanged, NativeUIOpen = 5, NativeUIClosed, Shutdown, Constrained, Unconstrained };
    char platformState[0xbc];
    bool bLostFocus;
    char userState[0xe4-0xbd];
    bool UserEngaged;
    static BSSystemUtility &QInstance();
    bool GetUserSignedIn() const;
    bool IsEngagedUserSignedOut() const { return UserEngaged && !GetUserSignedIn(); }
};
namespace InterfaceStrings {
    const BSFixedString &QMainMenu();
    const BSFixedString &QPauseMenu();
    const BSFixedString &QConsoleNativeUIMenu();
    const BSFixedString &QLoadingMenu();
}
class UI {public: bool GetMenuOpen(const BSFixedString &);};
enum UI_MESSAGE_TYPE { Open=1, Close=3, UpdateMenu=6 };
class UIMessageQueue { public: void AddMessage(const BSFixedString &,UI_MESSAGE_TYPE); };
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &,bool);
    static void SendUIBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,bool);
    static void SendUIStringMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { SaveOnSignOut=1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};
class MenuControls {public: void ForcePauseGame(); void ForceResumeGame();};
class IOManager { public: char ioState[0x1438]; bool bTasksPaused; void Resume(); };
class BSAudioManager { public: void Shutdown(); };
class BSAudio : public BSAudioManager {};
class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void Initialize();
    virtual void Update();
    virtual void Shutdown();
};
class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility &QInstance();
    bool ValidateUser();
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSThreadStagesManager { public: ~BSThreadStagesManager(); };
class BSTaskletManager {
public:
    static BSTaskletManager &QInstance();
    virtual ~BSTaskletManager();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSBatchRenderer { public: static void KillSDM(); };
class BGSMoviePlayer { public: static void Destroy(); };
namespace JobListManager { void Kill(); }
namespace HavokSystem { void Kill(); }
namespace BSResource { void UnmountGlobalLocations(); }
namespace BSPlatform { class BSBethesdaPlatform {public: void HandleAppConstrained(bool);}; }
extern void FUN_140d0ce20();
extern BSAudio &FUN_141ac9a70();
extern BSAwardsSystemUtility &FUN_141481640();
extern void ShutdownModelLoaderAndIOManager();
extern Main *DAT_145aa4278;
extern UI *DAT_1458d0898;
extern BGSSaveLoadManager *DAT_145a735c8;
extern MenuControls *DAT_1458d0ad8;
extern UIMessageQueue *DAT_1458d0ac8;
extern bool DAT_145aa4264, DAT_14378e630;
extern IOManager *DAT_145fff088;
extern BSThreadStagesManager *DAT_145a6bda0;
extern const BSFixedString DAT_145adbfc8,DAT_145adbfd0;
extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;

// src: PC_PDB_2019 0x140d3fd60
void SystemUtilityEventNotificationCallback(BSSystemUtility::EVENT_NOTIFICATION aeEventNotification) {
    switch (aeEventNotification) {
    case BSSystemUtility::SignOut: {
        DAT_145aa4278->bSignOutPending = true;
        UI *ui = DAT_1458d0898;
        if (!ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::SaveOnSignOut);
            ui = DAT_1458d0898;
            if (!ui->GetMenuOpen(InterfaceStrings::QPauseMenu()))
                DAT_1458d0ad8->ForcePauseGame();
        }
        break;
    }
    case BSSystemUtility::FocusChanged:
        if (BSSystemUtility::QInstance().bLostFocus) break;
    case BSSystemUtility::UserChanged: {
        UI *ui = DAT_1458d0898;
        if (ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(),UpdateMenu,DAT_145adbfc8,
                                                     BSSystemUtility::QInstance().GetUserSignedIn());
        } else if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPauseMenu(),UpdateMenu,false);
        }
        break;
    }
    case BSSystemUtility::NativeUIOpen:
        if (UIMessageQueue *queue=DAT_1458d0ac8) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Open);
        break;
    case BSSystemUtility::NativeUIClosed:
        if (!DAT_145aa4264) {
            if (UIMessageQueue *queue=DAT_1458d0ac8) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Close);
        }
        break;
    case BSSystemUtility::Shutdown:
        FUN_140d0ce20();
        BGSMoviePlayer::Destroy();
        while (DAT_145fff088 && DAT_145fff088->bTasksPaused) DAT_145fff088->Resume();
        FUN_141ac9a70().Shutdown();
        FUN_141481640().Shutdown();
        BSSaveDataSystemUtility::QInstance().Shutdown();
        JobListManager::Kill();
        if (DAT_145a6bda0) {
            DAT_145a6bda0->~BSThreadStagesManager();
            DAT_145a6bda0 = 0;
        }
        ShutdownModelLoaderAndIOManager();
        HavokSystem::Kill();
        BSTaskletManager::QInstance().Shutdown();
        BSBatchRenderer::KillSDM();
        BSResource::UnmountGlobalLocations();
        break;
    case BSSystemUtility::Unconstrained:
        if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            UI *ui = DAT_1458d0898;
            if (!ui->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
                BSSaveDataSystemUtility::QInstance().ValidateUser();
        }
        if (BSSystemUtility::QInstance().GetUserSignedIn()) {
            UI *ui = DAT_1458d0898;
            if (ui->GetMenuOpen(InterfaceStrings::QMainMenu()))
                BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(),UpdateMenu,DAT_145adbfd0);
            if (DAT_14378e630) DAT_1458d0ad8->ForceResumeGame();
            DAT_145a679f0->HandleAppConstrained(false);
        }
        break;
    case BSSystemUtility::Constrained:
        if (DAT_14378e630) DAT_1458d0ad8->ForcePauseGame();
        DAT_145a679f0->HandleAppConstrained(true);
        break;
    }
}
}   // namespace f4m_140d3fd60

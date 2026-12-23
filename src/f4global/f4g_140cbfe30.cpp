#include "f4_common.h"

class BSFaceGenManager;
class BSInputDeviceManager;
class BSInputEventQueue;
class BSInputEventReceiver;
class BSSystemUtility;
class GameUIModel;
class LoadingMenu;
class PipboyCompanionService;
class PipboyInventoryData;
class UI;
namespace BSGraphics {
class Context;
class Renderer;
}
namespace JobListManager {
class ServingThread;
}
namespace BSSystemFileStreamer { void EnableBulkLoading(bool); }
namespace BSMusicManager { void Update(); }
namespace BSGraphics {
class Renderer {
public:
    void Begin(unsigned int);
    void End();
    void SetContext(::BSGraphics::Context *);
};
}
namespace JobListManager {
class ServingThread {
private:
    void DisplayLoadingScreen();
};
}
class BSFaceGenManager {
public:
    void UpdatePendingCustomizationTextures();
};
class BSInputDeviceManager {
public:
    void PollInputDevices(float);
};
class BSInputEventQueue {
public:
    void StartInputProcessing(::BSInputEventReceiver &);
};
class BSSystemUtility {
public:
    static ::BSSystemUtility & QInstance();
    bool GetUserSignedIn() const;
};
class GameUIModel {
public:
    void UpdateSaveLoadMessage();
};
class LoadingMenu {
public:
    static void Render();
};
class PipboyCompanionService {
public:
    static void Update();
    void SendDataUpdate();
};
class PipboyInventoryData {
public:
    void RepopulateItemCards(bool);
};
class UI {
public:
    void ProcessMessages();
    void AdvanceMenus();
};

extern uint8_t * DAT_1458d0880;
extern uint8_t * DAT_1458d0898;
extern uint8_t * DAT_1458d0ad8;
extern int64_t DAT_1458d0af0;
extern uint8_t * DAT_145a5f668;
extern uint8_t * DAT_145a5fa60;
extern uint8_t * DAT_145a5fe10;
extern uint8_t * DAT_145a62f40;
extern uint8_t * DAT_145a67210;
extern float DAT_145b5b6d4;
extern uint8_t DAT_1461e0900;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141d0b390(uint8_t *);
uint8_t FUN_141d0b3b0(uint8_t *);

uint8_t FUN_14292c6c0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140cbfe30
void JobListManager::ServingThread::DisplayLoadingScreen()
{
    uint8_t *self = (uint8_t *)this;
    int v2;
    bool v4;
    uint8_t *v5;

    MemoryContextScope ctx0(0x45);
    ::BSSystemFileStreamer::EnableBulkLoading(true);
    v2 = *(int *)(self + 0x68);
    while ((v2 == 2 && (v5 = ((uint8_t *)&(::BSSystemUtility::QInstance())), v5[0xbd] == (uint8_t)0x0))) {
        v5 = ((uint8_t *)&(::BSSystemUtility::QInstance()));
        FUN_14292c6c0(v5);
        v5 = ((uint8_t *)&(::BSSystemUtility::QInstance()));
        if (((v5[0xe4] == (uint8_t)0x0) || (v4 = ((::BSSystemUtility *)(v5))->GetUserSignedIn(), v4)) && (::PipboyCompanionService::Update(), DAT_145a5fe10 != (uint8_t *)0x0)) {
            ((::PipboyCompanionService *)(DAT_145a5fe10))->SendDataUpdate();
        }
        ((::GameUIModel *)(DAT_145a62f40))->UpdateSaveLoadMessage();
        ((::BSInputEventQueue *)(DAT_145a5fa60))->StartInputProcessing(*(::BSInputEventReceiver *)(DAT_1458d0ad8));
        ((::BSInputEventQueue *)(DAT_145a5fa60))->StartInputProcessing(*(::BSInputEventReceiver *)(DAT_145a67210));
        ((::BSInputEventQueue *)(DAT_145a5fa60))->StartInputProcessing(*(::BSInputEventReceiver *)(DAT_1458d0898));
        ((::PipboyInventoryData *)((uint8_t *)(DAT_1458d0af0 + 0x358)))->RepopulateItemCards(true);
        ((::UI *)((uint8_t *)DAT_1458d0898))->ProcessMessages();
        ((::UI *)((uint8_t *)DAT_1458d0898))->AdvanceMenus();
        FUN_141d0b390(&DAT_1461e0900);
        ((::BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->Begin(0);
        ((::BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->SetContext((::BSGraphics::Context *)((uint8_t *)0x0));
        ::LoadingMenu::Render();
        if (DAT_1458d0880 != (uint8_t *)0x0) {
            FUN_141d0b3b0(&DAT_1461e0900);
            ((::BSFaceGenManager *)(DAT_1458d0880))->UpdatePendingCustomizationTextures();
            FUN_141d0b390(&DAT_1461e0900);
        }
        ((::BSGraphics::Renderer *)((uint8_t *)&DAT_1461e0900))->End();
        FUN_141d0b3b0(&DAT_1461e0900);
        ::BSMusicManager::Update();
        ((::BSInputDeviceManager *)(DAT_145a5f668))->PollInputDevices(DAT_145b5b6d4);
        v2 = *(int *)(self + 0x68);
    }
    ::BSSystemFileStreamer::EnableBulkLoading(false);
    return;
}

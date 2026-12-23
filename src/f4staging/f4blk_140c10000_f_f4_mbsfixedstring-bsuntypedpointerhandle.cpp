// src/f4staging/f4blk_140c10000_f_f4_mbsfixedstring-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x140c1fd20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140c1fd20 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (BSShaderDataEmptyPath)
extern const char DAT_142c4bb83[]; // shared empty string
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

// src: PDB 1.10.155 (enum UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 0
};

// src: PDB 1.10.155 (namespace InterfaceStrings: QSitWaitMenu)
namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204c270
    const BSFixedString& QSitWaitMenu();
}

class UIMessageQueue;
extern UIMessageQueue* DAT_1458d0ac8;

// src: PDB 1.10.155 (class UIMessageQueue: AddMessage)
class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 0x14204cb90
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

class BGSSaveLoadManager;
extern BGSSaveLoadManager* DAT_145a735c8;

// src: PDB 1.10.155 (class BGSSaveLoadManager: QUEUED_TASK, QueueSaveLoadTask)
class BGSSaveLoadManager : public BSTSingletonSDM<BGSSaveLoadManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    enum QUEUED_TASK
    {
        QT_SAVE = 1
    };

    // src: PC_PDB_2019 0x140cf1220
    void QueueSaveLoadTask(QUEUED_TASK aeTask);
};

class TESObjectREFR;

template <class THandleObj, class THandleBits>
class BSPointerHandle : public THandleBits
{
public:
    // Non-trivial copy: the handle passed by value to QueueFastTravel.
    BSPointerHandle() {}
    BSPointerHandle(const THandleBits& arOther) : THandleBits(arOther) {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandleBits(arOther) {}
};

// src: PDB 1.10.155 (class PlayerCharacter: QueueFastTravel)
class PlayerCharacter
{
public:
    // src: PC_PDB_2019 0x140e9d2c0
    void QueueFastTravel(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aMarker, bool abForce);
};

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
public:
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

// Engine singletons, timer counters, and invalid handle with no shared-map names (src: PDB 1.10.155)
extern unsigned __int64 DAT_145b5b6d8;
extern unsigned __int64 DAT_145a69550;
extern PlayerCamera* DAT_1458ceb28;
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;
extern PlayerCharacter* DAT_145aa4388;

class BGSNote;
class BGSTerminal;

// src: PC_PDB_2019 0x140c1fd20. PDB offsets while Inventory3DManager and the active event source are opaque.
class PipboyManager
{
public:
    void OnPipboyClosed();
    void PlayItemAnimOnClose();

protected:
    void ClosedownPipboy();

private:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > LocationHandle;
    // The contiguous close-time fields at offsets 0x180 through 0x1A7.
    struct PendingMenu
    {
        BGSNote* pHolotapeToLoad;
        BGSTerminal* pTerminalToLoad;
        BSFixedString strMenuToOpen;
        BSFixedString strOpenAnimEvent;
        BSFixedString strCloseAnimEvent;
    };
    PendingMenu& Pending()
    {
        return *reinterpret_cast<PendingMenu*>(reinterpret_cast<char*>(this) + 0x180);
    }
    LocationHandle& FastTravelLocation() { return *reinterpret_cast<LocationHandle*>(reinterpret_cast<char*>(this) + 0x1B8); }
    bool& PipboyClosing() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1C7); }
    bool& AutoSaveOnClose() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1E1); }
};

// src: PC_PDB_2019 0x140c1fd20
void PipboyManager::OnPipboyClosed()
{
    ClosedownPipboy();
    Pending().pHolotapeToLoad = 0;
    Pending().pTerminalToLoad = 0;
    Pending().strMenuToOpen = BSShaderDataEmptyPath();
    Pending().strOpenAnimEvent = BSShaderDataEmptyPath();
    Pending().strCloseAnimEvent = BSShaderDataEmptyPath();
    PipboyClosing() = false;

    UIMessageQueue& messages = *DAT_1458d0ac8;
    messages.AddMessage(InterfaceStrings::QSitWaitMenu(), UI_MESSAGE_SHOW);

    if (AutoSaveOnClose())
    {
        DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::QT_SAVE);
        DAT_145a69550 = DAT_145b5b6d8;
        AutoSaveOnClose() = false;
    }

    if (!DAT_1458ceb28->IsFreeRotation())
    {
        PlayItemAnimOnClose();
    }

    if (!(FastTravelLocation() == DAT_1438cce04))
    {
        DAT_145aa4388->QueueFastTravel(FastTravelLocation(), true);
        FastTravelLocation() = DAT_1438cce04;
    }
}
}   // namespace f4m_140c1fd20
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

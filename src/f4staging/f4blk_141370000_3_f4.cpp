// src/f4staging/f4blk_141370000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include <type_traits>
#include <windows.h>

// @f4 0x1413730b0
namespace f4m_1413730b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1413730b0 {
    explicit MemoryContextScope_1413730b0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1413730b0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr_1413730b0;

class FunctorQueue_1413730b0 {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr_1413730b0& a_object);
};

class GameVM {
public:
    bool QueueRenderSafeCall(const ObjectPtr_1413730b0& apFunctor);


    uint8_t unk0000[0x8720];
    BSSpinLock lock;              // +0x8720
    uint64_t unk8728;
    FunctorQueue_1413730b0* policy;     // +0x8730
};

// src: PC_PDB_2019 0x1413730b0
// Queues the functor on the render-safe queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueueRenderSafeCall(const ObjectPtr_1413730b0& apFunctor)
{
    MemoryContextScope_1413730b0 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && policy->Push(apFunctor);
}
}   // namespace f4m_1413730b0

// @f4 0x141373170
namespace f4m_141373170 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141373170 {
    explicit MemoryContextScope_141373170(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141373170() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141373170;

class FunctorQueue_141373170 {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr_141373170& a_object);
};

class GameVM {
public:
    bool QueuePostRenderCall(const ObjectPtr_141373170& apFunctor);


    uint8_t unk0000[0x8738];
    BSSpinLock lock;              // +0x8738
    uint64_t unk8740;
    FunctorQueue_141373170* queue;     // +0x8748
};

// src: PC_PDB_2019 0x141373170
// Queues the functor on the post-render queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueuePostRenderCall(const ObjectPtr_141373170& apFunctor)
{
    MemoryContextScope_141373170 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && queue->Push(apFunctor);
}
}   // namespace f4m_141373170

// @f4 0x1413737f0
namespace f4m_1413737f0 {
extern __declspec(thread) int DAT_146a8c9c0;  // thread-local VM processing marker

unsigned __int64 FUN_1412e3720(unsigned int auiFormID);
unsigned __int64 FUN_1412e3760(unsigned __int16 ausUniqueID, unsigned int auiContainerFormID);
void FUN_14131bfd0(void* apBindPolicy, unsigned __int64 auiHandle, unsigned __int64 auiObjectHandle);
void FUN_141373930(void* apVM, unsigned __int64 auiHandle);
void FUN_1413775f0(void* apVM, unsigned __int64 auiOldHandle, unsigned __int64 auiNewHandle);

enum NotifyControl_1413737f0 {
    kNotifyContinue_1413737f0 = 0,
    kNotifyStop_1413737f0 = 1
};

struct UniqueIDEvent_1413737f0 {
    unsigned int uiOldBaseID;         // 0x00
    unsigned int uiNewBaseID;         // 0x04
    unsigned int uiObjectID;          // 0x08
    unsigned __int16 usOldUniqueID;   // 0x0C
    unsigned __int16 usNewUniqueID;   // 0x0E
};

template <class Event> struct EventSource_1413737f0;

template <class Event> struct EventSink_1413737f0 {
    virtual NotifyControl_1413737f0 ProcessEvent(const Event& arEvent, EventSource_1413737f0<Event>* apSource);
};

struct ScriptStatsEvent_1413737f0 {};
struct InputLayerEvent_1413737f0 {};
struct PositionPlayerEvent_1413737f0 {};
struct FormDeleteEvent_1413737f0 {};
struct FormRemapEvent_1413737f0 {};
struct InitScriptEvent_1413737f0 {};
struct ResolveNpcEvent_1413737f0 {};

// The script object handle policy; slot 6 is the empty-handle value.
struct HandlePolicyBase_1413737f0 {
    virtual void PolicySlot0();
    virtual void PolicySlot1();
    virtual void PolicySlot2();
    virtual void PolicySlot3();
    virtual void PolicySlot4();
    virtual void PolicySlot5();
    virtual unsigned __int64 EmptyHandle() const;
};

struct HandlePolicy_1413737f0 : HandlePolicyBase_1413737f0 {
    unsigned char ucUnused[160];  // persist and remap maps
};

struct BindPolicy_1413737f0 {
    unsigned char ucUnused[216];
};

struct ClientVmBase_1413737f0 {
    virtual void ClientSlot0();
    virtual void ClientSlot1();
    virtual void ClientSlot2();
};

struct SaveInterfaceBase_1413737f0 {
    virtual void SaveSlot0();
    virtual void SaveSlot1();
    virtual void SaveSlot2();
};

template <class Event> struct EventSourceOf_1413737f0 {
    unsigned char ucUnused[88];
};

// The singleton's static storage, an empty-base stand-in of 8 bytes.
struct SingletonStorage_1413737f0 {
    unsigned char ucStorage[8];
};

// Saves a thread-local marker for the lifetime of the scope.
struct TlsMarkerScope_1413737f0 {
    int iSaved;
    TlsMarkerScope_1413737f0(int iValue) : iSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = iValue; }
    ~TlsMarkerScope_1413737f0() { DAT_146a8c9c0 = iSaved; }
};

struct GameVMStub_1413737f0 :
    ClientVmBase_1413737f0,                                  // 0x00
    SaveInterfaceBase_1413737f0,                // 0x08
    EventSink_1413737f0<ScriptStatsEvent_1413737f0>,                   // 0x10
    EventSink_1413737f0<InputLayerEvent_1413737f0>,       // 0x18
    EventSink_1413737f0<PositionPlayerEvent_1413737f0>,                  // 0x20
    EventSink_1413737f0<FormDeleteEvent_1413737f0>,                   // 0x28
    EventSink_1413737f0<FormRemapEvent_1413737f0>,                  // 0x30
    EventSink_1413737f0<InitScriptEvent_1413737f0>,                   // 0x38
    EventSink_1413737f0<ResolveNpcEvent_1413737f0>,          // 0x40
    EventSink_1413737f0<UniqueIDEvent_1413737f0>,               // 0x48
    SingletonStorage_1413737f0,                             // 0x50
    EventSourceOf_1413737f0<ScriptStatsEvent_1413737f0>                // 0x58
{
    unsigned char ucInterface[24];            // 0xB0
    unsigned char ucMemoryPagePolicy[48];     // 0xC8
    unsigned char ucScriptLoader[56];         // 0xF8
    unsigned char ucLogger[176];              // 0x130
    HandlePolicy_1413737f0 kHandlePolicy;     // 0x1E0
    BindPolicy_1413737f0 kObjectBindPolicy;  // 0x288

    NotifyControl_1413737f0 ProcessEvent(const UniqueIDEvent_1413737f0& arEvt, EventSource_1413737f0<UniqueIDEvent_1413737f0>* apSource);
};

// Handles a change of a reference's unique ID: releases the stale handle and rebinds or rewires the scripts.
// GameVMStub_1413737f0::ProcessEvent  // src: PC_PDB_2019 0x1413737f0
NotifyControl_1413737f0 GameVMStub_1413737f0::ProcessEvent(const UniqueIDEvent_1413737f0& arEvt, EventSource_1413737f0<UniqueIDEvent_1413737f0>* apSource)
{
    TlsMarkerScope_1413737f0 scope(18);

    unsigned __int64 uiOldHandle = kHandlePolicy.EmptyHandle();
    unsigned __int64 uiNewHandle = kHandlePolicy.EmptyHandle();

    bool bOldIsNull = false;
    bool bNewIsNull = false;

    if (arEvt.usOldUniqueID == 0)
    {
        bOldIsNull = (arEvt.uiOldBaseID == 0);
        uiOldHandle = FUN_1412e3720(arEvt.uiOldBaseID);
    }
    else
    {
        uiOldHandle = FUN_1412e3760(arEvt.usOldUniqueID, arEvt.uiOldBaseID);
    }

    if (arEvt.usNewUniqueID == 0)
    {
        bNewIsNull = (arEvt.uiNewBaseID == 0);
        uiNewHandle = FUN_1412e3720(arEvt.uiNewBaseID);
    }
    else
    {
        uiNewHandle = FUN_1412e3760(arEvt.usNewUniqueID, arEvt.uiNewBaseID);
    }

    unsigned __int64 uiReleaseHandle = bNewIsNull ? uiOldHandle : uiNewHandle;
    if (uiReleaseHandle != kHandlePolicy.EmptyHandle())
    {
        FUN_141373930(this, uiReleaseHandle);
    }

    if (bOldIsNull)
    {
        unsigned __int64 uiObjectHandle = FUN_1412e3720(arEvt.uiObjectID);
        FUN_14131bfd0(&kObjectBindPolicy, uiNewHandle, uiObjectHandle);
    }
    else if (!bNewIsNull)
    {
        FUN_1413775f0(this, uiOldHandle, uiNewHandle);
    }

    return kNotifyContinue_1413737f0;
}
}   // namespace f4m_1413737f0

// @f4 0x141373ab0
namespace f4m_141373ab0 {
class BSStorage;
class GameVM;
namespace BSStorageDefs {
enum ErrorCode {};
}
void FUN_141373ab0(uint8_t *self,uint8_t *a1);
class BSStorage {
    friend void FUN_141373ab0(uint8_t *self,uint8_t *a1);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64);
};
class GameVM {
    friend void FUN_141373ab0(uint8_t *self,uint8_t *a1);
public:
    bool IsCompletelyFrozen() const;
private:
    bool SaveGameImpl(BSStorage &, bool);
};

extern uint8_t DAT_142d8dce0;
extern int64_t DAT_145a735c8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_14137b630(uint8_t *, char *, uint32_t);
uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);
uint8_t FUN_14270a120(uint8_t *);
void FUN_14270a140(uint8_t *);
void FUN_14270a8f0(uint8_t *, uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_141373ab0(uint8_t *self,uint8_t *a1)
{
    int64_t *v2;
    int64_t v3;
    bool v4;
    bool v5;
    uint32_t EVar6;
    uint16_t home_18;
    struct { uint8_t **f0; char *f1; } m_s38;
    uint8_t s28[16];

    MemoryContextScope ctx0(0x12);
    v4 = ((GameVM *)(self))->IsCompletelyFrozen();
    if (v4) {
        if (*(int64_t *)(self + 0xb8) != 0) {
            v4 = *(bool *)(DAT_145a735c8 + 0x3c);
            v5 = ((GameVM *)(self))->SaveGameImpl(*(BSStorage *)(a1), v4);
            if (!v5) {
                FUN_14137b630 ((uint8_t *)(self + 0x130), "Errors occurred while saving the Papyrus save game data",2);
            }
            if (v4 == false) {
                (*(void (**)(int64_t *))(**(int64_t **)(self + 0xb8) + 0x28))(*(int64_t **)(self + 0xb8));
                return;
            }
        }
    }
    else {
        FUN_14270a120((uint8_t *)&m_s38.f0);
        m_s38.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s38.f1 = "Someone tried to save without freezing the Papyrus VM first. Script save will be flagged as invalid!" ;
        FUN_141b41ca0(s28);
        FUN_14270a8f0((uint8_t *)(self + 0x130),(uint8_t *)&m_s38.f0,2);
        FUN_141b41e60(s28);
        FUN_14270a140((uint8_t *)&m_s38.f0);
        v2 = *(int64_t **)(self + 0xb8);
        if (v2 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x18))(v2,a1);
            home_18 = 0xffff;
            if (!((a1[0x18] == (uint8_t)0x0) || (*(int64_t *)(a1 + 0x10) == 0))) {
                EVar6 = ((uint32_t)(((BSStorage *)(a1))->PrepareStreamBuffer(2)));
                if (EVar6 == 0) {
                    v3 = *(int64_t *)(a1 + 0x10);
                    **(uint16_t **)(v3 + 0x10) = home_18;
                    v2 = (int64_t *)(v3 + 0x10);
                    *v2 = *v2 + 2;
                    return;
                }
            }
            else {
                (*(void (**)(uint8_t *, uint64_t, uint16_t *))(*(int64_t *)a1 + 0x28))(a1,2,&home_18);
            }
        }
    }
    return;
}
}   // namespace f4m_141373ab0

// @f4 0x141373c50
namespace f4m_141373c50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class BSStorage;

// The engine's main heap.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    void PostError(const char* apMessage, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};
}

class GameVM;

// Binds the scripts of every reference in a cell (the lambda of GameVM::LoadGame).
struct InitScriptsFunctor {
    GameVM* pVM;
};

class TESObjectCELL {
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult FUN_14137a2c0(InitScriptsFunctor& arFunctor);

    char aUnknown00[0x44];
    uint8_t cCellState;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    char aUnknown00[0x10];
    uint32_t uiDimension;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    char aUnknown00[0x18];
    GridCellArray* pGridCells;
    char aUnknown20[0x38];
    TESObjectCELL* pInteriorCell;
};

extern TES* DAT_145aa4288;

// The game's message box callback: a vtable and a reference count. The vtable pointer is a plain member here because
// the one class built in this function, ExitToMainMenuCallback, is local to the game's GameVM.cpp and its vtable can
// only be referenced by address.
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    const void* pVTable;
    uint32_t uiRefCount;
};

// The vtable of the game's ExitToMainMenuCallback (a class local to GameVM.cpp).
extern const void* const DAT_142d92b08[];

// Returns to the main menu when the message box is closed.
class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    ExitToMainMenuCallback() { pVTable = DAT_142d92b08; }
};

enum WARNING_TYPES {
    WARNING_SAVE_LOAD = 6
};

class MessageMenuManager {
public:
    void CreateOKMessage(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowAgain);
};

extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

class GameVM {
public:
    void LoadGame(const BSStorage& aStorage);
    void UpdateGameTime();

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& abFatalLoad);

public:
    char aUnknown00[0xb8];
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    char aUnknownC0[0x70];
    BSScript::ErrorLogger kLogger;
};

// Loads the script state of a save game.
// src: PC_PDB_2019 0x141373c50
void GameVM::LoadGame(const BSStorage& aStorage) {
    if (pSaveLoadInterface) {
        UpdateGameTime();
        TES* pTES = DAT_145aa4288;
        {
            InitScriptsFunctor kInitScripts = {this};
            if (pTES->pInteriorCell) {
                pTES->pInteriorCell->FUN_14137a2c0(kInitScripts);
            } else {
                GridCellArray* pGrid = pTES->pGridCells;
                BSContainer::ForEachResult eResult = BSContainer::kContinue;
                for (uint32_t uiX = 0; uiX < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiX) {
                    for (uint32_t uiY = 0; uiY < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiY) {
                        TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                        if (pCell && pCell->IsAttached()) {
                            eResult = pCell->FUN_14137a2c0(kInitScripts);
                        }
                    }
                }
                if (eResult == BSContainer::kContinue) {
                    TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                    if (pSkyCell && pSkyCell->IsAttached()) {
                        pSkyCell->FUN_14137a2c0(kInitScripts);
                    }
                }
            }
        }
        {
            bool bfatalLoad = false;
            if (!LoadGameImpl(aStorage, bfatalLoad)) {
                kLogger.PostError("Errors occurred while loading the Papyrus save game data", BSScript::ErrorLogger::kFatal);
            }
            if (bfatalLoad) {
                DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, sSaveGameCorruptMenuMessage.uValue.str, new ExitToMainMenuCallback,
                                               WARNING_SAVE_LOAD, false);
            }
        }
        pSaveLoadInterface->CleanupLoad();
    }
}
}   // namespace f4m_141373c50

// @f4 0x141373e80
namespace f4m_141373e80 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;
    CachedString_FUN_141b41ca0 cached;
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<const char*> ErrorText;

class ErrorLog;
void FUN_14270a8f0(ErrorLog* log, ErrorText& error, int severity);
void FUN_14131c3d0(void* p);

class VMHost {
public:
    void FUN_1413762f0();
    void FUN_141373e80();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* errorLog;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* subsystem;
};

void VMHost::FUN_141373e80()
{
    {
        ErrorText error("Reverting game...");
        FUN_14270a8f0((ErrorLog*)&errorLog, error, 0);
    }
    FUN_1413762f0();
    FUN_14131c3d0(&subsystem);
}
}   // namespace f4m_141373e80

// @f4 0x141373f00
namespace f4m_141373f00 {
// src: reasoned timer factors and timeout diagnostic referenced by the stack dump.
extern const float DAT_143845850;
extern const float DAT_142c87544;
extern const char DAT_142d92e20[];

// src: PC_PDB_2019 0x141b158f0
class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& result) const;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};

} // namespace Internal

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    virtual ~ErrorLogger();

    enum Severity { kInfo, kWarning, kError, kFatal };

    template <class Message>
    void PostError(Message message, Severity severity) {
        Internal::CachedErrorMessageImpl<Message> cachedError(message);
        PostCachedError(cachedError, severity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

// src: RTTI and the VM update and freeze calls.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback();
    virtual void TraceStack();
    virtual void Update(float seconds);
    virtual void UpdateTasklets(float seconds);
    virtual void SetFrozen(bool frozen);
    virtual bool IsCompletelyFrozen() const;
};

// src: RTTI and the stack dump call.
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
};

class IVMSaveLoadInterface;

} // namespace BSScript

namespace GameScript {

// src: RTTI and the GameVM member layout.
class Logger : public BSScript::ErrorLogger {
private:
    std::aligned_storage<168, 8>::type loggerState;
};

} // namespace GameScript

// src: PC_PDB_2019 GameVM base layout and the event source's sink lists.
struct GameVMEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 GameVM layout through bFrozen.
class GameVM {
public:
    void DumpRunningStacksToLog();
    void Update(float seconds);

private:
    const void* clientVMVtable;
    const void* stackCallbackSaveVtable;
    const void* scriptStatsSinkVtable;
    const void* inputLayerDestroyedSinkVtable;
    const void* positionPlayerSinkVtable;
    const void* formDeleteSinkVtable;
    const void* formIDRemapSinkVtable;
    const void* initScriptSinkVtable;
    const void* resolveNPCTemplatesSinkVtable;
    const void* uniqueIDChangeSinkVtable;
    bool singletonInitialized;
    GameVMEventSource statsEventSource;
    BSScript::IVirtualMachine* pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    std::aligned_storage<48, 8>::type kMemoryPagePolicy;
    std::aligned_storage<56, 8>::type kScriptLoader;
    GameScript::Logger kLogger;
    std::aligned_storage<168, 8>::type kHandlePolicy;
    std::aligned_storage<216, 8>::type kObjectBindPolicy;
    const void* pScriptStore;
    std::aligned_storage<392, 8>::type kFragmentSystem;
    std::aligned_storage<256, 8>::type kProfiler;
    std::aligned_storage<8, 8>::type kSavePatcher;
    BSSpinLock kFreezeLock;
    bool bFrozen;
};

// src: reasoned alias for the atomic lock operations' count type.
typedef volatile long InterlockedCount;

// src: PC_PDB_2019 0x141373f00
void GameVM::DumpRunningStacksToLog() {
    if (pDebugInterface == nullptr) {
        return;
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = true;
    }

    const int64_t startTime = BSPrecisionTimer::GetTimer();
    bool timedOut = false;
    const int64_t timeout = static_cast<int64_t>(DAT_142c87544 * DAT_143845850);
    BSSpinLock* freezeLock = &kFreezeLock;
    for (;;) {
        bool frozen = false;
        const uint32_t threadID = GetCurrentThreadId();
        InterlockedCount* count = reinterpret_cast<InterlockedCount*>(&freezeLock->lockCount);
        if (freezeLock->owningThread == threadID) {
            _InterlockedIncrement(count);
        } else {
            unsigned int spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0) != 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            freezeLock->owningThread = threadID;
            _mm_mfence();
        }

        if (bFrozen) {
            frozen = pImpl->IsCompletelyFrozen();
        }
        freezeLock->Unlock();

        if (frozen || timedOut) {
            break;
        }

        Update(0.0f);
        pImpl->UpdateTasklets(0.0f);
        if (BSPrecisionTimer::GetTimer() - startTime > timeout) {
            kLogger.PostError(DAT_142d92e20, BSScript::ErrorLogger::kError);
            timedOut = true;
        }
    }

    if (!timedOut) {
        pDebugInterface->DumpRunningStacksToLog();
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = false;
    }
}
}   // namespace f4m_141373f00

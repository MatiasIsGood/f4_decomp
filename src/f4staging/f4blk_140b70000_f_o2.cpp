// src/f4staging/f4blk_140b70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b7f560
namespace f4m_140b7f560 {
// src: reasoned name unknown; kept as the placeholder.

struct PauseMenu140b7f560
{
    uint8_t unk00[0x265];
    uint8_t quitToMainMenu;  // +0x265
    uint8_t quitToDesktop;   // +0x266
};

void FUN_140bbbf90(PauseMenu140b7f560* menu);
void FUN_140cf1220(void* manager, int mode);
void* FUN_14204b970();
void* FUN_14204bc10();
void FUN_14204f6a0(void* queue, int type, const void* arg);
void FUN_141b41d40(void* str, const char* text);
int FUN_142936bcc(void (*fn)());
void FUN_142bce490();

extern uint8_t DAT_145a67da0;
extern void* DAT_145a735c8;
extern uint32_t DAT_145a67df8;   // init guard for the string below
extern void* DAT_145a67df0;      // "QuitToDesktop" fixed string

void FUN_140b7f560(PauseMenu140b7f560* menu)
{
    FUN_140bbbf90(menu);
    if (DAT_145a67da0) {
        FUN_140cf1220(DAT_145a735c8, 2);
        DAT_145a67da0 = 0;
    }
    if (menu->quitToMainMenu)
        FUN_14204f6a0(FUN_14204bc10(), 6, FUN_14204b970());
    if (menu->quitToDesktop) {
        uint32_t guard = DAT_145a67df8;
        if (!(guard & 1)) {
            DAT_145a67df8 = guard | 1;
            FUN_141b41d40(&DAT_145a67df0, "QuitToDesktop");
            FUN_142936bcc(FUN_142bce490);
        }
        FUN_14204f6a0(FUN_14204bc10(), 6, &DAT_145a67df0);
    }
}
}   // namespace f4m_140b7f560

// @f4 0x140b7f630
namespace f4m_140b7f630 {
void FUN_140bbc050(void*);
void FUN_142110390(void*, const char*, int);

void FUN_140b7f630(void* apArg1)
{
    FUN_142110390(apArg1, "PopulateHelpTopics", 0x35);
    FUN_142110390(apArg1, "RequestHelpTitle", 0x36);
    FUN_142110390(apArg1, "RequestHelpText", 0x37);
    FUN_142110390(apArg1, "DoQuicksave", 0x38);
    FUN_142110390(apArg1, "onQuitToDesktopPress", 0x39);
    FUN_140bbc050(apArg1);
}
}   // namespace f4m_140b7f630

// @f4 0x140b7f6c0
namespace f4m_140b7f6c0 {
class BSFixedString;

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    __forceinline void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: reasoned
extern UIMessageQueue* DAT_1458d0ac8;

// A message that carries a string.  src: PC_PDB_2019 (class name)
class BSUIMessageData {
public:
    // src: PC_PDB_2019 (bound name)
    static void SendUIStringMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, const BSFixedString& text);
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPauseMenu();
    const BSFixedString& QMainMenu();
}
// src: PC_PDB_2019 (bound name)
const BSFixedString& QQuitToDesktop();

namespace Workshop {
    // src: PC_PDB_2019 (bound name)
    void ForceCloseWorkshop();
}

// Saves and loads games.  src: PC_PDB_2019 (class name)
class BGSSaveLoadManager {
public:
    // A task the manager runs on its own thread.  src: PC_PDB_2019 (enum name)
    enum QUEUED_TASK {
        kQuickSave = 8,  // src: reasoned (the pause menu queues it, then closes)
    };
    // src: PC_PDB_2019 (bound names)
    bool IsSavingAllowed() const;
    void QueueSaveLoadTask(QUEUED_TASK task);
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* DAT_145a735c8;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names) and modding community
// (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
};

// The menu the main menu and the pause menu share.  src: PC_PDB_2019 (class name)
class StartMenuBase : public IMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound name)
    void OnSaveLoadPress(Scaleform::GFx::Value& entry, unsigned char kind, bool confirmed);
};

// The pause menu.  src: PC_PDB_2019 (class name)
class PauseMenu : public StartMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound names)
    void DoSaveGame(int index);
    void PopulateHelpTopics(Scaleform::GFx::Value& topics);
    void GetHelpTitle(unsigned int index, Scaleform::GFx::Value* result);
    void GetHelpText(unsigned int index, Scaleform::GFx::Value* result);
};

// Handles a call from the pause menu's movie: the base menu's calls first, then the pause menu's own (close, quit,
// save, load, help pages, quick save, and whether the game is paused).
// src: PC_PDB_2019 0x140b7f6c0
void PauseMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    StartMenuBase::Call(params);
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0: {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 15:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, InterfaceStrings::QMainMenu());
        break;
    case 57:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, QQuitToDesktop());
        break;
    case 6:
    case 8:
        if (params.ArgCount == 2 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array
            && params.pArgs[1].GetType() == Scaleform::GFx::Value::VT_UInt) {
            OnSaveLoadPress(params.pArgs[0], static_cast<unsigned char>(params.pArgs[1].GetUInt()), false);
        }
        break;
    case 9:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            DoSaveGame(params.pArgs[0].GetInt());
        }
        break;
    case 11:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            Workshop::ForceCloseWorkshop();
            DoLoadGame(params.pArgs[0].GetInt());
        }
        break;
    case 53:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array) {
            PopulateHelpTopics(params.pArgs[0]);
        }
        break;
    case 54:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpTitle(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 55:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpText(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 56:
        if (DAT_145a735c8 && DAT_145a735c8->IsSavingAllowed()) {
            DAT_145a735c8->QueueSaveLoadTask(BGSSaveLoadManager::kQuickSave);
        }
        {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 42:
        params.pRetVal->SetBoolean(true);
        break;
    }
}
}   // namespace f4m_140b7f6c0

// @f4 0x140b7fce0
namespace f4m_140b7fce0 {
extern void* DAT_145a735c8;
extern void* DAT_145aa4388;
extern uint8_t DAT_143795de0;
extern uint32_t DAT_145a68afc;
extern uint8_t DAT_1458df410;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

bool FUN_140cee3d0(void*) throw();
int FUN_140eb06b0(void*) throw();
bool FUN_140cee590(void*) throw();
bool FUN_140cef290(void*) throw();
void FUN_1401e1440(void*, uint32_t*) throw();
void FUN_1420b9c80(void*, void*, uint64_t) throw();
void FUN_1420b1d20(void*, uint64_t, void*, const char*, void*, uint64_t, bool) throw();
void FUN_1420d05e0(void*, uint64_t, const char*, void*, bool) throw();

struct GFxValue
{
    void* pObjectInterface;
    uint32_t type;
    union
    {
        uint64_t u64;
        bool BValue;
    } mValue;
    uint64_t pad_18;

    GFxValue() throw() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) throw() : pObjectInterface(0), type(2) { mValue.BValue = b; }

    bool IsManagedValue() const throw()
    {
        return ((type >> 6) & 1) != 0;
    }

    void ReleaseManagedValue() throw()
    {
        FUN_1420b9c80(pObjectInterface, this, mValue.u64);
        pObjectInterface = 0;
    }

    void Destroy() throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 0;
    }

    void SetBoolean(bool b) throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 2;
        mValue.BValue = b;
    }

    bool IsDisplayObject() const throw()
    {
        return (type & 0x8f) == 0xa;
    }

    void Invoke(const char* name, void* presult, const GFxValue* pargs, uint64_t nargs) throw()
    {
        FUN_1420b1d20(pObjectInterface, mValue.u64, presult, name, (void*)pargs, nargs, IsDisplayObject());
    }

    void SetMember(const char* name, const GFxValue& val) throw()
    {
        FUN_1420d05e0(pObjectInterface, mValue.u64, name, (void*)&val, IsDisplayObject());
    }
};

static inline void DestroyArray(GFxValue* arr, int count) throw()
{
    GFxValue* p = arr + count;
    int i = count - 1;
    do
    {
        --p;
        p->Destroy();
        --i;
    } while (i >= 0);
}

struct TlsGuard
{
    uint32_t prev;
    TlsGuard(uint32_t val) throw() : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = val; }
    ~TlsGuard() throw() { DAT_146a8c9c0 = prev; }
};

struct MenuObj
{
    uint8_t pad[0x20];
    GFxValue movie;

    void FUN_140b7fce0();
};

void MenuObj::FUN_140b7fce0()
{
    GFxValue args[2];
    args[0].SetBoolean(!FUN_140cee3d0(DAT_145a735c8) || FUN_140eb06b0(DAT_145aa4388) == 6);
    args[1].SetBoolean(!FUN_140cee590(DAT_145a735c8) || !FUN_140cef290(DAT_145a735c8));

    {
        TlsGuard guard(0x42);

        movie.Invoke("afterSaveLoadCheck", 0, args, 2);

        if (DAT_143795de0 != 0 && DAT_145a68afc >= 1)
        {
            uint32_t count = 0;
            FUN_1401e1440(&DAT_1458df410, &count);
            GFxValue val(count == 0);
            movie.SetMember("isSurvivalAvailable", val);
            val.Destroy();
        }
    }

    DestroyArray(args, 2);
}
}   // namespace f4m_140b7fce0

// @f4 0x140b7fef0
namespace f4m_140b7fef0 {
void FUN_1412bcaf0(char*, uint32_t);
void FUN_14210f6c0(char*, uint32_t);
extern char* DAT_1459da208;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b7fef0(char* arg0, uint32_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x261)) = 0x0;
    FUN_14210f6c0(arg0, 0);
    char* value2 = DAT_1459da208;
    FUN_1412bcaf0(value2, arg1);
}
}   // namespace f4m_140b7fef0

// @f4 0x140b7ff20
namespace f4m_140b7ff20 {
extern unsigned __int64 DAT_1459da208;
extern unsigned __int64 DAT_1458d0ac8;
void FUN_1412bca80(unsigned __int64);
void FUN_1412bcab0(unsigned __int64, unsigned int);
unsigned __int64 FUN_14204bc10();
void FUN_14204cb90(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140b7ff20(void*, unsigned int auiArg1)
{
	unsigned __int64 v0 = DAT_1459da208;
	if (!(unsigned int)auiArg1)
	{
	FUN_1412bca80(v0);
	}
	else
	{
	FUN_1412bcab0(v0, (unsigned int)auiArg1 - 1);
	}
	unsigned __int64 v1 = DAT_1458d0ac8;
	unsigned __int64 r2 = FUN_14204bc10();
	FUN_14204cb90(v1, r2, 3);
}
}   // namespace f4m_140b7ff20

// @f4 0x140b7ff70
namespace f4m_140b7ff70 {
// Prints a shutdown banner.  src: STRING "SHUTDOWN CLEAN"
extern "C" void FUN_140d3cbd0(const char* message);

// Runs the object's shutdown step.  src: reasoned name
extern "C" void FUN_14210f6c0(void* object, uint32_t flags);

// Tests whether the streaming manager can flush its data.  src: reasoned name
extern "C" bool FUN_140cee3d0(void* manager);

// Asks the streaming manager to flush the given flags.  src: reasoned name
extern "C" void FUN_140cf1220(void* manager, uint32_t flags);

// Returns the current thread token passed to the queue operation.  src: reasoned name
extern "C" void* FUN_14204bc10();

// Queues work on the asynchronous task object.  src: reasoned name
extern "C" void FUN_14204cb90(void* task, void* token, uint32_t priority);

// The shutdown banner string.  src: STRING "SHUTDOWN CLEAN"
extern "C" uint8_t DAT_143780d28[];
extern "C" uint8_t DAT_145a68af8[];
extern "C" uint8_t DAT_145aa425c[];
extern "C" uint8_t* DAT_145a735c8;
extern "C" uint8_t* DAT_1458d0ac8;
extern "C" uint8_t* DAT_145aa4278;

// The object being shut down: a completion byte at 0x261.  src: reasoned name
struct ShutdownTarget {
    char pad00[0x261];
    uint8_t field261;  // 0x261
};

// Records the clean-shutdown banner, stops the object and flushes the streaming manager.  src: reasoned name
void PerformCleanShutdown(ShutdownTarget* self)
{
    FUN_140d3cbd0("SHUTDOWN CLEAN");

    DAT_145aa425c[0] = 0;
    self->field261 = 0;
    FUN_14210f6c0(self, 0);

    if (DAT_143780d28[0] != 0 && DAT_145a735c8 != NULL && FUN_140cee3d0(DAT_145a735c8))
    {
        FUN_140cf1220(DAT_145a735c8, 0x4000);
        void* task = DAT_1458d0ac8;
        void* token = FUN_14204bc10();
        FUN_14204cb90(task, token, 3);
        DAT_145a68af8[0] = 1;
        return;
    }

    DAT_145aa4278[0x25] = 1;
    DAT_145a68af8[0] = 1;
}
}   // namespace f4m_140b7ff70

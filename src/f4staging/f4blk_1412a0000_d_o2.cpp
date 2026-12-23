// src/f4staging/f4blk_1412a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1412ad040
namespace f4m_1412ad040 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t writerThread;  // 00
    volatile uint32_t lockCount;     // 04
};

BSReadWriteLock* FUN_141b10910(BSReadWriteLock* a_lock);        // BSReadWriteLock ctor
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);           // BSTArrayHeapAllocator ctor
void FUN_141b10d00(BSTArrayBase* a_base);                         // BSTArrayBase ctor

class MessageMenuManager;
extern MessageMenuManager* DAT_1458d0ae8;  // the singleton

// src: reasoned name (singleton next to MessageBoxDataPtrArray's functions; lock + array of message boxes)
class MessageMenuManager
{
public:
    MessageMenuManager();

    uint8_t singletonFlag;               // 00
    BSReadWriteLock lock;                // 04
    struct MessageArray
    {
        BSTArrayHeapAllocator allocator; // 00
        BSTArrayBase base;               // 10
    } messages;                          // 10
    uint32_t bufferLength;               // 28
    char buffer[0x22];                   // 2C
};

MessageMenuManager::MessageMenuManager()
{
    DAT_1458d0ae8 = this;
    *FUN_141b10910(&lock);  // the original reads the constructed lock back (its fields are volatile)
    FUN_141b10fd0(&messages.allocator);
    FUN_141b10d00(&messages.base);
    bufferLength = sizeof(buffer);
    char* p = buffer;
    char* end = p + sizeof(buffer);
    for (; p != end; ++p)
        *p = 0;
}
}   // namespace f4m_1412ad040

// @f4 0x1412ada10
namespace f4m_1412ada10 {
// src: PDB 1.10.155
enum WARNING_TYPES
{
	WARNING_TYPE_NONE = 0
};

class IMessageBoxCallback;

// src: PDB 1.10.155
class MessageMenuManager
{
public:
	void CreateOKMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
						 WARNING_TYPES aWarningContext, bool aEnsureUnique);
};

extern const char DAT_142d1aa70[];

void FUN_1412ad190(MessageMenuManager *apManager, const char *apHeaderText, const char *apBodyText,
				   IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext, const char *apButton1,
				   const char *apButton2, const char *apButton3, const char *apButton4, bool aEnsureUnique);

// src: PDB 1.10.155
void MessageMenuManager::CreateOKMessage(const char *apHeaderText, const char *apBodyText,
										 IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext,
										 bool aEnsureUnique)
{
	FUN_1412ad190(this, apHeaderText, apBodyText, apCallback, aWarningContext, DAT_142d1aa70, nullptr, nullptr,
				  nullptr, aEnsureUnique);
}
}   // namespace f4m_1412ada10

// @f4 0x1412ada60
namespace f4m_1412ada60 {
class IMessageBoxCallback;
enum WARNING_TYPES { kWarningDefault = 0 };

class MessageMenuManager {
public:
    void Create(const char* header, const char* body, IMessageBoxCallback* cb, WARNING_TYPES warn,
                const char* btn1, const char* btn2, const char* btn3, const char* btn4, bool flag);
};

extern "C" {
extern const char DAT_142d217c8[];
extern const char DAT_142d217d0[];
}

extern "C" void FUN_1412ada60(MessageMenuManager* self, const char* header, const char* body,
                              IMessageBoxCallback* cb, WARNING_TYPES warn, bool swapYesNo, bool flag) {
    if (!swapYesNo) {
        self->Create(header, body, cb, warn, DAT_142d217c8, DAT_142d217d0, 0, 0, flag);
    } else {
        self->Create(header, body, cb, warn, DAT_142d217d0, DAT_142d217c8, 0, 0, flag);
    }
}
}   // namespace f4m_1412ada60

// @f4 0x1412adad0
namespace f4m_1412adad0 {
struct BSReadWriteLock_1412adad0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1412adad0
{
    explicit BSAutoWriteLock_1412adad0(BSReadWriteLock_1412adad0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1412adad0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1412adad0* lock;
};

struct Global_1412adad0
{
    char pad00[0xc5];
    uint8_t flagA;     // 0xc5
    uint8_t flagB;     // 0xc6
};

extern Global_1412adad0* DAT_145aa4288;
extern void* DAT_1458d0ac8;

struct Table_1412adad0
{
    bool FUN_1412adad0(int index);

    char pad00[4];
    BSReadWriteLock_1412adad0 lock;   // 0x04
    char pad0c[0x20 - 0xc];
    uint32_t count;                   // 0x20
    char pad24[0x2c - 0x24];
    uint8_t flags[1];                 // 0x2c
};

bool Table_1412adad0::FUN_1412adad0(int index)
{
    BSAutoWriteLock_1412adad0 guard(&lock);
    Global_1412adad0* g = DAT_145aa4288;
    if (g && !g->flagA && !g->flagB)
        return true;
    if (DAT_1458d0ac8 && (count < 0x14 || index == 0x1a) && index != 0x22 && !flags[index])
        return true;
    return false;
}
}   // namespace f4m_1412adad0

// @f4 0x1412adbb0
namespace f4m_1412adbb0 {
struct SelectionState {
    uint8_t selectionContext[0x28];
    int32_t activeIndex;
};

extern SelectionState* DAT_1458d0ae8;

struct SelectionFlags {
    uint8_t selectionContext[0x2c];
    bool marked[34];

    void FUN_1412adbb0();
};

void SelectionFlags::FUN_1412adbb0() {
    const int32_t index = DAT_1458d0ae8->activeIndex;
    if (index != 34) {
        marked[index] = true;
    }
}
}   // namespace f4m_1412adbb0

// @f4 0x1412adbd0
namespace f4m_1412adbd0 {
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458d0ac8;
extern "C" void* FUN_14204b6d0();
extern "C" bool FUN_142042160(void* a, void* b);
extern "C" void* FUN_14204ba90();
extern "C" void FUN_14204cb90(void* a, void* b, uint32_t c);

extern "C" void FUN_1412adbd0(void* self)
{
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) == 0) {
        return;
    }
    void* rbx = DAT_1458d0898;
    void* rax = FUN_14204b6d0();
    if (FUN_142042160(rbx, rax)) {
        return;
    }
    void* rbx2 = DAT_1458d0ac8;
    void* rax2 = FUN_14204ba90();
    FUN_14204cb90(rbx2, rax2, 1);
}
}   // namespace f4m_1412adbd0

// @f4 0x1412adc30
namespace f4m_1412adc30 {
void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);

class QueuedEvent
{
public:
    virtual ~QueuedEvent();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    int32_t type;
};

struct EventArray : BSTArrayHeapAllocator, BSTArrayBase
{
    QueuedEvent* PopBack()
    {
        uint32_t last = size - 1;
        QueuedEvent* item = static_cast<QueuedEvent**>(data)[last];
        size = last;
        return item;
    }
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct EventQueue
{
    QueuedEvent* FUN_1412adc30();

    uint32_t unk00;
    BSSpinLock lock;
    EventArray events;
    uint32_t unk28;
    bool discarded[0x22];
};

// Pops queued events until one whose type is not discarded; discarded ones are deleted.
QueuedEvent* EventQueue::FUN_1412adc30()
{
    SpinLockScope scope = { &lock };
    FUN_141b109b0(scope.lock);
    QueuedEvent* item = 0;
    while (!item && events.size != 0) {
        item = events.PopBack();
        if (item) {
            int32_t kind = item->type;
            if (kind != 0x22 && discarded[kind]) {
                delete item;
                item = 0;
            }
        }
    }
    if (scope.lock) {
        FUN_141b10c00(scope.lock);
    }
    return item;
}
}   // namespace f4m_1412adc30

// @f4 0x1412addd0
namespace f4m_1412addd0 {
void FUN_140aa6be0(char*, char*);
void FUN_140b325a0(char*);
extern char DAT_142d189b0[];
extern char DAT_142d8bcf8[];
extern char DAT_142d8bda8[];
extern char DAT_142d8bdf8[];
extern char* DAT_1458d0898;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412addd0(char* p0)
{
    *reinterpret_cast<char**>(p0) = DAT_142d8bcf8;
    *reinterpret_cast<char**>((p0 + 0x10)) = DAT_142d8bda8;
    *reinterpret_cast<char**>((p0 + 0xE0)) = DAT_142d8bdf8;
    char* v1 = DAT_1458d0898;
    FUN_140aa6be0((v1 + 0x70), (p0 + 0xE0));
    *reinterpret_cast<char**>((p0 + 0xE0)) = DAT_142d189b0;
    FUN_140b325a0(p0);
}
}   // namespace f4m_1412addd0

// @f4 0x1412ade40
namespace f4m_1412ade40 {
void FUN_142110390(void*, const char*, int);

void FUN_1412ade40(void* apArg1)
{
    FUN_142110390(apArg1, "onButtonPress", 0);
    FUN_142110390(apArg1, "PlayFocusSound", 1);
}
}   // namespace f4m_1412ade40

// @f4 0x1412ade80
namespace f4m_1412ade80 {
// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::Value, layout reduced to the fields read)
struct GFxValue_1412ade80 {
    void* pObjectInterface;  // src: reasoned
    uint32_t Type;           // src: reasoned
    uint32_t pad;            // src: reasoned
    uint32_t mValue;         // src: reasoned
};

// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::FunctionHandler::Params)
struct Params_1412ade80 {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    GFxValue_1412ade80* pArgs;
    uint32_t ArgCount;
    uint32_t pad;
    uint32_t pUserData;  // src: reasoned (only the low dword is read)
};

extern const char* DAT_1437823e8;
extern uint32_t DAT_143782400;

struct MessageBoxMenu_1412ade80;
void FUN_1412ae500(MessageBoxMenu_1412ade80* menu, uint32_t buttonIndex);  // src: PC_PDB_2019 MessageBoxMenu::OnButtonPress
void FUN_1412be490(const char* name, uint32_t flags);                      // src: PC_PDB_2019 UIUtils::PlayMenuSound_PreESM

struct MessageBoxMenu_1412ade80 {
    void FUN_1412ade80(const Params_1412ade80& params);
};

// src: PC_PDB_2019 0x1412ade80 (MessageBoxMenu::Call)
void MessageBoxMenu_1412ade80::FUN_1412ade80(const Params_1412ade80& params) {
    switch (params.pUserData) {
    case 0:
        if (params.ArgCount == 1) {
            GFxValue_1412ade80* arg = params.pArgs;
            uint32_t type = arg->Type & 0x8f;
            if (type == 4) {
                FUN_1412ae500(this, arg->mValue);
            } else if (type == 3) {
                FUN_1412ae500(this, arg->mValue);
            }
        }
        break;
    case 1:
        FUN_1412be490(DAT_1437823e8, DAT_143782400);
        break;
    }
}
}   // namespace f4m_1412ade80

// @f4 0x1412adee0
namespace f4m_1412adee0 {
// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// A kind of HUD mode.  src: PC_PDB_2019 (class name)
class HUDModeType;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void FUN_140ae1ff0(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void FUN_140ae2030(const HUDModeType& mode);

// Keeps the message boxes waiting to be shown.  src: PC_PDB_2019 (class name); layout src: reasoned (the count at +20)
class MessageMenuManager {
public:
    uint8_t pad00[0x20];
    unsigned int count;           // +20: how many messages wait
};
// The message menu manager.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* DAT_1458d0ae8;
// Whether message boxes are held back.  src: reasoned
extern bool DAT_1458d08b3;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The message box.  src: PC_PDB_2019 (class name)
class MessageBoxMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void ShowMessage();
};

// Handles a message to the message box: opening it, when a message waits and boxes are not held back, sets the HUD's
// message mode and shows the message; closing it shows the next message instead while one waits, or ends the
// message mode.
// src: PC_PDB_2019 0x1412adee0
UI_MESSAGE_RESULTS MessageBoxMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show:
        if (DAT_1458d0ae8->count == 0 || DAT_1458d08b3) {
            return kMessageResult_Ignore;
        }
        FUN_140ae1ff0(HUDMode::QMessageMode());
        ShowMessage();
        return kMessageResult_Handled;
    case kMessage_Hide:
        if (DAT_1458d0ae8->count != 0) {
            ShowMessage();
            return kMessageResult_Ignore;
        }
        FUN_140ae2030(HUDMode::QMessageMode());
        return kMessageResult_Handled;
    default:
        return IMenu::ProcessMessage(arMessage);
    }
}
}   // namespace f4m_1412adee0

// @f4 0x1412adf70
namespace f4m_1412adf70 {
struct MovieInterface;
struct MovieValue;
struct MovieEventSource;

struct MenuObject
{
    MovieInterface* movie;
    uint32_t valueType;
    void* object;
};

struct MessageBoxMenuBase
{
    MenuObject root;
    uint8_t menuState[0xa8];
};

struct MenuInvalidationEvent
{
    uint64_t eventId;
    bool refresh;
};

struct MenuInvalidationSink
{
    const void* dispatch;

    uint32_t FUN_1412adf70(const MenuInvalidationEvent& event, MovieEventSource* source);
};

struct MessageBoxMenu
{
    MessageBoxMenuBase menu;
    MenuInvalidationSink sink;
};

bool FUN_1420b1d20(MovieInterface* movie, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);

uint32_t MenuInvalidationSink::FUN_1412adf70(const MenuInvalidationEvent& event, MovieEventSource* source)
{
    if (event.refresh)
    {
        const char* menuAddress = reinterpret_cast<const char*>(this) - offsetof(MessageBoxMenu, sink);
        const MenuObject& root = reinterpret_cast<const MessageBoxMenu*>(menuAddress)->menu.root;
        const bool displayObject = (root.valueType & 0x8f) == 0x0a;
        FUN_1420b1d20(root.movie, root.object, 0, "InvalidateMenu", 0, 0, displayObject);
    }
    return 0;
}
}   // namespace f4m_1412adf70

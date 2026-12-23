// src/f4staging/f4blk_140bf0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140bf30d0
namespace f4m_140bf30d0 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown140bf30d0ContextScope {
    explicit Unknown140bf30d0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown140bf30d0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

namespace InterfaceStrings {
const BSFixedString& QWorkshopMenu();  // src: PC_PDB_2019 0x14204ca50
}

// What a menu message asks for; the value names are not known (3 closes the menu).
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_TYPE_3 = 3
};

// The queue of menu messages.  src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);  // src: PC_PDB_2019 0x14204cb90
};

extern UIMessageQueue* DAT_1458d0ac8;

namespace UserEvents {
// Who changed the enabled user events; the value names are not known.
enum SENDER_ID {
    SENDER_ID_2 = 2
};
}

// Sent when the enabled user events change.  src: PC_PDB_2019 (UserEventEnabledEvent)
class UserEventEnabledEvent {
public:
    int iNewUserEventFlag;
    int iOldUserEventFlag;
    UserEvents::SENDER_ID eSenderID;
};

// The workshop menu.  src: PC_PDB_2019 (WorkshopMenu); only the sink this function belongs to is modelled
class WorkshopMenu : public BSTEventSink<UserEventEnabledEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*);
};

// Closes the menu when the first user event flag is switched off by anyone but sender 2.
// src: PC_PDB_2019 0x140bf30d0
BSEventNotifyControl WorkshopMenu::ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*)
{
    if (arEvent.eSenderID != UserEvents::SENDER_ID_2 && !(arEvent.iNewUserEventFlag & 1) && (arEvent.iOldUserEventFlag & 1)) {
        Unknown140bf30d0ContextScope scope(0x42);
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QWorkshopMenu(), UI_MESSAGE_TYPE_3);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140bf30d0

// @f4 0x140bf31c0
namespace f4m_140bf31c0 {
extern uint8_t DAT_1458e0850[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryManagerAutoContext
{
    int32_t iPreviousContext;

    explicit MemoryManagerAutoContext(int32_t aiContext)
        : iPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        DAT_146a8c9c0 = iPreviousContext;
    }
};

struct LoadDisplay3DFunctor
{
    class WorkshopMenu* pMenu;
};

void FUN_140bfdbd0(void* apNode, LoadDisplay3DFunctor& arLambda, uint16_t ausArg3, bool abArg4, bool abArg5);

class WorkshopMenu
{
protected:
    void InitialLoadDisplay3D();
    void UpdateValidDirectionArrows();
};

// src: PC_PDB_2019 0x140bf31c0
void WorkshopMenu::InitialLoadDisplay3D()
{
    MemoryManagerAutoContext kContext(0x42);
    LoadDisplay3DFunctor lambda = { this };
    FUN_140bfdbd0(DAT_1458e0850, lambda, 0, false, true);
    UpdateValidDirectionArrows();
}
}   // namespace f4m_140bf31c0

// @f4 0x140bf3be0
namespace f4m_140bf3be0 {
class Unknown140bf3be0Interface;

// A script value with a type tag; managed values hold a reference through the interface.
class Unknown140bf3be0Value {
public:
    Unknown140bf3be0Value() : objectInterface(nullptr), type(0) {}
    ~Unknown140bf3be0Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManaged();
    void SetBoolean(bool value)
    {
        if (IsManaged()) {
            ReleaseManaged();
        }
        type = 2;
        data.boolean = value;
    }

    Unknown140bf3be0Interface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolean;
    } data;
    uint64_t unk18;
};

class Unknown140bf3be0Interface {
public:
    void FUN_1420b9c80(Unknown140bf3be0Value* value, void* data);
};

inline void Unknown140bf3be0Value::ReleaseManaged()
{
    objectInterface->FUN_1420b9c80(this, data.pointer);
    objectInterface = nullptr;
}

inline Unknown140bf3be0Value::~Unknown140bf3be0Value()
{
    if (IsManaged()) {
        ReleaseManaged();
    }
    type = 0;
}

class Unknown140bf3be0Movie;
class Unknown140bf3be0Target;
class Unknown140bf3be0Result;
bool FUN_1420b1d20(Unknown140bf3be0Movie* movie, Unknown140bf3be0Target* target, Unknown140bf3be0Result* result, const char* name, Unknown140bf3be0Value* args, uint64_t count, bool flag);

bool FUN_14020b4f0();
bool FUN_14020b530();
bool FUN_14020b4b0();
bool FUN_14020b490();

class Unknown140bf3be0 {
public:
    bool IsDisplayObject() const { return (flags & 0x8f) == 10; }
    void FUN_140bf3be0();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Unknown140bf3be0Movie* movie;
    uint32_t flags;
    Unknown140bf3be0Target* target;
};

// Tells the menu script which directions are currently allowed.  src: STRING "SetValidDirections"
void Unknown140bf3be0::FUN_140bf3be0()
{
    Unknown140bf3be0Value args[4];
    args[0].SetBoolean(FUN_14020b4f0());
    args[1].SetBoolean(FUN_14020b530());
    args[2].SetBoolean(FUN_14020b4b0());
    args[3].SetBoolean(FUN_14020b490());
    FUN_1420b1d20(movie, target, nullptr, "SetValidDirections", args, 4, IsDisplayObject());
}
}   // namespace f4m_140bf3be0

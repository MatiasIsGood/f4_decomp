// src/f4staging/f4blk_141290000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14129c010
namespace f4m_14129c010 {
// FUN_14129c010: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14129c010;

class Checker_14129c010 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14129c010* a_item);  // 20
};

struct Callback_14129c010 {
    bool*              result;   // 00
    Checker_14129c010* checker;  // 08

    uint32_t FUN_14129c010(void* a_key, Item_14129c010* a_item);
};

uint32_t Callback_14129c010::FUN_14129c010(void* a_key, Item_14129c010* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14129c010

// @f4 0x14129c050
namespace f4m_14129c050 {
struct Object;
struct Owner;
Owner* FUN_14129ed50(Object* object);
void FUN_14129fa00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14129c050(Object* object)
{
    FUN_14129fa00(FUN_14129ed50(object), object);
}
}   // namespace f4m_14129c050

// @f4 0x14129c080
namespace f4m_14129c080 {
struct Object;
struct Owner;
Owner* FUN_14129ed50(Object* object);
void FUN_14129fc30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_14129c080(Object* object)
{
    FUN_14129fc30(FUN_14129ed50(object), object);
}
}   // namespace f4m_14129c080

// @f4 0x14129c5a0
namespace f4m_14129c5a0 {
extern "C" {
extern const unsigned char DAT_142d8a5b8[];
extern const unsigned char DAT_142d8a668[];
extern struct EntryDB* DAT_1458cd0a0;
extern void* DAT_1458d0ac8;
extern void* DAT_145adbeb8;
extern struct ImageSpaceManager* DAT_1467220e8;
}

struct ReleaseBucket
{
    void* entries[3];
};

struct EntryDB
{
    char pad0[0x88700];
    ReleaseBucket ReleaseQueueBuckets[512];
    volatile unsigned int uiStep;
};

struct ImageSpaceManager
{
    char pad0[0x1b0];
    int ForceNoBokehDepthOfField;
};

struct NiObjectVftable
{
    void (*destructor)(void*);
    void (*deleteThis)(void*);
};

struct NiRefObject
{
    NiObjectVftable* vftable;
    volatile long refCount;
};

struct LockpickingMenu
{
    const void* primaryVftable;
    char pad008[8];
    const void* inputVftable;
    char pad018[0x168 - 0x18];
    void* hLockModelEntry;
    void* hPickModelEntry;
    NiRefObject* spLockRoot;
    char pad180[0x1b6 - 0x180];
    bool VATSWasEnabled;
    bool VATSDepthTestMask;
    char pad1b8[8];

    ~LockpickingMenu();  // src: PC_PDB_2019 0x14129c5a0
};

extern "C" {
void FUN_14129d2b0(LockpickingMenu* self);
const char* FUN_14204c930();
void FUN_14204cb90(void* queue, const char* message, int messageType);
void FUN_1401e8220(bool enable, bool depthMask);
bool FUN_141b6e100(void* entry);
void FUN_14000e6f0(void* bucket, void* entry);
void FUN_140b325a0(LockpickingMenu* self);
}

LockpickingMenu::~LockpickingMenu()
{
    this->primaryVftable = DAT_142d8a5b8;
    this->inputVftable = DAT_142d8a668;

    NiRefObject* lockRoot = this->spLockRoot;
    if (lockRoot != nullptr)
    {
        this->spLockRoot = nullptr;
        unsigned int newRefCount = _InterlockedDecrement(&lockRoot->refCount);
        if (newRefCount == 0)
            lockRoot->vftable->deleteThis(lockRoot);
    }

    FUN_14129d2b0(this);
    DAT_145adbeb8 = nullptr;

    void* queue = DAT_1458d0ac8;
    const char* vignette = FUN_14204c930();
    FUN_14204cb90(queue, vignette, 3);

    --DAT_1467220e8->ForceNoBokehDepthOfField;

    if (this->VATSWasEnabled)
        FUN_1401e8220(false, this->VATSDepthTestMask);

    NiRefObject* remainingRoot = this->spLockRoot;
    if (remainingRoot != nullptr)
    {
        unsigned int remainingRefCount = _InterlockedDecrement(&remainingRoot->refCount);
        if (remainingRefCount == 0)
            remainingRoot->vftable->deleteThis(remainingRoot);
    }

    void* pickEntry = this->hPickModelEntry;
    if (pickEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (FUN_141b6e100(pickEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            FUN_14000e6f0(&entryDb->ReleaseQueueBuckets[bucketIndex], pickEntry);
        }
    }

    void* lockEntry = this->hLockModelEntry;
    if (lockEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (FUN_141b6e100(lockEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            FUN_14000e6f0(&entryDb->ReleaseQueueBuckets[bucketIndex], lockEntry);
        }
    }

    FUN_140b325a0(this);
}
}   // namespace f4m_14129c5a0

// @f4 0x14129c700
namespace f4m_14129c700 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct LockMenuMessage_14129c700 {
    char unknown[0x10];
    uint32_t type;
};

struct ScopedLockMenuMemory_14129c700 {
    uint32_t previous;

    ScopedLockMenuMemory_14129c700() throw() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 0x42;
    }

    ~ScopedLockMenuMemory_14129c700() throw()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct LockpickingMenu {
    int FUN_14129c700(LockMenuMessage_14129c700* message);
};

void FUN_14129d520(LockpickingMenu* menu) throw();
int FUN_14210ee50(LockpickingMenu* menu, LockMenuMessage_14129c700* message) throw();

int LockpickingMenu::FUN_14129c700(LockMenuMessage_14129c700* message)
{
    ScopedLockMenuMemory_14129c700 memory;
    switch (message->type) {
    case 1:
        FUN_14129d520(this);
        return 0;
    default:
        return FUN_14210ee50(this, message);
    }
}
}   // namespace f4m_14129c700

// @f4 0x14129c8f0
namespace f4m_14129c8f0 {
// src: RTTI (LockpickingMenu : IMenu : SWFToCodeFunctionHandler, BSInputEventUser; this is BSInputEventUser slot 1)
// and modding community (BSInputEventUser slot 1 = ShouldHandleEvent). The lock-picking menu takes input only while
// its menu flag 0x80000 is set, the menu passes FUN_14210f680, the pick is ready and neither break nor exit is pending.

class InputEvent;

// src: RTTI (SWFToCodeFunctionHandler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    void* unk08;
};

// src: RTTI (BSInputEventUser)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event) = 0;

    bool inputEventHandlingEnabled;   // 08
};

// src: RTTI (IMenu)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    bool FUN_14210f680();

    char unk20[0x58 - 0x20];
    uint32_t menuFlags;               // 58
    uint32_t unk5c;                   // 5c
};

// src: RTTI (LockpickingMenu)
class LockpickingMenu : public IMenu
{
public:
    bool ShouldHandleEvent(const InputEvent* event);

    char unk60[0x1b0 - 0x60];
    bool pickReady;                   // 1b0
    bool pickBreaking;                // 1b1
    char unk1b2[0x1b4 - 0x1b2];
    bool exiting;                     // 1b4
};

bool LockpickingMenu::ShouldHandleEvent(const InputEvent* event)
{
    if ((menuFlags & 0x80000) > 0 && FUN_14210f680() && pickReady && !pickBreaking && !exiting)
        return true;
    return false;
}
}   // namespace f4m_14129c8f0

// @f4 0x14129c940
namespace f4m_14129c940 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

// src: RTTI (LockpickingMenu's input handler base at +0x10); fields from this function
struct LockpickingInputHandlerView {
    uint8_t unk000[0x1a2];
    bool unk1A2;   // 1A2 (set: the rotate control is ignored)
};

extern const void* DAT_145adbee8;   // the rotate control (a BSFixedString)
extern const void* DAT_145adbef0;   // the pick control (a BSFixedString)
extern float DAT_143808778;         // the rotate speed
extern float DAT_145b5b6d4;         // the frame time
void FUN_14129e2c0(LockpickingMenu* menu, float amount);   // rotates the lock
void FUN_14129eae0(LockpickingMenu* menu, float value);    // turns the pick

// src: RTTI (slot 4 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// Rotates the lock by the cubed thumbstick value (scaled by speed and frame time) for the rotate control, or turns the
// pick for the pick control, and marks the event handled.
void FUN_14129c940(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (!reinterpret_cast<LockpickingInputHandlerView*>(handler)->unk1A2 &&
        *reinterpret_cast<const void* const*>(event->v02()) == DAT_145adbee8) {
        float value = event->value;
        FUN_14129e2c0(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), value * value * value * DAT_143808778 * DAT_145b5b6d4);
        event->handled = 2;
        return;
    }
    if (*reinterpret_cast<const void* const*>(event->v02()) == DAT_145adbef0) {
        FUN_14129eae0(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
    }
    event->handled = 2;
}
}   // namespace f4m_14129c940

// @f4 0x14129c9f0
namespace f4m_14129c9f0 {
class LockpickingMenu;

// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct LockpickControlName {
    const char* data;
};

extern LockpickControlName DAT_145adbee8;  // the control the menu turns the pick with
extern float DAT_143808790;               // mouse-to-pick scale
extern float DAT_145b5b6d4;               // pick sensitivity setting

// src: modding community (MouseMoveEvent: InputEvent with the handled state at +0x24, mouse X at +0x38; slot 2
// gives the user-event name)
class LockpickMouseMoveEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LockpickControlName* GetUserEvent();  // slot 2

    uint8_t unk08[0x1c];
    int handled;     // 24 (2 = stop)
    uint8_t unk28[0x10];
    int mouseInputX; // 38
};

// src: RTTI (.?AVLockpickingMenu@@: its BSInputEventUser part is at +0x10); fields from this function
struct LockpickingMenuInputView {
    uint8_t unk000[0x1a2];
    bool busy;  // 1A2 (LockpickingMenu + 1B2)
};

void FUN_14129e2c0(LockpickingMenu* menu, float delta);  // turns the pick

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 6) and RTTI (LockpickingMenu). Turns the pick by
// the horizontal mouse move when the move is the pick control and the menu is not busy; the event stops here.
void OnMouseMoveEvent(LockpickingMenuInputView* input, LockpickMouseMoveEvent* event)
{
    if (!input->busy) {
        if (event->GetUserEvent()->data == DAT_145adbee8.data) {
            FUN_14129e2c0(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(input) - 0x10),
                          (float)event->mouseInputX * DAT_143808790 * DAT_145b5b6d4);
        }
    }
    event->handled = 2;
}
}   // namespace f4m_14129c9f0

// @f4 0x14129ca70
namespace f4m_14129ca70 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

extern const void* DAT_145adbef0;   // the control handled here (a BSFixedString)
void FUN_14129eae0(LockpickingMenu* menu, float value);                                   // turns the pick
bool FUN_14210f6f0(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base check
void FUN_14210f730(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base handling

// src: RTTI (slot 8 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// For its control, turns the pick by the event's value and marks the event handled; other events go to the base.
void FUN_14129ca70(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (*reinterpret_cast<const void* const*>(event->v02()) == DAT_145adbef0) {
        FUN_14129eae0(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
        event->handled = 2;
        return;
    }
    if (FUN_14210f6f0(handler, event)) {
        FUN_14210f730(handler, event);
    }
}
}   // namespace f4m_14129ca70

// @f4 0x14129cae0
namespace f4m_14129cae0 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
char* FUN_14204b7f0(char*);
void FUN_14204cb90(char*, char*, uint32_t);
extern char DAT_142bcb9e0[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a66d70;
extern char* DAT_145adbeb0;
extern uint32_t DAT_145a66d78;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_14129cae0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a66d78;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a66d78 = value2;
        FUN_141b41d40(&DAT_145a66d70, "Cancel");
        FUN_142936bcc(DAT_142bcb9e0);
    }
    char* value6 = DAT_145a66d70;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 == value6) {
        char* value8 = DAT_145adbeb0;
        if (value8 == 0) {
            char* value9 = DAT_1458d0ac8;
            char* result10 = FUN_14204b7f0(value6);
            FUN_14204cb90(value9, result10, 3);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_14129cae0

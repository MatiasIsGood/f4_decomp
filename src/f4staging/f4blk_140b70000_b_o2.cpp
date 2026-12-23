// src/f4staging/f4blk_140b70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x140b7b560
namespace f4m_140b7b560 {
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t maxLength;

    void FUN_140044040(const char* text, uint32_t size);
};

struct NamedEntry
{
    BSStringT name;
    void* unk10;
    uint32_t unk18;
    bool unk1C;

    NamedEntry* FUN_140b7b560();
};

NamedEntry* NamedEntry::FUN_140b7b560()
{
    name.data = 0;
    name.length = 0;
    name.maxLength = 0;
    name.FUN_140044040("", 0);
    unk10 = 0;
    unk18 = 4;
    unk1C = true;
    return this;
}
}   // namespace f4m_140b7b560

// @f4 0x140b7b5b0
namespace f4m_140b7b5b0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The empty string.  src: reasoned (.rdata)
extern const char DAT_142c4bb83[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { FUN_140044040(DAT_142c4bb83, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void FUN_140044040(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace MultiActivateManager {
enum BUTTON_INDEX {
};
}

namespace MultiActivateManager {
// One button of a choice between several activations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ButtonInfo {
public:
    ButtonInfo(BUTTON_INDEX index);

    BSStringT text;
    void* activation;
    BUTTON_INDEX index;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ButtonInfo::ButtonInfo(BUTTON_INDEX index) : activation(0), index(index), enabled(true)
{
}
}
}   // namespace f4m_140b7b5b0

// @f4 0x140b7b600
namespace f4m_140b7b600 {
extern const char DAT_142c4bb83[];
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct MultiActivateManager {
    struct ButtonInfo {
        const char* TextStr_ptr;
        uint8_t pad08[8];
        void* spCallbackObj;
        uint32_t eButtonIndex;
        bool IsEnabled;
        uint8_t pad1D[3];

        bool operator==(ButtonInfo const& aOther) const;
    };
};

// src: PC_PDB_2019 0x140b7b600
bool MultiActivateManager::ButtonInfo::operator==(ButtonInfo const& aOther) const
{
    if (eButtonIndex == aOther.eButtonIndex)
    {
        const char* otherText = aOther.TextStr_ptr;
        const char* emptyText = DAT_142c4bb83;
        if (otherText)
            emptyText = otherText;

        const char* thisText = TextStr_ptr;
        const char* cmpText = DAT_142c4bb83;
        if (thisText)
            cmpText = thisText;

        int cmpResult = 0;
        if (emptyText)
            cmpResult = _stricmp(cmpText, emptyText);
        else if (thisText)
            cmpResult = 1;

        if (cmpResult == 0)
        {
            if (IsEnabled == aOther.IsEnabled)
            {
                if (spCallbackObj == aOther.spCallbackObj)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140b7b600

// @f4 0x140b7b690
namespace f4m_140b7b690 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b7b690 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b7b690* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b7b690* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b7b690 {
    explicit ReadLockGuard140b7b690(ReadWriteLock140b7b690* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b7b690() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b7b690* lock;
};

struct Collection140b7b690 {
    char pad00[0x14];
    ReadWriteLock140b7b690 lock;  // 14
    char pad1c[0x1c];
    char items[0x20];             // 38

    void FUN_140b7b690(void* argument);
};
// Work on the items with `argument`.
void FUN_140b7c270(void* items, void* argument) throw();

// Run FUN_140b7c270 on the items under the read lock.
void Collection140b7b690::FUN_140b7b690(void* argument)
{
    ReadLockGuard140b7b690 guard(&lock);
    FUN_140b7c270(items, argument);
}
}   // namespace f4m_140b7b690

// @f4 0x140b7b950
namespace f4m_140b7b950 {
extern uint8_t DAT_142d20fc8;
extern uint8_t DAT_142d21078;
extern void* DAT_1459da210;
extern void* DAT_1459da218;

void FUN_141b28690(void* object, int index);
void FUN_140ae2030(void* object);
void FUN_140f437d0(void* object, float a, float b);
void FUN_140b325a0(void* object);

void* FUN_140a4ff60();

struct Object_140b7b950
{
    void* codeFunctionHandlerVtable;
    uint64_t unk08;
    void* inputEventUserVtable;
};

void FUN_140b7b950(Object_140b7b950* self)
{
    self->codeFunctionHandlerVtable = &DAT_142d20fc8;
    self->inputEventUserVtable = &DAT_142d21078;

    void* global210 = DAT_1459da210;
    if (global210 != 0)
        FUN_141b28690(global210, 0xf);

    void* created = FUN_140a4ff60();
    FUN_140ae2030(created);

    void* global218 = DAT_1459da218;
    if (global218 != 0)
        FUN_140f437d0(global218, 0.0f, 0.0f);

    return FUN_140b325a0(self);
}
}   // namespace f4m_140b7b950

// @f4 0x140b7b9c0
namespace f4m_140b7b9c0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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

// Keeps the choices of an object with several activations.  src: PC_PDB_2019 (class name)
class MultiActivateManager {
public:
    // src: PC_PDB_2019 (bound name)
    void SetButtonData(Scaleform::GFx::Value& menuObj) const;
};
// The multi-activate manager.  src: PC_PDB_2019 (MultiActivateManager* pinstanceS)
extern MultiActivateManager* DAT_145a65b00;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu of an object's several activations.  src: PC_PDB_2019 (class name)
class MultiActivateMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the multi-activate menu: opening or reopening it fills its buttons from the manager; other
// messages go to the base menu.
// src: PC_PDB_2019 0x140b7b9c0
UI_MESSAGE_RESULTS MultiActivateMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
    case kMessage_Reshow:
        if (menuObj.IsDisplayObject()) {
            DAT_145a65b00->SetButtonData(menuObj);
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_140b7b9c0

// @f4 0x140b7ba10
namespace f4m_140b7ba10 {
void FUN_142110390(void*, const char*, int);

void FUN_140b7ba10(void* apArg1)
{
    FUN_142110390(apArg1, "registerObjects", 0);
    FUN_142110390(apArg1, "onButtonRelease", 1);
}
}   // namespace f4m_140b7ba10

// @f4 0x140b7ba50
namespace f4m_140b7ba50 {
struct ActivationArgument_140b7ba50 {
    char unknown0[8];
    unsigned type;
    char unknown1[4];
    unsigned integer;
};

struct ActivationRequest_140b7ba50 {
    char unknown0[0x20];
    const ActivationArgument_140b7ba50* argument;
    unsigned argumentCount;
    char unknown1[4];
    unsigned command;
};

struct MultiActivateMenu;
extern MultiActivateMenu* DAT_145a65b00;
void FUN_140b7b4d0(MultiActivateMenu*, unsigned);

struct MultiActivateMenu {
    void FUN_140b7ba50(const ActivationRequest_140b7ba50& request);
};

void MultiActivateMenu::FUN_140b7ba50(const ActivationRequest_140b7ba50& request)
{
    switch (request.command) {
    case 1:
        if (request.argumentCount == 1 && (request.argument->type & 0x8f) == 4) {
            FUN_140b7b4d0(DAT_145a65b00, request.argument->integer);
        }
        break;
    }
}
}   // namespace f4m_140b7ba50

// @f4 0x140b7ba90
namespace f4m_140b7ba90 {
struct Entry {
    char pad[0x10];
    int kind;
};
struct Owner;
struct Manager;

extern Manager* DAT_145a5f668;
bool FUN_141b2bf40(Manager* m);
bool FUN_14210f6f0(Owner* o, Entry* e);

bool FUN_140b7ba90(Owner* self, Entry* e) {
    if (e->kind != 2 || FUN_141b2bf40(DAT_145a5f668)) {
        if (!FUN_14210f6f0(self, e))
            return false;
    }
    return true;
}
}   // namespace f4m_140b7ba90

// @f4 0x140b7baf0
namespace f4m_140b7baf0 {
class CursorMoveEvent
{
public:
    char inputEventData[0x24];
    mutable int handled;
    char cursorEventData[0x10];
    int x;
    int y;
};

class PlayerControls
{
public:
    void SetCameraAutoRotation(float horizontal, float vertical);
};

class MultiActivateMenu
{
public:
    virtual void HandleEvent(const CursorMoveEvent* event);
};

extern SettingT<INISettingCollection> bUseDialogueCursor;
extern SettingT<INISettingCollection> fDialogueScreenDivider;
extern SettingT<INISettingCollection> fDialogueScreenBottomDivider;
extern SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed;
extern unsigned int DAT_146541f70; // Screen width.
extern unsigned int DAT_146541f74; // Screen height.
extern PlayerControls* DAT_1459da218;

// src: PC_PDB_2019 (shared symbol map)
void MultiActivateMenu::HandleEvent(const CursorMoveEvent* event)
{
    if (bUseDialogueCursor.uValue.b) {
        const unsigned int width = DAT_146541f70;
        const int sideBorder = static_cast<int>(width * fDialogueScreenDivider.uValue.f);
        const int x = event->x;
        float horizontal;
        if (x <= sideBorder) {
            horizontal = static_cast<float>(sideBorder - x) / static_cast<float>(sideBorder) * -1.0f;
        } else if (x >= static_cast<int>(width) - sideBorder) {
            horizontal = static_cast<float>(x - static_cast<int>(width) + sideBorder) / static_cast<float>(sideBorder);
        } else {
            horizontal = 0.0f;
        }

        const float horizontalSpeed = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;
        const unsigned int height = DAT_146541f74;
        const int topBorder = static_cast<int>(height * fDialogueScreenDivider.uValue.f);
        const int bottomBorder = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        float vertical;
        const int y = event->y;
        if (y <= topBorder) {
            vertical = static_cast<float>(topBorder - y) / static_cast<float>(topBorder);
        } else if (y >= static_cast<int>(height) - bottomBorder) {
            vertical = static_cast<float>(y - static_cast<int>(height) + bottomBorder) / static_cast<float>(bottomBorder) * -1.0f;
        } else {
            vertical = 0.0f;
        }
        DAT_1459da218->SetCameraAutoRotation(horizontalSpeed, fDialogueMaxCursorLookSpeed.uValue.f * vertical);
    } else {
        DAT_1459da218->SetCameraAutoRotation(0.0f, 0.0f);
    }
    event->handled = 1;
}
}   // namespace f4m_140b7baf0

// @f4 0x140b7bc80
namespace f4m_140b7bc80 {
extern "C" void* DAT_1458d0898;
extern "C" void* FUN_14204af50();
extern "C" void* FUN_14204c870();
extern "C" bool FUN_142042160(void* a, void* b);

struct Cls_1458d0898 {
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

extern "C" bool FUN_140b7bc80()
{
    Cls_1458d0898* obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
    if (!FUN_142042160(obj, FUN_14204af50())) {
        obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
        if (!FUN_142042160(obj, FUN_14204c870())) {
            obj = static_cast<Cls_1458d0898*>(DAT_1458d0898);
            if (obj->count1e0 <= 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140b7bc80

// @f4 0x140b7bd00
namespace f4m_140b7bd00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b7bd00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7bd00

// @f4 0x140b7bd80
namespace f4m_140b7bd80 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b7bd80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b7bd80

// @f4 0x140b7be10
namespace f4m_140b7be10 {
struct Item_140b7be10
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager_140b7be10
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager_140b7be10* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, Item_140b7be10* item);

struct Visitor_140b7be10
{
    bool FUN_140b7be10(Item_140b7be10* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor_140b7be10::FUN_140b7be10(Item_140b7be10* const& item)
{
    Item_140b7be10* current = item;
    Manager_140b7be10* manager = DAT_1438ccfd0;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace f4m_140b7be10

// @f4 0x140b7be60
namespace f4m_140b7be60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b7be60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b7be60

// @f4 0x140b7bee0
namespace f4m_140b7bee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b7bee0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b7bee0

// @f4 0x140b7bf00
namespace f4m_140b7bf00 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b7bf00(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b7bf00

// @f4 0x140b7bf80
namespace f4m_140b7bf80 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140b7bf80(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140b7bf80

// @f4 0x140b7bff0
namespace f4m_140b7bff0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_140b7bff0(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_140b7bff0

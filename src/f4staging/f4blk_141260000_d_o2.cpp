// src/f4staging/f4blk_141260000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <memory>

// @f4 0x14126d0e0
namespace f4m_14126d0e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a809c0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_14126d0e0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140a809c0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_14126d0e0

// @f4 0x14126d4e0
namespace f4m_14126d4e0 {
uint64_t FUN_14126e3e0(uint64_t);
uint64_t FUN_140b325a0(uint64_t);
class DispatchInterface14126d4e0_89 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126d4e0_73 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14126d4e0_5d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126d4e0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d870d8[];
extern unsigned char DAT_142d87188[];

struct ObservedLayout1 {
    uint8_t unknown0[224];
    uint64_t fielde0;
    uint64_t fielde8;
    uint64_t fieldf0;
};

uint64_t FUN_14126d4e0(const ObservedLayout1* typed1)
{
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xf8) = reinterpret_cast<uintptr_t>(DAT_142d870d8);
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xe8) = reinterpret_cast<uintptr_t>(DAT_142d87188);
    FUN_14126e3e0((reinterpret_cast<uintptr_t>(typed1) + 0xf8));
    const uint64_t value491 = typed1->fieldf0;
    if (!(value491 == 0)) {
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value491);
        reinterpret_cast<DispatchInterface14126d4e0_40*>(value491)->Invoke();
    }
    const uint64_t value671 = typed1->fieldf0;
    if (!(value671 == 0)) {
        const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value671)->value));
        if (!(atomicValue791 != 0)) {
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface14126d4e0_5d*>(value671)->Invoke(1);
        }
    }
    const uint64_t value951 = typed1->fielde8;
    if (!(value951 == 0)) {
        const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<DispatchInterface14126d4e0_73*>(value951)->Invoke(1);
    }
    const uint64_t value1171 = typed1->fielde0;
    if (!(value1171 == 0)) {
        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(value1171);
        reinterpret_cast<DispatchInterface14126d4e0_89*>(value1171)->Invoke(1);
    }
    return FUN_140b325a0(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace f4m_14126d4e0

// @f4 0x14126d580
namespace f4m_14126d580 {
class BSGFxShaderFXTarget;

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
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

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
};

// What a fade is opened with.  src: PC_PDB_2019 (struct name); layout src: reasoned (the controls flag at +31)
struct FaderData : public IUIMessageData {
    uint8_t pad18[0x19];
    bool blockPlayerInput;        // +31
};

// The names of the game's UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad00[0x251];
    bool unknown251;              // +251
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* DAT_1459da218;

// Whether a fade may be closed.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> bCloseMenu;

// What the fader shows.  src: PC_PDB_2019 (class name)
class FaderMenuDisplayState;

// An event source that keeps the last value it sent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    // src: PC_PDB_2019 (bound name)
    void ClearValueIfHasValue();
    uint8_t pad08[0x20];
};

// The callback a fade runs when it ends.  src: reasoned (the virtual destructor, the count at +8)
class FadeCallback {
public:
    virtual ~FadeCallback();
    volatile long refCount;           // +08
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* object = pointer;
        if (object) {
            pointer = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }
    }
    T* pointer;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The screen fade.  src: PC_PDB_2019 (class name and layout)
class FaderMenu : public GameMenuBase {
public:
    // Holds the fade's callback.  src: PC_PDB_2019 (class name)
    class FadeCallbackAccessor : public BSTSmartPointer<FadeCallback> {
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void InitFade(const FaderData& data, bool show);

public:
    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;               // +E0
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;               // +E8
    FadeCallbackAccessor m_FadeCallback;                            // +F0
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;   // +F8
    bool bFadeIsVisible;                                            // +120
    bool bFadeIsBlack;                                              // +121
    bool bFadeIsActive;                                             // +122
    bool bRemainVisible;                                            // +123
    bool bBlockPlayerInput;                                         // +124
};

// Handles a message to the fader: opening it (starts the fade, unless one runs, and may lock the player's controls),
// reopening it, and closing it (unless all menus close at once), which clears the fade and unlocks the controls.
// src: PC_PDB_2019 0x14126d580
UI_MESSAGE_RESULTS FaderMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_PassOn;
    switch (arMessage.eType) {
    case kMessage_Show:
        if (!menuObj.IsDisplayObject()) {
            result = kMessageResult_Ignore;
        } else if (arMessage.QData()) {
            const FaderData* data = static_cast<const FaderData*>(arMessage.QData());
            if (!bFadeIsActive) {
                InitFade(*data, true);
                result = kMessageResult_Handled;
            }
            bBlockPlayerInput = data->blockPlayerInput;
            if (bBlockPlayerInput) {
                DAT_1459da218->unknown251 = true;
            }
        }
        break;
    case kMessage_Reshow:
        if (bCloseMenu.uValue.b && arMessage.QData()) {
            InitFade(*static_cast<const FaderData*>(arMessage.QData()), false);
            result = kMessageResult_Handled;
        }
        break;
    case kMessage_Hide:
        if (!bCloseMenu.uValue.b
            || arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData == InterfaceStrings::QClosingAllMenus()) {
            result = kMessageResult_Ignore;
            break;
        }
        FaderDisplayState.ClearValueIfHasValue();
        bFadeIsVisible = false;
        bFadeIsActive = false;
        m_FadeCallback.reset();
        result = kMessageResult_Handled;
        if (bBlockPlayerInput) {
            DAT_1459da218->unknown251 = false;
        }
        break;
    }
    return result;
}
}   // namespace f4m_14126d580

// @f4 0x14126d9b0
namespace f4m_14126d9b0 {
void FUN_142110390(void*, const char*, int);

void FUN_14126d9b0(void* apArg1)
{
    FUN_142110390(apArg1, "onFadeDone", 0);
}
}   // namespace f4m_14126d9b0

// @f4 0x14126dab0
namespace f4m_14126dab0 {
// Reference-counted object (NiRefObject-style: virtual destructor first, count at +8).
class RefCounted_14126dab0
{
public:
    virtual ~RefCounted_14126dab0();
    virtual void Stop();

    uint32_t refCount;      // 0x08
};

template <class T>
class SmartPointer_14126dab0
{
public:
    ~SmartPointer_14126dab0() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->refCount) == 0)
            delete pointer;
    }

    T* object;
};

// Owns a running object: stops it, then drops the reference.
class ObjectHandle_FUN_14126dab0
{
public:
    ~ObjectHandle_FUN_14126dab0() throw()
    {
        if (object.object)
            object.object->Stop();
    }

    SmartPointer_14126dab0<RefCounted_14126dab0> object;
};

void FUN_14126dab0(ObjectHandle_FUN_14126dab0* handle)
{
    handle->~ObjectHandle_FUN_14126dab0();
}
}   // namespace f4m_14126dab0

// @f4 0x14126db00
namespace f4m_14126db00 {
struct RefCounted_14126db00 {
    virtual void FUN_0000(int flag);
    virtual void FUN_0008();
    volatile long refCount;
};

extern "C" void FUN_14126db00(RefCounted_14126db00** self, RefCounted_14126db00** other)
{
    RefCounted_14126db00* old = *self;
    if (old != nullptr) {
        old->FUN_0008();
    }
    RefCounted_14126db00* src = *other;
    RefCounted_14126db00* cur = *self;
    if (src != cur) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *self = src;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                cur->FUN_0000(1);
            }
        }
    }
}
}   // namespace f4m_14126db00

// @f4 0x14126deb0
namespace f4m_14126deb0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14126deb0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126deb0

// @f4 0x14126df30
namespace f4m_14126df30 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14126df30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126df30

// @f4 0x14126dfc0
namespace f4m_14126dfc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14126dfc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14126dfc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14126dfc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14126dfc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14126dfc0(void* context, Entry14126dfc0** item)
{
    EntryManager14126dfc0* manager = DAT_1438ccfd0;
    Entry14126dfc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14126dfc0

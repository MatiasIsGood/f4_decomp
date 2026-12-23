// src/f4staging/f4blk_140bc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bc70c0
namespace f4m_140bc70c0 {
// src: PC_PDB_2019 0x140bc70c0

class BSFixedString {
public:
    const char* data;
};

class ScaleformValue {
public:
    void* object;
    uint32_t flags;
    uint8_t pad0c[4];
    void* unk10;
    uint8_t unk18[8];
};

class IntrusiveHandle {
public:
    virtual void release(int flags) = 0;
    volatile long refCount;
    uint8_t pad0c[4];
    uint32_t state;
    void* payload;
};

class MaskedObject {
public:
    void** vtable;
    volatile long refCount;
};

class GlobalHolder {
public:
    uint8_t pad00[0x20];
    MaskedObject object;
};

class Renderer;

class SWFToCodeFunctionHandler {
public:
    virtual void handlerFn0();
    void* pad08;
};

class BSInputEventUser {
public:
    virtual void inputFn0();
};

class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    virtual ~GameMenuBase() throw();
    uint8_t pad18[0x30];
};

class TerminalMenu : public GameMenuBase {
public:
    virtual ~TerminalMenu() throw();

    BSFixedString menuName;                 // 0x48
    uint8_t pad50[0x90];
    ScaleformValue values[6];               // 0xe0
    BSTArrayHeapAllocator alloc1a0;
    BSTArrayBase base1b0;
    uint8_t culled1b8[0x18];
    BSTArrayHeapAllocator alloc1d0;
    BSTArrayBase base1e0;
    uint8_t map1e8[0x30];
    IntrusiveHandle* handle;                // 0x218
    uint8_t display220[8];
};

extern void* DAT_1459da210;
extern GlobalHolder* DAT_145a68e40;
extern void* DAT_145a68d48;
extern void* DAT_145a68c38;
extern uint32_t DAT_145a68e68;
extern void* DAT_145a68e70;
extern ScaleformValue DAT_145a68e60;
extern void* DAT_145a68e48;
extern void* DAT_1458d0ac8;

extern "C" void FUN_141b28690(void*, uint32_t);
extern "C" void* FUN_140a506e0();
extern "C" void FUN_140ae2030(void*);
extern "C" Renderer* FUN_140ae5ca0(const BSFixedString&);
extern "C" void FUN_140ae5ad0(Renderer*);
extern "C" const BSFixedString& FUN_14204c570();
extern "C" const BSFixedString& FUN_14204c5d0();
extern "C" const BSFixedString& FUN_14204bd30();
extern "C" void FUN_14204f7c0(const BSFixedString&, uint32_t, const BSFixedString&, bool);
extern "C" void FUN_1420b9c80(void*, ScaleformValue*, void*);
extern "C" void FUN_142107210(void*);
extern "C" void FUN_14204cb90(void*, const BSFixedString&, uint32_t);
extern "C" BSFixedString* FUN_141b41d40(BSFixedString*, const char*);
extern "C" void FUN_141b41e60(BSFixedString*);
extern "C" void FUN_142114350(void*);
extern "C" void FUN_140bd1390(void*);
extern "C" void FUN_140173900(void*);
extern "C" void FUN_141b10fc0(BSTArrayBase*);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator*);
extern "C" void FUN_140b325a0(TerminalMenu*);

static inline void ReleaseHandle(IntrusiveHandle* handle, int flags)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->release(flags);
}

static inline void DestroyArray(BSTArrayHeapAllocator* allocator, BSTArrayBase* base)
{
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    FUN_141b10fc0(base);
    FUN_141b11250(allocator);
}

static inline void DestroyArrayDerived(BSTArrayHeapAllocator* allocator)
{
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    FUN_141b10fc0(base);
    FUN_141b11250(allocator);
}

TerminalMenu::~TerminalMenu()
{
    int32_t negativeOne = -1;

    IntrusiveHandle* first = this->handle;
    first->state = (uint32_t)negativeOne;
    first->payload = 0;
    IntrusiveHandle* handle = this->handle;
    if (handle) {
        this->handle = 0;
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->release((int)(negativeOne + 2));
    }

    FUN_141b28690(DAT_1459da210, 3);
    FUN_140ae2030(FUN_140a506e0());

    GlobalHolder* holder = DAT_145a68e40;
    if (holder) {
        DAT_145a68e40 = 0;
        MaskedObject* object = &holder->object;
        long oldValue = _InterlockedExchangeAdd(&object->refCount, (long)negativeOne);
        if (((oldValue - 1) & 0x3ff) == 0)
            ((void (*)(MaskedObject*))object->vtable[1])(object);
    }

    DAT_145a68d48 = 0;
    DAT_145a68c38 = 0;

    Renderer* renderer = FUN_140ae5ca0(this->menuName);
    if (renderer && this->menuName.data == FUN_14204c570().data) {
        FUN_140ae5ad0(renderer);
    } else {
        const BSFixedString& overrideName = FUN_14204c5d0();
        const BSFixedString& pipboyName = FUN_14204bd30();
        FUN_14204f7c0(pipboyName, 0, overrideName, false);
    }

    uint8_t globalBit = (uint8_t)(DAT_145a68e68 >> 6);
    if (globalBit & 1) {
        FUN_1420b9c80(DAT_145a68e60.object, &DAT_145a68e60, DAT_145a68e70);
        DAT_145a68e60.object = 0;
    }

    void* pending = DAT_145a68e48;
    DAT_145a68e68 = 0;
    if (pending)
        FUN_142107210(pending);
    DAT_145a68e48 = 0;

    void* queue = DAT_1458d0ac8;
    BSFixedString buttons;
    BSFixedString* result = FUN_141b41d40(&buttons, "TerminalMenuButtons");
    FUN_14204cb90(queue, *result, 3);
    FUN_141b41e60(&buttons);

    FUN_142114350((void*)((char*)this + 0x220));
    ReleaseHandle(this->handle, 1);

    FUN_140bd1390((void*)((char*)this + 0x1f0));
    DestroyArray(&this->alloc1d0, &this->base1e0);

    FUN_140173900((void*)((char*)this + 0x1b8));
    DestroyArrayDerived(&this->alloc1a0);

    int index = 5;
    ScaleformValue* value = this->values + 6;
    do {
        uint32_t flags = (value - 1)->flags;
        --value;
        uint8_t bit = (uint8_t)(flags >> 6);
        if (bit & 1) {
            FUN_1420b9c80(value->object, value, value->unk10);
            value->object = 0;
        }
        --index;
        value->flags = 0;
    } while (index >= 0);
}
}   // namespace f4m_140bc70c0

// @f4 0x140bc7340
namespace f4m_140bc7340 {
struct TerminalMenu;

void FUN_142110390(TerminalMenu* menu, const char* name, int index);

void FUN_140bc7340(TerminalMenu* menu)
{
    FUN_142110390(menu, "RegisterTerminalElements", 0);
    FUN_142110390(menu, "PlaySound", 1);
    FUN_142110390(menu, "ActivateScrollSound", 2);
    FUN_142110390(menu, "OnMenuItemSelect", 3);
    FUN_142110390(menu, "GetHackingBoardCharWidth", 4);
    FUN_142110390(menu, "GetHackingBoardCharHeight", 5);
    FUN_142110390(menu, "GetDisplayImageTextureName", 6);
    FUN_142110390(menu, "SelectHackingWord", 7);
    FUN_142110390(menu, "ValidateHackingWord", 8);
    FUN_142110390(menu, "GetStartingListPosition", 9);
    FUN_142110390(menu, "GetNumGuesses", 11);
    FUN_142110390(menu, "GetDisplayRate", 12);
    FUN_142110390(menu, "HolotapeActivate", 13);
}
}   // namespace f4m_140bc7340

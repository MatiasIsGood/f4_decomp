// src/f4staging/f4blk_142100000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <wchar.h>

// @f4 0x14210f0d0
namespace f4m_14210f0d0 {
extern "C" const char DAT_142eb4cf0[]; // "SetSafeRect"

struct SafeRect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

// Layout mirrored from the value type used by the Scaleform code (src: PDB 1.10.155).
struct GFxValue
{
    void* pObjectInterface; // +0x00
    union
    {
        unsigned int Type;  // +0x08
        struct
        {
            unsigned int typeLow : 6;
            unsigned int flags : 26;
        } typeBits;
    };
    unsigned int reserved;  // +0x0C
    union
    {
        double NValue;      // +0x10
        void* pObject;      // +0x10
    } mValue;
    char pad[8];            // +0x18

    void SetNumber(float value)
    {
        mValue.NValue = (double)value;
        pObjectInterface = nullptr;
        Type = 5;
    }
};

struct GFxMovieVTable
{
    char pad[0x98];
    void (*GetSafeRect)(void* movie, SafeRect* rect);
};

struct GFxMovie
{
    GFxMovieVTable* vtable;
};

struct IMenu
{
    char pad0[0x20];
    GFxValue MenuObj;       // +0x20
    void* pUIMovieObject;   // +0x40
};

extern "C" bool FUN_1420afcb0(void* pObjectInterface, void* pStringManaged, const char* name, bool isString);
extern "C" void FUN_1420b1d20(void* pObjectInterface, void* pStringManaged, void* pUnused, const char* name, GFxValue* args, unsigned __int64 count, bool isString);
extern "C" void FUN_1420b9c80(void* pObjectInterface, GFxValue* value, void* pObject);

// IMenu::OnSetSafeRect (src: PDB 1.10.155)
void FUN_14210f0d0(IMenu* self)
{
    SafeRect safeRect;

    GFxMovie* movie = (GFxMovie*)self->pUIMovieObject;
    if (movie == nullptr)
        return;

    movie->vtable->GetSafeRect(movie, &safeRect);

    unsigned int menuType = self->MenuObj.Type & 0x8f;
    if ((unsigned int)(menuType - 8) > 3)
        return;

    if (!FUN_1420afcb0(self->MenuObj.pObjectInterface, self->MenuObj.mValue.pObject, DAT_142eb4cf0, menuType == 10))
        return;

    GFxValue paramsA[2];
    paramsA[0].SetNumber(safeRect.x1);
    menuType = self->MenuObj.Type & 0x8f;
    paramsA[1].SetNumber(safeRect.y1);

    FUN_1420b1d20(self->MenuObj.pObjectInterface, self->MenuObj.mValue.pObject, nullptr, DAT_142eb4cf0, paramsA, 2, menuType == 10);

    GFxValue* cursor = paramsA + 2;
    for (int i = 1; i >= 0; --i)
    {
        unsigned int releaseFlags = (cursor - 1)->typeBits.flags;
        --cursor;
        if ((releaseFlags & 1) != 0)
        {
            FUN_1420b9c80(cursor->pObjectInterface, cursor, cursor->mValue.pObject);
            cursor->pObjectInterface = nullptr;
        }
        cursor->Type = 0;
    }
}
}   // namespace f4m_14210f0d0

// @f4 0x14210f210
namespace f4m_14210f210 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void FUN_142101df0(unsigned __int64, void*);
void FUN_1421100b0(Object*, unsigned __int64, void*);

void FUN_14210f210(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_142101df0(auiArg1, &apThis->k20);
	FUN_1421100b0(apThis, auiArg1, &apThis->k20);
}
}   // namespace f4m_14210f210

// @f4 0x14210f260
namespace f4m_14210f260 {
void FUN_142110220(void* first, void* second);
void FUN_1420b9c80(void* first, void* second, void* third);

struct Handle_14210f260
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Holder_14210f260
{
    char pad00[0x20];
    Handle_14210f260 handle;
};

void FUN_14210f260(Holder_14210f260* self)
{
    Handle_14210f260* handle = &self->handle;
    FUN_142110220(self, handle);
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        FUN_1420b9c80(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
        handle->flags = 0;
    }
    else
    {
        handle->flags = 0;
    }
}
}   // namespace f4m_14210f260

// @f4 0x14210f2b0
namespace f4m_14210f2b0 {
extern "C" void* FUN_14203f8d0();
extern "C" void FUN_14210e890(void* self);

struct Cls_14210f2b0 {
    uint8_t unk00[0x40];
    void* ptr40;
};

extern "C" void FUN_14210f2b0(Cls_14210f2b0* self)
{
    void* p = self->ptr40;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        void* r = FUN_14203f8d0();
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1b])(p, r);
        void* q = self->ptr40;
        void** vt2 = *reinterpret_cast<void***>(q);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x30])(q);
        FUN_14210e890(r2);
    }
}
}   // namespace f4m_14210f2b0

// @f4 0x14210f310
namespace f4m_14210f310 {
class BSFixedString {
public:
    unsigned int QLength() const;
    const void* pData;
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
    char pad00[0x24a];
    bool bFlag24a;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

extern UI* DAT_1458d0898;
extern bool FUN_1420422e0(const UI* self);

enum MENU_RENDER_CONTEXT {
    kMenuDelete,
    kPreDisplay,
    kRenderScreenspace,
    kRenderCopyQuads,
    kRenderImagespace,
    kEnsureDisplayMenuCalled,
    kPostDisplay
};

class IMenu {
public:
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const;

    char pad08[0x48 - 8];
    BSFixedString CustomRendererName;
    char pad50[0x58 - 0x50];
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
};

// src: PC_PDB_2019 0x14210f310
bool IMenu::PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const {
    bool bResult = false;
    switch (aeReason) {
    case kMenuDelete:
    case kPreDisplay:
    case kPostDisplay:
        bResult = true;
        break;
    case kRenderScreenspace:
        if (bHasDoneFirstAdvanceMovie && !((uiMenuFlags & 0x8000) > 0)) {
            bResult = true;
            if (FUN_1420422e0(DAT_1458d0898)) {
                UI* pUI = DAT_1458d0898;
                if (pUI->GetMenuOpen(InterfaceStrings::QPauseMenu()) && (uiMenuFlags & 0x2000000) > 0 && !DAT_1458d0898->bFlag24a)
                    bResult = false;
            }
        } else {
            bResult = false;
        }
        break;
    case kRenderCopyQuads:
        if (bPassesTopMenuTest && bMenuCanBeVisible && bHasDoneFirstAdvanceMovie && bHasQuadsForCumstomRenderer &&
            (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() && arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kRenderImagespace:
        if (bHasDoneFirstAdvanceMovie && (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() &&
            arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kEnsureDisplayMenuCalled:
        bResult = AdvanceWithoutRenderCount > 0;
        break;
    }
    return bResult;
}
}   // namespace f4m_14210f310

// @f4 0x14210f450
namespace f4m_14210f450 {
struct Settings {
    uint8_t pad0[0x248];
    uint8_t flag;
};

struct Manager {
    uint8_t pad0[0x18];
    void* inner;
};

extern "C" {
void FUN_14210ebf0(void* p);
void FUN_14213e7f0(void* p);
void FUN_14204d9c0(void* mgr, void* handle, bool flag);
extern Settings* DAT_1458d0898;
extern uint8_t* DAT_1458de410;
}

struct Handle {
    void* p;
    Handle(const Handle& o)
    {
        if (o.p) {
            FUN_14210ebf0(o.p);
        }
        p = o.p;
    }
};

extern "C" void FUN_14210f450(void* self, bool enable)
{
    void* obj = *(void**)((uint8_t*)self + 0x40);
    if (obj) {
        Handle* src = ((Handle*(*)(void*))(*(void***)obj)[26])(obj);
        Handle h(*src);
        FUN_14204d9c0(*(void**)(DAT_1458de410 + 0x18), &h, enable && DAT_1458d0898->flag != 0);
        _InterlockedExchange((long*)((uint8_t*)self + 0x5c), 0);
        FUN_14213e7f0(&h);
    }
}
}   // namespace f4m_14210f450

// @f4 0x14210f4f0
namespace f4m_14210f4f0 {
extern "C" {
    void FUN_14210f4f0_VirtualMethod(void* rcx, uint32_t edx);
}

extern "C" {
    void FUN_14210f4f0_VirtualTable_Callee(void* rcx, uint32_t edx);
}

struct FUN_14210f4f0_Context {
    uint8_t unk00[0x40];
    void* target_ptr;
};

extern "C" void FUN_14210f4f0(void* rcx)
{
    FUN_14210f4f0_Context* self = (FUN_14210f4f0_Context*)rcx;
    void* target = self->target_ptr;

    if (target != nullptr)
    {
        void* vtable_ptr = *(void**)target;
        void** vtable = (void**)vtable_ptr;
        void* method_ptr = vtable[0xe0 >> 3];

        ((void (*)(void*, uint32_t))method_ptr)(target, 0);
    }
}
}   // namespace f4m_14210f4f0

// @f4 0x14210f510
namespace f4m_14210f510 {
class FUN_14210f510_Check
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();    virtual bool Passes(); // 0xe8
};

// Reasoned: the check at 0x40 (true without one).
struct FUN_14210f510_Owner
{
    bool FUN_14210f510();

    uint8_t               unk00[0x40];
    FUN_14210f510_Check* check; // 0x40
};

bool FUN_14210f510_Owner::FUN_14210f510()
{
    if (check)
        return check->Passes();
    return true;
}
}   // namespace f4m_14210f510

// @f4 0x14210f530
namespace f4m_14210f530 {
// An object with 32-bit flags at +0x58.  src: reasoned name
struct Flags {
    char unknown000[0x58];
    uint32_t bits;

    void FUN_14210f530(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_14210f530(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_14210f530

// @f4 0x14210f550
namespace f4m_14210f550 {
// A pooled string (one pointer); equal strings share one entry.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

const BSFixedString& FUN_14204bc10();

// The base of the game's menus: flags at 0x58 (0x200000: shown only on top), the top-menu test result at 0x60; slot 10
// reacts to a display state change.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    virtual ~GameMenuBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void OnMenuDisplayStateChanged();

    void OnMenuStackChanged(const BSFixedString& menuName, bool onStack);

    char unk08[0x50];
    uint32_t menuFlags;
    uint32_t unk5C;
    bool passesTopMenuTest;
};

// Re-evaluates whether the menu passes the top-menu test after the menu stack changed, and reacts if that changed.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuStackChanged(const BSFixedString& menuName, bool onStack)
{
    bool passes = onStack || (menuName == FUN_14204bc10() && (menuFlags & 0x200000) > 0);
    if (passesTopMenuTest != passes) {
        passesTopMenuTest = passes;
        OnMenuDisplayStateChanged();
    }
}
}   // namespace f4m_14210f550

// @f4 0x14210f5b0
namespace f4m_14210f5b0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	char pad08[0x50];
	unsigned int u58;
};



void FUN_14210f5b0(Object* apThis)
{
	apThis->u58 = apThis->u58 | 0x40;
	apThis->V10();
}
}   // namespace f4m_14210f5b0

// @f4 0x14210f5d0
namespace f4m_14210f5d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	char pad08[0x50];
	unsigned int u58;
};



void FUN_14210f5d0(Object* apThis)
{
	apThis->u58 = apThis->u58 & 0xffffffbf;
	apThis->V10();
}
}   // namespace f4m_14210f5d0

// @f4 0x14210f5f0
namespace f4m_14210f5f0 {
class DispatchInterface14210f5f0_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_142110220(uint64_t, uint64_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

uint32_t FUN_14210f5f0(uint64_t arg1)
{
    reinterpret_cast<DispatchInterface14210f5f0_10*>(arg1)->Invoke();
    FUN_142110220(arg1, arg1 + 0x20);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    if (!((static_cast<uint8_t>((value4 >> 6)) & 1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        FUN_1420b9c80(value6, arg1 + 0x20, value5);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0;
    return 0;
}
}   // namespace f4m_14210f5f0

// @f4 0x14210f680
namespace f4m_14210f680 {
// Reasoned: whether both flags (0x60, 0x61) are set.
struct FUN_14210f680_Object
{
    bool FUN_14210f680() const;

    uint8_t unk00[0x60];
    bool    first;  // 0x60
    bool    second; // 0x61
};

bool FUN_14210f680_Object::FUN_14210f680() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace f4m_14210f680

// @f4 0x14210f6a0
namespace f4m_14210f6a0 {
// A menu: flags at 0x58, depth at 0x64.  src: modding community (F4SE IMenu)
class GameMenuBase {
public:
    bool CanAdvanceMovie(bool paused);

    char unk00[0x58];
    uint32_t flags;
    uint32_t unk5C;
    uint32_t unk60;
    uint8_t depth;
};

// Whether the menu's movie runs: always when not paused, else for deep menus or menus flagged to run while paused.  src: modding community (F4SE 0.6.23)
bool GameMenuBase::CanAdvanceMovie(bool paused)
{
    return !paused || depth >= 11 || (flags & 0x100000) > 0;
}
}   // namespace f4m_14210f6a0

// @f4 0x14210f6c0
namespace f4m_14210f6c0 {
// Reasoned: sets the flag at 0x61 and notifies (virtual 0x50) when it changes.
class FUN_14210f6c0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void OnFlagChanged(bool value); // 0x50

    void FUN_14210f6c0(bool value);

    uint8_t unk08[0x59];
    bool    flag; // 0x61
};

void FUN_14210f6c0_Object::FUN_14210f6c0(bool value)
{
    if (flag != value)
    {
        flag = value;
        OnFlagChanged(value);
    }
}
}   // namespace f4m_14210f6c0

// @f4 0x14210f6e0
namespace f4m_14210f6e0 {
class BarterMenu;

bool FUN_14210f6e0(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_14210f6e0

// @f4 0x14210f9c0
namespace f4m_14210f9c0 {
class DispatchInterface14210f9c0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14210f9c0(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14210f9c0_c*>(arg1)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x62) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_14210f9c0

// @f4 0x14210f9f0
namespace f4m_14210f9f0 {
enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kPassOn = 1,
    kIgnore = 2
};

namespace Scaleform {
namespace GFx {

struct Event {
    uint32_t Type;
    uint32_t Pad04;
    float x;
    float y;
};

struct Viewport {
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    int32_t ScissorLeft;
    int32_t ScissorTop;
    int32_t ScissorWidth;
    int32_t ScissorHeight;
    uint32_t Flags;
    float Scale;
    float AspectRatio;

    Viewport() {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = 0;
        Top = 0;
        Height = 1;
        Width = 1;
        ScissorWidth = 0;
        ScissorHeight = 0;
        ScissorLeft = 0;
        ScissorTop = 0;
        Flags = 0;
        AspectRatio = 1.0f;
        Scale = 1.0f;
    }
};

class Movie {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void GetViewport(Viewport* pdesc) const;
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual unsigned int HandleEvent(const Event& event);
};

} // namespace GFx
} // namespace Scaleform

class IUIMessageData {
public:
    uint64_t pad00[3];
};

class BSUIScaleformData : public IUIMessageData {
public:
    Scaleform::GFx::Event* pEvent;
};

class IMenu {
protected:
    UI_MESSAGE_RESULTS ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData);
};

// src: PC_PDB_2019 0x14210f9f0
UI_MESSAGE_RESULTS IMenu::ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData) {
    UI_MESSAGE_RESULTS eResult = kIgnore;
    if (apMovie && apData) {
        Scaleform::GFx::Event* pEvent = static_cast<const BSUIScaleformData*>(apData)->pEvent;
        if (pEvent->Type >= 1 && pEvent->Type <= 4) {
            Scaleform::GFx::Viewport viewport;
            apMovie->GetViewport(&viewport);
            pEvent->x -= static_cast<float>(viewport.Left);
            pEvent->y -= static_cast<float>(viewport.Top);
        }

        apMovie->HandleEvent(*pEvent);
        eResult = kHandled;
    }
    return eResult;
}
}   // namespace f4m_14210f9f0

// @f4 0x14210fac0
namespace f4m_14210fac0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14210fac0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14210fac0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fac0

// @f4 0x14210fb00
namespace f4m_14210fb00 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14210fb00(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14210fb00(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fb00

// @f4 0x14210fb40
namespace f4m_14210fb40 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14210fb40(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14210fb40(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fb40

// @f4 0x14210fb80
namespace f4m_14210fb80 {
extern "C" void FUN_14210ed80(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_14210fb80(unsigned int flag);
};

void *ObjectStub::FUN_14210fb80(unsigned int flag)
{
    FUN_14210ed80(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_14210fb80

// @f4 0x14210fbc0
namespace f4m_14210fbc0 {
class IMenu;

bool FUN_14210fbc0(const IMenu*)
{
    return false;
}
}   // namespace f4m_14210fbc0

// @f4 0x14210fbd0
namespace f4m_14210fbd0 {
class IMenu;

// src: RTTI (slot 10 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14210fbd0(IMenu* object)
{
}
}   // namespace f4m_14210fbd0

// @f4 0x14210fbe0
namespace f4m_14210fbe0 {
// movzx eax, byte ptr [rcx + 0x34]. // src: reasoned name

unsigned char FUN_14210fbe0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x34);
}
}   // namespace f4m_14210fbe0

// @f4 0x14210fbf0
namespace f4m_14210fbf0 {
// movzx eax, byte ptr [rcx + 0x60]. // src: reasoned name

unsigned char FUN_14210fbf0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x60);
}
}   // namespace f4m_14210fbf0

// @f4 0x14210fc00
namespace f4m_14210fc00 {
class IMenu;

// src: RTTI (slot 8 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14210fc00(IMenu* object)
{
}
}   // namespace f4m_14210fc00

// @f4 0x14210fc10
namespace f4m_14210fc10 {
class IMenu;

// src: RTTI (slot 18 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14210fc10(IMenu* object)
{
}
}   // namespace f4m_14210fc10

// @f4 0x14210fc20
namespace f4m_14210fc20 {
class IMenu;

// src: RTTI (slot 17 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14210fc20(IMenu* object)
{
}
}   // namespace f4m_14210fc20

// @f4 0x14210fc30
namespace f4m_14210fc30 {
extern "C" {
    typedef bool (*FUN_14210fc30_Cmp)(void* elem, uint16_t value);
}

extern "C" int64_t FUN_14210fc30(void* base, int64_t lo, int64_t hi, uint16_t* key, FUN_14210fc30_Cmp cmp)
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            uint16_t value = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp((uint8_t*)base + mid * 4, value)) {
                pos = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return pos;
}
}   // namespace f4m_14210fc30

// @f4 0x14210fcd0
namespace f4m_14210fcd0 {
extern "C" {
    typedef bool (*FUN_14210fc30_Cmp)(void* elem, uint16_t value);
}

extern "C" int64_t FUN_14210fcd0(void* base, int64_t lo, int64_t hi, uint16_t* key, FUN_14210fc30_Cmp cmp)
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            uint16_t value = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp((uint8_t*)base + mid * 4, value)) {
                pos = mid + 1;
                count += -1 - half;
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return pos;
}
}   // namespace f4m_14210fcd0

// @f4 0x14210fd80
namespace f4m_14210fd80 {
void FUN_142936d0e(void* object);

void* FUN_14210fd80(void* object)
{
    FUN_142936d0e(object);
    return object;
}
}   // namespace f4m_14210fd80

// @f4 0x14210fda0
namespace f4m_14210fda0 {
void FUN_142936c74();

void FUN_14210fda0(void)
{
    FUN_142936c74();
    return;
}
}   // namespace f4m_14210fda0

// @f4 0x14210fdb0
namespace f4m_14210fdb0 {
// src: PC_PDB_2019 0x14210fdb0
extern "C" int __cdecl _strnicmp(const char* a, const char* b, unsigned __int64 count);

namespace Scaleform
{
    // src: PC_PDB_2019 0x14210fdb0
    int SFstrnicmp(const char* a, const char* b, unsigned __int64 count)
    {
        return _strnicmp(a, b, count);
    }
}
}   // namespace f4m_14210fdb0

// @f4 0x14210fe70
namespace f4m_14210fe70 {
namespace Scaleform {

typedef unsigned short UInt16;
typedef size_t UPInt;
typedef ptrdiff_t SPInt;

struct GUnicodePairType {
    UInt16 Key;
    UInt16 Value;
};

}

// The two-level bit table of characters that have a lower-case form, and the sorted table of their pairs.
extern const Scaleform::UInt16 DAT_142eb7640[];
extern const Scaleform::GUnicodePairType DAT_142eb83d0[677];

namespace Scaleform {

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) {
        return false;
    }
    if (offset == 1) {
        return true;
    }
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline bool CmpUnicodeKey(const GUnicodePairType& a, UInt16 b)
{
    return a.Key < b;
}

namespace Alg {

template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return (UPInt)first;
}

}

// src: PC_PDB_2019 0x14210fe70
int SFtowlower(wchar_t charCode)
{
    if (UnicodeCharIs(DAT_142eb7640, charCode)) {
        UPInt idx = Alg::LowerBoundSliced(DAT_142eb83d0, 0, sizeof(DAT_142eb83d0) / sizeof(DAT_142eb83d0[0]) - 1, (UInt16)charCode, CmpUnicodeKey);
        return DAT_142eb83d0[idx].Value;
    }
    return charCode;
}

}
}   // namespace f4m_14210fe70

// @f4 0x14210ff10
namespace f4m_14210ff10 {
extern "C" const unsigned short DAT_142eb72e0[1];
extern "C" const unsigned short DAT_142eb79c0[1280];

// src: PC_PDB_2019 0x14210ff10
namespace Scaleform
{
static inline int CheckCharBitmap(const unsigned short* table, wchar_t charCode)
{
    unsigned int page = table[charCode >> 8];
    if (page == 0)
        return 0;
    if (page == 1)
        return 1;
    return (table[page + ((charCode >> 4) & 0xf)] & (1 << (charCode & 0xf))) != 0;
}

int SFtowupper(wchar_t charCode)
{
    if (CheckCharBitmap(DAT_142eb72e0, charCode))
    {
        __int64 first = 0;
        __int64 count = 0x280;
        while (count > 0)
        {
            __int64 step = count >> 1;
            __int64 mid = first + step;
            if (DAT_142eb79c0[mid * 2] < charCode)
            {
                first = mid + 1;
                count -= step + 1;
            }
            else
            {
                count = step;
            }
        }
        return DAT_142eb79c0[first * 2 + 1];
    }
    return charCode;
}
}
}   // namespace f4m_14210ff10

// @f4 0x14210ffb0
namespace f4m_14210ffb0 {
void FUN_142937ad4(void* object);

void* FUN_14210ffb0(void* object)
{
    FUN_142937ad4(object);
    return object;
}
}   // namespace f4m_14210ffb0

// @f4 0x14210ffd0
namespace f4m_14210ffd0 {
// Scaleform::SFwcscmp - 0x14210ffd0, 30 bytes.
// The engine's own wide-string compare, declared in the Scaleform kernel header
// SF_Std.h ("int SF_CDECL SFwcscmp(const wchar_t* a, const wchar_t* b)") and
// defined in SF_Std.cpp, where the Win32 build forwards to the C runtime.


namespace Scaleform
{

// src: PC_PDB_2019 0x14210ffd0
int SFwcscmp(const wchar_t* a, const wchar_t* b)
{
    return wcscmp(a, b);
}

} // namespace Scaleform
}   // namespace f4m_14210ffd0

// @f4 0x14210fff0
namespace f4m_14210fff0 {
void FUN_142937ada(void* object);

void* FUN_14210fff0(void* object)
{
    FUN_142937ada(object);
    return object;
}
}   // namespace f4m_14210fff0

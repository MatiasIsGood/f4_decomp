// src/f4staging/f4blk_140be0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140be93b0
namespace f4m_140be93b0 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_140be93b0(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_140be93b0

// @f4 0x140be9460
namespace f4m_140be9460 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140be9460(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140be9460

// @f4 0x140be94b0
namespace f4m_140be94b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140be94b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140be94b0

// @f4 0x140be9740
namespace f4m_140be9740 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "Land" and 0.  src: STRING "Land"
void CallLand(void* target)
{
    FUN_142110390(target, "Land", 0);
}
}   // namespace f4m_140be9740

// @f4 0x140be9760
namespace f4m_140be9760 {
extern void* DAT_1458d0898;
extern void* DAT_1458d0ac8;

uint8_t FUN_142042160(void*, void*);
void* FUN_14204c8d0();
void FUN_14204cb90(void*, void*, int);

void FUN_140be9760()
{
    void* value = DAT_1458d0898;
    if (FUN_142042160(value, FUN_14204c8d0()) == 0) {
        void* value2 = DAT_1458d0ac8;
        FUN_14204cb90(value2, FUN_14204c8d0(), 1);
    }
}
}   // namespace f4m_140be9760

// @f4 0x140be97b0
namespace f4m_140be97b0 {
extern void* DAT_1458d0ac8;

void* FUN_14204c8d0();
void FUN_14204cb90(void*, void*, int);

void FUN_140be97b0()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c8d0(), 3);
}
}   // namespace f4m_140be97b0

// @f4 0x140be97f0
namespace f4m_140be97f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140be97f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140be97f0

// @f4 0x140be9820
namespace f4m_140be9820 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140be9820(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140be9820

// @f4 0x140be9850
namespace f4m_140be9850 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140be9850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be9850

// @f4 0x140be98d0
namespace f4m_140be98d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140be98d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be98d0

// @f4 0x140be9980
namespace f4m_140be9980 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140be9980(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140be9980

// @f4 0x140be99a0
namespace f4m_140be99a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140be99a0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140be99a0

// @f4 0x140be99f0
namespace f4m_140be99f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140be99f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140be99f0

// @f4 0x140be9a40
namespace f4m_140be9a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140be9a40(ManagedObject* const& object)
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
}   // namespace f4m_140be9a40

// @f4 0x140be9ac0
namespace f4m_140be9ac0 {
// src: modding community (TESForm_140be9ac0, formType at 0x1A)
struct TESForm_140be9ac0
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_140be9ac0* const& form);

struct FormTypeFilter_140be9ac0
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_140be9ac0(const FormTypeFilter_140be9ac0* filter, TESForm_140be9ac0* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140be9ac0

// @f4 0x140be9b00
namespace f4m_140be9b00 {
void FUN_1400115b0(void* apArg1);

int FUN_140be9b00(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140be9b00

// @f4 0x140be9b40
namespace f4m_140be9b40 {
struct Form_140be9b40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140be9b40
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140be9b40** form);

struct Functor_140be9b40
{
    const uint8_t* formType;
    Collector_140be9b40** collector;

    uint32_t operator()(Form_140be9b40** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140be9b40(Functor_140be9b40* self, Form_140be9b40** form)
{
    return (*self)(form);
}
}   // namespace f4m_140be9b40

// @f4 0x140be9b70
namespace f4m_140be9b70 {
extern unsigned char DAT_1437832b0[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_140be9c30();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_140be9b70(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_1437832b0, FUN_140be9c30, object2);
    return object;
}
}   // namespace f4m_140be9b70

// @f4 0x140be9be0
namespace f4m_140be9be0 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* DAT_146577eb0;

// VertibirdMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VertibirdMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VertibirdMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d281e8[];
extern const void* const DAT_142d28298[];
// GameMenuBase destructor
void FUN_140b325a0(VertibirdMenu* menu);

// src: RTTI: scalar deleting destructor of VertibirdMenu (vtable slot 0)
VertibirdMenu* VertibirdMenu_ScalarDeletingDestructor(VertibirdMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d281e8;
    menu->inputEventUserVtable = DAT_142d28298;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_140be9be0

// @f4 0x140be9cb0
namespace f4m_140be9cb0 {
class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual void RegisterFunctions() = 0;
private:
    void* handler;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void ProcessInput() = 0;
private:
    void* inputControl;
};

class Movie;
class DisplayObject;

class __declspec(novtable) MenuBase_FUN_140b324e0 : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    MenuBase_FUN_140b324e0() throw();

    unsigned char inheritedState[0x20];
    Movie* movie;                       // 0x40
    unsigned char movieState[0x10];
    uint32_t menuFlags;                 // 0x58
    unsigned char pad5c[8];
    uint8_t field64;                    // 0x64
    unsigned char pad65[3];
    uint32_t field68;                   // 0x68
    unsigned char pad6c[4];
    BSTArrayHeapAllocator displaysStorage;
    BSTArrayBase displaysEntries;
    DisplayObject* root;
    unsigned char rootState[0x50];
};

extern void* DAT_1458de410;
void FUN_142110ad0(void* manager, MenuBase_FUN_140b324e0*, Movie**, const char*, const char*, int, float);

class VignetteMenu : public MenuBase_FUN_140b324e0 {
public:
    VignetteMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();

private:
    uint8_t active;                     // 0xe0
};

VignetteMenu::VignetteMenu()
    : active(0)
{
    menuFlags |= 0x800;
    field68 = 0x22;
    field64 = 3;
    FUN_142110ad0(DAT_1458de410, this, &movie, "VignetteMenu", "root1.VignetteClipInstance", 2, 0.0f);
}
}   // namespace f4m_140be9cb0

// @f4 0x140be9d60
namespace f4m_140be9d60 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

namespace GFx {

// A Scaleform value: an interface pointer, a type tag and the payload.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined,
        VT_Null,
        VT_Boolean,
        VT_Int,
        VT_UInt,
        VT_Number,
        VT_String,
        VT_StringW,
        VT_Object,
        VT_Array,
        VT_DisplayObject,
        VT_Closure,

        VT_ConvertBit = 0x80,
        VTC_TypeMask = VT_ConvertBit | 0x0F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, UPInt nargs, bool isdobj);
    };

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsObject() const { return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject || GetType() == VT_Closure; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, UPInt nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* pmethodName, Value* presult = 0)
    {
        return Invoke(pmethodName, presult, 0, 0);
    }

    ObjectInterface* pObjectInterface;   // 0x00
    ValueType        Type;               // 0x08
    union ValueUnion
    {
        void* pData;
        double NValue;
    } mValue;                            // 0x10
    UPInt            DataAux;            // 0x18
};

} // namespace GFx
} // namespace Scaleform

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE,
    UI_MESSAGE_SHOW,
    UI_MESSAGE_RESHOW,
    UI_MESSAGE_HIDE
};

enum UI_MESSAGE_RESULTS
{
    UI_MESSAGE_HANDLED,
    UI_MESSAGE_IGNORE,
    UI_MESSAGE_PASS_ON
};

class UIMessage
{
public:
    virtual ~UIMessage();

    BSFixedString   Menu;    // 0x08
    UI_MESSAGE_TYPE eType;   // 0x10
};

// The menu base: its Scaleform movie object at 0x20; the rest of its 0xE0 bytes are not modelled here.
class IMenu
{
public:
    virtual ~IMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    __int64 unk08;                           // 0x08
    __int64 unk10;                           // 0x10
    __int64 unk18;                           // 0x18
    Scaleform::GFx::Value menuObj;           // 0x20
    __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;   // 0x40
    __int64 unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;   // 0x80
    __int64 unkC0, unkC8, unkD0, unkD8;      // 0xC0
};

class GameMenuBase : public IMenu
{
};

class VignetteMenu : public GameMenuBase
{
protected:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    bool bClosing;   // 0xE0
};

// src: PC_PDB_2019 0x140be9d60
UI_MESSAGE_RESULTS VignetteMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS eResult = UI_MESSAGE_HANDLED;
    if (arMessage.eType != UI_MESSAGE_HIDE)
    {
        eResult = GameMenuBase::ProcessMessage(arMessage);
    }
    else if (!bClosing)
    {
        bClosing = true;
        if (menuObj.IsObject())
        {
            eResult = UI_MESSAGE_IGNORE;
            menuObj.Invoke("AnimateOut");
        }
    }
    return eResult;
}
}   // namespace f4m_140be9d60

// @f4 0x140be9de0
namespace f4m_140be9de0 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "OnAnimateOutComplete" and 0.  src: STRING "OnAnimateOutComplete"
void CallOnAnimateOutComplete(void* target)
{
    FUN_142110390(target, "OnAnimateOutComplete", 0);
}
}   // namespace f4m_140be9de0

// @f4 0x140be9e00
namespace f4m_140be9e00 {
char* FUN_14204c930();
void FUN_14204cb90(char*, char*, uint32_t);
extern char* DAT_1458d0ac8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140be9e00(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x30));
    if (value1 == 0) {
        char* value2 = DAT_1458d0ac8;
        char* result3 = FUN_14204c930();
        FUN_14204cb90(value2, result3, 3);
    }
}
}   // namespace f4m_140be9e00

// @f4 0x140be9e40
namespace f4m_140be9e40 {
extern unsigned char DAT_143783338[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_140be9f00();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_140be9e40(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143783338, FUN_140be9f00, object2);
    return object;
}
}   // namespace f4m_140be9e40

// @f4 0x140be9eb0
namespace f4m_140be9eb0 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* DAT_146577eb0;

// VignetteMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct VignetteMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of VignetteMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d282f8[];
extern const void* const DAT_142d283a8[];
// GameMenuBase destructor
void FUN_140b325a0(VignetteMenu* menu);

// src: RTTI: scalar deleting destructor of VignetteMenu (vtable slot 0)
VignetteMenu* VignetteMenu_ScalarDeletingDestructor(VignetteMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d282f8;
    menu->inputEventUserVtable = DAT_142d283a8;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_140be9eb0

// @f4 0x140be9ff0
namespace f4m_140be9ff0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140be9ff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be9ff0

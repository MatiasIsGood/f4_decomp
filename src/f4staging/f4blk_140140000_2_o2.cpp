// src/f4staging/f4blk_140140000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140142070
namespace f4m_140142070 {
// addr: 0x140142070
// src: reasoned from keyword array lookup with virtual fallback
struct KeywordForm_140142070 { void** vtable; char pad[8]; void** arr; unsigned int count; };
int FUN_140142070(KeywordForm_140142070* self, void* keyword) {
    unsigned int count = self->count;
    int found = -1;
    unsigned int i = 0;
    unsigned int n = 0;
    if (count) {
        void** arr = self->arr;
        do {
            unsigned int keep = 1;
            if (arr[n] == keyword) { keep = 0; found = (int)i; }
            ++i;
            if (keep != 1) n = count;
            ++n;
        } while (n < count);
    }
    void* p = ((void*(__fastcall*)(void*))self->vtable[7])(self);
    if (p && p == keyword) found = (int)i;
    return found;
}
}   // namespace f4m_140142070

// @f4 0x1401420f0
namespace f4m_1401420f0 {
extern void* DAT_142c582e8[];

void** FUN_1401420f0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c582e8;
	return apThis;
}
}   // namespace f4m_1401420f0

// @f4 0x140142110
namespace f4m_140142110 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140142110(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140142110

// @f4 0x140142130
namespace f4m_140142130 {
struct Self140142130 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void FUN_140142130(Self140142130* self)
{
    self->field08 = 0;
}
}   // namespace f4m_140142130

// @f4 0x140142140
namespace f4m_140142140 {
// Does nothing (an empty override or callback).
void FUN_140142140()
{
}
}   // namespace f4m_140142140

// @f4 0x140142150
namespace f4m_140142150 {
// Copies the menu display object of another menu-display component, when the other component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESBoundObject;

// src: RTTI (BGSMenuDisplayObject); its field after CommonLibF4 FormComponents.h.
class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    void FUN_140142150(BaseFormComponent* copy);

    TESBoundObject* menuDispObject;
};

void BGSMenuDisplayObject::FUN_140142150(BaseFormComponent* copy)
{
    BGSMenuDisplayObject* object = dynamic_cast<BGSMenuDisplayObject*>(copy);
    if (object)
        menuDispObject = object->menuDispObject;
}
}   // namespace f4m_140142150

// @f4 0x1401421a0
namespace f4m_1401421a0 {
extern "C" void* FUN_140153690(void* self, int index);
extern "C" void FUN_1401549f0(uint32_t* index, void* file);
extern "C" void* FUN_140152c90(uint32_t index);

struct Cls_1401421a0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void FUN_1401421a0(Cls_1401421a0* self, void* form)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0) {
        void* file = FUN_140153690(form, -1);
        FUN_1401549f0(&index, file);
        void* obj = FUN_140152c90(index);
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            if (reinterpret_cast<bool(*)(void*)>(vtbl[0x2e])(obj)) {
                self->unk08 = obj;
                return;
            }
        }
        self->unk08 = nullptr;
    }
}
}   // namespace f4m_1401421a0

// @f4 0x140142220
namespace f4m_140142220 {
// Interface whose slot 7 reports a value.
class ValueSource
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual uint32_t GetValue();
};

// A game form; its type byte is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
    uint8_t pad1b[0x30 - 0x1b];
    ValueSource listSource;  // 0x30
    uint8_t pad38[0xe0 - 0x38];
    ValueSource objectSource;  // 0xe0
};

bool FUN_140154ee0(TESForm* form);

// Reads the value from the form's source: the one at 0x30 for types 0x15 and 0x7b, the one at 0xe0 for other
// forms that qualify.
uint32_t FUN_140142220(TESForm* form)
{
    ValueSource* source = 0;
    if (form)
    {
        uint32_t type = form->formType;
        if (type == 0x15 || type == 0x7b)
        {
            source = &form->listSource;
        }
        else if (FUN_140154ee0(form))
        {
            source = &form->objectSource;
        }
    }
    if (source)
    {
        return source->GetValue();
    }
    return 0;
}
}   // namespace f4m_140142220

// @f4 0x140142280
namespace f4m_140142280 {
// A form-like object whose type byte selects an attachment.  src: reasoned name
struct FormObject {
    char pad00[0x1a];
    uint8_t type;   // +0x1a
};

extern "C" bool FUN_140154ee0(FormObject* self);

// Returns the attachment selected by the object's type.
void* FUN_140142280(FormObject* self)
{
    if (self != NULL) {
        uint32_t type = self->type;
        if (type == 0x15 || type == 0x7b)
            return (char*)self + 0x30;

        if (FUN_140154ee0(self))
            return (char*)self + 0xe0;
    }

    return NULL;
}
}   // namespace f4m_140142280

// @f4 0x1401422e0
namespace f4m_1401422e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401422e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401422e0

// @f4 0x140142360
namespace f4m_140142360 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140142360(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142360

// @f4 0x1401423f0
namespace f4m_1401423f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_1401423f0(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401423f0

// @f4 0x140142410
namespace f4m_140142410 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140142410(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142410

// @f4 0x140142440
namespace f4m_140142440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140142440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140142440

// @f4 0x140142490
namespace f4m_140142490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140142490(ManagedObject* const& object)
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
}   // namespace f4m_140142490

// @f4 0x1401424f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_1401424f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_1401424f0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401424f0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x140142540
namespace f4m_140142540 {
extern "C" void* DAT_142c58338;
extern "C" void FUN_14015aed0(void* self);

struct BGSMessageIcon_140142540 {
    void* vtable;
    void* unk08;
};

extern "C" BGSMessageIcon_140142540* FUN_140142540(BGSMessageIcon_140142540* self)
{
    self->vtable = &DAT_142c58338;
    FUN_14015aed0(&self->unk08);
    void** obj = static_cast<void**>(self->unk08);
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(obj[2]);
    fn(&self->unk08);
    return self;
}
}   // namespace f4m_140142540

// @f4 0x140142580
namespace f4m_140142580 {
class TESIcon {
public:
    virtual ~TESIcon();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    const void* textureName;
};

struct BGSMessageIcon {
    const void* dispatch;
    TESIcon icon;
};

extern const void* const DAT_142c58338[];
extern const void* const DAT_142c4bf38[];
void FUN_1401690c0(TESIcon* icon);

// RTTI: BGSMessageIcon and BaseFormComponent.
extern "C" void FUN_140142580(BGSMessageIcon* component)
{
    component->dispatch = DAT_142c58338;
    component->icon.ClearDataComponent();
    FUN_1401690c0(&component->icon);
    component->dispatch = DAT_142c4bf38;
}
}   // namespace f4m_140142580

// @f4 0x1401425d0
namespace f4m_1401425d0 {
// Sets a message icon component's data to its defaults: its icon sets its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void FUN_1401425d0();

    TESIcon icon;
};

void BGSMessageIcon::FUN_1401425d0()
{
    icon.InitializeDataComponent();
}
}   // namespace f4m_1401425d0

// @f4 0x1401425f0
namespace f4m_1401425f0 {
// Clears a message icon component's data: its icon clears its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void FUN_1401425f0();

    TESIcon icon;
};

void BGSMessageIcon::FUN_1401425f0()
{
    icon.ClearDataComponent();
}
}   // namespace f4m_1401425f0

// @f4 0x140142610
namespace f4m_140142610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140169570(void*);

void FUN_140142610(Object* apArg1)
{
    FUN_140169570(&apArg1->m8);
}
}   // namespace f4m_140142610

// @f4 0x140142620
namespace f4m_140142620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_1436cdee8[];
extern unsigned char DAT_1436ced70[];
void* FUN_141b41e70(void*, void*);
void* FUN_141b41fe0(void*);
Object* FUN_142936c62(void*, int, void*, void*, int);

void FUN_140142620(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(FUN_142936c62(apArg2, 0, DAT_1436cdee8, DAT_1436ced70, 0));
    if (result != 0)
    {
        void* result2 = FUN_141b41fe0(&result->m10);
        int value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x62;
        FUN_141b41e70(&apArg1->m10, result2);
        DAT_146a8c9c0 = value3;
    }
}
}   // namespace f4m_140142620

// @f4 0x140142710
namespace f4m_140142710 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140142710(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142710

// @f4 0x140142790
namespace f4m_140142790 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140142790(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142790

// @f4 0x140142820
namespace f4m_140142820 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140142820(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142820

// @f4 0x140142840
namespace f4m_140142840 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140142840(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140142840

// @f4 0x140142870
namespace f4m_140142870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140142870(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140142870

// @f4 0x1401428c0
namespace f4m_1401428c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401428c0(ManagedObject* const& object)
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
}   // namespace f4m_1401428c0

// @f4 0x140142920
namespace f4m_140142920 {
// The class vtables and the memory manager's one-time-init state.
// src: RTTI (??_7BGSMessageIcon@@6B@, ??_7BaseFormComponent@@6B@)
extern "C" uint8_t DAT_142c58338[];
extern "C" uint8_t DAT_142c4bf38[];

// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// Releases the embedded texture and brings the memory manager up.
// src: reasoned name
extern "C" void FUN_1401690c0(void* texture) throw();
extern "C" void FUN_141b0f450(void* manager, uint32_t* state) throw();

// The texture record embedded at offset 8; its fourth virtual (slot 3) is the
// release hook the destructor runs first.  src: reasoned name
struct TextureRef
{
    virtual void T0();
    virtual void T1();
    virtual void T2();
    virtual void Unload();
};

// A message icon: a vtable slot followed by the embedded texture.
// src: reasoned name
struct Owner
{
    void* m_pVtable;        // 0x00
    TextureRef m_texture;   // 0x08
};

// src: reasoned name — destroys the message icon and frees it when requested.
void* FUN_140142920(Owner* self, unsigned int flags)
{
    self->m_pVtable = DAT_142c58338;
    self->m_texture.Unload();
    FUN_1401690c0(&self->m_texture);
    self->m_pVtable = DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140142920

// @f4 0x140142a40
namespace f4m_140142a40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140142a40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140142a40

// @f4 0x140142a90
namespace f4m_140142a90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140142a90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140142a90

// @f4 0x140142ae0
namespace f4m_140142ae0 {
// Stand-ins for the owning class and for the block it hands out. Only the
// offsets the code reaches are known, so the members are placed by padding.

struct VariantBlock
{
    unsigned char storage[0x28];
};

struct VariantOwner
{
    unsigned char pad00[0x1a];
    unsigned char kind;           // 0x1a: selects which block applies
    unsigned char pad1b[0xc8 - 0x1b];
    VariantBlock first;           // 0xc8
    VariantBlock second;          // 0xf0
    unsigned char pad118[0x120 - 0x118];
    VariantBlock third;           // 0x120
};

bool FUN_140142ba0(VariantOwner* owner);

VariantBlock* FUN_140142ae0(VariantOwner* owner)
{
    VariantBlock* result = 0;

    if (owner != 0 && FUN_140142ba0(owner)) {
        switch (owner->kind) {
        case 0x1b:
        case 0x20:
        case 0x2a:
        case 0x37:
            result = &owner->first;
            break;
        case 0x1f:
            result = &owner->second;
            break;
        case 0x22:
            result = &owner->third;
            break;
        default:
            break;
        }
    }

    return result;
}
}   // namespace f4m_140142ae0

// @f4 0x140142ba0
namespace f4m_140142ba0 {
// addr: 0x140142ba0
// src: FUN

struct Object_140142ba0
{
    char pad00[0x1a];
    uint8_t type; // 0x1a
};

bool FUN_140142ba0(Object_140142ba0* obj)
{
    bool result = false;
    if (obj)
    {
        switch (obj->type)
        {
        case 0x1b:
        case 0x1f:
        case 0x20:
        case 0x22:
        case 0x2a:
        case 0x37:
            result = true;
            break;
        case 0x1c:
        case 0x29:
            goto done;
        }
    }
done:
    return result;
}
}   // namespace f4m_140142ba0

// @f4 0x140142c10
namespace f4m_140142c10 {
// Plays the draw or sheathe change for an actor: uses the two named nodes of
// the 3D when they exist, otherwise falls back to the graph and handle path.

struct ItemForm
{
    uint64_t unk00[3];
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
};

struct ActorBase
{
    uint64_t unk00[3];
    uint16_t unk18;
    uint8_t  formType;           // +0x1a
    uint8_t  unk1b;
    uint32_t unk1c;
    uint64_t unk20[34];
    uint8_t  flags;              // +0x130
};

struct ActorRace
{
    uint64_t unk00[8];
    uint32_t unk40;
    uint8_t  type;               // +0x44
};

struct ActorProcess
{
    uint64_t unk00[4];
    uint8_t  flags;              // +0x20

    bool IsFlagged() const { return (flags & 1) != 0; }
};

struct NamedNode
{
    uint64_t unk00[13];
    int32_t  state;              // +0x68
};

struct HandleRef
{
    virtual void Unk00();
    virtual void DeleteThis() throw();
    long     refCount;           // +0x08 of this part

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct RefObject
{
    uint64_t  unk00[4];
    HandleRef handleRef;         // +0x20
};

class DrawHandler
{
public:
    virtual void Unk00();
    virtual void OnDraw(void* actor, ItemForm* item, bool instant);      // +0x08
    virtual void OnSheathe(void* actor, ItemForm* item, bool instant);   // +0x10
    virtual void OnDrawDone(void* actor, ItemForm* item);                // +0x18
    virtual void OnSheatheDone(void* actor, ItemForm* item);             // +0x20
};

class DrawActor
{
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004();
    virtual void V005(); virtual void V006(); virtual void V007(); virtual void V008(); virtual void V009();
    virtual void V010(); virtual void V011(); virtual void V012(); virtual void SetFlags(uint32_t flags); virtual void V014();
    virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029();
    virtual void V030(); virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034();
    virtual void V035(); virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043(); virtual void V044();
    virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048(); virtual void V049();
    virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064();
    virtual void V065(); virtual void V066(); virtual void V067(); virtual void V068(); virtual void V069();
    virtual void V070(); virtual void V071(); virtual void V072(); virtual void V073(); virtual void V074();
    virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089();
    virtual void V090(); virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094();
    virtual void V095(); virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103(); virtual void V104();
    virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108(); virtual void V109();
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114();
    virtual void V115(); virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123(); virtual void V124();
    virtual void V125(); virtual void V126(); virtual void V127(); virtual void V128(); virtual void V129();
    virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133(); virtual void V134();
    virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void* Get3D();       // +0x460

    void FUN_140142c10(ItemForm* item);
    bool HasFlaggedProcess() const
    {
        if (process)
            return process->IsFlagged();
        return false;
    }

    uint64_t      unk08[8];
    uint8_t       graph[0x70];   // +0x48
    ActorRace*    race;          // +0xb8
    uint64_t      unkc0[4];
    ActorBase*    base;          // +0xe0
    uint64_t      unke8;
    ActorProcess* process;       // +0xf0
    uint64_t      unkf8;
    void*         handles;       // +0x100
};

uint32_t     FUN_1401439b0(DrawActor* actor);
DrawHandler* FUN_140142ae0(ActorBase* base);
void*        FUN_141c0f840(void* root);
NamedNode*   FUN_14013ec10(void* root, void* name);
void         FUN_1403f91b0(DrawActor* actor, uint32_t mode);
void         FUN_1403f9230(DrawActor* actor, uint32_t mode);
void*        FUN_14047fc20(DrawActor* actor);
void         FUN_140d5a190(void* manager, void* root);
void         FUN_140143f60(DrawActor* actor, void* root, NamedNode* first, NamedNode* second, bool instant);
uint32_t*    FUN_140411410(void* form, uint32_t* handle) throw();
void         FUN_14008f490(void* handles, uint32_t* handle);
void         FUN_14008f460(void* handles, uint32_t* handle);
bool         FUN_14081cdb0(void* graph);
bool         FUN_140144150(DrawActor* actor, bool draw);
bool         FUN_1401f2e00(DrawActor* actor);
void         FUN_14000ab60(uint32_t* handle, RefObject** out) throw();
void         FUN_14000ac90(uint32_t* handle, RefObject** out) throw();
void         FUN_140436b30(RefObject** target, RefObject** source, bool draw) throw();
extern uint8_t  DAT_1458d4e98;
extern uint8_t  DAT_1458d4ea0;
extern bool     DAT_1436d5fa8;
extern void*    DAT_145aa4388;
extern void*    DAT_145ac64f0;
extern uint32_t DAT_1438cce04;

struct RefPtr
{
    RefObject* ptr;

    RefPtr() : ptr(0) {}
    ~RefPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

void DrawActor::FUN_140142c10(ItemForm* item)
{
    if (!this)
        return;
    bool draw = false;
    uint32_t state = FUN_1401439b0(this);
    if (state == 3 || state == 4)
        draw = true;
    DrawHandler* handler = FUN_140142ae0(base);
    void* root = FUN_141c0f840(Get3D());
    if (root) {
        NamedNode* nodeA = FUN_14013ec10(root, &DAT_1458d4e98);
        NamedNode* nodeB = FUN_14013ec10(root, &DAT_1458d4ea0);
        if (nodeA && nodeB) {
            if (nodeA->state == 1 || nodeB->state == 1)
                return;
            bool instant = !(race && race->type == 8);
            NamedNode* first;
            NamedNode* second;
            if (draw) {
                first = nodeA;
                second = nodeB;
                FUN_1403f91b0(this, 4);
                if (handler)
                    handler->OnDraw(this, item, instant);
            } else {
                first = nodeB;
                second = nodeA;
                FUN_1403f9230(this, 4);
                if (handler)
                    handler->OnSheathe(this, item, instant);
            }
            if (!DAT_1436d5fa8 && item) {
                ItemForm* weapon = item->formType == 0x41 ? item : 0;
                if (weapon && item != DAT_145aa4388 && Get3D() && !instant && HasFlaggedProcess()) {
                    if (base->formType != 0x20 || (!(base->flags & 0x10) && !FUN_14047fc20(this)))
                        FUN_140d5a190(DAT_145ac64f0, Get3D());
                }
            }
            FUN_140143f60(this, root, first, second, instant);
            if (item && !instant) {
                void* list = handles;
                uint32_t handle;
                FUN_14008f490(list, FUN_140411410(item, &handle));
            }
            SetFlags(0x80000000);
            if (!instant)
                return;
            if (handler) {
                if (draw)
                    handler->OnDrawDone(this, item);
                else
                    handler->OnSheatheDone(this, item);
            }
            return;
        }
    }
    if (FUN_14081cdb0(graph)) {
        if (item) {
            void* list = handles;
            uint32_t handle;
            FUN_14008f490(list, FUN_140411410(item, &handle));
        }
        if (FUN_140144150(this, draw)) {
            if (draw) {
                FUN_1403f91b0(this, 4);
                if (handler)
                    handler->OnDraw(this, item, false);
            } else {
                FUN_1403f9230(this, 4);
                if (handler)
                    handler->OnSheathe(this, item, false);
            }
            return;
        }
        uint32_t none = DAT_1438cce04;
        FUN_14008f490(handles, &none);
    }
    if (draw)
        FUN_1403f91b0(this, 4);
    else
        FUN_1403f9230(this, 4);
    if (FUN_1401f2e00(this)) {
        uint32_t targetHandle;
        FUN_14008f460(handles, &targetHandle);
        RefPtr target;
        FUN_14000ab60(&targetHandle, &target.ptr);
        uint32_t selfHandle;
        uint32_t* selfPtr = FUN_140411410(this, &selfHandle);
        RefPtr self;
        FUN_14000ac90(selfPtr, &self.ptr);
        FUN_140436b30(&self.ptr, &target.ptr, draw);
    }
    if (handler) {
        if (draw)
            handler->OnDrawDone(this, item);
        else
            handler->OnSheatheDone(this, item);
    }
}
}   // namespace f4m_140142c10

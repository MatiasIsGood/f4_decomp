// src/f4staging/f4blk_141260000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412630f0
namespace f4m_1412630f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412630f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412630f0

// @f4 0x141263170
namespace f4m_141263170 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141263170(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141263170

// @f4 0x141263200
namespace f4m_141263200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141263200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141263200

// @f4 0x141263250
namespace f4m_141263250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141263250(ManagedObject* const& object)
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
}   // namespace f4m_141263250

// @f4 0x1412632d0
namespace f4m_1412632d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412632d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412632d0

// @f4 0x1412632f0
namespace f4m_1412632f0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1412632f0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1412632f0

// @f4 0x141263320
namespace f4m_141263320 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x40];
	unsigned int u58;
	char pad5c[0x84];
	unsigned char ue0;
};

extern void* DAT_142d861b8[];
extern void* DAT_142d86268[];
void FUN_140b324e0();

Object* FUN_141263320(Object* apThis)
{
	FUN_140b324e0();
	apThis->u58 = apThis->u58 | 1;
	apThis->ue0 = 0;
	apThis->pVtable = DAT_142d861b8;
	apThis->pVtable10 = DAT_142d86268;
	return apThis;
}
}   // namespace f4m_141263320

// @f4 0x141263360
namespace f4m_141263360 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141263360(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    if (value1 == 5) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xE0));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(arg1);
            char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
            char* value5 = *reinterpret_cast<char**>((result4 + 0x18));
            uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
            if (value6 == 6) {
                uint32_t value7 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
                if (value7 == 0x10) {
                    *reinterpret_cast<uint8_t*>((arg0 + 0xE0)) = 1;
                    return 2;
                }
                return 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141263360

// @f4 0x1412633b0
namespace f4m_1412633b0 {
extern char DAT_145a66dd0;
extern void* DAT_1458d0898;

void* FUN_1420419c0(void* arg);
void FUN_142043cf0(void* registry, const char* name, void* callback, void* userData);
void FUN_141263490();

struct Registrar_FUN_1412633b0 { void* pad; };

Registrar_FUN_1412633b0* FUN_1412633b0(Registrar_FUN_1412633b0* self, void* userData)
{
    void* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    FUN_142043cf0(registry, "ConsoleNativeUIMenu", (void*)&FUN_141263490, userData);
    return self;
}
}   // namespace f4m_1412633b0

// @f4 0x141263440
namespace f4m_141263440 {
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

// ConsoleNativeUIMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct ConsoleNativeUIMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of ConsoleNativeUIMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d861b8[];
extern const void* const DAT_142d86268[];
// GameMenuBase destructor
void FUN_140b325a0(ConsoleNativeUIMenu* menu);

// src: RTTI: scalar deleting destructor of ConsoleNativeUIMenu (vtable slot 0)
ConsoleNativeUIMenu* ConsoleNativeUIMenu_ScalarDeletingDestructor(ConsoleNativeUIMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d861b8;
    menu->inputEventUserVtable = DAT_142d86268;
    FUN_140b325a0(menu);
    if (flags & 1) {
        DAT_146577eb0->vtbl->Free(DAT_146577eb0, menu);
    }
    return menu;
}
}   // namespace f4m_141263440

// @f4 0x1412635a0
namespace f4m_1412635a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412635a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412635a0

// @f4 0x1412635f0
namespace f4m_1412635f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412635f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412635f0

// @f4 0x141263640
namespace f4m_141263640 {
struct PluginFileList;
struct ExtraDataList;
struct Keyword;

struct ObjectReference
{
    void** dispatch;
    PluginFileList* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    const ObjectReference* AsActor() const
    {
        return formType == 0x41 ? this : 0;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t id;
};

extern Keyword* DAT_145aa4388;
ReferenceHandle* FUN_140411410(ObjectReference* reference, ReferenceHandle* handle);
bool FUN_14047f770(ObjectReference* reference, const Keyword* keyword, bool checkBase, bool checkInstance);
bool FUN_14008b100(ExtraDataList* extras);

struct ReferenceRequest
{
    ReferenceHandle handle;
    uint32_t mode;
    bool useFallback;

    ReferenceRequest* FUN_141263640(ObjectReference* reference, uint32_t requestedMode, bool fallback);
};

ReferenceRequest* ReferenceRequest::FUN_141263640(ObjectReference* reference, uint32_t requestedMode, bool fallback)
{
    FUN_140411410(reference, &handle);
    mode = requestedMode;
    useFallback = fallback;
    if (requestedMode == 0 && !reference->AsActor()
        && !FUN_14047f770(reference, DAT_145aa4388, true, false)
        && !FUN_14008b100(reference->GetExtraData()))
    {
        mode = 1;
    }
    return this;
}
}   // namespace f4m_141263640

// @f4 0x1412636e0
namespace f4m_1412636e0 {
void FUN_1420502b0(char*);
extern char DAT_142d863f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_1412636e0(char* p0, char* p1)
{
    FUN_1420502b0(p0);
    *reinterpret_cast<char**>(p0) = DAT_142d863f8;
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p1 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v3;
    uint8_t v4 = *reinterpret_cast<uint8_t*>((p1 + 0x8));
    *reinterpret_cast<uint8_t*>((p0 + 0x20)) = v4;
    return p0;
}
}   // namespace f4m_1412636e0

// @f4 0x141263730
namespace f4m_141263730 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141263730(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* r2 = (*reinterpret_cast<char* (***)(char*)>(p0))[2](p0);
    return (r2 + 0x18);
}
}   // namespace f4m_141263730

// @f4 0x141263850
namespace f4m_141263850 {
struct Counter_141263850
{
    uint8_t  unk000[0x1B0];
    int32_t  openMenus; // 0x1B0
};

extern Counter_141263850* DAT_1467220e8;

struct Owned_141263850
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor
};

extern void* DAT_142d86418[]; // ContainerMenu's vtable
extern void* DAT_142d86528[]; // its vtable for the base at 0x10
extern void* DAT_142d86578[]; // its vtable for the base at 0xE0
extern void* DAT_142d86590[]; // its vtable for the base at 0xE8

struct ContainerMenu_141263850;

void FUN_140b0a090(ContainerMenu_141263850* menu); // base class destructor

// src: RTTI (ContainerMenu)
struct ContainerMenu_141263850
{
    void FUN_141263850();

    void**           vtable;      // 0x000
    uint64_t         unk008;
    void**           vtable10;    // 0x010
    uint8_t          unk018[0xC8];
    void**           vtableE0;    // 0x0E0
    void**           vtableE8;    // 0x0E8
    uint8_t          unk0F0[0x340];
    Owned_141263850* owned;       // 0x430
};

// Destructor: reinstalls the vtables, updates the open-menu count, deletes the owned object and runs the base destructor.
void ContainerMenu_141263850::FUN_141263850()
{
    vtable = DAT_142d86418;
    vtable10 = DAT_142d86528;
    vtableE0 = DAT_142d86578;
    vtableE8 = DAT_142d86590;
    --DAT_1467220e8->openMenus;
    if (owned)
    {
        owned->DeleteThis(1);
    }
    FUN_140b0a090(this);
}
}   // namespace f4m_141263850

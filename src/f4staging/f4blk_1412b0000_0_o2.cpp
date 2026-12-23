// src/f4staging/f4blk_1412b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1412b0080
namespace f4m_1412b0080 {
void FUN_142110390(void* target, const char* name, int argument);

// Calls FUN_142110390 on target with the name "StartWaiting" and 0.  src: STRING "StartWaiting"
void CallStartWaiting(void* target)
{
    FUN_142110390(target, "StartWaiting", 0);
}
}   // namespace f4m_1412b0080

// @f4 0x1412b00a0
namespace f4m_1412b00a0 {
struct WaitMenuEvent_1412b00a0 {
    char unknown[0x30];
    uint32_t type;
};

struct WaitMenuConditions_1412b00a0 {
    char unknown0[0x1a8];
    uint32_t blocked;
    char unknown1[0x1a];
    bool firstBlocker;
    bool secondBlocker;
};

struct MenuResource;
struct MenuResourceManager;

extern uint32_t DAT_1438cce04;
extern uint32_t DAT_145adc3b4;
extern WaitMenuConditions_1412b00a0* DAT_1459d9dd0;
extern MenuResourceManager* DAT_1458d0ac8;

MenuResource* FUN_14204c270();
void FUN_14204cb90(MenuResourceManager* manager, MenuResource* resource, uint32_t operation);
void FUN_1412b1510(uint32_t* handle, bool immediate);

struct SitWaitMenu {
    char unknown[0x61];
    bool menuReady;

    void FUN_1412b00a0(const WaitMenuEvent_1412b00a0& event);
};

void FUN_1412b0310(SitWaitMenu* menu);

void SitWaitMenu::FUN_1412b00a0(const WaitMenuEvent_1412b00a0& event)
{
    if (event.type != 0 || DAT_145adc3b4 == DAT_1438cce04) {
        return;
    }
    WaitMenuConditions_1412b00a0* conditions = DAT_1459d9dd0;
    if (conditions->firstBlocker || conditions->secondBlocker || conditions->blocked) {
        return;
    }
    FUN_1412b0310(this);
    if (menuReady) {
        MenuResourceManager* manager = DAT_1458d0ac8;
        FUN_14204cb90(manager, FUN_14204c270(), 3);
        uint32_t handle = DAT_145adc3b4;
        FUN_1412b1510(&handle, false);
    }
}
}   // namespace f4m_1412b00a0

// @f4 0x1412b02c0
namespace f4m_1412b02c0 {
extern uint32_t DAT_1438cce04;
extern void* DAT_1458d0ac8;
extern uint32_t DAT_145adc3b4;

void* FUN_14204c270();
void FUN_14204cb90(void*, void*, int);

uint32_t FUN_1412b02c0()
{
    if (DAT_145adc3b4 != DAT_1438cce04) {
        void* value = DAT_1458d0ac8;
        FUN_14204cb90(value, FUN_14204c270(), 3);
        DAT_145adc3b4 = DAT_1438cce04;
    }
    return DAT_1438cce04;
}
}   // namespace f4m_1412b02c0

// @f4 0x1412b0310
namespace f4m_1412b0310 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1
};

class UI
{
public:
    bool GetMenuOpen(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames);
};

class UIMessageQueue
{
public:
    bool HasMessage(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames, UI_MESSAGE_TYPE aType) const;
};

class PipboyManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint32_t unk1C0;
    uint16_t unk1C4;
    bool unk1C6;
};

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern PipboyManager* DAT_1459d9dd0;

class IMenu
{
public:
    virtual ~IMenu();
    void SetMenuCanBeVisible(bool abVisible);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
};

class GameMenuBase : public IMenu
{
};

class SitWaitMenu : public GameMenuBase
{
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;

private:
    void UpdateSitWaitVisibility();
};

// src: PC_PDB_2019 0x1412b0310
void SitWaitMenu::UpdateSitWaitVisibility()
{
    bool visible = !(DAT_1458d0898->GetMenuOpen(OverridingMenusA) || DAT_1458d0ac8->HasMessage(OverridingMenusA, UI_MESSAGE_SHOW) || DAT_1459d9dd0->unk1C6);
    SetMenuCanBeVisible(visible);
}
}   // namespace f4m_1412b0310

// @f4 0x1412b0390
namespace f4m_1412b0390 {
extern void* DAT_1459da210;

void FUN_1412b0310(void* obj);
void FUN_141b287b0(void* a, uint32_t b, uint8_t c);

struct Target {
    uint8_t reserved[0x61];
    uint8_t flag;
    uint8_t pad[6];
    uint32_t state;
};

// FUN_1412b0390 - src: reasoned name (flag-change state update at 0x61/0x68)
void FUN_1412b0390(Target* p) {
    uint8_t oldFlag = p->flag;
    FUN_1412b0310(p);
    uint8_t curFlag = p->flag;
    if (oldFlag != curFlag) {
        FUN_141b287b0(DAT_1459da210, 0x12, curFlag);
        p->state = p->flag ? 0x12 : 0x22;
    }
}
}   // namespace f4m_1412b0390

// @f4 0x1412b0400
namespace f4m_1412b0400 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412b0400(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412b0400

// @f4 0x1412b0480
namespace f4m_1412b0480 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b0480(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0480

// @f4 0x1412b0500
namespace f4m_1412b0500 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b0500(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0500

// @f4 0x1412b0580
namespace f4m_1412b0580 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b0580(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0580

// @f4 0x1412b0600
namespace f4m_1412b0600 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b0600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0600

// @f4 0x1412b0690
namespace f4m_1412b0690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1412b0690(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412b0690

// @f4 0x1412b06b0
namespace f4m_1412b06b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1412b06b0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412b06b0

// @f4 0x1412b0700
namespace f4m_1412b0700 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412b0700 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412b0700 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412b0700* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1412b0700* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412b0700(void* context, Entry1412b0700** item)
{
    EntryManager1412b0700* manager = DAT_1438ccfd0;
    Entry1412b0700* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412b0700

// @f4 0x1412b0750
namespace f4m_1412b0750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b0750(ManagedObject* const& object)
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
}   // namespace f4m_1412b0750

// @f4 0x1412b07b0
namespace f4m_1412b07b0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* DAT_1458cd0a0;
void FUN_14000e040(void* owner, RefTarget* target);

bool FUN_1412b07b0(void* unused, RefTarget** targetRef)
{
    RefTarget* target = *targetRef;
    char* owner = DAT_1458cd0a0;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace f4m_1412b07b0

// @f4 0x1412b0800
namespace f4m_1412b0800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b0800(ManagedObject* const& object)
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
}   // namespace f4m_1412b0800

// @f4 0x1412b0860
namespace f4m_1412b0860 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412b0860(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412b0860

// @f4 0x1412b0880
namespace f4m_1412b0880 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_1412b0880(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412b0880

// @f4 0x1412b08b0
namespace f4m_1412b08b0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1412b08b0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412b08b0

// @f4 0x1412b08d0
namespace f4m_1412b08d0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_1412b08d0(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_1412b08d0

// @f4 0x1412b0900
namespace f4m_1412b0900 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_1412b09b0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SitWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SitWaitMenu"
Registration* FUN_1412b0900(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "SitWaitMenu", FUN_1412b09b0, argument);
    return registration;
}
}   // namespace f4m_1412b0900

// @f4 0x1412b0970
namespace f4m_1412b0970 {
extern "C" void FUN_1412afee0(void *obj);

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
    void *FUN_1412b0970(unsigned int flag);
};

void *ObjectStub::FUN_1412b0970(unsigned int flag)
{
    FUN_1412afee0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1412b0970

// @f4 0x1412b09b0
namespace f4m_1412b09b0 {
struct SitWaitMenu;
struct MenuCreationContext;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[10])();
    void* (*allocate)(ScaleformHeap* heap, size_t bytes, uint32_t alignment);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern ScaleformHeap* DAT_146577eb0;

SitWaitMenu* FUN_1412afd00(void* storage, const MenuCreationContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

SitWaitMenu* FUN_1412b09b0(const MenuCreationContext* context)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    ScaleformHeap* heap = DAT_146577eb0;
    void* storage = heap->dispatch->allocate(heap, 0xf8, 0);
    if (storage)
    {
        SitWaitMenu* menu = FUN_1412afd00(storage, context);
        scope.Leave();
        return menu;
    }
    scope.Leave();
    return 0;
}
}   // namespace f4m_1412b09b0

// @f4 0x1412b0aa0
namespace f4m_1412b0aa0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412b0aa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412b0aa0

// @f4 0x1412b0af0
namespace f4m_1412b0af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412b0af0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412b0af0

// @f4 0x1412b0b40
namespace f4m_1412b0b40 {
struct Object;
struct Owner;
Owner* FUN_1412b1920(Object* object);
void FUN_1412b28c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1412b0b40(Object* object)
{
    FUN_1412b28c0(FUN_1412b1920(object), object);
}
}   // namespace f4m_1412b0b40

// @f4 0x1412b0b70
namespace f4m_1412b0b70 {
extern void* FUN_1412b1920();
extern void FUN_1412b2c70(void* manager, void* object);
// src: reasoned name; forwards an object to a lazily initialized singleton manager.
void DispatchObjectToSingletonManager(void* object)
{
    FUN_1412b2c70(FUN_1412b1920(), object);
}
}   // namespace f4m_1412b0b70

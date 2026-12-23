// src/f4staging/f4blk_140b30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140b34030
namespace f4m_140b34030 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b34030(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b34030

// @f4 0x140b34050
namespace f4m_140b34050 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b34050(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b34050

// @f4 0x140b34080
namespace f4m_140b34080 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b34080(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b34080

// @f4 0x140b340a0
namespace f4m_140b340a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b340a0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b340a0

// @f4 0x140b340f0
namespace f4m_140b340f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b340f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b340f0

// @f4 0x140b34140
namespace f4m_140b34140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b34140(ManagedObject* const& object)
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
}   // namespace f4m_140b34140

// @f4 0x140b341c0
namespace f4m_140b341c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b341c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b341c0

// @f4 0x140b341e0
namespace f4m_140b341e0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b341e0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b341e0

// @f4 0x140b34210
namespace f4m_140b34210 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b34480(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the GenericMenu creator with the UI, creating the UI on first use.  src: STRING "GenericMenu"
Registration* FUN_140b34210(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "GenericMenu", FUN_140b34480, argument);
    return registration;
}
}   // namespace f4m_140b34210

// @f4 0x140b34270
namespace f4m_140b34270 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b34500(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyOpeningSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyOpeningSequenceMenu"
Registration* FUN_140b34270(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PipboyOpeningSequenceMenu", FUN_140b34500, argument);
    return registration;
}
}   // namespace f4m_140b34270

// @f4 0x140b342d0
namespace f4m_140b342d0 {
struct PipboyOpeningSequenceMenu
{
    const void* menuDispatch;
    void* referenceState;
    const void* eventDispatch;
};

extern const char DAT_142d1d1d8;
extern const char DAT_142d1d288;
PipboyOpeningSequenceMenu* FUN_140b33280(PipboyOpeningSequenceMenu* menu);

PipboyOpeningSequenceMenu* FUN_140b342d0(PipboyOpeningSequenceMenu* menu)
{
    FUN_140b33280(menu);
    menu->menuDispatch = &DAT_142d1d1d8;
    menu->eventDispatch = &DAT_142d1d288;
    return menu;
}
}   // namespace f4m_140b342d0

// @f4 0x140b34330
namespace f4m_140b34330 {
extern "C" void FUN_140b33420(void *obj);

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
    void *FUN_140b34330(unsigned int flag);
};

void *ObjectStub::FUN_140b34330(unsigned int flag)
{
    FUN_140b33420(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b34330

// @f4 0x140b34370
namespace f4m_140b34370 {
class BSFixedString;

const BSFixedString& FUN_14204bd30();  // static "PipboyMenu" name

class UIMessageQueue
{
public:
    void FUN_14204cb90(const BSFixedString& menu, uint32_t type);
};

class MemoryHeap
{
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
    virtual void Free(void* memory);
};

extern UIMessageQueue* DAT_1458d0ac8;
extern bool DAT_1458d08b3;
extern MemoryHeap* DAT_146577eb0;
extern const void* DAT_142d1d1d8[];
extern const void* DAT_142d1d288[];

struct PipboyOpeningSequenceMenu;

void FUN_140b33420(PipboyOpeningSequenceMenu* menu);  // ~GenericMenu

struct PipboyOpeningSequenceMenu
{
    const void* const* vtable;           // 00
    uint64_t unk08;                      // 08
    const void* const* inputUserVtable;  // 10

    PipboyOpeningSequenceMenu* FUN_140b34370(uint32_t flags);
};

// Scalar deleting destructor: queues a message for the Pipboy menu unless the flag is set, runs the GenericMenu
// destructor and frees the menu through the heap when asked to.
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu::FUN_140b34370(uint32_t flags)
{
    vtable = DAT_142d1d1d8;
    inputUserVtable = DAT_142d1d288;
    if (!DAT_1458d08b3) {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->FUN_14204cb90(FUN_14204bd30(), 1);
    }
    FUN_140b33420(this);
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_140b34370

// @f4 0x140b34400
namespace f4m_140b34400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1404e7ca0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140b34400(void* apArg1, int apArg2)
{
    FUN_1404e7ca0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140b34400

// @f4 0x140b34500
namespace f4m_140b34500 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id

// The global UI memory heap.
class UIMemoryHeap {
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
    virtual void* Alloc(size_t size, size_t align);
};

extern UIMemoryHeap* DAT_146577eb0;

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class UIMessage;
struct PipboyOpeningSequenceMenu {
    const void* vtable;
    uint64_t unk08;
    const void* inputVtable;
};

extern const void* const DAT_142d1d1d8; // PipboyOpeningSequenceMenu vtable
extern const void* const DAT_142d1d288; // its input-handler subobject vtable
void FUN_140b33280(PipboyOpeningSequenceMenu* menu, UIMessage* message);

// src: RTTI PipboyOpeningSequenceMenu (menu factory)
PipboyOpeningSequenceMenu* PipboyOpeningSequenceMenu_Create(UIMessage* message) throw()
{
    ScopedMemoryContext context(0x42);
    PipboyOpeningSequenceMenu* menu = (PipboyOpeningSequenceMenu*)DAT_146577eb0->Alloc(0xf0, 0);
    if (menu) {
        FUN_140b33280(menu, message);
        menu->vtable = &DAT_142d1d1d8;
        menu->inputVtable = &DAT_142d1d288;
    }
    return menu;
}
}   // namespace f4m_140b34500

// @f4 0x140b346f0
namespace f4m_140b346f0 {
extern const void* DAT_145a60c18;

struct UIMessage
{
    const void* unk00;
    const void* unk08;
    const void* unk10;
    const void* type;
};

class FlashHitIndicator
{
public:
    void FUN_140a22cc0();
    void FUN_14210d600(const char* name);
    bool FUN_140b346f0(const UIMessage* message);
};

// Starts the hit indicator animation when the matching message arrives.
bool FlashHitIndicator::FUN_140b346f0(const UIMessage* message)
{
    if (message->type == DAT_145a60c18)
    {
        FUN_140a22cc0();
        FUN_14210d600("Start");
        return true;
    }
    return false;
}
}   // namespace f4m_140b346f0

// @f4 0x140b34730
namespace f4m_140b34730 {
void FUN_140a22cc0(void*);
void FUN_14210d600(void*, const char*);

void FUN_140b34730(void* apArg1)
{
    FUN_140a22cc0(apArg1);
    FUN_14210d600(apArg1, "Start");
}
}   // namespace f4m_140b34730

// @f4 0x140b34760
namespace f4m_140b34760 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140a22ce0();

void FUN_140b34760(void)
{
    FUN_140a22ce0();
    return;
}
}   // namespace f4m_140b34760

// @f4 0x140b34770
namespace f4m_140b34770 {
char* FUN_140a4fb50();
void FUN_140a22a70(char*, char*, char*, char*);
void FUN_140a22ce0(char*);
extern char DAT_142d1d3b8[];
extern char DAT_142d1d408[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b34770(char* arg0, char* arg1, char* arg2)
{
    char* result1 = FUN_140a4fb50();
    FUN_140a22a70(arg0, arg1, arg2, result1);
    *reinterpret_cast<char**>(arg0) = DAT_142d1d3b8;
    *reinterpret_cast<char**>((arg0 + 0x50)) = DAT_142d1d408;
    FUN_140a22ce0(arg0);
    return arg0;
}
}   // namespace f4m_140b34770

// @f4 0x140b34910
namespace f4m_140b34910 {
// addr: 0x140b34910
// src: public symbol name, PC_PDB_2019 0x140b34910
// FlashLocationText::FlashLocationText(arFlashObject, apMemberName)

struct HUDModeInitParams_140b34910;

class HUDComponentBase_140b34910
{
public:
    void FUN_140a22a70(const void* arFlashObject, const char* apMemberName, const HUDModeInitParams_140b34910* arParams);

    void* vtable;
    char flashObject[0x48];
    void* sinkVtable;
    char pad58[0xa0];
};

struct ManualCountdownTimer_140b34910
{
    // Zeroes the countdown and the running flag in one block.
    void Clear() { memset(this, 0, offsetof(ManualCountdownTimer_140b34910, running) + sizeof(running)); }

    uint64_t remaining;
    bool running;
};

struct BSFixedString_140b34910
{
    void FUN_141b41ca0(); // default constructor

    void* data;
};

class FlashLocationText_140b34910 : public HUDComponentBase_140b34910
{
public:
    FlashLocationText_140b34910* FUN_140b34910(const void* arFlashObject, const char* apMemberName);

    ManualCountdownTimer_140b34910 LocationTextDisplayTimer;
    BSFixedString_140b34910 MostRecentLocationText;
};

extern const HUDModeInitParams_140b34910* FUN_140a4f970();
extern void FUN_1420f10c0(void* object, const char* member, const char* value);
extern bool FUN_14210d680(FlashLocationText_140b34910* self, const char* text);
extern void* DAT_142d1d428[];
extern void* DAT_142d1d478[];
extern const char DAT_142c50118[];
extern const char DAT_142d149b0[];
extern const char DAT_142c969bc[];

FlashLocationText_140b34910* FlashLocationText_140b34910::FUN_140b34910(const void* arFlashObject, const char* apMemberName)
{
    FUN_140a22a70(arFlashObject, apMemberName, FUN_140a4f970());
    vtable = DAT_142d1d428;
    sinkVtable = DAT_142d1d478;
    LocationTextDisplayTimer.Clear();
    MostRecentLocationText.FUN_141b41ca0();
    FUN_1420f10c0(flashObject, DAT_142d149b0, DAT_142c969bc);
    FUN_14210d680(this, DAT_142c50118);
    return this;
}
}   // namespace f4m_140b34910

// @f4 0x140b34a40
namespace f4m_140b34a40 {
uint64_t FUN_141b41e70(uint64_t);
uint64_t FUN_14210d680(uint64_t, uint64_t);
uint64_t FUN_140a22cc0(uint64_t);

extern uint32_t DAT_14376be38;
extern float DAT_142c4b194;

uint32_t FUN_140b34a40(uint64_t arg1, uint64_t arg2)
{
    FUN_141b41e70((arg1 + 0x108));
    FUN_14210d680(arg1, arg2);
    FUN_140a22cc0(arg1);
    const uint32_t value4 = DAT_14376be38;
    *reinterpret_cast<uint8_t*>(arg1 + 0x100) = 1;
    const float value6 = DAT_142c4b194;
    *reinterpret_cast<float*>(arg1 + 0xf8) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    *reinterpret_cast<float*>(arg1 + 0xfc) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    return value4;
}
}   // namespace f4m_140b34a40

// @f4 0x140b34ab0
namespace f4m_140b34ab0 {
uint64_t FUN_140a4fc10();
uint64_t FUN_140a22a70(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420f0dc0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14210d1c0(uint64_t, uint64_t);
uint64_t FUN_140b36400(uint64_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d1d4c8[];
extern unsigned char DAT_142d1d518[];
extern unsigned char DAT_142d1d750[];

uint64_t FUN_140b34ab0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = FUN_140a4fc10();
    FUN_140a22a70(arg1, arg2, arg3, callResult1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1d4c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142d1d518);
    const uint64_t callResult3 = FUN_1420f0dc0(arg1 + 0x8, reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_142d1d750));
    FUN_14210d1c0(arg1 + 0xf8, callResult3);
    const uint32_t value7 = localState1.value2;
    if ((static_cast<uint8_t>((value7 >> 6)) & 1) == 0) {
        const uint64_t callResult5 = FUN_140b36400(arg1 + 0x148);
        return arg1;
    }
    const uint64_t value8 = localState1.value3;
    const uint64_t value9 = localState1.value1;
    const uint64_t callResult5 = FUN_1420b9c80(value9, reinterpret_cast<uintptr_t>(&localState1), value8);
    FUN_140b36400(arg1 + 0x148);
    return arg1;
}
}   // namespace f4m_140b34ab0

// @f4 0x140b34fb0
namespace f4m_140b34fb0 {
// addr: 0x140b34fb0
// src: PC_PDB_2019 0x140b34fb0
// src: public symbol name, PC_PDB_2019 0x140b34fb0
extern const float DAT_142c4cd98;
extern float DAT_14377dcc8;
class BSGFxDisplayObject;
class BSGFxDisplayObjectScopedUpdate_140b34fb0 {
public:
    BSGFxDisplayObjectScopedUpdate_140b34fb0(BSGFxDisplayObject& aObj) { FUN_14210dbe0(aObj); }
    ~BSGFxDisplayObjectScopedUpdate_140b34fb0() { FUN_14210dd70(); }
    void SetVisible(bool abVisible) { FUN_14210dfb0(abVisible); }
    void FUN_14210dbe0(BSGFxDisplayObject& aObj) throw();
    void FUN_14210dd70() throw();
    void FUN_14210dfb0(bool abVisible) throw();
    char pad[0x1d0];
};
enum ExplosiveIndicatorType_140b34fb0 { EIT_NONE };
struct HUDExplosiveIndicatorData_140b34fb0 { ExplosiveIndicatorType_140b34fb0 type; int pad; float time; };
struct HUDExplosiveIndicatorDataArray_140b34fb0 { HUDExplosiveIndicatorData_140b34fb0* data; uint32_t cap; uint32_t pad; uint32_t size; };
struct FlashExplosiveIndicators_140b34fb0 {
    struct SingleExplosiveIndicator_140b34fb0 {
        void FUN_140b35210(ExplosiveIndicatorType_140b34fb0 aeType, float afTime);
    };
    char pad[0xf8];
    SingleExplosiveIndicator_140b34fb0** indicators;
    uint32_t cap;
    uint32_t pad2;
    uint32_t count;
protected:
    void FUN_140b34fb0(const HUDExplosiveIndicatorDataArray_140b34fb0& arActiveExplosives);
};
void FlashExplosiveIndicators_140b34fb0::FUN_140b34fb0(const HUDExplosiveIndicatorDataArray_140b34fb0& arActiveExplosives) {
    uint32_t total = count;
    uint32_t n = arActiveExplosives.size;
    if (total < n) n = total;
    uint32_t i = 0;
    if (i < n && n >= 1) {
        float bias = DAT_142c4cd98;
        for (; i < n; i++) {
            const HUDExplosiveIndicatorData_140b34fb0& d = arActiveExplosives.data[i];
            indicators[i]->FUN_140b35210(d.type, DAT_14377dcc8 * d.time - bias);
        }
    }
    for (uint32_t j = n; j < total; j++) {
        BSGFxDisplayObjectScopedUpdate_140b34fb0 u(*(BSGFxDisplayObject*)indicators[j]);
        u.SetVisible(false);
    }
}
}   // namespace f4m_140b34fb0

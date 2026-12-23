// src/f4staging/f4blk_140160000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14016c090
namespace f4m_14016c090 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14016c090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016c090

// @f4 0x14016c0e0
namespace f4m_14016c0e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14016c0e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14016c0e0

// @f4 0x14016c130
namespace f4m_14016c130 {
extern "C" void FUN_1400244d0(long*, int);
extern "C" void FUN_14016e670(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void FUN_14016c130()
{
    FUN_1400244d0(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    FUN_14016e670(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016c130

// @f4 0x14016c190
namespace f4m_14016c190 {
extern bool DAT_1436d7f98[];
extern "C" void FUN_14016dd00(__int64, __int64);

__forceinline void Help_1(__int64& v1001, __int64& v1002)
{
    __int64 v_lh0;
    v1001 = ((__int64)&v_lh0);
    v1002 = (__int64)((__int64)DAT_1436d7f98);
}

void FUN_14016c190(void)
{
    __int64 v1001;
    __int64 v1002;
    Help_1(v1001, v1002);
    FUN_14016dd00((__int64)(v1002), (__int64)(v1001));
    return;
}
}   // namespace f4m_14016c190

// @f4 0x14016c1b0
namespace f4m_14016c1b0 {
extern "C" void FUN_1400244d0(long*, int);
extern "C" void FUN_14016e670(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void FUN_14016c1b0()
{
    FUN_1400244d0(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    FUN_14016e670(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016c1b0

// @f4 0x14016ca60
namespace f4m_14016ca60 {
struct Actor;
struct SceneObject;
struct ActorActionContext;
struct Form;

struct FixedString
{
    const char* text;
};

struct ActorDispatch
{
    void (*otherOperations[140])();
    SceneObject* (*getModel)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
};

extern Actor* DAT_1459d6fd0;
Form* FUN_14082f6b0(uint32_t formId);
uint32_t FUN_141b42170(const FixedString* text);
SceneObject* FUN_141c93980(SceneObject* root, const FixedString* name,
                           bool includeRoot, bool searchChildren);
void FUN_14016cc90(Actor* actor, ActorActionContext* context, const FixedString* name,
                   SceneObject* model, Form* form, bool isPlayer);

void FUN_14016ca60(Actor* actor, ActorActionContext* context, const FixedString* name, uint32_t formId)
{
    Form* form = FUN_14082f6b0(formId);
    SceneObject* model = actor->dispatch->getModel(actor);
    if (FUN_141b42170(name) && model)
    {
        model = FUN_141c93980(model, name, true, true);
    }
    if (form && model)
    {
        FUN_14016cc90(actor, context, name, model, form, actor == DAT_1459d6fd0);
    }
}
}   // namespace f4m_14016ca60

// @f4 0x14016cb20
namespace f4m_14016cb20 {
// src: reasoned name

extern unsigned char DAT_1458d4430[];

void* FUN_14016cb20()
{
    return DAT_1458d4430;
}
}   // namespace f4m_14016cb20

// @f4 0x14016cb30
namespace f4m_14016cb30 {
// src: reasoned name

extern unsigned char DAT_1458d4438[];

void* FUN_14016cb30()
{
    return DAT_1458d4438;
}
}   // namespace f4m_14016cb30

// @f4 0x14016cb40
namespace f4m_14016cb40 {
// src: reasoned name

extern unsigned char DAT_1458d4440[];

void* FUN_14016cb40()
{
    return DAT_1458d4440;
}
}   // namespace f4m_14016cb40

// @f4 0x14016cb50
namespace f4m_14016cb50 {
struct SharedState;
extern SharedState DAT_1458d4448;

SharedState* FUN_14016cb50()
{
    return &DAT_1458d4448;
}
}   // namespace f4m_14016cb50

// @f4 0x14016cb60
namespace f4m_14016cb60 {
// src: reasoned name

extern unsigned char DAT_1458d4450[];

void* FUN_14016cb60()
{
    return DAT_1458d4450;
}
}   // namespace f4m_14016cb60

// @f4 0x14016cb70
namespace f4m_14016cb70 {
extern "C" uint64_t DAT_1458d4450;
extern "C" uint64_t DAT_1458d4430;
extern "C" uint64_t DAT_1458d4438;
extern "C" uint64_t DAT_1458d4440;
extern "C" uint64_t DAT_1458d4448;

extern "C" uint8_t FUN_14016cb70(uint64_t* self, uint32_t flag)
{
    uint64_t value = *self;
    uint8_t isDefault = (value == DAT_1458d4450);
    if (isDefault != 0 || flag == 0) {
        return isDefault;
    }
    if (value == DAT_1458d4430 || value == DAT_1458d4438 || value == DAT_1458d4440 || value == DAT_1458d4448) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14016cb70

// @f4 0x14016cbc0
namespace f4m_14016cbc0 {
void* FUN_14016cbc0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14016cbc0

// @f4 0x14016cbd0
namespace f4m_14016cbd0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14016cbd0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14016cbd0

// @f4 0x14016cc00
namespace f4m_14016cc00 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14016cc00(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14016cc00

// @f4 0x14016cc20
namespace f4m_14016cc20 {
struct Context;
struct Arg;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void FUN_141ac88c0(Part* part, bool value);

// Turns the item's part on; always continues.
int FUN_14016cc20(Context* context, Arg* arg, Item** slot)
{
    FUN_141ac88c0(&(*slot)->part, true);
    return 1;
}
}   // namespace f4m_14016cc20

// @f4 0x14016cc50
namespace f4m_14016cc50 {
struct Context;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void FUN_141ac88c0(Part* part, bool value);

// Turns the item's part on; always continues.
int FUN_14016cc50(Context* context, Item** slot)
{
    FUN_141ac88c0(&(*slot)->part, true);
    return 1;
}
}   // namespace f4m_14016cc50

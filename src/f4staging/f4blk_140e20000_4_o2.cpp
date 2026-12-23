// src/f4staging/f4blk_140e20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e24460
namespace f4m_140e24460 {
// src: RTTI and form header layout.
struct TESForm
{
    enum FormType
    {
        kAction = 6
    };

    const void* vtable;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t formType;
};

// src: RTTI and the reference's animation graph interface.
struct IAnimationGraphManagerHolder
{
    const void* vtable;
};

// src: RTTI and the reference event sink interfaces.
struct TESObjectREFR : TESForm
{
    const void* handleObjectVtable;
    uint32_t handleRefCount;
    const void* activeGraphEventSinkVtable;
    const void* animationGraphEventSinkVtable;
    const void* inventoryEventSinkVtable;
    IAnimationGraphManagerHolder animationGraphHolder;
};

// src: RTTI and the positions of the default forms in the manager.
struct BGSDefaultObjectManager : TESForm
{
    enum ObjectIndex
    {
        kActionIndex45 = 45,
        kActionIndex46 = 46,
        kActionIndex94 = 94,
        kActionIndex95 = 95,
        kActionIndex96 = 96,
        kActionIndex97 = 97,
        kActionIndex98 = 98,
        kActionIndex99 = 99,
        kActionIndex100 = 100,
        kActionIndex101 = 101,
        kActionIndex102 = 102
    };

    TESForm* objects[kActionIndex102 + 1];
};

// src: RTTI and the source, target and action carried by an action input.
struct TESActionData
{
    const void* vtable;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESForm* action;

    void FUN_140e24460();
};

struct BSFixedString;
struct PlayerCharacter;

extern const BSFixedString DAT_1458d5078;
extern const BSFixedString DAT_1458d5080;
extern const BSFixedString DAT_1458d5220;
extern const BSFixedString DAT_1458d5230;
extern const BSFixedString DAT_1458d5430;
extern const BSFixedString DAT_1458d5438;
extern TESObjectREFR* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern TESForm* DAT_145a014c0;
extern TESForm* DAT_145a01488;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

BGSDefaultObjectManager* FUN_14006b2a0() throw();
void FUN_14081d3f0(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value) throw();
bool FUN_140d87240(PlayerCharacter* player) throw();
void FUN_140db7dd0(PlayerCharacter* player) throw();

// src: Reasoned from the comparison of an action input with a default form.
inline bool MatchesDefaultAction(TESForm* action, BGSDefaultObjectManager::ObjectIndex index) throw()
{
    return action == FUN_14006b2a0()->objects[index];
}

// src: Reasoned from the saved per-thread memory context.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

    uint32_t previousContext;
};

// src: Reasoned from the action comparisons and animation graph variable updates.
void TESActionData::FUN_140e24460()
{
    const uint32_t actionGraphMemoryContext = 101;
    const ScopedMemoryContext memoryContext(actionGraphMemoryContext);

    if (source)
    {
        if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex94))
        {
            FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5078, 1);
            if (source == DAT_1459d6fd0 && FUN_140d87240(DAT_145aa4388))
            {
                FUN_140db7dd0(DAT_145aa4388);
            }
        }
        else
        {
            if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex95))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5078, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex96))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5080, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex98))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5080, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex97))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5080, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex99))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5220, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex100))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5220, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex102))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5230, 0);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex101))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5230, 1);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex45))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5430, 2);
            }
            else if (MatchesDefaultAction(action, BGSDefaultObjectManager::kActionIndex46))
            {
                FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5430, 0);
            }
            else
            {
                TESForm* specialAction = DAT_145a014c0;
                TESForm* currentAction = action;
                if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                {
                    FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5438, 0);
                }
                else
                {
                    specialAction = DAT_145a01488;
                    if (currentAction == (specialAction && specialAction->formType == TESForm::kAction ? specialAction : nullptr))
                    {
                        FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5430, 0);
                        FUN_14081d3f0(&source->animationGraphHolder, DAT_1458d5438, 1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140e24460

// @f4 0x140e24b10
namespace f4m_140e24b10 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e24b10(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e24b10

// @f4 0x140e24b40
namespace f4m_140e24b40 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e24b40(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e24b40

// @f4 0x140e24b80
namespace f4m_140e24b80 {
// FUN_140e24b80: callback that decides whether a target's count goes over the
// allowed amount (scaled by two looked-up multipliers, capped by the item's limit),
// writes the answer to the caller's flag and returns 1 (keep going) while the flag is clear.

class RefCountedObject
{
public:
    virtual void DeleteThis(uint32_t flags);  // 00

    long refCount;                       // 08
};

struct CountTarget
{
    uint8_t pad000[0x168];
    uint32_t count;              // 168
};

struct TargetExtra
{
    uint8_t pad00[0x68];
    CountTarget* target;         // 68
    uint8_t pad70[0x130 - 0x70];
    uint16_t limit;              // 130
};

struct TargetOwner
{
    uint8_t pad000[0x200];
    CountTarget* target;         // 200
    uint8_t pad208[0x2c8 - 0x208];
    uint16_t limit;              // 2C8
};

struct CountLimit
{
    uint8_t pad00[0x18];
    uint32_t amount;             // 18
};

struct CountArgs
{
    TargetOwner* owner;          // 00
    TargetExtra* extra;          // 08
    uint8_t pad10[0x10];
    CountLimit* limit;           // 20
};

struct CountCallback
{
    bool* result;                // 00
    void** actor;                // 08
};

struct FloatSink
{
    float* value;                // 00
};

struct ModifierSource
{
    void* unk00;                 // 00
    RefCountedObject* object;    // 08
};

extern void* DAT_1459d6fd0;
extern float DAT_142c48d60;
bool FUN_14030d220(CountTarget* target);
void* FUN_1403fdf70(void* actor, CountTarget* target);
void FUN_140e25680(void* entry, FloatSink* sink);
void FUN_1402f7b50(ModifierSource* source, CountTarget* target, void* extra);
void FUN_140560d00(uint32_t id, void* actor, ModifierSource* source, float* value);
uint32_t FUN_1403fb480(void* actor, CountTarget* target);
void FUN_140ae20c0(void* player);

inline uint16_t ItemLimit(CountArgs* args)
{
    return args->extra ? args->extra->limit : args->owner->limit;
}

uint32_t FUN_140e24b80(CountCallback* self, CountArgs* args)
{
    CountTarget* target;
    if (args->owner)
        target = args->extra ? args->extra->target : args->owner->target;
    else
        target = 0;
    if (FUN_14030d220(target))
    {
        *self->result = true;
    }
    else if (target && target->count > 0)
    {
        void* entry = FUN_1403fdf70(*self->actor, target);
        if (entry)
        {
            float scale = 0.0f;
            FloatSink sink;
            sink.value = &scale;
            FUN_140e25680(entry, &sink);
            float multiplier = DAT_142c48d60;
            ModifierSource source;
            FUN_1402f7b50(&source, target, 0);
            FUN_140560d00(0x7d, *self->actor, &source, &multiplier);
            uint32_t allowed = (uint32_t)(multiplier * scale * (float)target->count);
            if (args->owner)
            {
                uint32_t cap = ItemLimit(args);
                if (cap < allowed)
                    allowed = cap;
            }
            *self->result = allowed > args->limit->amount;
            RefCountedObject* object = source.object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis(1);
        }
    }
    else
    {
        uint32_t amount = args->limit->amount;
        uint32_t current = FUN_1403fb480(*self->actor, target);
        uint32_t cap;
        if (args->owner && ItemLimit(args) != 0)
            cap = ItemLimit(args);
        else
            cap = target ? 0xffffffff : 0;
        if (amount < cap)
            *self->result = current > amount;
    }
    if (*self->actor == DAT_1459d6fd0)
        FUN_140ae20c0(DAT_1459d6fd0);
    return *self->result == false;
}
}   // namespace f4m_140e24b80

// @f4 0x140e24da0
namespace f4m_140e24da0 {
// A list of extra data.  src: reasoned
class ExtraDataList {
public:
    float GetHealthPerc() const;
};

// A stack entry that holds an extra data list.  src: reasoned
struct StackEntry {
    uint8_t unknown00[0x18];
    ExtraDataList* extra;
};

extern const float DAT_142c48d60;

// Raises the tracked maximum health percentage.  src: PC_PDB_2019 0x140e24da0
struct HealthMaxFunctor {
    float* maxHealth;

    int operator()(StackEntry* entry) const
    {
        float health = entry->extra->GetHealthPerc();
        if (!(health >= 0.0f)) {
            health = DAT_142c48d60;
        }
        float current = *maxHealth;
        *maxHealth = (health > current) ? health : current;
        return 1;
    }
};

int FUN_140e24da0(HealthMaxFunctor* self, StackEntry* entry)
{
    return (*self)(entry);
}
}   // namespace f4m_140e24da0

// @f4 0x140e24e10
namespace f4m_140e24e10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e24e10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24e10

// @f4 0x140e24e90
namespace f4m_140e24e90 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e24e90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24e90

// @f4 0x140e24f10
namespace f4m_140e24f10 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e24f10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24f10

// @f4 0x140e24f90
namespace f4m_140e24f90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e24f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e24f90

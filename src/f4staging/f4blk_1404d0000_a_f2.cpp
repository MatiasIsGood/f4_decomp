// src/f4staging/f4blk_1404d0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1404da1a0
namespace f4m_1404da1a0 {
class Actor;
class TESForm;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: REFR_LOCK (only the key is used here)
struct REFR_LOCK {
    uint8_t pad00[0x08];
    TESForm* m_key;                     // 08
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    REFR_LOCK* FUN_14047fee0();         // the lock data, if the reference has any

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d90410(TESForm* item, void* extra, uint32_t a3, uint32_t a4, int32_t* count);   // looks for an item in the inventory
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasKey, condition function)
bool Cmd_HasKey_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* ref = (TESObjectREFR*)param1;
    if (actor && ref) {
        const uint8_t type = ref->m_baseObject->m_formType;
        if (type == 0x1f || type == 0x20 || type == 0x37) {
            REFR_LOCK* lock = ref->FUN_14047fee0();
            if (lock) {
                int32_t count = 0;
                if (lock->m_key && actor->FUN_140d90410(lock->m_key, 0, 1, 0, &count))
                    result = 1.0f;
            }
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("HasKey: %s", result == 0 ? "false" : "true");
    return true;
}
}   // namespace f4m_1404da1a0

// @f4 0x1404da2a0
namespace f4m_1404da2a0 {
class TESObjectREFR;

bool FUN_140cc1b20(float radius);       // whether the player is listening within a radius

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerListening, condition function)
bool Cmd_IsPlayerListening_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    float radius = 0;
    void* value = param1;
    memcpy_s(&radius, sizeof(radius), &value, sizeof(radius));
    result = FUN_140cc1b20(radius) ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsPlayerListening(%0.1f): %s", radius, result == 0.0f ? "false" : "true");
    return true;
}
}   // namespace f4m_1404da2a0

// @f4 0x1404daf60
namespace f4m_1404daf60 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern float DAT_142c48d60;

uint64_t FUN_1404daf60(uint64_t *argument1,int64_t *argument2)
{
  char value1;
  int64_t *value2;

  if (*(char *)(*argument2 + 0x1a) == '\x1d') {
    value2 = (int64_t *)(*argument2 + 0x1e0);
    value1 = (char)(((Callback2R)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(*(uint32_t *)*argument1)));
    if (value1 != '\0') {
      *(uint32_t *)argument1[1] = 0x3f800000;
    }
  }
  if (DAT_142c48d60 == *(float *)argument1[1]) {
    return 0;
  }
  return 1;
}
}   // namespace f4m_1404daf60

// @f4 0x1404dafe0
namespace f4m_1404dafe0 {
struct Item_1404dafe0
{
    char pad[0x1a];
    uint8_t type;
};

bool FUN_140400050(void* p);
extern float DAT_142c48d60;

class Functor_1404dafe0
{
public:
    int FUN_1404dafe0(Item_1404dafe0* item);

    void** owner;
    float* value;
};

int Functor_1404dafe0::FUN_1404dafe0(Item_1404dafe0* item)
{
    if (item->type == 4 && FUN_140400050(*owner))
        *value = 1.0f;
    if (*value == DAT_142c48d60)
        return 0;
    return 1;
}
}   // namespace f4m_1404dafe0

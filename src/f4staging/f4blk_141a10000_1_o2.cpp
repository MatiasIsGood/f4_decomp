// src/f4staging/f4blk_141a10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a11040
namespace f4m_141a11040 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Breakpoint
{
    uint8_t unknown000[0x400];
    Breakpoint* unknown400;
    Breakpoint* unknown408;
    uint8_t unknown410[0x10];
    int32_t unknown420;
    uint8_t unknown424[4];
    uint32_t unknown428;
};

struct BreakpointList
{
    Breakpoint* unknown000[128];
    uint8_t unknown400[8];
    Breakpoint* unknown408;
};

}}

void FUN_141a11040(hkbInternal::hks::BreakpointList* object, hkbInternal::hks::Breakpoint* breakpoint)
{
    int32_t index = breakpoint->unknown420 % 128;
    hkbInternal::hks::Breakpoint** slot = &object->unknown000[index];
    breakpoint->unknown400 = *slot;
    *slot = breakpoint;
    breakpoint->unknown428 = 1;
    hkbInternal::hks::Breakpoint* next = object->unknown408;
    object->unknown408 = breakpoint;
    breakpoint->unknown408 = next;
}
}   // namespace f4m_141a11040

// @f4 0x141a11090
namespace f4m_141a11090 {
// src: PC_PDB_2019 0x141a11090
namespace hkbInternal { namespace hks {

class Debugger;

class Breakpoint
{
public:
    char m_data[0x400];
    Breakpoint* m_next;     // +0x400
    char pad408[0x18];
    int m_line;             // +0x420
    void Destroy(Debugger* debugger);
};

class BreakpointList
{
public:
    Breakpoint* m_buckets[128];
    Debugger* m_debugger;   // +0x400
    void Remove(Breakpoint* bp);
private:
    int RemoveFromList(Breakpoint* bp);
};

void BreakpointList::Remove(Breakpoint* bp)
{
    RemoveFromList(bp);
    Breakpoint** bucket = &m_buckets[bp->m_line % 128];
    Breakpoint* prev = 0;
    for (Breakpoint* cur = *bucket; cur; prev = cur, cur = cur->m_next)
    {
        if (cur == bp)
        {
            if (prev)
                prev->m_next = cur->m_next;
            if (*bucket == cur)
                *bucket = cur->m_next;
            cur->Destroy(m_debugger);
            return;
        }
    }
}

} }
}   // namespace f4m_141a11090

// @f4 0x141a11130
namespace f4m_141a11130 {
extern void FUN_141a10ef0(uint64_t, uint64_t);

void FUN_141a11130(int64_t argument1)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value3 = 0;
  do {
    value2 = *(int64_t *)(argument1 + value3 * 8);
    while (value2 != 0) {
      value1 = *(int64_t *)(value2 + 0x400);
      FUN_141a10ef0((uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x400)));
      value2 = value1;
    }
    *(uint64_t *)(argument1 + value3 * 8) = 0;
    value3 = value3 + 1;
  } while (value3 < 0x80);
  *(uint64_t *)(argument1 + 0x408) = 0;
  return;
}
}   // namespace f4m_141a11130

// @f4 0x141a111b0
namespace f4m_141a111b0 {
extern uint64_t FUN_141a10f10(uint64_t, uint64_t);

int64_t FUN_141a111b0(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;
  char value2;
  uint32_t value3;

  value3 = argument3 & 0x8000007f;
  if ((int)value3 < 0) {
    value3 = (value3 - 1 | 0xffffff80) + 1;
  }
  value1 = *(int64_t *)(argument1 + (int64_t)(int)value3 * 8);
  while( true ) {
    if (value1 == 0) {
      return 0;
    }
    if ((argument3 == *(uint32_t *)(value1 + 0x420)) &&
       (value2 = (char)FUN_141a10f10((uint64_t)(value1), (uint64_t)(argument2)), value2 != '\0')) break;
    value1 = *(int64_t *)(value1 + 0x400);
  }
  return value1;
}
}   // namespace f4m_141a111b0

// @f4 0x141a11250
namespace f4m_141a11250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x400];
    Object3* m400;
    void* m408;
};

struct Object2
{
    uint8_t pad0[0x408];
    void* m408;
    uint8_t pad410[0x14];
    int m424;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(void*, int);
};

extern "C" int FUN_141a10f80(void*, void*);

int FUN_141a11250(Object* apArg1, unsigned char apArg2, void* apArg3)
{
    int value6 = 0;
    unsigned char value2 = apArg2;
    Object2* value5 = (Object2*)apArg1->m408;
    while (value5 != 0)
    {
        if (FUN_141a10f80(value5, apArg3) != 0)
        {
            if (value2 != 0)
            {
                ++value5->m424;
                apArg1->m400->vf16(value5, value2);
                value6 = 1;
            }
            else
            {
                if (value5->m424 > 0)
                {
                    --value5->m424;
                }
                if (value5->m424 > 0)
                {
                    value6 = 1;
                }
                else
                {
                    apArg1->m400->vf16(value5, 0);
                    value6 = 1;
                }
            }
        }
        value5 = (Object2*)value5->m408;
    }
    return value6;
}
}   // namespace f4m_141a11250

// @f4 0x141a11380
namespace f4m_141a11380 {
extern void FUN_141a0a4a0(uint64_t, uint64_t);

void FUN_141a11380(int64_t argument1,int64_t argument2,int64_t argument3)
{
  *(uint64_t *)(*(int64_t *)(argument1 + 0x48) + 0x30) = *(uint64_t *)(argument3 + 8);
  if (*(int *)(argument2 + 0x60) == 1) {
    FUN_141a0a4a0((uint64_t)(argument2), (uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_141a11380

// @f4 0x141a113b0
namespace f4m_141a113b0 {
extern void FUN_141a120a0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a12170(uint64_t, uint64_t);
extern uint64_t FUN_141a12b40(uint64_t, uint64_t);
extern void FUN_141a12c30(uint64_t, uint64_t);

void FUN_141a113b0(int64_t argument1,int64_t argument2,uint64_t argument3,uint64_t *argument4)
{
  int value1;

  if (*(int *)(argument1 + 0x20) == 0) {
    *(int64_t *)(argument1 + 8) = argument2;
    *(uint32_t *)(argument1 + 0x20) = 1;
    *(uint64_t *)(argument1 + 0x48) = argument3;
    value1 = (int)FUN_141a12b40((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1));
    if (value1 != 0) {
      FUN_141a120a0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
      FUN_141a12c30((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1));
      FUN_141a12170((uint64_t)(argument1), (uint64_t)(argument2));
      *argument4 = *(uint64_t *)(argument2 + 0x50);
    }
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace f4m_141a113b0

// @f4 0x141a11450
namespace f4m_141a11450 {
namespace hkbInternal {
struct lua_State;

namespace hks {

class Debugger {
public:
    enum CallBackActions { Continue, StepInto, StepOut, StepOver };

    char prefix[0x10];
    CallBackActions stepMode;
    int stepDepth;
    lua_State* stepThread;
};

class DebugInstance {
public:
    bool SteppingTest(lua_State* state, int line);

private:
    char prefix[0x18];
    Debugger* debugger;
    char debugState[0x18];
    int stepStartLine;
};

// src: PC_PDB_2019 0x141a11450
bool DebugInstance::SteppingTest(lua_State* state, int line)
{
    switch (debugger->stepMode) {
    case Debugger::StepInto:
        return true;
    case Debugger::StepOut:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == state))
            return true;
        break;
    case Debugger::StepOver:
        if (debugger->stepDepth <= 0 && (!debugger->stepThread || debugger->stepThread == state) && line != stepStartLine)
            return true;
        break;
    default:
        break;
    }
    return false;
}

}
}
}   // namespace f4m_141a11450

// @f4 0x141a114b0
namespace f4m_141a114b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    int m20; // +0x20
};

void FUN_141a120a0(Object*, void*, void*);
void FUN_141a12170(Object*, void*);
void FUN_141a121e0(Object*, void*, void*, void*);
int FUN_141a12b60(void*, Object*, void*);
void FUN_141a12c30(void*, Object*);

void FUN_141a114b0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1->m20 == 0)
    {
        FUN_141a121e0(apArg1, apArg2, apArg3, apArg4);
        void* value = apArg1->m18;
        ++apArg1->m20;
        apArg1->m8 = apArg2;
        if ((FUN_141a12b60(value, apArg1, apArg4)) != 0)
        {
            FUN_141a120a0(apArg1, apArg2, apArg3);
            FUN_141a12c30(apArg1->m18, apArg1);
            FUN_141a12170(apArg1, apArg2);
        }
        --apArg1->m20;
        apArg1->m8 = 0;
    }
}
}   // namespace f4m_141a114b0

// @f4 0x141a11560
namespace f4m_141a11560 {
// src: PC_PDB_2019 0x141a11560

namespace hkbInternal {

namespace hks {

struct ActivationRecord {
    uint8_t data[24];
};

struct CallStack {
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
};

} // namespace hks

struct lua_State {
    uint8_t pad_00[0x18];
    hks::CallStack m_callStack;
};

namespace hks {

class Debugger {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual int IsActive();

    uint8_t pad_08[0x08];
    int m_stepping;
    int m_stepDepth;
    lua_State* m_stepState;
    int m_callLines[64];
};

class DebugInstance {
public:
    uint8_t pad_00[0x18];
    Debugger* m_owner;
    int m_DebuggerLevel;

    void Return(lua_State* s, bool isYield);
};

void DebugInstance::Return(lua_State* s, bool isYield) {
    if (m_DebuggerLevel != 0) {
        return;
    }
    if (!m_owner->IsActive()) {
        return;
    }
    if (m_owner->m_stepping == 0) {
        return;
    }
    int depth = static_cast<int>(s->m_callStack.m_current - s->m_callStack.m_records);
    if (depth != 0) {
        int idx = (depth - 1) % 64;
        m_owner->m_callLines[idx] = -m_owner->m_callLines[idx];
    }
    if (m_owner->m_stepState == 0 || s == m_owner->m_stepState) {
        --m_owner->m_stepDepth;
        if (m_owner->m_stepDepth < 0 && !isYield) {
            m_owner->m_stepState = 0;
        }
    }
}

} // namespace hks

} // namespace hkbInternal
}   // namespace f4m_141a11560

// @f4 0x141a117d0
namespace f4m_141a117d0 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {

class CallStack
{
public:
    bool containsAnyLua(lua_State* s) const;

    char pad00[0x30];
};

class Debugger;

class DebugInstance
{
public:
    bool Assertion(lua_State* s, const char* errorMessage);
    void SaveStateForDebugging(lua_State* s, const hksInstruction* pc);
    void RestoreStateAfterDebugging(lua_State* s);

    int m_savedObjects;
    int m_keepAliveObjects;
    lua_State* m_activeState;       // 0x08
    lua_State* m_mainState;         // 0x10
    Debugger* m_owner;              // 0x18
    int m_DebuggerLevel;            // 0x20
};

class Debugger
{
public:
    enum RunMode { RUN_NONE = 0, RUN_STOP = 1 };
    friend class DebugInstance;

    void* vptr;
    const hksInstruction* m_entryPC;    // 0x08
    RunMode m_runMode;                  // 0x10

private:
    void OnLuaAssertion(DebugInstance* instance, const char* message);
};

}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;     // 0x18
};

}

// src: PC_PDB_2019 0x141a117d0
bool hkbInternal::hks::DebugInstance::Assertion(lua_State* s, const char* errorMessage)
{
    if (m_DebuggerLevel == 0)
    {
        if (s->m_callStack.containsAnyLua(s))
        {
            m_DebuggerLevel = 1;
            m_activeState = s;
            SaveStateForDebugging(s, 0);
            m_owner->OnLuaAssertion(this, errorMessage);
            RestoreStateAfterDebugging(s);
            if (m_owner->m_runMode == Debugger::RUN_STOP)
            {
                m_activeState = 0;
                m_DebuggerLevel--;
                return false;
            }
            m_activeState = 0;
            m_DebuggerLevel--;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141a117d0

// @f4 0x141a11870
namespace f4m_141a11870 {
extern uint64_t FUN_141a07cd0(uint64_t);
extern void FUN_141a120a0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a12170(uint64_t, uint64_t);
extern void FUN_141a12f90(uint64_t, uint64_t, uint32_t, uint64_t);

void FUN_141a11870(int64_t argument1,int64_t argument2,uint32_t argument3,uint64_t argument4)
{
  char value1;

  if (*(int *)(argument1 + 0x20) == 0) {
    value1 = (char)FUN_141a07cd0((uint64_t)(argument2 + 0x18));
    if (value1 != '\0') {
      *(uint32_t *)(argument1 + 0x20) = 1;
      *(int64_t *)(argument1 + 8) = argument2;
      FUN_141a120a0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(0));
      FUN_141a12f90((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1), (uint32_t)(argument3), (uint64_t)(argument4));
      FUN_141a12170((uint64_t)(argument1), (uint64_t)(argument2));
      *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
      *(uint64_t *)(argument1 + 8) = 0;
    }
  }
  return;
}
}   // namespace f4m_141a11870

// @f4 0x141a11900
namespace f4m_141a11900 {
struct Record_141a11900
{
    int32_t elapsed0;
    int32_t elapsed1;
    int32_t elapsed2;
    int32_t elapsed3;
    uint64_t marker;
    uint64_t value0;
    uint64_t value1;
};

struct Counters_141a11900
{
    uint8_t unk00[0x18];
    uint64_t counter0;
    uint64_t counter1;
    uint64_t counter2;
    uint64_t counter3;
    uint8_t unk38[0x18];
    uint32_t value0;
    uint8_t unk54[0x04];
    uint32_t value1;
};

struct Inner_141a11900
{
    uint8_t unk00[0x18];
    uint64_t marker;
    uint8_t unk20[0x488];
    Counters_141a11900 counters;
};

struct Source_141a11900
{
    uint8_t unk00[0x10];
    Inner_141a11900* inner;
};

struct Context_141a11900
{
    uint8_t unk00[0x08];
    void* current;
    uint8_t unk10[0x08];
    void* callback;
    int32_t guard;
    uint8_t unk24[0x2c];
    int32_t count;
    uint8_t unk54[0x04];
    Record_141a11900 records[30];
};

void FUN_141a130a0(void* callback, Context_141a11900* context, Record_141a11900* records);
double FUN_141a13580();

static inline double UnsignedToDouble_141a11900(uint64_t value)
{
    return (double)value;
}

void FUN_141a11900(Context_141a11900* context, Source_141a11900* source)
{
    if (context->guard != 0)
        return;

    context->current = source;

    if (context->count == 30)
    {
        context->guard = 1;
        FUN_141a130a0(context->callback, context, context->records);
        --context->guard;
        context->count = 0;
    }

    Counters_141a11900* counters = &source->inner->counters;
    double frequency = FUN_141a13580();
    uint64_t first = counters->counter0;
    double scale = 1.0 / frequency;

    context->records[context->count].elapsed0 = (int32_t)(UnsignedToDouble_141a11900(first) * scale * 1000.0);
    context->records[context->count].elapsed1 = (int32_t)(UnsignedToDouble_141a11900(counters->counter1) * scale * 1000.0);
    context->records[context->count].elapsed2 = (int32_t)(UnsignedToDouble_141a11900(counters->counter2) * scale * 1000.0);
    context->records[context->count].elapsed3 = (int32_t)(UnsignedToDouble_141a11900(counters->counter3) * scale * 1000.0);

    context->records[context->count].marker = source->inner->marker;
    context->records[context->count].value0 = counters->value0;
    context->records[context->count].value1 = counters->value1;

    ++context->count;
    context->current = 0;
}
}   // namespace f4m_141a11900

// @f4 0x141a11a90
namespace f4m_141a11a90 {
struct Holder_141a11a90 {
    uint64_t unk00;
    void* value;        
    uint64_t unk10;
    void* target;       
    int depth;          
};

void FUN_141a12b10(void* target, Holder_141a11a90* holder);

void FUN_141a11a90(Holder_141a11a90* holder, void* value) {
    int depth = holder->depth;
    if (depth <= 0) {
        holder->value = value;
        holder->depth = depth + 1;
        FUN_141a12b10(holder->target, holder);
        --holder->depth;
        holder->value = 0;
    }
}
}   // namespace f4m_141a11a90

// @f4 0x141a11ad0
namespace f4m_141a11ad0 {
extern void FUN_141a12b00(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a11ad0(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint64_t argument6,uint64_t argument7)
{
  int *value1;

  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
  if (*(int *)(argument1 + 0x20) == 1) {
    *(uint64_t *)(argument1 + 8) = argument2;
  }
  FUN_141a12b00((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7));
  value1 = (int *)(argument1 + 0x20);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace f4m_141a11ad0

// @f4 0x141a11b30
namespace f4m_141a11b30 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141a11b30(int64_t argument1,uint64_t argument2)
{
  if (*(int *)(argument1 + 0x20) == 0) {
    *(uint64_t *)(argument1 + 8) = argument2;
    *(uint32_t *)(argument1 + 0x20) = 1;
    ((Callback2V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x18)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument1));
    *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
    *(uint64_t *)(argument1 + 8) = 0;
  }
  return;
}
}   // namespace f4m_141a11b30

// @f4 0x141a11b70
namespace f4m_141a11b70 {
struct Handler_141a11b70 {
    virtual void unk00(void* arg);
};

struct Dispatcher_141a11b70 {
    int64_t unk00;
    void* current;          
    int64_t unk10;
    Handler_141a11b70* handler;  
    uint32_t depth;         
};

void FUN_141a11b70(Dispatcher_141a11b70* self, void* arg)
{
    ++self->depth;
    self->current = arg;
    self->handler->unk00(self);
    --self->depth;
    self->current = 0;
}
}   // namespace f4m_141a11b70

// @f4 0x141a11bd0
namespace f4m_141a11bd0 {
struct LuaState { unsigned long long opaque; };
struct Method { unsigned long long opaque; };
struct DebugInstance;

// Debugger virtual interface; the released callback is vtable slot 13 (0x68).
class Debugger {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(DebugInstance* instance, LuaState* s, Method* method);
};

struct DebugInstance {
    unsigned char pad00[0x18];   // +0x00 .. +0x17
    Debugger* m_owner;           // +0x18
    int m_DebuggerLevel;         // +0x20
};

// src: PC_PDB_2019 0x141a11bd0
void FUN_141a11bd0(DebugInstance* self, LuaState* s, Method* method)
{
    ++self->m_DebuggerLevel;
    self->m_owner->v13(self, s, method);
    --self->m_DebuggerLevel;
}
}   // namespace f4m_141a11bd0

// @f4 0x141a11c00
namespace f4m_141a11c00 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a11c00(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1;
  ((Callback4V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x18) + 0x70)))((uint64_t)(*(int64_t **)(argument1 + 0x18)), (uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  *(int *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + -1;
  return;
}
}   // namespace f4m_141a11c00

// @f4 0x141a11c30
namespace f4m_141a11c30 {
void FUN_141a12b20(void* target, void* source);

struct Waiter_141a11c30
{
    uint64_t unk00;
    void* callback;
    uint64_t unk10;
    void* target;
    uint32_t depth;
};

void FUN_141a11c30(Waiter_141a11c30* self, void* callback)
{
    uint32_t oldDepth = self->depth;
    int nested = (oldDepth != 0) ? 1 : 0;

    if (!nested)
        self->callback = callback;

    self->depth = oldDepth + 1;
    FUN_141a12b20(self->target, self);
    --self->depth;

    if (!nested)
        self->callback = 0;
}
}   // namespace f4m_141a11c30

// src/f4staging/f4blk_141a00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x141a03010
namespace f4m_141a03010 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a17f10(void);

void FUN_141a03010(int64_t argument1)
{
  uint64_t UNRECOVERED_JUMPTABLE;

  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  UNRECOVERED_JUMPTABLE = *(uint64_t *)(argument1 + 0x390);
  value1 = *(uint64_t *)(argument1 + 0x398);
  value2 = *(uint64_t *)(argument1 + 0x3a0);
  value3 = *(uint64_t *)(argument1 + 0x3b0);
  FUN_141a17f10();
                     ((Callback4V)(UNRECOVERED_JUMPTABLE))((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(value3), (uint64_t)(0));
  return;
}
}   // namespace f4m_141a03010

// @f4 0x141a03080
namespace f4m_141a03080 {
struct State_141a03080
{
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0a0; 
    uint64_t unk0a8; 
    uint64_t unk0b0; 
    uint64_t unk0b8; 
    uint64_t unk0c0; 
    uint64_t unk0c8; 
    uint64_t unk0d0; 
    uint64_t unk0d8; 
    uint64_t unk0e0; 
    uint64_t unk0e8; 
    uint64_t unk0f0; 
    uint64_t unk0f8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint64_t unk168; 
    uint64_t unk170; 
    uint64_t unk178; 
    uint64_t unk180; 
    uint64_t unk188; 
    uint64_t unk190; 
    uint64_t unk198; 
    uint64_t unk1a0; 
    uint64_t unk1a8; 
    uint64_t unk1b0; 
    uint64_t unk1b8; 
    uint64_t unk1c0; 
    uint64_t unk1c8; 
    uint64_t unk1d0; 
    uint64_t unk1d8; 
    uint64_t unk1e0; 
    uint64_t unk1e8; 
    uint64_t unk1f0; 
    uint64_t unk1f8; 
    uint64_t unk200; 
    uint64_t unk208; 
    uint64_t unk210; 
    uint64_t unk218; 
    uint64_t unk220; 
    uint64_t unk228; 
    uint64_t unk230; 
    uint64_t unk238; 
    uint64_t unk240; 
    uint64_t unk248; 
    uint64_t unk250; 
    uint64_t unk258; 
    uint64_t unk260; 
    uint64_t unk268; 
    uint64_t unk270; 
    uint64_t unk278; 
    uint64_t unk280; 
    uint64_t unk288; 
    uint64_t unk290; 
    uint64_t unk298; 
    uint64_t unk2a0; 
    uint64_t unk2a8; 
    uint64_t unk2b0; 
    uint64_t unk2b8; 
    uint64_t unk2c0; 
    uint64_t unk2c8; 
    uint64_t unk2d0; 
    uint64_t unk2d8; 
    uint64_t unk2e0; 
    uint64_t unk2e8; 
    uint64_t unk2f0; 
    uint64_t unk2f8; 
    uint64_t unk300; 
    uint64_t unk308; 
    uint64_t unk310; 
    uint64_t unk318; 
    uint64_t unk320; 
    uint64_t unk328; 
    uint64_t unk330; 
    uint64_t unk338; 
    uint64_t unk340; 
    uint64_t unk348; 
    uint64_t unk350; 
    uint64_t unk358; 
    uint64_t unk360; 
    uint64_t unk368; 
    uint64_t unk370; 
    uint64_t unk378; 
    uint64_t unk380; 
    uint64_t unk388; 
    uint64_t unk390; 
    uint64_t unk398; 
    uint64_t unk3a0; 
    uint64_t usedAmount; 
    uint64_t limit; 
    uint64_t unk3b8; 
    uint32_t percent; 
    uint32_t unk3c4; 
    void (*callback)(State_141a03080*, uint64_t, uint64_t); 
};

void FUN_141a17a30(State_141a03080* state);
void* FUN_141a17ef0(State_141a03080* state, void* tag, uint64_t amount);

void* FUN_141a03080(State_141a03080* state, void* tag, uint64_t oldValue, uint64_t newValue)
{
    if (newValue == 0) {
        FUN_141a17a30(state);
        state->usedAmount -= oldValue;
        return 0;
    }

    void* result = FUN_141a17ef0(state, tag, newValue);
    if (result != 0) {
        uint64_t limit = state->limit;
        uint32_t percent = state->percent;
        state->usedAmount += newValue - oldValue;
        uint64_t used = state->usedAmount;
        if (used > limit * percent / 100)
            state->callback(state, used, limit);
    }
    return result;
}
}   // namespace f4m_141a03080

// @f4 0x141a03140
namespace f4m_141a03140 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
};


void FUN_141a03140(Object* apArg1)
{
    apArg1->m0 = 0x3c;
    apArg1->m4 = 0x54;
    apArg1->m8 = 0x78;
    apArg1->mc = 0x18;
    apArg1->m10 = 0x3c;
    apArg1->m14 = 0xc;
    apArg1->m18 = 3;
    apArg1->m1c = 4;
    apArg1->m20 = 4;
    apArg1->m24 = 4;
    apArg1->m28 = 0xc0;
    apArg1->m2c = 0xc;
}
}   // namespace f4m_141a03140

// @f4 0x141a031a0
namespace f4m_141a031a0 {
int FUN_141a031a0(int *argument1)
{
  return (argument1[0xb] + argument1[10] + argument1[9] + argument1[8] + argument1[7] + argument1[6] +
          argument1[5] + argument1[4] + argument1[3] + argument1[2] + argument1[1] + *argument1) / 0x33;
}
}   // namespace f4m_141a031a0

// @f4 0x141a031f0
namespace f4m_141a031f0 {
void FUN_141a03670();

void FUN_141a031f0(void)
{
    FUN_141a03670();
    return;
}
}   // namespace f4m_141a031f0

// @f4 0x141a03200
namespace f4m_141a03200 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_call(lua_State* s, int nargs, int nresults);

    // src: PC_PDB_2019 0x141a03200
    void lua_call(lua_State* s, int nargs, int nresults)
    {
        hksi_lua_call(s, nargs, nresults);
    }
}
}   // namespace f4m_141a03200

// @f4 0x141a03210
namespace f4m_141a03210 {
struct Container_141a06020;

struct Inner_141a03210;

struct Object_141a03210
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Inner_141a03210* inner;               
};

struct Inner_141a03210
{
    void (*unk00)(void* arg, Inner_141a03210* self, int code, int flags); 
    void* unk08;                          
    uint8_t unk10[0x48];                  
    uint8_t unk58;                        
    uint8_t unk59[0x14f];                 
    uint8_t unk1a8[0x30];                 
    void* unk1d8;                         
    uint8_t unk1e0[2];                    
    uint16_t unk1e2;                      
    uint8_t unk1e4[0x3a4];                
    void* unk588;                         
    int32_t unk590;                       
};

void FUN_141a043c0(Object_141a03210* object);
void FUN_141a16320(void* item);
void FUN_141a0a230(void* part);
void FUN_141a064d0(Inner_141a03210* inner, void* data, uint64_t flags, int count);
void FUN_141a06dc0(void* part, Object_141a03210* object);
void FUN_141a06020(Container_141a06020*);

void FUN_141a03210(Object_141a03210* object)
{
    object->inner->unk590 = -1;
    FUN_141a043c0(object);

    void* item = object->inner->unk588;
    while (item != 0)
    {
        FUN_141a16320(item);
        item = object->inner->unk588;
    }

    FUN_141a0a230(&object->inner->unk58);

    FUN_141a064d0(object->inner, object->inner->unk1d8, (uint64_t)object->inner->unk1e2 << 3, 0x13);

    Inner_141a03210* inner = object->inner;
    FUN_141a06dc0(&inner->unk1a8, object);

    void* arg = inner->unk08;
    void (*callback)(void*, Inner_141a03210*, int, int) = inner->unk00;
    FUN_141a06020(reinterpret_cast<Container_141a06020*>(inner));
    return callback(arg, inner, 0x5a8, 0);
}
}   // namespace f4m_141a03210

// @f4 0x141a032e0
namespace f4m_141a032e0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_concat(lua_State* s, int n);

    // src: PC_PDB_2019 0x141a032e0
    void lua_concat(lua_State* s, int n)
    {
        hksi_lua_concat(s, n);
    }
}
}   // namespace f4m_141a032e0

// @f4 0x141a032f0
namespace f4m_141a032f0 {
void FUN_141a03820();

void FUN_141a032f0(void)
{
    FUN_141a03820();
    return;
}
}   // namespace f4m_141a032f0

// @f4 0x141a03300
namespace f4m_141a03300 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_createtable(lua_State* s, int narr, int nrec);

    // src: PC_PDB_2019 0x141a03300
    void lua_createtable(lua_State* s, int narr, int nrec)
    {
        hksi_lua_createtable(s, narr, nrec);
    }
}
}   // namespace f4m_141a03300

// @f4 0x141a03310
namespace f4m_141a03310 {
void FUN_141a042e0(void*, void*, void*, int);

void FUN_141a03310(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a042e0(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_141a03310

// @f4 0x141a03320
namespace f4m_141a03320 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_error(lua_State* s);

    // src: PC_PDB_2019 0x141a03320
    int lua_error(lua_State* s)
    {
        return hksi_lua_error(s);
    }
}
}   // namespace f4m_141a03320

// @f4 0x141a03330
namespace f4m_141a03330 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_gc(lua_State* s, int what, int data);

    // src: PC_PDB_2019 0x141a03330
    int lua_gc(lua_State* s, int what, int data)
    {
        return hksi_lua_gc(s, what, data);
    }
}
}   // namespace f4m_141a03330

// @f4 0x141a03340
namespace f4m_141a03340 {
void FUN_141a03a30();

void FUN_141a03340(void)
{
    FUN_141a03a30();
    return;
}
}   // namespace f4m_141a03340

// @f4 0x141a03350
namespace f4m_141a03350 {
void FUN_141a03a50();

void FUN_141a03350(void)
{
    FUN_141a03a50();
    return;
}
}   // namespace f4m_141a03350

// @f4 0x141a03360
namespace f4m_141a03360 {
struct Context_141a03360
{
    void* unk00;          
    void* unk08;          
    void* unk10;          
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint64_t unk38;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
    uint64_t unk80;       
    uint64_t unk88;       
};

void FUN_141a02df0(Context_141a03360* context);
void FUN_141a044f0(Context_141a03360* context);

void FUN_141a03360(void* first, void* second)
{
    Context_141a03360 context;
    FUN_141a02df0(&context);
    context.unk08 = first;
    context.unk10 = second;
    FUN_141a044f0(&context);
}
}   // namespace f4m_141a03360

// @f4 0x141a033b0
namespace f4m_141a033b0 {
namespace hkbInternal
{
    struct lua_State;
    lua_State* hksi_lua_newthread(lua_State* s);

    // src: PC_PDB_2019 0x141a033b0
    lua_State* lua_newthread(lua_State* s)
    {
        return hksi_lua_newthread(s);
    }
}
}   // namespace f4m_141a033b0

// @f4 0x141a033c0
namespace f4m_141a033c0 {
namespace hkbInternal
{
    struct lua_State;
    void* hksi_lua_newuserdata(lua_State* s, size_t size);

    // src: PC_PDB_2019 0x141a033c0
    void* lua_newuserdata(lua_State* s, size_t size)
    {
        return hksi_lua_newuserdata(s, size);
    }
}
}   // namespace f4m_141a033c0

// @f4 0x141a033d0
namespace f4m_141a033d0 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc)
    {
        return hksi_lua_pcall(s, nargs, nresults, errfunc);
    }
}
}   // namespace f4m_141a033d0

// @f4 0x141a033e0
namespace f4m_141a033e0 {
// src: PC_PDB_2019 0x141a033e0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a033e0
    char const* lua_pushfstring(lua_State* L, char const* pfmt, ...)
    {
        va_list args;
        va_start(args, pfmt);
        const char* result = hksi_lua_pushvfstring(L, pfmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace f4m_141a033e0

// @f4 0x141a03410
namespace f4m_141a03410 {
void FUN_141a03df0();

void FUN_141a03410(void)
{
    FUN_141a03df0();
    return;
}
}   // namespace f4m_141a03410

// @f4 0x141a03420
namespace f4m_141a03420 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_resume(lua_State* s, int narg);

    // src: PC_PDB_2019 0x141a03420
    int lua_resume(lua_State* s, int narg)
    {
        return hksi_lua_resume(s, narg);
    }
}
}   // namespace f4m_141a03420

// @f4 0x141a03430
namespace f4m_141a03430 {
void FUN_141a04170();

void FUN_141a03430(void)
{
    FUN_141a04170();
    return;
}
}   // namespace f4m_141a03430

// @f4 0x141a03440
namespace f4m_141a03440 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_typename(lua_State* s, int tp);

    // src: PC_PDB_2019 0x141a03440
    const char* lua_typename(lua_State* s, int tp)
    {
        return hksi_lua_typename(s, tp);
    }
}
}   // namespace f4m_141a03440

// @f4 0x141a03450
namespace f4m_141a03450 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_yield(lua_State* s, int nresults);

    // src: PC_PDB_2019 0x141a03450
    int lua_yield(lua_State* s, int nresults)
    {
        return hksi_lua_yield(s, nresults);
    }
}
}   // namespace f4m_141a03450

// @f4 0x141a03460
namespace f4m_141a03460 {
void FUN_141a042a0();

void FUN_141a03460(void)
{
    FUN_141a042a0();
    return;
}
}   // namespace f4m_141a03460

// @f4 0x141a03470
namespace f4m_141a03470 {
struct Obj_141a03470
{
    void FUN_141a03470();
};

void Obj_141a03470::FUN_141a03470()
{
}
}   // namespace f4m_141a03470

// @f4 0x141a03480
namespace f4m_141a03480 {
void FUN_141a042e0();

void FUN_141a03480(void)
{
    FUN_141a042e0();
    return;
}
}   // namespace f4m_141a03480

// @f4 0x141a03490
namespace f4m_141a03490 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_dumpstats(lua_State* s);

    // src: PC_PDB_2019 0x141a03490
    void hks_dumpstats(lua_State* s)
    {
        hksi_hks_dumpstats(s);
    }
}
}   // namespace f4m_141a03490

// @f4 0x141a034a0
namespace f4m_141a034a0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a034a0
void hks_tick(lua_State* s)
{
}

}
}   // namespace f4m_141a034a0

// @f4 0x141a034b0
namespace f4m_141a034b0 {
void FUN_141a044c0();

void FUN_141a034b0(void)
{
    FUN_141a044c0();
    return;
}
}   // namespace f4m_141a034b0

// @f4 0x141a034c0
namespace f4m_141a034c0 {
void FUN_141a044f0();

void FUN_141a034c0(void)
{
    FUN_141a044f0();
    return;
}
}   // namespace f4m_141a034c0

// @f4 0x141a034d0
namespace f4m_141a034d0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_setname(lua_State* s, const char* name);

    // src: PC_PDB_2019 0x141a034d0
    void hks_setname(lua_State* s, const char* name)
    {
        hksi_hks_setname(s, name);
    }
}
}   // namespace f4m_141a034d0

// @f4 0x141a034e0
namespace f4m_141a034e0 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_hks_getname(lua_State* s);

    // src: PC_PDB_2019 0x141a034e0
    const char* hks_getname(lua_State* s)
    {
        return hksi_hks_getname(s);
    }
}
}   // namespace f4m_141a034e0

// @f4 0x141a034f0
namespace f4m_141a034f0 {
void FUN_141a04a10();

void FUN_141a034f0(void)
{
    FUN_141a04a10();
    return;
}
}   // namespace f4m_141a034f0

// @f4 0x141a03500
namespace f4m_141a03500 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_memorystats(lua_State* s, char const* filename);

    // src: PC_PDB_2019 0x141a03500
    void hks_memorystats(lua_State* s, char const* filename)
    {
        hksi_hks_memorystats(s, filename);
    }
}
}   // namespace f4m_141a03500

// @f4 0x141a03510
namespace f4m_141a03510 {
void FUN_141a04ad0();

void FUN_141a03510(void)
{
    FUN_141a04ad0();
    return;
}
}   // namespace f4m_141a03510

// @f4 0x141a03520
namespace f4m_141a03520 {
void FUN_141a04ae0();

void FUN_141a03520(void)
{
    FUN_141a04ae0();
    return;
}
}   // namespace f4m_141a03520

// @f4 0x141a03530
namespace f4m_141a03530 {
void FUN_141a04af0();

void FUN_141a03530(void)
{
    FUN_141a04af0();
    return;
}
}   // namespace f4m_141a03530

// @f4 0x141a03540
namespace f4m_141a03540 {
void FUN_141a04b00();

void FUN_141a03540(void)
{
    FUN_141a04b00();
    return;
}
}   // namespace f4m_141a03540

// @f4 0x141a03550
namespace f4m_141a03550 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03550
    int lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
    {
        return hksi_lua_getinfo(s, what, ar);
    }
}
}   // namespace f4m_141a03550

// @f4 0x141a03560
namespace f4m_141a03560 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03560
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_getlocal(s, ar, n);
    }
}
}   // namespace f4m_141a03560

// @f4 0x141a03570
namespace f4m_141a03570 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03570
    int lua_getstack(lua_State* s, int level, lua_Debug* ar)
    {
        return hksi_lua_getstack(s, level, ar);
    }
}
}   // namespace f4m_141a03570

// @f4 0x141a03580
namespace f4m_141a03580 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a03580
    const char* lua_getupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_getupvalue(s, funcindex, n);
    }
}
}   // namespace f4m_141a03580

// @f4 0x141a03590
namespace f4m_141a03590 {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03590
    const char* lua_setlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_setlocal(s, ar, n);
    }
}
}   // namespace f4m_141a03590

// @f4 0x141a035a0
namespace f4m_141a035a0 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a035a0
    const char* lua_setupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_setupvalue(s, funcindex, n);
    }
}
}   // namespace f4m_141a035a0

// @f4 0x141a035b0
namespace f4m_141a035b0 {
void FUN_141a05240();

void FUN_141a035b0(void)
{
    FUN_141a05240();
    return;
}
}   // namespace f4m_141a035b0

// @f4 0x141a035c0
namespace f4m_141a035c0 {
void FUN_141a052c0();

void FUN_141a035c0(void)
{
    FUN_141a052c0();
    return;
}
}   // namespace f4m_141a035c0

// @f4 0x141a035d0
namespace f4m_141a035d0 {
void FUN_141a05350();

void FUN_141a035d0(void)
{
    FUN_141a05350();
    return;
}
}   // namespace f4m_141a035d0

// @f4 0x141a035e0
namespace f4m_141a035e0 {
void FUN_141a05480();

void FUN_141a035e0(void)
{
    FUN_141a05480();
    return;
}
}   // namespace f4m_141a035e0

// @f4 0x141a035f0
namespace f4m_141a035f0 {
void FUN_141a054a0();

void FUN_141a035f0(void)
{
    FUN_141a054a0();
    return;
}
}   // namespace f4m_141a035f0

// @f4 0x141a03600
namespace f4m_141a03600 {
void FUN_141a05410();

void FUN_141a03600(void)
{
    FUN_141a05410();
    return;
}
}   // namespace f4m_141a03600

// @f4 0x141a03610
namespace f4m_141a03610 {
void FUN_141a05470();

void FUN_141a03610(void)
{
    FUN_141a05470();
    return;
}
}   // namespace f4m_141a03610

// @f4 0x141a03620
namespace f4m_141a03620 {
void FUN_141a054b0();

void FUN_141a03620(void)
{
    FUN_141a054b0();
    return;
}
}   // namespace f4m_141a03620

// @f4 0x141a03630
namespace f4m_141a03630 {
void FUN_141a05530();

void FUN_141a03630(void)
{
    FUN_141a05530();
    return;
}
}   // namespace f4m_141a03630

// @f4 0x141a03640
namespace f4m_141a03640 {
void FUN_141a05630();

void FUN_141a03640(void)
{
    FUN_141a05630();
    return;
}
}   // namespace f4m_141a03640

// @f4 0x141a03650
namespace f4m_141a03650 {
void FUN_141a05920();

void FUN_141a03650(void)
{
    FUN_141a05920();
    return;
}
}   // namespace f4m_141a03650

// @f4 0x141a03660
namespace f4m_141a03660 {
void FUN_141a05a90();

void FUN_141a03660(void)
{
    FUN_141a05a90();
    return;
}
}   // namespace f4m_141a03660

// @f4 0x141a03670
namespace f4m_141a03670 {
uint64_t FUN_141a03670(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x580);
  *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x580) = argument2;
  return value1;
}
}   // namespace f4m_141a03670

// @f4 0x141a03690
namespace f4m_141a03690 {
void FUN_141a2e3a0(void* obj, int64_t index, int value, int flags);

void FUN_141a03690(void* obj, int index, int value)
{
	FUN_141a2e3a0(obj, index, value, 0);
}
}   // namespace f4m_141a03690

// @f4 0x141a036b0
namespace f4m_141a036b0 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a036b0
void hksi_lua_close(lua_State* s)
{
}

}
}   // namespace f4m_141a036b0

// @f4 0x141a036c0
namespace f4m_141a036c0 {
// Havok Script (hks) API: lua_concat, as Lua 5.1's lapi.c (luaV_concat's loop inlined, hks style).
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_TM_CONCAT = 9
        };

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* L, const char* str, size_t len, unsigned int hash);
        };

        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        void callBinaryHandler(lua_State* L, const HksObject* p1, const HksObject* p2, Metamethod event,
                               const char* opName, const hksInstruction* pc);
    }

    struct HksGlobal
    {
        uint8_t pad0000[0x1a8];
        hks::StringTable m_stringTable;   // 0x1a8
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;          // 0x10
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNUMBER = 3,
        LUA_TSTRING = 4
    };

    int concatenateStrings(lua_State* L, int total);

    extern const char DAT_142c4bb83[];   // ""
    extern const char DAT_142d20040[];   // the concatenation operator's name

    __forceinline bool hks_obj_tostringable(const HksObject* o)
    {
        unsigned int t = o->t & 0xf;
        return t == LUA_TNUMBER || t == LUA_TSTRING;
    }

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(lua_State* L, int n)
    {
        if (n < 0)
            return;
        if (n == 0)
        {
            // push the empty string
            hks::InternString* s = L->m_global->m_stringTable.internHashed(L, DAT_142c4bb83, 0, 0x6b6f7265);
            L->m_top->v = s;
            L->m_top->t = LUA_TSTRING;
            ++L->m_top;
            return;
        }
        if (n == 1)
            return;
        do
        {
            if (L->m_top + 3 > L->m_stackEnd)
                L->m_callStack.growApiStack(L, 3);
            HksObject* __restrict top = L->m_top;
            const HksObject* o1 = top - 2;
            const HksObject* o2 = top - 1;
            uint32_t t2 = o2->t & 0xf;
            if (hks_obj_tostringable(o1) && (t2 == LUA_TSTRING || t2 == LUA_TNUMBER))
                n -= concatenateStrings(L, n) - 1;
            else
            {
                hks::callBinaryHandler(L, o1, o2, hks::HKS_TM_CONCAT, DAT_142d20040, 0);
                // the result is pushed above the operands: move it below them and drop them
                top = L->m_top;
                HksObject c = *(top + (-1));
                top[-1] = top[-2];
                top[-2] = top[-3];
                top[-3] = c;
                --n;
                L->m_top -= 2;
            }
        } while (n > 1);
    }
}
}   // namespace f4m_141a036c0

// @f4 0x141a03820
namespace f4m_141a03820 {
struct StampEntry_141a03820 {
    uint32_t kind;        
    void* object;         
};

struct OwnerData_141a03820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    StampEntry_141a03820* entry; 
};

void FUN_141a052c0(void* self, void* arg, void* unused, uint32_t zero, uint32_t zeroStack, uint32_t zeroStack2);
void FUN_141a03be0(void* self, uint32_t count, void* unused, uint32_t zero);

void FUN_141a03820(OwnerData_141a03820* owner, void* arg, void* object)
{
    FUN_141a052c0(owner, arg, 0, 0, 0, 0);

    StampEntry_141a03820* entry = owner->entry;
    entry->object = object;
    entry->kind = 2;
    owner->entry = entry + 1;

    FUN_141a03be0(owner, 1, 0, 0);
}
}   // namespace f4m_141a03820

// @f4 0x141a03880
namespace f4m_141a03880 {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct HashTable {
    static HashTable* Create(lua_State* s, unsigned int narr, unsigned int nrec);
};

} // namespace hks

enum HksObjectType {
    TTABLE = 5
};

union HksValue {
    hks::HashTable* table;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    void* m_chunkHeaderNext;
    void* m_chunkHeaderSize;
    void* m_global;
    void* m_callStackRecords;
    void* m_callStackLastRecord;
    void* m_callStackCurrent;
    void* m_callStackCurrentLuaPc;
    void* m_callStackHookReturnAddr;
    void* m_callStackHookLevel;
    hks::ApiStack m_apistack;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);

// src: PC_PDB_2019 0x141a03880
void hksi_lua_createtable(lua_State* s, int narr, int nrec) {
    HksObject tableObj;
    tableObj.v.table = hks::HashTable::Create(s, narr, nrec);
    tableObj.t = TTABLE;
    HksObject* top = s->m_apistack.top;
    *top = tableObj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a03880

// @f4 0x141a038c0
namespace f4m_141a038c0 {
void FUN_141a042e0(void*, void*, void*, int);

void FUN_141a038c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141a042e0(apArg1, apArg2, apArg3, 0);
}
}   // namespace f4m_141a038c0

// @f4 0x141a038d0
namespace f4m_141a038d0 {
void FUN_141a05240(void*, unsigned int);

void FUN_141a038d0(void* apArg1)
{
    FUN_141a05240(apArg1, 0xffffff9c);
}
}   // namespace f4m_141a038d0

// @f4 0x141a038e0
namespace f4m_141a038e0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_gc@hkbInternal@@YAHPEAUlua_State@1@HH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal { struct lua_State; int hksi_lua_gc(lua_State* s, int what, int data); }
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_CClosure;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Header;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_State;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_StructInst;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Table;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Userdata;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	enum HksObjectType {};
}
namespace hkbInternal { namespace hks {
	enum GCResumePhase {};
}}
namespace hkbInternal { namespace hks {
	enum GC_Call_Type {};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
	friend int hkbInternal::hksi_lua_gc(hkbInternal::lua_State* s, int what, int data);
		private:
		void createFinalizerState();
	public:
		int setStepMul(int mul);
		int stepNonIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType);
		int stepIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType, int size);
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_gc(hkbInternal::lua_State * s, int what, int data);
}
// ref: Lua 5.1.5 lapi.c lua_gc (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_gc(lua_State* s, int what, int data)
{
    int res = 0;
    switch (what)
    {
    case 0:
        s->m_global->m_collector.m_stopped = true;
        break;
    case 1:
    {
        hks::GarbageCollector& gc = s->m_global->m_collector;
        gc.m_stopped = false;
        if (gc.m_finalizerState == 0)
            gc.createFinalizerState();
        break;
    }
    case 3:
        res = (int)s->m_global->m_memory.m_used / 1024;
        break;
    case 4:
        res = (int)s->m_global->m_memory.m_used % 1024;
        break;
    case 6:
        res = s->m_global->m_collector.m_pauseMultiplier;
        s->m_global->m_collector.m_pauseMultiplier = data;
        break;
    case 7:
        res = s->m_global->m_collector.setStepMul(data);
        break;
    case 2:
        s->m_global->m_collector.stepNonIncremental(s, (hks::GC_Call_Type)1);
        break;
    case 5:
        res = s->m_global->m_collector.stepIncremental(s, (hks::GC_Call_Type)1, data);
        break;
    default:
        res = -1;
        break;
    }
    return res;
}
}
}   // namespace f4m_141a038e0

// @f4 0x141a03a30
namespace f4m_141a03a30 {
uint64_t FUN_141a03a30(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x10);
  if (argument2 != (uint64_t *)0x0) {
    *argument2 = value1[1];
  }
  return *value1;
}
}   // namespace f4m_141a03a30

// @f4 0x141a03a50
namespace f4m_141a03a50 {
extern void FUN_141a044c0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a03a50(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141a044c0((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141a03a50

// @f4 0x141a03a80
namespace f4m_141a03a80 {
extern "C" {
extern char DAT_14383c008[];
}

// FUN_141a03a80: 245 bytes.
// Real name (PC_PDB_2019): hkbInternal::hksi_lua_newthread
// Declaration: hkbInternal::lua_State* hkbInternal::hksi_lua_newthread(hkbInternal::lua_State* s)
// Decorated: ?hksi_lua_newthread@hkbInternal@@YAPEAUlua_State@1@PEAU21@@Z
// Locals: thread
// Original source file: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// Tag it: // src: PC_PDB_2019 0x141a03a80   (pack.json "pdb" has the layouts of the classes involved)
// src: PC_PDB_2019 0x141a03a80

namespace hkbInternal {
struct lua_State;
namespace hks {
    enum AllocTypes { ALLOC_TYPE_THREAD = 0xe };
    typedef struct { int type; void* value; } HksObject;
    typedef struct { HksObject* top; HksObject* base; } ApiStack;
    struct HksState {
        char m_pad00[0xb0];
        lua_State* m_state;
    };
    struct HksGlobal {
        char m_pad00[0x200];
        HksState* m_state;
    };
    struct DebugHook {
        void* m_hook;
        unsigned int m_flags;
        char m_padD4[4];
        unsigned int m_value;
        char m_padDC[0xc];
    };
    void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
}

struct lua_State {
    char m_pad00[0x10];
    hks::HksGlobal* m_global;
    char m_pad18[0x30];
    hks::ApiStack m_apistack;
    char m_pad58[0x18];
    hks::HksObject globals;
    hks::HksObject m_cEnv;
    char m_pad90[0x18];
    const char* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    unsigned int m_status;
    unsigned int m_error;
    hks::DebugHook m_debugHook;
};

extern "C" {
void FUN_141a42f70(hkbInternal::lua_State*, hkbInternal::lua_State*);
}

lua_State* hksi_lua_newthread(lua_State* s) {
    lua_State* thread = (lua_State*)hks::getMemoryNoSweep(
        s, sizeof(lua_State), hks::ALLOC_TYPE_THREAD);
    memset((char*)thread + 0x10, 0, 0xd8);
    thread->m_name = DAT_14383c008;
    memcpy(&thread->globals, &s->globals, sizeof(hks::HksObject));
    thread->m_global = s->m_global;
    thread->m_debugHook.m_hook = s->m_debugHook.m_hook;
    thread->m_debugHook.m_flags = s->m_debugHook.m_flags;
    thread->m_debugHook.m_value = s->m_debugHook.m_value;
    thread->m_status = 1;

    thread->m_next = s->m_global->m_state->m_state;
    s->m_global->m_state->m_state = thread;

    hks::HksObject top = { 8, thread };
    hks::HksObject* topPtr = s->m_apistack.top;
    *topPtr = top;
    s->m_apistack.top = topPtr + 1;
    FUN_141a42f70(s, thread);
    return thread;
}
}
}   // namespace f4m_141a03a80

// @f4 0x141a03b80
namespace f4m_141a03b80 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TUSERDATA = 7,
            TCFUNCTION = 10
        };

        class CallStack
        {
        public:
            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct UserData
        {
            static UserData* Create(lua_State* s, size_t size);

            size_t m_hash;
            UserData* m_next;
            void* m_meta;
            size_t m_size;
        };

        struct cclosure
        {
            static cclosure* Create(lua_State* s, int (*function)(lua_State*), int numUpvalues, int isHksFunc, int treatClosureAsFunc);
        };

        struct HksGlobal
        {
            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            void* unk068;
            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            void* unk0d8;
            void* unk0e0;
            void* unk0e8;
            void* unk0f0;
            void* unk0f8;
            void* unk100;
            void* unk108;
            void* unk110;
            void* unk118;
            void* unk120;
            void* unk128;
            void* unk130;
            void* unk138;
            void* unk140;
            void* unk148;
            void* unk150;
            void* unk158;
            void* unk160;
            void* unk168;
            void* unk170;
            void* unk178;
            void* unk180;
            void* unk188;
            void* unk190;

            UserData* m_userDataList;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    void hksi_hks_setfname(lua_State* s, const char* name);

    // Creates a full userdata of `size` bytes, pushes it and returns its memory.
    // src: PC_PDB_2019 0x141a03b80
    void* hksi_lua_newuserdata(lua_State* s, size_t size)
    {
        hks::UserData* ud = hks::UserData::Create(s, size);
        HksObject o;
        o.t = hks::TUSERDATA;
        o.v.ptr = ud;
        hks_pushobject(s, o);
        hks::HksGlobal* g = s->m_global;
        ud->m_hash &= ~size_t(1);
        if (g->m_userDataList->m_next == ud)
        {
            g->m_userDataList = ud;
        }
        return ud + 1;
    }
}
}   // namespace f4m_141a03b80

// @f4 0x141a03be0
namespace f4m_141a03be0 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
} // namespace hks
union HksValue {
  hks::cclosure *cClosure;
  hks::HksClosure *closure;
  hks::UserData *userData;
  hks::HashTable *table;
  hks::StructInst *tstruct;
  hks::InternString *str;
  lua_State *thread;
  void *ptr;
  float number;
  unsigned native;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
struct CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void recoverFromError(lua_State *, int, HksObject *);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
namespace hks {
struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct DebugHook {
  void (*m_callback)();
  int m_mask, m_count, m_counter;
  bool m_inuse;
  const hksInstruction *m_prevPC;
};
} // namespace hks
struct lua_State {
  char gcObject[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue *pending;
  HksObject globals, m_cEnv;
  hks::CallSite *m_callsites;
  int m_numberOfCCalls;
  void *m_context;
  hks::InternString *m_name;
  lua_State *m_next, *m_nextStateStack;
  int m_status, m_error;
  hks::DebugHook m_debugHook;
};
namespace hks {
typedef void (*ProtectedFunction)(lua_State *, void *, int,
                                  const hksInstruction *);
int runProtected(lua_State *, ProtectedFunction, void *, int);
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks

// src: PC_PDB_2019 0x141a03be0
int hksi_lua_pcall(lua_State *s, int nargs, int nresults, int errfunc) {
  hks::ApiStack &stack = s->m_apistack;
  hks::CallStack &calls = s->m_callStack;
  int base = int(stack.base - stack.bottom);
  int top = int(stack.top - stack.bottom);
  int level = int(calls.m_current - calls.m_records);
  int depth = s->m_numberOfCCalls;
  bool inHook = s->m_debugHook.m_inuse;
  void *arg = reinterpret_cast<void *>(static_cast<ptrdiff_t>(nargs));
  int status = hks::runProtected(s, hks::vm_call_internal, arg, nresults);
  if (!status)
    return 0;
  {
    if (errfunc) {
      int index = (errfunc < 0 ? top : base - 1) + errfunc;
      HksObject *handler = stack.bottom + index;
      unsigned type = handler->t & 15;
      int handlerStatus = 1;
      if (type - 9u <= 1u) {
        HksObject *end = stack.top + 1;
        *stack.top = *handler;
        stack.top = end;
        HksObject *function = end - 1, *argument = end - 2;
        HksObject callback = *function;
        *function = *argument;
        *argument = callback;
        stack.top = end;
        handlerStatus = hks::runProtected(s, hks::vm_call_internal,
                                          reinterpret_cast<void *>(1), 1);
      }
      if (handlerStatus) {
        status = -300;
      }
    }
    s->m_numberOfCCalls = depth;
    calls.recoverFromError(s, level,
                           s->m_apistack.bottom + (ptrdiff_t(top) - nargs));
    HksObject *error = stack.top - 1;
    stack.base = stack.bottom + base;
    stack.top = stack.bottom + (ptrdiff_t(top) - (nargs + 1));
    HksObject *slot = stack.top;
    *slot = *error;
    s->m_apistack.top = slot + 1;
    if (s->m_debugHook.m_inuse && !inHook) {
      calls.m_hook_return_addr = 0;
      calls.m_hook_level = -2;
      s->m_debugHook.m_inuse = inHook;
    }
  }
  return status;
}
} // namespace hkbInternal
}   // namespace f4m_141a03be0

// @f4 0x141a03dc0
namespace f4m_141a03dc0 {
// src: PC_PDB_2019 0x141a03dc0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a03dc0
    char const* hksi_lua_pushfstring(lua_State* L, char const* pfmt, ...)
    {
        va_list args;
        va_start(args, pfmt);
        const char* result = hksi_lua_pushvfstring(L, pfmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace f4m_141a03dc0

// @f4 0x141a03df0
namespace f4m_141a03df0 {
namespace hkbInternal {

struct HksObj_141a03df0 {
    uint32_t t;
    void* v;
};

struct HksGlobal_141a03df0 {
    uint8_t pad00[0x1a8];
    uint8_t stringTable[1];
};

struct lua_State_141a03df0 {
    uint8_t pad00[0x10];
    HksGlobal_141a03df0* m_global;
    uint8_t pad18[0x30];
    HksObj_141a03df0* top;
};

extern "C" {
int __fastcall FUN_141a05f90(char* buf, int size, const char* fmt, void* args);
char* __fastcall FUN_141a06740(void* st, lua_State_141a03df0* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Formats a string into a stack buffer, interns it, pushes it on the Lua stack, and returns its C string.
// src: PC_PDB_2019 0x141a03df0
const char* hksi_lua_pushvfstring(lua_State_141a03df0* s, const char* fmt, void* args) {
    char buf[512];
    int n = FUN_141a05f90(buf, 512, fmt, args);
    size_t len = static_cast<size_t>(n);
    HksGlobal_141a03df0* g = s->m_global;
    char* istr = FUN_141a06740(g->stringTable, s, buf, len, stringHash_inline(buf, len));
    HksObj_141a03df0 obj;
    obj.t = 4;
    obj.v = istr;
    HksObj_141a03df0* top = s->top;
    *top = obj;
    s->top = top + 1;
    return istr + 0x14;
}

} // namespace hkbInternal
}   // namespace f4m_141a03df0

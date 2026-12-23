// src/f4staging/f4blk_141a90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a93020
namespace f4m_141a93020 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e50(uint64_t, uint64_t);

uint32_t * FUN_141a93020(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x29));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(8));
    FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93020

// @f4 0x141a93100
namespace f4m_141a93100 {
struct hkServerDebugDisplayHandler;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct hkServerDebugDisplayHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    void* FUN_141a93100(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8);
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    unsigned char m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct StackObj90
{
};

struct StackObj20
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    inline StackObj20(const StackObj20& rhs_) : m0(rhs_.m0), m10(rhs_.m10), m20(rhs_.m20), m30(rhs_.m30) {  }
    StackObj20() {}
};


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void FUN_1417c5950(void*, unsigned char);
extern "C" void FUN_1417c59e0(void*, int);
void FUN_1417c5a10(void*, int);
void FUN_1417c5a70(void*, __int64);
Object5* FUN_1417c5ee0(void*, void*);
void FUN_141a90e50(void*, void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

static __forceinline void Help_1(StackObj20& tmp, __m128& value2, __m128& value3)
{
    tmp.m20 = value2;
    tmp.m30 = value3;
}

void* hkServerDebugDisplayHandler::FUN_141a93100(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8)
{
    StackObj20 tmp;
    StackObj90 tmp2;
    EnterCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m20);
    void* value6 = c;
    unsigned __int64 value7 = (unsigned __int64)b;
    if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0)
    {
        __m128 value = c->m0;
        __m128 value2;
        value2 = color->m0;
        tmp.m0 = b->m0;
        __m128 value3 = b->m0;
        tmp.m10 = value;
        Help_1(tmp, value2, value3);
        
        void* cur2 = &tmp;
        __int64 cur = 3;
        do
        {
            FUN_1417c5a10(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 0x29);
            FUN_1417c5950(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 8);
            FUN_141a90e50(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, cur2);
            FUN_141a90e50(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (uint8_t*)cur2 + 0x10);
            FUN_1417c5a10(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, id);
            FUN_1417c5a70(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (__int64)tag);
            auto t1 = (uint8_t*)this;
            FUN_1417c59e0(((hkServerDebugDisplayHandler*)(t1 - 0x18))->m0, apArg8);
            cur = cur - 1;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((cur) != 0);
        value6 = cur2;
        value7 = cur;
    }
    {
      unsigned char value8;
      if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0 && ((FUN_1417c5ee0(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, &tmp2))->m0) != 0)
      {
          value8 = 1;
      }
      else
      {
          value8 = 0;
      }
      LeaveCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m20);
      a->m0 = (value8 == 0);
    }
    return a;
}
}   // namespace f4m_141a93100

// @f4 0x141a93250
namespace f4m_141a93250 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t FUN_1416549e0(uint64_t);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59b0(uint64_t, uint64_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern void FUN_1417c5ea0(uint64_t, uint64_t, uint32_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a93250(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  uint32_t value2;
  char *value3;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (uint32_t)FUN_1416549e0((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)value2 < 0xffff) {
      value4 = value2;
    }
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0x13));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(9));
    FUN_1417c59b0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    FUN_1417c5ea0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93250

// @f4 0x141a93340
namespace f4m_141a93340 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Object
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
};

struct hkVector4f
{
    float x;
    float y;
    float z;
};

struct hkResult
{
    int m_result;
    hkResult(int value) : m_result(value) {}
};

struct Object3
{
    uint8_t m0;
};

struct StackObj40
{
};

int FUN_1416549e0(const char* text);
void FUN_1417c5a10(void* archive, int size);
void FUN_1417c5950(void* archive, uint8_t value);
void FUN_1417c59b0(void* archive, uint16_t length);
int FUN_1417c5ea0(void* archive, const char* text, int length);
void FUN_1417c59e0(void* archive, uint32_t value);
void FUN_1417c5a70(void* archive, int64_t value);
void FUN_1417c5aa0(void* archive, float value);
Object3* FUN_1417c5ee0(void* archive, void* result);

class hkServerDebugDisplayHandler
{
public:
    hkResult FUN_141a93340(const char* text, const hkVector4f& pos, uint32_t color, int32_t arg1, uint32_t arg2);
};

hkResult hkServerDebugDisplayHandler::FUN_141a93340(const char* text, const hkVector4f& pos, uint32_t color, int32_t arg1, uint32_t arg2)
{
    StackObj40 tmp;

    EnterCriticalSection(((Object*)((uint8_t*)this - 0x18))->m20);

    if (((Object*)((uint8_t*)this - 0x18))->m0 != 0)
    {
        int textLength = FUN_1416549e0(text);
        int length = 0xffff;
        if (textLength < length)
            length = textLength;

        FUN_1417c5a10(((Object*)((uint8_t*)this - 0x18))->m0, length + 0x1f);
        FUN_1417c5950(((Object*)((uint8_t*)this - 0x18))->m0, 0x11);
        FUN_1417c59b0(((Object*)((uint8_t*)this - 0x18))->m0, (uint16_t)length);
        FUN_1417c5ea0(((Object*)((uint8_t*)this - 0x18))->m0, text, length);
        FUN_1417c59e0(((Object*)((uint8_t*)this - 0x18))->m0, color);
        FUN_1417c5a70(((Object*)((uint8_t*)this - 0x18))->m0, (int64_t)arg1);
        FUN_1417c59e0(((Object*)((uint8_t*)this - 0x18))->m0, arg2);
        FUN_1417c5aa0(((Object*)((uint8_t*)this - 0x18))->m0, pos.x);
        FUN_1417c5aa0(((Object*)((uint8_t*)this - 0x18))->m0, pos.y);
        FUN_1417c5aa0(((Object*)((uint8_t*)this - 0x18))->m0, pos.z);
    }

    bool ok;
    if (((Object*)((uint8_t*)this - 0x18))->m0 != 0)
    {
        Object3* status = FUN_1417c5ee0(((Object*)((uint8_t*)this - 0x18))->m0, &tmp);
        if (status->m0 == 0)
            goto L_e5;
        ok = true;
    }
    else
    {
    L_e5:
        ok = false;
    }

    LeaveCriticalSection(((Object*)((uint8_t*)this - 0x18))->m20);

    int result = ok ? 0 : 1;
    return hkResult(result);
}
}   // namespace f4m_141a93340

// @f4 0x141a93460
namespace f4m_141a93460 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a93460(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141a93460

// @f4 0x141a93470
namespace f4m_141a93470 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a93470(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141a93470

// @f4 0x141a93480
namespace f4m_141a93480 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a93480(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141a93480

// @f4 0x141a93490
namespace f4m_141a93490 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141a93490(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141a93490

// @f4 0x141a934a0
namespace f4m_141a934a0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t FUN_1416549e0(uint64_t);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59b0(uint64_t, uint64_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern void FUN_1417c5ea0(uint64_t, uint64_t, uint32_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a934a0(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t argument5)
{
  bool value1;
  uint32_t value2;
  char *value3;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (uint32_t)FUN_1416549e0((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)value2 < 0xffff) {
      value4 = value2;
    }
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0xf));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x14));
    FUN_1417c59b0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    FUN_1417c5ea0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument4));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a934a0

// @f4 0x141a93580
namespace f4m_141a93580 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern void FUN_1417c5c00(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e50(uint64_t, uint64_t);

uint32_t * FUN_141a93580(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6,uint32_t argument7)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x31));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x1e));
    FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    FUN_141a90e50((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5c00((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5), (uint64_t)(4));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93580

// @f4 0x141a93660
namespace f4m_141a93660 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a90e70(uint64_t, uint64_t);
extern void FUN_141a93aa0(uint64_t, uint64_t);
extern uint64_t FUN_141a94870(uint64_t);

uint32_t * FUN_141a93660(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)FUN_141a94870((uint64_t)(argument3));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x2d));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(5));
    FUN_141a93aa0((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    FUN_141a90e70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93660

// @f4 0x141a93750
namespace f4m_141a93750 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5a70(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);
extern void FUN_141a93aa0(uint64_t, uint64_t);
extern uint64_t FUN_141a94870(uint64_t);

uint32_t * FUN_141a93750(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)FUN_141a94870((uint64_t)(argument3));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x11));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(6));
    FUN_141a93aa0((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    FUN_1417c5a10((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    FUN_1417c5a70((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93750

// @f4 0x141a93830
namespace f4m_141a93830 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_1417c5a10(uint64_t, uint32_t);
extern void FUN_1417c5ea0(uint64_t, uint64_t, uint32_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a93830(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint32_t)(argument4 + 5));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xf));
    FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    FUN_1417c5ea0((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(argument4));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a93830

// @f4 0x141a938f0
namespace f4m_141a938f0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c5950(uint64_t, uint8_t);
extern void FUN_1417c5a10(uint64_t, uint64_t);
extern uint64_t FUN_1417c5ee0(uint64_t, uint64_t);

uint32_t * FUN_141a938f0(int64_t argument1,uint32_t *argument2)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    FUN_1417c5a10((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(1));
    FUN_1417c5950((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xb));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)FUN_1417c5ee0((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace f4m_141a938f0

// @f4 0x141a93980
namespace f4m_141a93980 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char DAT_14383fae4[];

void* FUN_141a93980(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = DAT_14383fae4;
    apArg3->m0 = 3;
    return DAT_14383fae4;
}
}   // namespace f4m_141a93980

// @f4 0x141a93a90
namespace f4m_141a93a90 {
class hkProcess {
public:
    virtual ~hkProcess();
    virtual void step(float frameTimeInMs);
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess {
public:
    virtual void step(float frameTimeInMs);
protected:
    void buildAndSendGeometries();
};

// src: PC_PDB_2019 0x141a93a90
void hkServerDebugDisplayHandler::step(float frameTimeInMs) {
    (void)frameTimeInMs;
    buildAndSendGeometries();
}
}   // namespace f4m_141a93a90

// @f4 0x141a93aa0
namespace f4m_141a93aa0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1417c59e0(uint64_t, uint32_t);
extern void FUN_141a91020(uint64_t, uint64_t);

void FUN_141a93aa0(int64_t argument1,int64_t *argument2)
{
  int value1;
  int64_t value2;

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  FUN_1417c59e0((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint32_t)((int)argument2[1]));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    value2 = 0;
    do {
      FUN_141a91020((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(*(uint64_t *)(*argument2 + value2)));
      value1 = value1 + 1;
      value2 = value2 + 8;
    } while (value1 < (int)argument2[1]);
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  return;
}
}   // namespace f4m_141a93aa0

// @f4 0x141a93b20
namespace f4m_141a93b20 {
struct hkResult { hkResult() {} int m_enum; };
class hkReferencedObject { public: virtual ~hkReferencedObject(); uint32_t m_memSizeAndRefCount; uint32_t m_pad0c; };
class hkProcess {
public:
    virtual ~hkProcess();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class hkDisplayGeometryBuilder;
class hkTransformf;
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
protected:
    hkResult addGeometryInParts(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
public:
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int m_partsMode;   // 88
};

// src: PC_PDB_2019 0x141a93b20
hkResult hkServerDebugDisplayHandler::addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint) {
    hkResult res;
    if (m_partsMode)
        res = addGeometryInParts(source, builder, transform, id, tag, shapeIdHint);
    else
        res = hkDebugDisplayHandler::addGeometryLazily(source, builder, transform, id, tag, shapeIdHint);
    return res;
}
}   // namespace f4m_141a93b20

// @f4 0x141a93b90
namespace f4m_141a93b90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141a93b90(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m50;
    return apArg2;
}
}   // namespace f4m_141a93b90

// @f4 0x141a93ba0
namespace f4m_141a93ba0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
public:
	void writeTransform(const hkTransformf& t);
	void writeHash(const hkUint64& hash);
	void writeAabb(const hkAabb& aabb);
};

// hkOArchive::write8u, write32, write32u, write64u (not bound in the shared map)
void FUN_1417c5950(hkOArchive* ar, hkUint8 v);
void FUN_1417c59e0(hkOArchive* ar, hkInt32 v);
void FUN_1417c5a10(hkOArchive* ar, hkUint32 v);
void FUN_1417c5a70(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDisplayGeometryBuilder.h
class hkDisplayGeometryBuilder : public hkReferencedObject
{
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
	// color is hkColor::Argb (hkUint32)
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag) { return HK_FAILURE; }
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag);

protected:
	mutable hkCriticalSection* m_outstreamLock;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
	hkReferencedObject* m_continueData;

	typedef hkPointerMap<Hash, int> HashCountMap;
	HashCountMap m_hashCountMap;
};

// src: PC_PDB_2019 0x141a93ba0
hkResult hkServerDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		const int packetSize = 1 + 8 + 6 * 4 + 4 + 7 * 4 + 8 + 4;
		FUN_1417c59e0(m_outStream, packetSize);
		FUN_1417c5950(m_outStream, 0x1b); // hkVisualDebuggerProtocol::HK_ADD_GEOMETRY_HASH
		m_outStream->writeHash(hash);
		m_outStream->writeAabb(aabb);
		FUN_1417c5a10(m_outStream, color);
		m_outStream->writeTransform(transform);
		FUN_1417c5a70(m_outStream, id);
		FUN_1417c59e0(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();

	HashCountMap::Iterator it = m_hashCountMap.findOrInsertKey(hash, 0);
	int count = m_hashCountMap.getValue(it);
	if (count == 0)
	{
		UnbuiltGeometryInfo& info = m_geometriesAwaitingRequests.expandOne();
		info.m_hash = hash;
		info.m_source = source;
		info.m_builder = builder;
		source->addReference();
		builder->addReference();
	}
	m_hashCountMap.setValue(it, count + 1);

	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_141a93ba0

// @f4 0x141a93d80
namespace f4m_141a93d80 {
// Stand-ins for the Havok visualization types used by this unit.
class hkDisplayGeometry;

template <class T>
class hkArrayBase;

class hkBool {
public:
    hkBool() : m_bool(0) {}
    char m_bool;
};

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f {
    float m[4];
};
struct hkRotationf {
    hkVector4f m_col[3];
};
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct CRITICAL_SECTION_STANDIN {
    void* data[5];
};

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STANDIN*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STANDIN*);
}

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(hkTransformf const& transform);
};

extern "C" void FUN_1417c5950(hkOArchive* archive, unsigned char value);
extern "C" void FUN_1417c59e0(hkOArchive* archive, unsigned int value);
extern "C" void FUN_1417c5a70(hkOArchive* archive, unsigned __int64 value);
extern "C" unsigned __int64 FUN_141a94870(hkArrayBase<hkDisplayGeometry*> const& geometries);

class hkServerDebugDisplayHandler {
public:
    char m_padding0[0x28];                       // +0x00..+0x27
    hkDisplaySerializeOStream* m_outstream;      // +0x28
    char m_padding1[0x18];                       // +0x30..+0x47
    CRITICAL_SECTION_STANDIN* m_outstreamLock;   // +0x48

protected:
    void sendGeometryData(hkArrayBase<hkDisplayGeometry*> const& geometries);

    // src: PC_PDB_2019 0x141a93d80
    hkResult addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                             hkTransformf const& transform,
                             unsigned __int64 id,
                             int tag,
                             unsigned __int64 shapeIdHint,
                             hkBool final);
};

hkResult hkServerDebugDisplayHandler::addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                                                     hkTransformf const& transform,
                                                     unsigned __int64 id,
                                                     int tag,
                                                     unsigned __int64 shapeIdHint,
                                                     hkBool final)
{
    EnterCriticalSection(m_outstreamLock);

    if (m_outstream)
    {
        if (final.m_bool)
        {
            FUN_1417c59e0(m_outstream, static_cast<unsigned int>(FUN_141a94870(geometries) + 0x29));
            FUN_1417c5950(m_outstream, 0x1a);
            sendGeometryData(geometries);
            m_outstream->writeTransform(transform);
            FUN_1417c5a70(m_outstream, id);
            FUN_1417c59e0(m_outstream, static_cast<unsigned int>(tag));
        }
        else
        {
            FUN_1417c59e0(m_outstream, static_cast<unsigned int>(FUN_141a94870(geometries) + 1));
            FUN_1417c5950(m_outstream, 0x19);
            sendGeometryData(geometries);
        }
    }

    bool ok = (m_outstream != 0) && (m_outstream->isOk().m_bool != 0);

    LeaveCriticalSection(m_outstreamLock);

    return hkResult(ok ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace f4m_141a93d80

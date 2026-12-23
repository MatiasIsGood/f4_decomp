// src/f4staging/f4blk_142460000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1424654c0
namespace f4m_1424654c0 {
// The writer object with its write-function slot.  src: reasoned name
struct Object
{
    uint8_t pad000[0x120];
    void  (*field120)(Object* self);   // +0x120
};

// Reports a fatal writer error.  src: reasoned name
extern "C" __declspec(noreturn) void FUN_14245fc40(Object* self, const char* message);

// Calls the object's write function, or reports a missing one.  src: reasoned name
void FUN_1424654c0(Object* self)
{
    void (*fn)(Object*) = self->field120;
    if (fn != NULL)
        fn(self);
    else
        FUN_14245fc40(self, "Call to NULL write function");
}
}   // namespace f4m_1424654c0

// @f4 0x142465540
namespace f4m_142465540 {
struct Tag {};

struct Object {
    uint8_t pad[0x2a0];
    void (*func)();
};

void FUN_142465540(Object* obj, Tag)
{
    if (obj->func != 0)
    {
        obj->func();
    }
}
}   // namespace f4m_142465540

// @f4 0x142465560
namespace f4m_142465560 {
// The object holding the stream.  src: reasoned name
struct Object
{
    uint8_t pad000[0x130];
    void*   field130;   // +0x130
};

// An unused by-value argument carried by the wrapper.  src: reasoned name
struct Arg2
{
    uint8_t a;   // +0x00
};

// The C runtime flush.  src: symbol
extern "C" int fflush(void* stream);

// Flushes the object's stream.  src: reasoned name
void FUN_142465560(Object* self, Arg2 arg2)
{
    if (self == NULL)
        return;
    fflush(self->field130);
}
}   // namespace f4m_142465560

// @f4 0x142465580
namespace f4m_142465580 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142465580 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1424654f0[];
extern uint8_t DAT_142465560[];
extern uint8_t DAT_14302ae60[];
void FUN_14245f8e0(uint8_t*, uint8_t*);

void FUN_142465580(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, Tag)
{
    uint64_t t0;
    if (((uint64_t)a0 != (uint64_t)0)) {
        *(uint64_t*)(a0 + 0x130) = a1;
        *(uint64_t*)(a0 + 0x120) = ((a2 != (uint64_t)0) ? a2 : (uint64_t)DAT_1424654f0);
        t0 = *(uint64_t*)(a0 + 0x128);
        *(uint64_t*)(a0 + 0x2a0) = ((a3 != (uint64_t)0) ? a3 : (uint64_t)DAT_142465560);
        if ((t0 != (uint64_t)0)) {
            *(uint64_t*)(a0 + 0x128) = (uint64_t)0;
            FUN_14245f8e0(a0, DAT_14302ae60);
        }
    }
}
}   // namespace f4m_142465580

// @f4 0x1424655e0
namespace f4m_1424655e0 {
extern "C" __declspec(noreturn) void FUN_14245fc40(void* self, const char* message);

// src: reasoned name
struct Self;

typedef int (*ReadFunc)(Self* self, void* buffer, uint32_t size, uint32_t offset);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap000[0x128];
    ReadFunc m_pReadFunction;  // 0x128
};

// src: reasoned name — calls the installed read function.
int FUN_1424655e0(Self* self, void* buffer, uint32_t size, uint32_t offset)
{
    if (!self->m_pReadFunction)
    {
        FUN_14245fc40(self, "Call to NULL read function");
        __debugbreak();
    }

    return self->m_pReadFunction(self, buffer, size, offset);
}
}   // namespace f4m_1424655e0

// @f4 0x142465610
namespace f4m_142465610 {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130;
};

extern "C" size_t __cdecl fread(void*, size_t, size_t, void*);
void FUN_14245fc40(Object*, const char*);
extern char DAT_14302aec8[];

void FUN_142465610(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != 0)
    {
        if (fread(apArg2, 1, (size_t)apArg3, apArg1->m130) != (size_t)apArg3)
        {
            FUN_14245fc40(apArg1, DAT_14302aec8);
            __debugbreak();
        }
    }
}
}   // namespace f4m_142465610

// @f4 0x142465660
namespace f4m_142465660 {
uint64_t FUN_14245f8e0(uint64_t, uint64_t);

extern unsigned char DAT_142465610[];
extern unsigned char DAT_14302ae60[];

void FUN_142465660(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        *reinterpret_cast<uint64_t*>(arg1 + 0x130) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x128) = (arg3 != 0) ? arg3 : reinterpret_cast<uintptr_t>(DAT_142465610);
        if (!(value271 == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x120) = 0;
            FUN_14245f8e0(arg1, reinterpret_cast<uintptr_t>(DAT_14302ae60));
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x2a0) = 0;
    }
}
}   // namespace f4m_142465660

// @f4 0x1424656c0
namespace f4m_1424656c0 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

uint32_t FUN_1424656c0(Object* object, const Object* other, uint32_t mask)
{
    if (object == nullptr || other == nullptr)
        return 0;
    return other->value & mask;
}
}   // namespace f4m_1424656c0

// @f4 0x1424656e0
namespace f4m_1424656e0 {
struct Object
{
    uint8_t unknown000[0x10];
    void* result;
};

void* FUN_1424656e0(Object* object, Object* source)
{
    if (object != nullptr)
    {
        if (source != nullptr)
        {
            return source->result;
        }
    }
    return nullptr;
}
}   // namespace f4m_1424656e0

// @f4 0x142465700
namespace f4m_142465700 {
struct Source
{
    uint8_t unknown000[0x130];
    void* unknown130;
};

void* FUN_142465700(void* object, Source* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown130;
    return nullptr;
}
}   // namespace f4m_142465700

// @f4 0x142465720
namespace f4m_142465720 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};



unsigned int FUN_142465720(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return apArg1->u0;
	}
	}
	return 0;
}
}   // namespace f4m_142465720

// @f4 0x142465730
namespace f4m_142465730 {
struct Owner;
struct Record {
    uint32_t unk00;
    uint32_t value;
};

// Returns record's value when both owner and record are present, else 0.
uint32_t FUN_142465730(const Owner* owner, const Record* record) {
    if (owner && record) {
        return record->value;
    }
    return 0;
}
}   // namespace f4m_142465730

// @f4 0x142465750
namespace f4m_142465750 {
struct Object
{
    uint8_t unknown000[0x24];
    bool unknown024;
};

bool FUN_142465750(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown024;
    return false;
}
}   // namespace f4m_142465750

// @f4 0x142465770
namespace f4m_142465770 {
struct Object
{
    uint8_t unknown000[0x25];
    uint8_t unknown025;
};

uint8_t FUN_142465770(void* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown025;
    return 0;
}
}   // namespace f4m_142465770

// @f4 0x142465790
namespace f4m_142465790 {
struct Data
{
    uint8_t unknown000[0x27];
    uint8_t unknown027;
};

uint8_t FUN_142465790(void* object, Data* data)
{
    if (object != nullptr && data != nullptr)
        return data->unknown027;
    return 0;
}
}   // namespace f4m_142465790

// @f4 0x1424657b0
namespace f4m_1424657b0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint8_t unknown028;
};

uint8_t FUN_1424657b0(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown028;
    return 0;
}
}   // namespace f4m_1424657b0

// @f4 0x1424657d0
namespace f4m_1424657d0 {
struct Arg1;

struct Arg1
{
	char pad00[0x26];
	unsigned char u26;
};



unsigned char FUN_1424657d0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return (unsigned char)apArg1->u26;
	}
	}
	return 0;
}
}   // namespace f4m_1424657d0

// @f4 0x1424657f0
namespace f4m_1424657f0 {
uint32_t FUN_1424657f0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x88);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1424657f0

// @f4 0x142465820
namespace f4m_142465820 {
uint32_t FUN_142465820(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8c);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142465820

// @f4 0x142465850
namespace f4m_142465850 {
int FUN_142465850(int64_t argument1,int64_t argument2)



{

  int value1;

  

  if ((((argument1 == 0) || (argument2 == 0)) || ((*(uint8_t *)(argument2 + 8) & 0x80) == 0)) ||

     ((*(char *)(argument2 + 0x90) != '\x01' ||

      (value1 = *(int *)(argument2 + 0x88), value1 != *(int *)(argument2 + 0x8c))))) {

    value1 = 0;

  }

  return value1;

}
}   // namespace f4m_142465850

// @f4 0x1424658c0
namespace f4m_1424658c0 {
struct Arg1;
struct Local8;

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7f];
	unsigned int u88;
	unsigned int u8c;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int FUN_14245a270(void*, unsigned int, unsigned int, unsigned int);

unsigned int FUN_1424658c0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local8 kLocal8;
	if (auiArg0)
	{
	if (apArg1)
	{
	if ((apArg1->u8 & 0x80))
	{
	unsigned int v0 = apArg1->u88;
	if (v0)
	{
	unsigned int v1 = apArg1->u8c;
	if (v1)
	{
	if (v0 <= 0x7fffffff)
	{
	if (v1 <= 0x7fffffff)
	{
	unsigned int r0 = FUN_14245a270(&kLocal8, v1, 0x186a0, v0);
	if ((unsigned int)r0)
	{
	return kLocal8.u0;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1424658c0

// @f4 0x1424659e0
namespace f4m_1424659e0 {
extern "C" int FUN_14245a270(uint32_t* out, uint32_t value, int a3, int a4);

uint32_t FUN_1424659e0(uint32_t arg) {
    uint32_t out;
    if (arg > 0x7fffffffu || !FUN_14245a270(&out, arg, 0x7f, 0x1388))
        return 0;
    return out;
}
}   // namespace f4m_1424659e0

// @f4 0x142465a20
namespace f4m_142465a20 {
int FUN_14245a270(__int64, int, int, int);

int FUN_142465a20(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)((char*)obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)((char*)obj + 0x90) != 1) goto done;
    value2 = *(int*)((char*)obj + 0x88);
    if (value2 != *(int*)((char*)obj + 0x8c)) goto done;
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)FUN_14245a270((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}
}   // namespace f4m_142465a20

// @f4 0x142465a80
namespace f4m_142465a80 {
// src: reasoned name (resolves a form value from its runtime state).

extern "C" int32_t FUN_14245a270(int32_t* result, uint32_t valueId, int32_t minValue,
                                 int32_t maxValue);

struct FormState
{
    uint8_t m_auPad00[0x08];
    uint8_t m_uFlags08;                    // 0x08
    uint8_t m_auPad09[0x88 - 0x09];
    uint32_t m_uValueId88;                 // 0x88
    uint8_t m_auPad8c[0x90 - 0x8c];
    uint8_t m_uMode90;                     // 0x90
};

int32_t FUN_142465a80(void* owner, FormState* state)
{
    int32_t value;
    if (owner != 0 && state != 0 && (state->m_uFlags08 & 0x80) != 0 &&
        state->m_uMode90 == 1)
    {
        uint32_t valueId = state->m_uValueId88;
        if (valueId > 0x7fffffff)
            return 0;
        if (!FUN_14245a270(&value, valueId, 0x7f, 0x1388))
            goto fail;
    }
    else
    {
        if (!FUN_14245a270(&value, 0, 0x7f, 0x1388))
            goto fail;
    }
    return value;

fail:
    return 0;
}
}   // namespace f4m_142465a80

// @f4 0x142465ae0
namespace f4m_142465ae0 {
int FUN_14245a270(__int64, int, int, int);

int FUN_142465ae0(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)((char*)obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)((char*)obj + 0x90) != 1) goto done;
    value2 = *(int*)((char*)obj + 0x8c);
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)FUN_14245a270((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}
}   // namespace f4m_142465ae0

// src/f4staging/f4blk_141320000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141322000
namespace f4m_141322000 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    Object2* m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    Object4* m10;
    Object5* m18;
    Object6* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    int m0;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj20
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_140cf8360(void*);
void FUN_141324da0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426ebfa0(void*);
void FUN_1426ed160(void*);
int FUN_1426ed210(void*);

void FUN_141322000(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    Object2* table;
    int count;
    Object3* cur;
    int value;
    void* obj;
    int refs;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    void* value6;
    void* value7;
    table = apArg1->m20;
    if (table != 0)
    {
        count = apArg1->m4;
        if (count != 0)
        {
            cur = (Object3*)&table->m18;
            do
            {
                count = count - 1;
                if (((Object3*)((uint8_t*)cur - 0x10))->m20 != 0)
                {
                    tmp.m0 = ((Object3*)((uint8_t*)cur - 0x10))->m0;
                    if (tmp.m0 == 1)
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                        if (obj != 0)
                        {
                            FUN_1426ed160(obj);
                        }
                        value2 = ((Object3*)((uint8_t*)cur - 0x10))->m10;
                        (&tmp2.m0)[0] = value2;
                        if (value2 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object4*)value2)->m0);
                        }
                        value3 = ((Object3*)((uint8_t*)cur - 0x10))->m18;
                        (&tmp2.m8)[0] = value3;
                        if (value3 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object5*)value3)->m0);
                        }
                    }
                    else
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                    }
                    FUN_141324da0(&tmp);
                    if (tmp.m0 == 1)
                    {
                        FUN_140cf8360(&tmp2);
                        value4 = tmp.m8;
                        if (value4 != 0)
                        {
                            refs = FUN_1426ed210(value4);
                            if (refs == 0)
                            {
                                FUN_1426ebfa0(value4);
                                if (DAT_1438cce00 != 2)
                                {
                                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                }
                                FUN_141b0f2e0(DAT_1438cc980, value4, 0);
                            }
                        }
                    }
                    (&((Object3*)((uint8_t*)cur - 0x10))->m20)[0] = 0;
                    if (((Object3*)((uint8_t*)cur - 0x10))->m0 == 1)
                    {
                        FUN_140cf8360(cur);
                        value5 = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        if (value5 != 0)
                        {
                            refs = FUN_1426ed210(value5);
                            if (refs == 0)
                            {
                                FUN_1426ebfa0(value5);
                                if (DAT_1438cce00 != 2)
                                {
                                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                }
                                FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                            }
                        }
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x30);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            value6 = apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                value7 = apArg1->m20;
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                value6 = value7;
            }
            FUN_141b0f2e0(DAT_1438cc980, value6, 0);
            (&apArg1->m4)[0] = 0;
            (&apArg1->m20)[0] = 0;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    value = apArg1->m4;
    (&apArg1->m8)[0] = value;
    (&apArg1->mc)[0] = value;
}
}   // namespace f4m_141322000

// @f4 0x1413221d0
namespace f4m_1413221d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dfc8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413221d0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dfc8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413221d0

// @f4 0x141322250
namespace f4m_141322250 {
struct ScriptMachine;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_142d8dce0[];

void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
void FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void FUN_141322250(const char* message, uint32_t severity);
};

void ScriptMachine::FUN_141322250(const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.message = message;
    error.dispatch = DAT_142d8dce0;
    FUN_141b41ca0(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, severity);
    FUN_141b41e60(&error.cachedText);
    FUN_14270a140(&error);
}
}   // namespace f4m_141322250

// @f4 0x1413222d0
namespace f4m_1413222d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdb0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413222d0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fdb0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413222d0

// @f4 0x141322350
namespace f4m_141322350 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fd98;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141322350(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fd98;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141322350

// @f4 0x1413223d0
namespace f4m_1413223d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdf8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413223d0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fdf8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413223d0

// @f4 0x141322450
namespace f4m_141322450 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fe10;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141322450(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fe10;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141322450

// @f4 0x1413224d0
namespace f4m_1413224d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fd80;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413224d0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fd80;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413224d0

// @f4 0x141322550
namespace f4m_141322550 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fde0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141322550(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fde0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141322550

// @f4 0x1413225d0
namespace f4m_1413225d0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8fdc8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413225d0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8fdc8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413225d0

// @f4 0x141322650
namespace f4m_141322650 {
struct ScriptMachine;
struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const DAT_142d8fe28[];

void FUN_14270a120(CachedErrorMessage* error);
void FUN_14270a140(CachedErrorMessage* error);
void FUN_141b41ca0(FixedString* text);
void FUN_141b41e60(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void FUN_141322650(const char* message, uint32_t severity);
};

void ScriptMachine::FUN_141322650(const char* message, uint32_t severity)
{
    CachedErrorMessage error;
    FUN_14270a120(&error);
    error.message = message;
    error.dispatch = DAT_142d8fe28;
    FUN_141b41ca0(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, severity);
    FUN_141b41e60(&error.cachedText);
    FUN_14270a140(&error);
}
}   // namespace f4m_141322650

// @f4 0x1413226d0
namespace f4m_1413226d0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo: the raw type word, 8 bytes)
class TypeInfo
{
public:
    enum RawType
    {
        kNone
    };

    TypeInfo()
    {
        uiRaw = 0;
        eRawType = kNone;
    }

    union
    {
        unsigned __int64 uiRaw;
        RawType eRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable: type + 8-byte value, copied through the private Assign 0x1426f0fb0)
class Variable
{
public:
    Variable(const Variable& arVariable)
    {
        uiValue = 0;
        Assign(arVariable);
    }
    Variable& operator=(const Variable& arVariable)
    {
        Assign(arVariable);
        return *this;
    }

private:
    void Assign(const Variable& arVariable) throw();   // Q14: declared nothrow (see BSFixedString)

    TypeInfo varType;          // 0x00
    unsigned __int64 uiValue;  // 0x08
};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8>
    StringVariableMapTraits_t;
typedef BSTScatterTableKernel<StringVariableMapTraits_t> StringVariableMapKernel_t;

// src: PC_PDB_2019 0x1413226d0
template bool StringVariableMapKernel_t::SetAt<StringVariableMapKernel_t::NoOpPreviousValueFunctor>(
    StringVariableMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringVariableMapKernel_t::Key& aKey, const StringVariableMapKernel_t::Value& aValue,
    StringVariableMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_1413226d0

// @f4 0x141322850
namespace f4m_141322850 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct ValueT {
    char data[32];
    ValueT& FUN_141323f50(const ValueT& arOther);
};
struct HandleEntry {
    unsigned __int64 key;
    ValueT value;
    HandleEntry* next;
    void FUN_141323150(HandleEntry* apNext, const unsigned __int64& aKey, const ValueT& aValue);
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* FUN_1413258b0(HandleEntry* apEntries);
    bool FUN_141322850(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141322850
bool HandleKernel::FUN_141322850(HandleEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->FUN_141323150(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value.FUN_141323f50(aValue);
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = FUN_1413258b0(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->key, 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->FUN_141323150(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->FUN_141323150(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141322850

// @f4 0x1413229d0
namespace f4m_1413229d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141325da0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1413226d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1413229d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1413226d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141325da0(table);
    }
}
}   // namespace f4m_1413229d0

// @f4 0x141322a60
namespace f4m_141322a60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141325e70(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141322850(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141322a60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141322850(table, table->entries, keyHash, key, value, extra)) {
        FUN_141325e70(table);
    }
}
}   // namespace f4m_141322a60

// @f4 0x141322b10
namespace f4m_141322b10 {
void FUN_141b10d00(void* apThis);

void** FUN_141322b10(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141322b10

// @f4 0x141322b40
namespace f4m_141322b40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::MergedBoundScript>: a BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>.
class BSScript_MergedBoundScriptScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapArray* BSScript_MergedBoundScriptScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace f4m_141322b40

// @f4 0x141322bb0
namespace f4m_141322bb0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141322bb0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141322bb0

// @f4 0x141322be0
namespace f4m_141322be0 {
// The allocator constructor of 0x141b10d00 is not declared in the shared headers yet.
void FUN_141b10d00(BSTArrayHeapAllocator* allocator);

// An array head: the heap block at the end, the heap block and element count of
// the array it belongs to in front of it.
// src: reasoned name
struct ArrayHead {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase countBase;
    uint32_t gap;
    BSTArrayHeapAllocator block;
};

ArrayHead* FUN_141322be0(ArrayHead* array) {
    BSTArrayHeapAllocator* block = &array->block;
    memset(&array->allocator, 0, sizeof(array->allocator) + sizeof(array->countBase));
    FUN_141b10d00(block);
    return array;
}
}   // namespace f4m_141322be0

// @f4 0x141322c10
namespace f4m_141322c10 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
class BSScript_MergedBoundScriptScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapBSTArray* BSScript_MergedBoundScriptScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace f4m_141322c10

// @f4 0x141322c80
namespace f4m_141322c80 {
void FUN_141b10d00(void* apThis);

void** FUN_141322c80(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141322c80

// @f4 0x141322d00
namespace f4m_141322d00 {
extern const char DAT_14380e1f8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141322d00(Entry* entry)
{
    entry->field_10 = DAT_14380e1f8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322d00

// @f4 0x141322d60
namespace f4m_141322d60 {
void FUN_141322f20(void* apThis);

void* FUN_141322d60(void* apThis)
{
	FUN_141322f20(apThis);
	return apThis;
}
}   // namespace f4m_141322d60

// @f4 0x141322d80
namespace f4m_141322d80 {
extern const char DAT_14380e1f4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141322d80(Entry* entry)
{
    entry->field_10 = DAT_14380e1f4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322d80

// @f4 0x141322de0
namespace f4m_141322de0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380e1f8;
void FUN_141b0f450(void*,uint32_t*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_141322de0(InitObject* self)
{
    self->vtable = &DAT_14380e1f8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141322de0

// @f4 0x141322e40
namespace f4m_141322e40 {
void FUN_141322f20(void*);

void* FUN_141322e40(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141322f20(ptr);
    return apArg1;
}
}   // namespace f4m_141322e40

// @f4 0x141322e60
namespace f4m_141322e60 {
class HeapManager;
class ScrapHeap;
struct ScatterTableEntry;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern ScatterTableEntry DAT_14380e1f4;

void FUN_141b0f450(HeapManager* manager, int* state);
ScrapHeap* FUN_141b0e470(HeapManager* manager);

struct ScrapScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterTableEntry* sentinel;
    ScrapHeap* heap;
    ScatterTableEntry* entries;
    ScrapScatterTable* FUN_141322e60();
};

// Sets up an empty table whose entries come from the thread's scrap heap.
ScrapScatterTable* ScrapScatterTable::FUN_141322e60()
{
    capacity = 0;
    freeCount = 0;
    freeOffset = 0;
    sentinel = &DAT_14380e1f4;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    heap = FUN_141b0e470(&DAT_1438cc980);
    ScatterTableEntry** slot = &entries;
    *slot = 0;
    return this;
}
}   // namespace f4m_141322e60

// @f4 0x141322ec0
namespace f4m_141322ec0 {
extern const char DAT_14380e1f8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141322ec0(Entry* entry)
{
    entry->field_10 = DAT_14380e1f8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141322ec0

// @f4 0x141322f20
namespace f4m_141322f20 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14380e1f4;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_141630b70 {
    uint64_t payload[3];
    ScrapEntry_141630b70* next;
};

struct ScrapStorage_141630b70 {
    ScrapHeap* heap;
    ScrapEntry_141630b70* entries;

    ScrapStorage_141630b70() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_141322f20 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_141630b70 storage;

    void ClearEntries() {
        ScrapEntry_141630b70* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_141322f20(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_141630b70(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_141322f20::ScrapTable_141322f20(uint32_t initialSize)
    : capacity(CalcPow2Cap_141630b70(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14380e1f4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_141630b70*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_141630b70), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_141322f20

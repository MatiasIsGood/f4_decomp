// src/f4staging/f4blk_140cf0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140cf8020
namespace f4m_140cf8020 {
extern "C" {
    void FUN_141b41e60(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void FUN_140cf8020(TargetObject* self) {
    self->unk_field_0x10 = 0;
    FUN_141b41e60((uint8_t*)self + 0x08);
    FUN_141b41e60(self);
}
}   // namespace f4m_140cf8020

// @f4 0x140cf8170
namespace f4m_140cf8170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1426ff320(char*);
void FUN_141b41e60(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf8170(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1426ff320(value1);
            FUN_141b41e60((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140cf8170

// @f4 0x140cf8220
namespace f4m_140cf8220 {
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140cf8220(void* self)
{
    int32_t count = 7;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x118;
    do {
        p -= 0x20;
        FUN_141b41e60(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_140cf8220

// @f4 0x140cf8270
namespace f4m_140cf8270 {
void FUN_141b159c0(char*);
extern char DAT_142d37cb8[];
extern void* DAT_142c17508;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cf8270(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x700)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x80)) = DAT_142d37cb8;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    reinterpret_cast<void (*)(char*)>(DAT_142c17508)(value1);
    FUN_141b159c0(arg0);
}
}   // namespace f4m_140cf8270

// @f4 0x140cf82b0
namespace f4m_140cf82b0 {
// Runs the cleanup hook, then destroys the owned member at offset 8.
// src: reasoned name (call pattern: a hook on this followed by a destructor on this+8).
extern void FUN_1426ff320();
extern void FUN_141b41e60(void* owned);

struct CleanupOwner {
    uint64_t unk00;
    uint64_t owned08;
};

void FUN_140cf82b0(CleanupOwner* self) {
    FUN_1426ff320();
    FUN_141b41e60(&self->owned08);
}
}   // namespace f4m_140cf82b0

// @f4 0x140cf8300
namespace f4m_140cf8300 {
extern uint64_t DAT_145a73640;
extern __declspec(thread) uint64_t DAT_146a8c8e8;
void FUN_140cf7e00(uint64_t);

void FUN_140cf8300(int64_t argument1)

{
  DAT_146a8c8e8 = 0;
  FUN_140cf7e00((uint64_t)(argument1 + 0x10));
  DAT_145a73640 = 0;
  return;
}
}   // namespace f4m_140cf8300

// @f4 0x140cf8360
namespace f4m_140cf8360 {
// Releasing one reference of the two intrusive reference-counted members of a
// resource object.  The pointed-to object holds a reference count, a string at
// +8 and another sub-object whose destructor is FUN_1426ff320.

extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_1426ff320(void* object);
void FUN_141b0f450(void* manager, uint32_t* state);
}

class BSFixedString {
public:
    ~BSFixedString();
};

struct RefCounted {
    volatile long refCount;
    uint32_t pad;
    BSFixedString name;
};

struct Owner {
    RefCounted* first;
    RefCounted* second;
};

extern "C" long _InterlockedDecrement(volatile long*);

void FUN_140cf8360(Owner* self)
{
    RefCounted* p = self->second;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        FUN_1426ff320(p);
        p->name.~BSFixedString();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
    p = self->first;
    if (p && _InterlockedDecrement(&p->refCount) == 0) {
        FUN_1426ff320(p);
        p->name.~BSFixedString();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
}
}   // namespace f4m_140cf8360

// @f4 0x140cf8470
namespace f4m_140cf8470 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cf8470(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x148));
    if (value1 != 0) {
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x148)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x138));
    if (value5 != 0) {
        int value6 = DAT_1438cce00;
        if (value6 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value5, false);
        *reinterpret_cast<char**>((arg0 + 0x138)) = 0;
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x128));
    if (value9 != 0) {
        int value10 = DAT_1438cce00;
        if (value10 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value9, false);
        *reinterpret_cast<char**>((arg0 + 0x128)) = 0;
    }
}
}   // namespace f4m_140cf8470

// @f4 0x140cf8560
namespace f4m_140cf8560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140cf8560(void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_140cf8560

// @f4 0x140cf85c0
namespace f4m_140cf85c0 {
void FUN_141b41ed0(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140cf85c0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(((arg1 + 0x18) - 0x10));
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = value2;
    char* value3 = *reinterpret_cast<char**>(((arg1 + 0x18) - 0x8));
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x8)) = value3;
    FUN_141b41ed0((arg0 + 0x18), (arg1 + 0x18));
    return arg0;
}
}   // namespace f4m_140cf85c0

// @f4 0x140cf87a0
namespace f4m_140cf87a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cda780(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_140cf87a0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140cda780(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140cf87a0

// @f4 0x140cf8800
namespace f4m_140cf8800 {
void FUN_14037f800(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140cf8800(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    FUN_14037f800(value1);
    return 1;
}
}   // namespace f4m_140cf8800

// @f4 0x140cf8820
namespace f4m_140cf8820 {
void FUN_141b41ed0(void*, void*);

bool FUN_140cf8820(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41ed0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_140cf8820

// @f4 0x140cf8840
namespace f4m_140cf8840 {
extern void* DAT_145a735c8;
extern uint32_t DAT_143789b14;
void FUN_140cf1220(void* manager, uint32_t value);
void FUN_140cf3980(void* a, uint8_t kind);

void FUN_140cf8840(void* a, uint8_t kind)
{
    if (kind == 0)
    {
        FUN_140cf1220(DAT_145a735c8, DAT_143789b14);
    }
    else if (kind == 1)
    {
        FUN_140cf3980(a, kind);
    }
}
}   // namespace f4m_140cf8840

// @f4 0x140cf8870
namespace f4m_140cf8870 {
extern void FUN_140cf3980();

void FUN_140cf8870(const void*, bool enabled)
{
    if (!enabled)
        FUN_140cf3980();
}
}   // namespace f4m_140cf8870

// @f4 0x140cf8880
namespace f4m_140cf8880 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d37cb8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140cf8880(void** self, uint32_t flags) {
    self[208] = nullptr;
    self[0] = DAT_142d37cb8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cf8880

// @f4 0x140cf88e0
namespace f4m_140cf88e0 {
struct BGSSaveLoadThread
{
    struct AsyncRequest;
};

template <class Message>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}
    BSTMessageQueue* FUN_140cf88e0(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

template <>
BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>*
BSTMessageQueue<BGSSaveLoadThread::AsyncRequest>::FUN_140cf88e0(uint32_t flags)
{
    this->BSTMessageQueue::~BSTMessageQueue();
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140cf88e0

// @f4 0x140cf8930
namespace f4m_140cf8930 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140cf8930(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cf8930

// @f4 0x140cf8980
namespace f4m_140cf8980 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140cf8980 {
    void* unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" Cls_140cf8980* FUN_140cf8980(Cls_140cf8980* self, uint32_t flags)
{
    self->unk10 = 0;
    FUN_141b41e60(&self->unk08);
    FUN_141b41e60(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140cf8980

// @f4 0x140cf89f0
namespace f4m_140cf89f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140cf89f0(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cf89f0

// @f4 0x140cf8a60
namespace f4m_140cf8a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140cf8a60(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140cf8a60

// @f4 0x140cf8ad0
namespace f4m_140cf8ad0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cf8ad0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m0->m10;
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            sub->vf1(apArg2);
        }
    }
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
}   // namespace f4m_140cf8ad0

// @f4 0x140cf8b40
namespace f4m_140cf8b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_140cf8b40(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x18);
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
}   // namespace f4m_140cf8b40

// @f4 0x140cf8ba0
namespace f4m_140cf8ba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cda3c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cf8ba0(void* apArg1, int apArg2)
{
    FUN_140cda3c0(apArg1, apArg2);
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
}   // namespace f4m_140cf8ba0

// @f4 0x140cf8c00
namespace f4m_140cf8c00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cda780(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cf8c00(void* apArg1, int apArg2)
{
    FUN_140cda780(apArg1, apArg2);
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
}   // namespace f4m_140cf8c00

// @f4 0x140cf8c60
namespace f4m_140cf8c60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cec800(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cf8c60(void* apArg1, int apArg2)
{
    FUN_140cec800(apArg1, apArg2);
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
}   // namespace f4m_140cf8c60

// @f4 0x140cf8cc0
namespace f4m_140cf8cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x20];
    void* m80; // +0x80
    uint8_t pad88[0x678];
    void* m700; // +0x700
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d37cb8[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_140cf8cc0(Object* apArg1, int apArg2)
{
    apArg1->m700 = 0;
    apArg1->m80 = DAT_142d37cb8;
    CloseHandle(apArg1->m58);
    FUN_141b159c0(apArg1);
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
}   // namespace f4m_140cf8cc0

// @f4 0x140cf8d40
namespace f4m_140cf8d40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1426ff320(void*, int);

void* FUN_140cf8d40(Object* apArg1, int apArg2)
{
    FUN_1426ff320(apArg1, apArg2);
    FUN_141b41e60(&apArg1->m8);
    if ((apArg2 & 1) != 0 && apArg1 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140cf8d40

// @f4 0x140cf8db0
namespace f4m_140cf8db0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) void* DAT_146a8c8e8;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a73640;
void* FUN_140cf7e00(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140cf8db0(Object* apArg1, int apArg2)
{
    DAT_146a8c8e8 = 0;
    FUN_140cf7e00(&apArg1->m10, apArg2);
    DAT_145a73640 = 0;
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
}   // namespace f4m_140cf8db0

// @f4 0x140cf8e40
namespace f4m_140cf8e40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_140cf8e40(unsigned int flags);
};

void* IMessageBoxCallback::FUN_140cf8e40(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140cf8e40

// @f4 0x140cf8e90
namespace f4m_140cf8e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cf8360(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140cf8e90(void* apArg1, int apArg2)
{
    FUN_140cf8360(apArg1, apArg2);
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
}   // namespace f4m_140cf8e90

// @f4 0x140cf8ef0
namespace f4m_140cf8ef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* FUN_140cf8ef0(unsigned int flags);
};

void* IMessageBoxCallback::FUN_140cf8ef0(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140cf8ef0

// @f4 0x140cf8f40
namespace f4m_140cf8f40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace PlayerDifficultySettingChanged {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerDifficultySettingChanged@@@@)
template <>
class BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUPlayerIDUpdater@?A0xa4cb50b8@@; in an anonymous namespace in the original)
struct PlayerIDUpdater : public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual ~PlayerIDUpdater() {}
};

// src: RTTI (slot 0 of PlayerIDUpdater's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerIDUpdater* object, unsigned int flags)
{
    object->PlayerIDUpdater::~PlayerIDUpdater();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140cf8f40

// @f4 0x140cf8fa0
namespace f4m_140cf8fa0 {
extern uint8_t DAT_142c49db8;

struct Tag_140cf8fa0 {};

struct ScrapAllocator_140cf8fa0
{
    uint64_t unk00;              
    void* data;                  
    uint32_t capacity;           
};

struct ValueEntry_140cf8fa0
{
    uint64_t unk00;              
    uint16_t unk08;              
    uint16_t unk0a;              
};

struct ValueArray_140cf8fa0 : ScrapAllocator_140cf8fa0, BSTArrayBase
{
};

struct AllocatorFunctor_140cf8fa0
{
    void** unk00;                                  
    ScrapAllocator_140cf8fa0* allocator;           
};

uint32_t FUN_140cf8fa0(ValueArray_140cf8fa0* array, ValueEntry_140cf8fa0& value, Tag_140cf8fa0)
{
    void** vtable = reinterpret_cast<void**>(&DAT_142c49db8);
    AllocatorFunctor_140cf8fa0 allocator;
    allocator.allocator = array;
    allocator.unk00 = vtable;
    const uint32_t index = array->AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator), array->capacity, sizeof(ValueEntry_140cf8fa0));
    ValueEntry_140cf8fa0* slot = static_cast<ValueEntry_140cf8fa0*>(array->data) + index;
    if (slot != nullptr) {
        slot->unk00 = 0;
        slot->unk08 = value.unk08;
        slot->unk0a = value.unk0a;
        uint64_t saved = value.unk00;
        value.unk00 = 0;
        slot->unk00 = saved;
        value.unk08 = 0;
        value.unk0a = 0;
    }
    return index;
}
}   // namespace f4m_140cf8fa0

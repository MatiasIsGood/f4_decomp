// src/f4staging/f4blk_141120000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14112ddb0
namespace f4m_14112ddb0 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14112ddb0_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14112ddb0_Ref* __fastcall FUN_141123d60(void* mem, void* a, void* b);

struct _14112ddb0_Ptr {
    _14112ddb0_Ref* p;
    void operator=(_14112ddb0_Ref* rhs) {
        _14112ddb0_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14112ddb0_Obj {
    _14112ddb0_Ptr ptr;
    uint8_t pad8[0x30];
    uint8_t end40[8];

    // src: reasoned name
    _14112ddb0_Ref* __fastcall InitPtr();
};

_14112ddb0_Ref* __fastcall _14112ddb0_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1f0, 0, false);
    _14112ddb0_Ref* res = mem ? FUN_141123d60(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14112ddb0

// @f4 0x14112de40
namespace f4m_14112de40 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14112de40_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14112de40_Ref* __fastcall FUN_141123e90(void* mem, void* a, void* b);

struct _14112de40_Ptr {
    _14112de40_Ref* p;
    void operator=(_14112de40_Ref* rhs) {
        _14112de40_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _14112de40_Obj {
    _14112de40_Ptr ptr;
    uint8_t pad8[0x38];
    uint8_t end40[8];

    // src: reasoned name
    _14112de40_Ref* __fastcall InitPtr();
};

_14112de40_Ref* __fastcall _14112de40_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1f8, 0, false);
    _14112de40_Ref* res = mem ? FUN_141123e90(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14112de40

// @f4 0x14112ded0
namespace f4m_14112ded0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (a reference-counted job object, deleting destructor in slot 0)
struct Job_14112ded0
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

Job_14112ded0* FUN_141123ff0(void* memory, void* settings, void* target); // constructs the job in place

// src: reasoned
struct Owner_14112ded0
{
    Job_14112ded0* FUN_14112ded0();

    Job_14112ded0* job;          // 0x00
    uint8_t        settings[0x28]; // 0x08
    uint8_t        target[0x10];   // 0x30
};

// Creates a new job from the owner's settings, makes it the current job and returns it.
Job_14112ded0* Owner_14112ded0::FUN_14112ded0()
{
    void* memory = FUN_141b0efd0(&MemoryManager::GetSingleton(), 0x1A8, 0, false);
    Job_14112ded0* created = memory ? FUN_141123ff0(memory, settings, target) : NULL;
    Job_14112ded0* old = job;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        job = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
    return job;
}
}   // namespace f4m_14112ded0

// @f4 0x14112df60
namespace f4m_14112df60 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14112ddb0(void*);

void FUN_14112df60(Object* apArg1)
{
    FUN_14112ddb0(&apArg1->m110);
}
}   // namespace f4m_14112df60

// @f4 0x14112df70
namespace f4m_14112df70 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14112de40(void*);

void FUN_14112df70(Object* apArg1)
{
    FUN_14112de40(&apArg1->m110);
}
}   // namespace f4m_14112df70

// @f4 0x14112df80
namespace f4m_14112df80 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14112ded0(void*);

void FUN_14112df80(Object* apArg1)
{
    FUN_14112ded0(&apArg1->md0);
}
}   // namespace f4m_14112df80

// @f4 0x14112df90
namespace f4m_14112df90 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14112ddb0(void*);

void FUN_14112df90(Object* apArg1)
{
    FUN_14112ddb0(&apArg1->md8);
}
}   // namespace f4m_14112df90

// @f4 0x14112dfa0
namespace f4m_14112dfa0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14112de40(void*);

void FUN_14112dfa0(Object* apArg1)
{
    FUN_14112de40(&apArg1->md8);
}
}   // namespace f4m_14112dfa0

// @f4 0x14112dfb0
namespace f4m_14112dfb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14112ded0(void*);

void FUN_14112dfb0(Object* apArg1)
{
    FUN_14112ded0(&apArg1->m98);
}
}   // namespace f4m_14112dfb0

// @f4 0x14112dfc0
namespace f4m_14112dfc0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14112ddb0(void*);

void FUN_14112dfc0(Object* apArg1)
{
    FUN_14112ddb0(&apArg1->mb8);
}
}   // namespace f4m_14112dfc0

// @f4 0x14112dfd0
namespace f4m_14112dfd0 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14112de40(void*);

void FUN_14112dfd0(Object* apArg1)
{
    FUN_14112de40(&apArg1->mb8);
}
}   // namespace f4m_14112dfd0

// @f4 0x14112dfe0
namespace f4m_14112dfe0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14112ded0(void*);

void FUN_14112dfe0(Object* apArg1)
{
    FUN_14112ded0(&apArg1->m78);
}
}   // namespace f4m_14112dfe0

// @f4 0x14112dff0
namespace f4m_14112dff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14112ddb0(void*);

void FUN_14112dff0(Object* apArg1)
{
    FUN_14112ddb0(&apArg1->m80);
}
}   // namespace f4m_14112dff0

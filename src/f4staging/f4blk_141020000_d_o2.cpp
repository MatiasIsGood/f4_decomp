// src/f4staging/f4blk_141020000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14102d180
namespace f4m_14102d180 {
// A heap-allocated array: the block, its capacity, then the element count.
struct UnkArray : BSTArrayHeapAllocator
{
    uint32_t size; // 10
};

// The reference-counted object held at +A0: the deleting destructor is the first
// virtual function, the count sits at +0x80.
class UnkRefObject
{
public:
    virtual void DeleteThis(int32_t flag);

    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    uint64_t unk58; // 58
    uint64_t unk60; // 60
    uint64_t unk68; // 68
    uint64_t unk70; // 70
    uint64_t unk78; // 78

    volatile long refCount; // 80
};

// The bits of a float seen as a 32-bit value.
union FloatBits
{
    float value;
    uint32_t bits;
};

extern float DAT_142c4b1f4;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// The state cleared here: an owned reference object, the angle and speed values
// that go back to their defaults, and two waypoint arrays.
struct UnkProcedureState
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    uint64_t unk58; // 58
    uint64_t unk60; // 60
    uint64_t unk68; // 68
    uint64_t unk70; // 70
    uint64_t unk78; // 78
    uint64_t unk80; // 80
    uint64_t unk88; // 88
    uint64_t unk90; // 90

    uint32_t unk98;            // 98
    uint32_t unk9C;            // 9C
    UnkRefObject* unkA0;       // A0
    float unkA8;               // A8
    float unkAC;               // AC
    float unkB0;               // B0
    float unkB4;               // B4
    uint32_t unkB8;            // B8
    uint32_t unkBC;            // BC
    float unkC0;               // C0
    float unkC4;               // C4
    float unkC8;               // C8
    uint32_t unkCC;            // CC
    uint64_t unkD0;            // D0
    uint32_t unkD8;            // D8
    uint32_t unkDC;            // DC
    UnkArray unkE0;            // E0
    UnkArray unkF8;            // F8
};

void FUN_14102d180(UnkProcedureState* state)
{
    UnkRefObject* owner = state->unkA0;
    if (owner)
    {
        state->unkA0 = 0;
        if (_InterlockedDecrement(&owner->refCount) == 0)
            owner->DeleteThis(1);
    }

    FloatBits speed;
    speed.value = DAT_142c4b1f4;
    state->unkB8 = speed.bits;

    state->unkA8 = -3.402823466e+38F;
    state->unkAC = -3.402823466e+38F;
    state->unkB0 = -3.402823466e+38F;
    state->unkB4 = -3.402823466e+38F;
    state->unk98 = 0;
    state->unkD8 = 0;
    state->unkC0 = DAT_145c08da0;
    state->unkC4 = DAT_145c08da4;
    state->unkC8 = DAT_145c08da8;
    state->unkD0 = 0;

    UnkArray* first = &state->unkE0;
    if (first->data)
    {
        first->Deallocate();
        first->size = 0;
    }
    UnkArray* second = &state->unkF8;
    if (second->data)
    {
        second->Deallocate();
        second->size = 0;
    }
}
}   // namespace f4m_14102d180

// @f4 0x14102d290
namespace f4m_14102d290 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_1400229c0(Handle* handle, Target* target);

// An object holding a handle at +0xbc.  src: reasoned name
struct HandleHolder {
    char unknown000[0xbc];
    Handle handle;

    void FUN_14102d290(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FUN_14102d290(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_1400229c0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_14102d290

// @f4 0x14102dd70
namespace f4m_14102dd70 {
struct RefCounted_14102dd70 {
    virtual void unk00() {}
    virtual void unk08() {}
    long refCount;                 
};

struct CountedObject_14102dd70 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    RefCounted_14102dd70 ref;      
};

struct Object_14102dd70 {
    uint32_t first;                
    uint32_t second;               
    uint32_t unk08;                
};

struct Owner_14102dd70 {
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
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
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unka0;                
    uint64_t unka8;                
    uint64_t unkb0;                
    uint64_t unkb8;                
    uint64_t unkc0;                
    uint64_t unkc8;                
    uint64_t unkd0;                
    uint64_t unkd8;                
    uint64_t unke0;                
    uint64_t unke8;                
    uint64_t unkf0;                
    Object_14102dd70* pairs;         
    uint64_t unk100;               
    uint32_t count;                
};

void FUN_14000ab60(uint32_t* handle, CountedObject_14102dd70** result);

static inline void releaseRef_14102dd70(CountedObject_14102dd70* object)
{
    if (object == 0)
        return;
    RefCounted_14102dd70* ref = &object->ref;
    if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
        ref->unk08();
}

Object_14102dd70* FUN_14102dd70(Owner_14102dd70* owner, CountedObject_14102dd70* target)
{
    for (uint32_t i = 0; i < owner->count; ++i)
    {
        Object_14102dd70* pair = &owner->pairs[i];
        CountedObject_14102dd70* first = 0;
        FUN_14000ab60(&pair->first, &first);
        CountedObject_14102dd70* second = 0;
        FUN_14000ab60(&pair->second, &second);
        if (first == target || second == target)
        {
            releaseRef_14102dd70(second);
            releaseRef_14102dd70(first);
            return pair;
        }
        releaseRef_14102dd70(second);
        releaseRef_14102dd70(first);
    }
    return 0;
}
}   // namespace f4m_14102dd70

// @f4 0x14102deb0
namespace f4m_14102deb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*, int);
Object* FUN_14047fc20(void*);
void* FUN_14102dd70(void*, void*);
void* FUN_141033190(void*, void*, void*);

void FUN_14102deb0(Object3* apArg1, void* apArg2)
{
    Object2* tmp;
    int tmp2;
    void* tmp3;
    void* result = FUN_14102dd70(apArg1, apArg2);
    if (result == 0)
    {
        Object* result2 = (Object*)FUN_14047fc20(apArg2);
        int value3 = result2->m8;
        tmp = 0;
        tmp2 = value3;
        FUN_14000ac90(&tmp2, &tmp, value3);
        if (tmp != 0)
        {
            _InterlockedIncrement((long*)&tmp->m28);
        }
        tmp3 = tmp;
        Object4* value5 = (Object4*)tmp;
        FUN_141033190(&apArg1->mf8, apArg2, &tmp3);
        if (value5 != 0)
        {
            Object5* sub = (Object5*)&value5->m20;
            long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace f4m_14102deb0

// @f4 0x14102df60
namespace f4m_14102df60 {
struct FlagHolder
{
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char flag;
};

FlagHolder* FUN_14102dd70();

void FUN_14102df60()
{
    FlagHolder* holder = FUN_14102dd70();
    if (holder)
        holder->flag = 1;
}
}   // namespace f4m_14102df60

// @f4 0x14102df80
namespace f4m_14102df80 {
struct UnkStruct_14102dd70 {
    uint8_t unk00[0x08];
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" UnkStruct_14102dd70* FUN_14102dd70();

void FUN_14102df80()
{
    UnkStruct_14102dd70* ptr = FUN_14102dd70();

    if (ptr != nullptr)
    {
        ptr->unk08++;
        ptr->unk0a = 0;
    }
}
}   // namespace f4m_14102df80

// @f4 0x14102dfa0
namespace f4m_14102dfa0 {
// The object returned by the lookup.  src: reasoned name
struct LookupResult {
    char pad00[0x0a];
    uint8_t flag;   // +0x0a
};

LookupResult* FUN_14102dd70(void* self, void* arg);

// Marks the looked-up object.  src: reasoned name
void FUN_14102dfa0(void* self, void* arg)
{
    LookupResult* result = FUN_14102dd70(self, arg);
    if (result != NULL)
        result->flag = 1;
}
}   // namespace f4m_14102dfa0

// @f4 0x14102dfc0
namespace f4m_14102dfc0 {
struct FUN_14102dfc0_Entry
{
    uint8_t unk00[0xa];
    bool    active; // 0x0a
};

FUN_14102dfc0_Entry* FUN_14102dd70(void* key);

// Reasoned: clears the active flag of the entry for the key, if there is one.
void FUN_14102dfc0(void* key)
{
    FUN_14102dfc0_Entry* entry = FUN_14102dd70(key);
    if (entry)
        entry->active = false;
}
}   // namespace f4m_14102dfc0

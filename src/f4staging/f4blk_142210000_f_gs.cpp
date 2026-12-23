// src/f4staging/f4blk_142210000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14221f0a0
namespace f4m_14221f0a0 {
struct ReleaseRecord14221F0A0
{
    uint32_t flags;          
    uint32_t unk04;          
    uint64_t unk08;          
    uint8_t unk10[0x10];     
};

struct TargetObject14221F0A0
{
    uint8_t unk000[0x308];   
    void* target;            
};

struct OwnerObject14221F0A0
{
    uint8_t unk000[0x80];    
    TargetObject14221F0A0* target; 
};

struct FunctionContext14221F0A0
{
    uint8_t unk000[0x28];    
    OwnerObject14221F0A0* owner; 
};

void FUN_142065bd0(ReleaseRecord14221F0A0* records, void* source);
void FUN_1420dbef0(void* object, uint64_t* result, void* target, uint32_t count, ReleaseRecord14221F0A0* records);
void FUN_1420c6b30(ReleaseRecord14221F0A0* record);
void FUN_1420c6890(ReleaseRecord14221F0A0* record);

uint64_t* FUN_14221f0a0(FunctionContext14221F0A0* context, uint64_t* result, void* source, bool flag, bool extra)
{
    *result = 0;

    ReleaseRecord14221F0A0 records[3];
    FUN_142065bd0(records, source);

    uint8_t extraByte = extra;
    records[1].flags = 1;
    records[2].unk10[0] = extraByte;
    OwnerObject14221F0A0* owner = context->owner;
    records[1].unk08 = 0;
    records[1].unk10[0] = flag;
    records[2].flags = 1;
    records[2].unk08 = 0;

    TargetObject14221F0A0* targetObject = owner->target;
    FUN_1420dbef0(targetObject, result, targetObject->target, 3, records);

    ReleaseRecord14221F0A0* record = records + 3;
    for (int index = 2; index >= 0; --index)
    {
        --record;
        uint32_t flags = record->flags;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            uint8_t shifted = (uint8_t)(flags >> 9);
            if ((shifted & 1) != 0)
                FUN_1420c6b30(record);
            else
                FUN_1420c6890(record);
        }
    }

    return result;
}
}   // namespace f4m_14221f0a0

// @f4 0x14221fe80
namespace f4m_14221fe80 {
struct VM;
struct Traits;
struct EventDispatcher;

void FUN_142065bd0(void*, void*) throw();
void FUN_1420c6890(void*) throw();
extern "C" void FUN_1420c6b30(void*) throw();

struct Value
{
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint8_t VBool;
    uint8_t pad11[7];
    void* Obj;

    Value(void* type) throw()
    {
        FUN_142065bd0(this, type);
    }
    Value(bool v) throw()
    {
        Flags = 1;
        Bonus = 0;
        VBool = v;
    }
    inline void Release()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (((uint8_t)(Flags >> 9) & 1) != 0)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

bool FUN_1420dbef0(void*, void*, void*, uint32_t, const Value*) throw();

struct VM
{
    uint8_t pad0[0x360];
    void* ProgressEventTraits;
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* pVM;
};

struct EventDispatcher
{
    uint8_t pad0[0x28];
    Traits* pTraits;
    void* FUN_14221fe80(void** result, void* type);
};

void* EventDispatcher::FUN_14221fe80(void** result, void* type)
{
    VM* vm = pTraits->pVM;
    *result = 0;
    Value params[3] = {
        Value(type),
        Value(false),
        Value(false)
    };
    FUN_1420dbef0(vm, result, vm->ProgressEventTraits, 3, params);
    Value* p = params + 3;
    int i = 2;
    do
    {
        --p;
        p->Release();
        --i;
    } while (i >= 0);
    return result;
}
}   // namespace f4m_14221fe80

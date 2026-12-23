// src/f4staging/f4blk_140660000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140660010
namespace f4m_140660010 {
struct InstanceData_140660010
{
    virtual void unk00(uint32_t flags) = 0;     
    long refCount;                              
    uint8_t unk0c[0xfc];                        
    int32_t unk108;                             
};

struct Object_140660010
{
    uint8_t unk00[0x1a];                        
    uint8_t formType;                           
    uint8_t unk1b[0x285];                       
    int32_t unk2a0;                             
};

struct Object3_140660010;

void FUN_1402f7bf0(Object3_140660010* dest, const Object3_140660010* src);
void FUN_1402f7b50(Object3_140660010* dest, Object_140660010* form, InstanceData_140660010* data);

struct Object3_140660010
{
    Object3_140660010(const Object3_140660010& other) { FUN_1402f7bf0(this, &other); }
    Object3_140660010(Object_140660010* form, InstanceData_140660010* data) { FUN_1402f7b50(this, form, data); }
    ~Object3_140660010()
    {
        InstanceData_140660010* value = data;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk00(1);
        }
    }

    Object_140660010* form;                    
    InstanceData_140660010* data;               
};

struct AttackData_140660010
{
    virtual void unk00() = 0;                   
    virtual void unk08() = 0;                 
    long refCount;                              
    uint8_t unk0c[0x28];                        
    int32_t unk34;                              
};

struct Object2_140660010
{
    AttackData_140660010* ptr;                  
};

struct AttackDataRef_140660010
{
    AttackDataRef_140660010(const Object2_140660010& other)
    {
        AttackData_140660010* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    AttackDataRef_140660010() : ptr(0) {}
    AttackDataRef_140660010(const AttackDataRef_140660010& other)
    {
        AttackData_140660010* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    ~AttackDataRef_140660010()
    {
        AttackData_140660010* value = ptr;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk08();
        }
    }

    AttackData_140660010* ptr;                  
};

struct Object4_140660010
{
    uint64_t unk00;                             
};

struct Base_140660010
{
    uint8_t unk00[0x58];                        
};

struct Object5_140660010 : Base_140660010, Object4_140660010
{
};

const Object2_140660010& FUN_140e00290(const Object5_140660010* actor);
int32_t FUN_140660220(Object4_140660010* victim, Object4_140660010* attacker, int32_t damage);

int32_t FUN_140660010(Object4_140660010* victim, Object4_140660010* attacker,
                      const Object3_140660010& weapon)
{
    Object_140660010* form = weapon.form;
    int32_t attackDamage = 0;

    Object3_140660010 instance =
        (form != 0 && form->formType == 0x2b)
        ? Object3_140660010(weapon)
        : Object3_140660010(0, 0);

    int32_t weaponDamage = instance.form
        ? (instance.data ? instance.data->unk108 : instance.form->unk2a0)
        : 0;

    AttackDataRef_140660010 attack =
        (static_cast<Object5_140660010*>(victim) != 0)
        ? AttackDataRef_140660010(FUN_140e00290(static_cast<Object5_140660010*>(victim)))
        : AttackDataRef_140660010();

    if (attack.ptr)
        attackDamage = attack.ptr->unk34;

    return FUN_140660220(victim, attacker, weaponDamage + attackDamage);
}
}   // namespace f4m_140660010

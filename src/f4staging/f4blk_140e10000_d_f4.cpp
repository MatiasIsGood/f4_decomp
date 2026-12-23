// src/f4staging/f4blk_140e10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e1d780
namespace f4m_140e1d780 {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;  // 08
};

struct InstanceDataPointer
{
    TBO_InstanceData* object;

    ~InstanceDataPointer()
    {
        TBO_InstanceData* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct BGSObjectInstance
{
    TESBoundObject* object;            // 00
    InstanceDataPointer instanceData;  // 08
};

struct ObjectEquipParams
{
    void* unk00;          // 00
    void* ammo;           // 08
    void* source;         // 10
    bool queueEquip;      // 18
};

class ActorHandleResult
{
public:
    ActorHandleResult();
    void FUN_1412b9820(TESBoundObject* object);

    uint32_t value;
};

class Actor
{
public:
    ActorHandleResult FUN_140411410();
};

extern __declspec(thread) void* DAT_146a8c8c8;

void FUN_140da4540(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
void FUN_140dbf900(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
uint32_t FUN_140e11730(Actor* equipper, void* ammo);
void FUN_140e13c90(Actor* equipper, uint32_t count, void* extra);

class ActorEquipManager
{
public:
    void FUN_140e1d780(Actor* equipper, BGSObjectInstance object, ObjectEquipParams& params) const;
};

// Unequips an object instance from the actor (the DoUnequip step for BGSObjectInstanceT<TESBoundObject>).
void ActorEquipManager::FUN_140e1d780(Actor* equipper, BGSObjectInstance object, ObjectEquipParams& params) const
{
    if (params.queueEquip)
    {
        params.source = DAT_146a8c8c8;
        FUN_140da4540(equipper, object.object, params);
    }
    else
        FUN_140dbf900(equipper, object.object, params);
    if (object.object->formType == 0x1a && params.ammo)
        FUN_140e13c90(equipper, FUN_140e11730(equipper, params.ammo), 0);
    TESBoundObject* item = object.object;
    equipper->FUN_140411410().FUN_1412b9820(item);
}
}   // namespace f4m_140e1d780

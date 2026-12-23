// src/f4staging/f4blk_1404c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404cc190
namespace f4m_1404cc190 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

protected:
    uint8_t formType;
};

class Actor;
class TESObjectREFR : public TESForm
{
public:
    Actor* AsActor();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

protected:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* object, TBO_InstanceData* data) : BGSObjectInstance(object, data) {}
    T* GetObject() const { return static_cast<T*>(object); }
};

class TESObjectWEAP : public TESForm
{
public:
    int GetWeaponType() const { return weaponType; }

private:
    char weaponData[0x2cf - 0x20];
    int8_t weaponType;
};

class BGSEquipIndex
{
    uint32_t index;
};

class AIProcess;
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    char actorData[0x300 - 0x20];
    AIProcess* pCurrentProcess;
};

inline Actor* TESObjectREFR::AsActor()
{
    enum { kActorFormType = 0x41 };
    return formType == kActorFormType ? static_cast<Actor*>(this) : nullptr;
}

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
};

class Script
{
public:
    static bool GetWeaponAnimTypeConditionFunction(ConditionCheckParams& params, void*, void*, float& result);
};

// src: PC_PDB_2019 0x1404cc190
bool Script::GetWeaponAnimTypeConditionFunction(ConditionCheckParams& params, void*, void*, float& result)
{
    result = 0.0f;
    if (params.actionRef) {
        Actor* actor = params.actionRef->AsActor();
        if (actor && actor->GetCurrentProcess()) {
            TESObjectWEAP* weapon =
                actor->GetCurrentWeapon(actor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr)))
                    .GetObject();
            if (weapon)
                result = static_cast<float>(weapon->GetWeaponType());
            else
                result = 0.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("Get Weapon Anim >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cc190

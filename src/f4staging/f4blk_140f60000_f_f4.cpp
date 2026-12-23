// src/f4staging/f4blk_140f60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x140f6f150
namespace f4m_140f6f150 {
// src: PC_PDB_2019 0x140f6f150
// Game/AI/Animation/AnimationEventHandlers.cpp

class TESForm;
class TBO_InstanceData;
class Actor;
class BSFixedString;
class BGSEquipSlot;

enum COMMAND_TYPE : int {
    COMMAND_TYPE_NONE = 0,
    COMMAND_TYPE_HEAL = 9,
};

class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};

class PlayerCharacter {
public:
    Actor* GetActorDoingPlayerCommand();
    bool FinishCommandHealTarget();

    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// A pooled string entry: vtable at +0, intrusive refcount at +8.
struct BSStringPoolEntry {
    virtual void Release(int iFree) = 0;
    long uiRefCount;   // 0x08
};

class BSFixedString {
public:
    BSStringPoolEntry* pData;

    ~BSFixedString()
    {
        BSStringPoolEntry* const pEntry = pData;
        if (pEntry) {
            if (_InterlockedDecrement(&pEntry->uiRefCount) == 0)
                pEntry->Release(1);
        }
    }
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pForm;          // 0x00
    BSFixedString sName;     // 0x08
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& aInstance,
        unsigned int auiSlot3, unsigned int auiSlot4, const BGSEquipSlot* apSlot,
        bool abArg6, bool abArg7, bool abArg8, bool abArg9, bool abArg10);
};

class PipboyManager {
public:
    uint8_t unk00[0x1b0];
    TESForm* pCurrentItem;   // 0x1b0
};

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern TESForm* DAT_1459dcbb0;
extern PipboyManager* DAT_1459d9dd0;
extern ActorEquipManager* DAT_1459d75c8;

bool IsTrackedFormActiveForOwner(void* pOwner);

class UseStimpakHandler {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arEventName);
};

bool UseStimpakHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (&arActor == DAT_1459d6fd0) {
        AIProcess* const pProcess = DAT_145aa4388->pCurrentProcess;
        if (pProcess->QCommandType() == COMMAND_TYPE_HEAL) {
            if (DAT_145aa4388->GetActorDoingPlayerCommand())
                return DAT_145aa4388->FinishCommandHealTarget();
        }
    }

    if (IsTrackedFormActiveForOwner(&arActor)) {
        if (&arActor != DAT_1459d6fd0 || DAT_1459d9dd0->pCurrentItem != DAT_1459dcbb0) {
            BGSObjectInstance kInstance(DAT_1459dcbb0, nullptr);
            DAT_1459d75c8->EquipObject(&arActor, kInstance, 0, 1, nullptr,
                false, true, true, false, false);
        }
    }

    if (&arActor == DAT_1459d6fd0)
        DAT_1459d9dd0->pCurrentItem = nullptr;

    return true;
}
}   // namespace f4m_140f6f150

// @f4 0x140f6f770
namespace f4m_140f6f770 {
// src: PC_PDB_2019 0x140f6f770

class BSFixedString
{
public:
    uint32_t FUN_141b42170() const;
    const char* FUN_141b41fe0() const;
};

class TESForm;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    volatile long m_uiRefCount;
};

struct InstanceDataPtr
{
    TBO_InstanceData* pData;

    ~InstanceDataPtr()
    {
        TBO_InstanceData* p = pData;
        if (p && _InterlockedDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    InstanceDataPtr spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData)
    {
    }
};

struct BGSEquipIndex
{
    uint32_t uiIndex;

    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(uint32_t auiIndex) : uiIndex(auiIndex) {}
};

class Actor
{
public:
    BGSEquipIndex FUN_140dffdd0(const BGSObjectInstanceT<TESObjectWEAP>& arInstance) const;
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex aEquipIndex) const;
};

class TaskQueueInterface
{
public:
    void FUN_140d5af30(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

extern TaskQueueInterface* DAT_145ac64f0;

class WeaponAttachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

bool WeaponAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex kEquipIndex;
    kEquipIndex = arPayload.FUN_141b42170() == 0
        ? arActor.FUN_140dffdd0(static_cast<TESObjectWEAP*>(0))
        : BGSEquipIndex(static_cast<uint32_t>(atoi(arPayload.FUN_141b41fe0())));

    BGSObjectInstanceT<TESObjectWEAP> kWeapon(arActor.FUN_140dffd00(kEquipIndex));
    if (kWeapon.pObject)
    {
        DAT_145ac64f0->FUN_140d5af30(&arActor, kWeapon, kEquipIndex);
    }
    return true;
}
}   // namespace f4m_140f6f770

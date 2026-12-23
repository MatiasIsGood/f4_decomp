#include "f4_common.h"
#include "Actor.h"
#include "NiRefObject.h"

enum COMBAT_STANCE
{
    COMBAT_STANCE_NONE = 0,
    COMBAT_STANCE_NORMAL = 1,
    COMBAT_STANCE_CROUCH = 2,
    COMBAT_STANCE_COVER = 3,
    COMBAT_STANCE_IDLE = 4,
    COMBAT_STANCE_COVER_IDLE = 5
};

enum ACTOR_STANCE
{
    STANCE_NONE = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5
};

class CombatCoverLocation : public NiRefObject
{
public:
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    uintptr_t unk58;
    uintptr_t unk60;
    uintptr_t unk68;
    uintptr_t unk70;
    uintptr_t unk78;
    uintptr_t unk80;
    uintptr_t unk88;
    uintptr_t unk90;
    uintptr_t unk98;
    uintptr_t unkA0;
    ACTOR_STANCE eActorStance;
    unsigned int uiFlags;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) bool Get(const CombatBlackboardKey<T>& arKey, T& arValue) const; // Q14: match LTCG interprocedural non-escape of spcoverLocation

    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);
};

class CombatController
{
public:
    void ForceStance(COMBAT_STANCE aeStance);

    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    CombatBlackboard* pCombatBlackboard;
    uintptr_t unk60;
    uintptr_t unk68;
    unsigned int unk70;
    COMBAT_STANCE eCurrentStance;
};

extern CombatBlackboardKey<NiPointer<CombatCoverLocation> > DAT_145ad7480;
bool FUN_14089ed40(CombatController* apController, COMBAT_STANCE aeStance);
bool FUN_140e04340(Actor* apActor);

namespace CombatCoverActorUtilities
{
// src: PC_PDB_2019 0x141010fa0
void ExitCoverLocation(Actor* apActor)
{
    CombatController* pCombatController = apActor->pCombatController;
    NiPointer<CombatCoverLocation> spcoverLocation;
    if (pCombatController && (pCombatController->eCurrentStance == COMBAT_STANCE_COVER ||
                              pCombatController->eCurrentStance == COMBAT_STANCE_COVER_IDLE))
    {
        if (pCombatController->pCombatBlackboard->Get(DAT_145ad7480, spcoverLocation))
        {
            spcoverLocation->uiFlags &= ~0x2000u;
            pCombatController->pCombatBlackboard->Remove(DAT_145ad7480);
            pCombatController->ForceStance(COMBAT_STANCE_NORMAL);
            *reinterpret_cast<unsigned int*>(apActor->m_uFlags) &= ~0x10u;

            ACTOR_STANCE eStance = spcoverLocation->eActorStance;
            if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
            {
                FUN_140e04340(apActor);
                apActor->uiFlags &= ~0x100000u;
            }
            else if (eStance == STANCE_SNEAKING && apActor->nStance == STANCE_SNEAKING)
            {
                pCombatController->ForceStance(COMBAT_STANCE_CROUCH);
                FUN_14089ed40(pCombatController, COMBAT_STANCE_NORMAL);
            }
        }
    }
}
}

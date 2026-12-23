// src/f4staging/f4blk_1410a0000_9_o2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1410a9df0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410a9df0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle: a typed handle)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Untyped(arOther) {}
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatObjectBase: the class type in slot 2)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void unresolved_vfunc_1();
    virtual unsigned int GetObjectType() const;   // slot 2 (+0x10)

    static unsigned int GenerateClassType(const char* apName);
};

// src: PC_PDB_2019 (CombatThreat: position 0x18, radius 0x30, time window 0x48/0x4c, attacker/target 0x54/0x58, velocity 0x5c)
class CombatThreat : public CombatObjectBase
{
public:
    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(ActorHandle arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    char cData08[0x18 - 0x8];
    NiPoint3 kPosition;    // 0x18
    char cData24[0x30 - 0x24];
    float fRadius;         // 0x30
    char cData34[0x48 - 0x34];
    float fStartTime;      // 0x48
    float fEndTime;        // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker; // 0x54
    ActorHandle hTarget;   // 0x58
    NiPoint3 kVelocity;    // 0x5c
};

extern unsigned int DAT_145ad87a4;   // first-use guard of the class type below
extern unsigned int DAT_145ad87a0;   // CombatThreatExplosion's class type

// src: PC_PDB_2019 (CombatThreatExplosion: a threat from an explosion)
class CombatThreatExplosion : public CombatThreat
{
public:
    static unsigned int GetClassType()
    {
        if (!(DAT_145ad87a4 & 1))
        {
            DAT_145ad87a4 |= 1;
            DAT_145ad87a0 = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return DAT_145ad87a0;
    }
};

template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPathingAvoidNode: a sphere to keep away from)
struct BSPathingAvoidNode
{
    NiPoint3 kCenter;   // 0x00
    char cData0C[0x18 - 0xc];
    float fRadius;      // 0x18
    float fCost;        // 0x1c
    int eType;          // 0x20

    void SetSphere(const NiPoint3& arCenter, float afRadius) { eType = 4; fRadius = afRadius; kCenter = arCenter; }
};

// src: PC_PDB_2019 (CombatPathingRequest: the actor's handle at 0x140)
class CombatPathingRequest
{
public:
    void FUN_1411edb70(const BSPathingAvoidNode& arNode);   // AddAvoidNode

    char cData00[0x140];
    ActorHandle hActor;   // 0x140
};

extern float DAT_145ac7a08;   // the current combat time
extern SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost;

// The lambda in the combat threat map that adds an avoid node for each explosion threatening the pathing actor.
class lambda_6945c082a0351eb8eb2746ffe9620434
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatPathingRequest* const& rpRequest;
};

// src: PC_PDB_2019 0x1410a9df0
BSContainer::ForEachResult lambda_6945c082a0351eb8eb2746ffe9620434::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    if (arspThreat->GetObjectType() == CombatThreatExplosion::GetClassType())
    {
        CombatPathingRequest* pRequest = rpRequest;
        CombatThreat* pThreat = arspThreat.get();
        if (pThreat->ThreatensActor(pRequest->hActor)
            && !(pThreat->fStartTime - DAT_145ac7a08 > fCombatThreatSetupPathEndTime.uValue.f)
            && pThreat->fEndTime - DAT_145ac7a08 >= fCombatThreatSetupPathStartTime.uValue.f)
        {
            BSPathingAvoidNode kNode;
            kNode.SetSphere(fCombatThreatSetupPathAnticipateTime.uValue.f * pThreat->kVelocity + pThreat->kPosition, arspThreat->fRadius);
            kNode.fCost = fCombatThreatSetupPathAvoidNodeCost.uValue.f;
            pRequest->FUN_1411edb70(kNode);
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410a9df0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

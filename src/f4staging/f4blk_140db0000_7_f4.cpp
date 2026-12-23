// src/f4staging/f4blk_140db0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140db7dd0
namespace f4m_140db7dd0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

extern const float DAT_142c5442c;

namespace Movement
{
struct MaxSpeeds
{
    MaxSpeeds()
    {
        for (unsigned direction = 0; direction < 7; ++direction) {
            for (unsigned gait = 0; gait < 4; ++gait)
                speeds[direction][gait] = 0.0f;
        }
    }

    float speeds[7][4];
};

struct TypeData
{
    TypeData() : name(), maxSpeeds(), minimumSpeed(0.0f), rotationSpeed(DAT_142c5442c) {}

    BSFixedString name;
    MaxSpeeds maxSpeeds;
    float minimumSpeed;
    float rotationSpeed;
};
}

class BGSMovementType;

class TESRace
{
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* type, Movement::TypeData& data) const;
};

class AIProcess
{
public:
    enum { kMiddleHighProcess = 1 };
    bool IsHighOrMiddleHigh() const { return processLevel <= kMiddleHighProcess; }
    void SetCachedMovementType(const Movement::TypeData& data);
    void QueueUpdateMovmentTypeCache(bool update);

private:
    char precedingProcessLevel[0xdf];
    unsigned char processLevel;
};

class Actor
{
public:
    void ForceUpdateCachedMovementType();
    const BGSMovementType* GetMovementType() const;

protected:
    void ModifyMovementTypeBasedOnCurrentState(Movement::TypeData& data) const;

private:
    char precedingCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
    char precedingRace[0x418 - 0x308];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140db7dd0
void Actor::ForceUpdateCachedMovementType()
{
    if (!pCurrentProcess || !pCurrentProcess->IsHighOrMiddleHigh())
        return;

    Movement::TypeData movement;
    const BGSMovementType* type = GetMovementType();
    if (type && pRace && pRace->GetMovementTypeDataForMovementType(type, movement))
        ModifyMovementTypeBasedOnCurrentState(movement);

    pCurrentProcess->SetCachedMovementType(movement);
    pCurrentProcess->QueueUpdateMovmentTypeCache(false);
}
}   // namespace f4m_140db7dd0

// @f4 0x140db7eb0
#pragma push_macro("ActorVtbl_140db7eb0")
#pragma push_macro("Actor_140db7eb0")
#pragma push_macro("BGSMovementType_140db7eb0")
#pragma push_macro("BSAnimationGraphManager_140db7eb0")
#pragma push_macro("BSFixedString_140db7eb0")
#pragma push_macro("BSTSmartPointer_AnimGraph_140db7eb0")
#pragma push_macro("BaseMoveType_140db7eb0")
#pragma push_macro("GetMotionStateFunctor_140db7eb0")
#pragma push_macro("IAnimationGraphManagerHolder_140db7eb0")
#pragma push_macro("TESRace_140db7eb0")
namespace f4m_140db7eb0 {
// addr: 0x140db7eb0
// src: Fallout Actor::GetMovementType (PC_PDB_2019 0x140db7eb0)

#define BSFixedString_140db7eb0 BSFixedString
#define BGSMovementType_140db7eb0 BGSMovementType
#define BaseMoveType_140db7eb0 BaseMoveType
#define GetMotionStateFunctor_140db7eb0 GetMotionStateFunctor
#define BSAnimationGraphManager_140db7eb0 BSAnimationGraphManager
#define IAnimationGraphManagerHolder_140db7eb0 IAnimationGraphManagerHolder
#define TESRace_140db7eb0 TESRace
#define Actor_140db7eb0 Actor
#define ActorVtbl_140db7eb0 ActorVtbl
#define BSTSmartPointer_AnimGraph_140db7eb0 BSTSmartPointer_AnimGraph

class BSFixedString_140db7eb0
{
public:
    BSFixedString_140db7eb0();
    ~BSFixedString_140db7eb0();
    void* data;
};

class BGSMovementType_140db7eb0
{
public:
    enum BaseMoveType_140db7eb0
    {
        BMT_WALK = 0
    };
    static BGSMovementType_140db7eb0* GetMovementTypeFromID(const BSFixedString_140db7eb0& id);
    static BGSMovementType_140db7eb0* GetDefaultMovementType(BaseMoveType_140db7eb0 type);
};

namespace AnimationSystemUtils
{
    struct GetMotionStateFunctor_140db7eb0
    {
        BSFixedString_140db7eb0* pString;
        bool bFound;
    };
}

class BSAnimationGraphManager_140db7eb0
{
public:
    virtual ~BSAnimationGraphManager_140db7eb0();
    long uiRefCount;
    template <class T> void VisitActiveGraph(const T& functor) const;
};

struct BSTSmartPointer_AnimGraph_140db7eb0
{
    BSAnimationGraphManager_140db7eb0* pPtr;
};

class IAnimationGraphManagerHolder_140db7eb0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer_AnimGraph_140db7eb0& arManager) const;
};

class TESRace_140db7eb0
{
public:
    BGSMovementType_140db7eb0* GetBaseMovementType(BGSMovementType_140db7eb0::BaseMoveType_140db7eb0 type) const;
};

class Actor_140db7eb0
{
public:
    virtual void Vfn000();
    uint8_t pad08[0x40];
    IAnimationGraphManagerHolder_140db7eb0 graphHolder;
    BGSMovementType_140db7eb0::BaseMoveType_140db7eb0 GetCurrentMovementType() const;
};

struct ActorVtbl_140db7eb0
{
    void* slots[145];
    TESRace_140db7eb0* (*GetVisualsRace)(const Actor_140db7eb0*);
};

BGSMovementType_140db7eb0* FUN_140db7eb0(const Actor_140db7eb0* actor)
{
    BGSMovementType_140db7eb0* result = 0;
    BSFixedString_140db7eb0 currentMovementStateString;
    bool found = false;
    {
        BSTSmartPointer_AnimGraph_140db7eb0 manager;
        manager.pPtr = 0;
        if (actor->graphHolder.GetAnimationGraphManagerImpl(manager))
        {
            AnimationSystemUtils::GetMotionStateFunctor_140db7eb0 functor;
            functor.pString = &currentMovementStateString;
            functor.bFound = false;
            manager.pPtr->VisitActiveGraph(functor);
            found = functor.bFound;
        }
        BSAnimationGraphManager_140db7eb0* p = manager.pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }
    if (!found || (result = BGSMovementType_140db7eb0::GetMovementTypeFromID(currentMovementStateString)) == 0)
    {
        BGSMovementType_140db7eb0::BaseMoveType_140db7eb0 type = actor->GetCurrentMovementType();
        TESRace_140db7eb0* race = (*(ActorVtbl_140db7eb0* const*)actor)->GetVisualsRace(actor);
        if (!race || (result = race->GetBaseMovementType(type)) == 0)
            BGSMovementType_140db7eb0::GetDefaultMovementType(type);
    }
    return result;
}
}   // namespace f4m_140db7eb0
#pragma pop_macro("ActorVtbl_140db7eb0")
#pragma pop_macro("Actor_140db7eb0")
#pragma pop_macro("BGSMovementType_140db7eb0")
#pragma pop_macro("BSAnimationGraphManager_140db7eb0")
#pragma pop_macro("BSFixedString_140db7eb0")
#pragma pop_macro("BSTSmartPointer_AnimGraph_140db7eb0")
#pragma pop_macro("BaseMoveType_140db7eb0")
#pragma pop_macro("GetMotionStateFunctor_140db7eb0")
#pragma pop_macro("IAnimationGraphManagerHolder_140db7eb0")
#pragma pop_macro("TESRace_140db7eb0")

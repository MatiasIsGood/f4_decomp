// src/f4staging/f4blk_140ef0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140efb9d0
namespace f4m_140efb9d0 {
class BGSAction;

struct BSFixedString_FUN_141b41ca0 : public BSFixedString
{
    __declspec(noalias) BSFixedString_FUN_141b41ca0();
    ~BSFixedString_FUN_141b41ca0() { FUN_141b41e60(); }
    void FUN_141b41e60();
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

class TESObjectREFR;
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_QUEUE = 1
    };

    struct Data
    {
        Data() : fValue(0.0f) {}
        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    char pad08[0x20];
};

class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimSequence(0), iSequenceIndex(0), uiUnk30(0) {}

    BSFixedString_FUN_141b41ca0 strAnimEvent;   // 0x00
    BSFixedString_FUN_141b41ca0 strTargetEvent; // 0x08
    unsigned int uiResult;                      // 0x10
    void* pSequence;                            // 0x18
    void* pAnimSequence;                        // 0x20
    int iSequenceIndex;                         // 0x28
    int iPad2C;
    unsigned int uiUnk30;                       // 0x30
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget = 0, Data aData = Data())
        : ActionInput(aePriority, apRef, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget = 0, Data aData = Data())
        : BGSActionData(aePriority, apRef, apAction, apTarget, aData)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x1e0];
    BGSAction* pDrawAction;      // 0x1e0
    BGSAction* pSheatheAction;   // 0x1e8
};

template <class T>
struct BSTSingletonImplicit
{
    __declspec(noalias) static T& QInstance();
};

extern BSFixedString DAT_1458d5388;
extern BSFixedString DAT_1458d4f40;
extern float DAT_143795ca8;

class IAnimationGraphManagerHolder
{
public:
    bool FUN_14081d3f0(const BSFixedString& arVariable, int aiValue);
    void* pVtbl;
};

class ActorState
{
public:
    virtual void Slot00();
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33();
    virtual bool SetWeaponState(unsigned int aeState);   // 0x110

    unsigned int GetWeaponState() const { return (uiFlags2 >> 1) & 7; }

    unsigned int uiFlags1;   // 0x08
    unsigned int uiFlags2;   // 0x0c
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    char pad08[0x40];
    IAnimationGraphManagerHolder kGraphHolder;   // 0x48
    char pad50[0xd8];
};

class Actor : public TESObjectREFR
{
public:
    void ForceUpdateCachedMovementType();

    ActorState kState;                           // 0x128
    char pad138[0xb88];
    float fWeaponTimer;                          // 0xcc0
};

class PlayerCharacter : public Actor
{
public:
    virtual void DrawWeaponMagicHands(bool abDraw);
    void YieldRequest(bool abYield);
};

// src: PC_PDB_2019 0x140efb9d0
void PlayerCharacter::DrawWeaponMagicHands(bool abDraw)
{
    unsigned int estate = kState.GetWeaponState();
    bool bresult = false;
    if (abDraw)
    {
        if (estate == 2 || estate == 3)
            return;
        TESActionData actionData(ActionInput::ACTIONPRIORITY_QUEUE, this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDrawAction);
        kGraphHolder.FUN_14081d3f0(DAT_1458d5388, 1);
        bresult = actionData.DoIt();
        kGraphHolder.FUN_14081d3f0(DAT_1458d5388, 0);
        if (bresult)
        {
            kState.SetWeaponState(kState.GetWeaponState() == 3 ? 3 : 2);
            if (kState.GetWeaponState() == 2)
                fWeaponTimer = DAT_143795ca8;
            YieldRequest(false);
        }
    }
    else
    {
        if (estate == 5 || estate == 0)
            return;
        TESActionData actionData(ActionInput::ACTIONPRIORITY_QUEUE, this, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pSheatheAction);
        bresult = actionData.DoIt();
        if (bresult && actionData.strAnimEvent == DAT_1458d4f40)
        {
            kState.SetWeaponState(kState.GetWeaponState() == 0 ? 0 : 5);
            if (kState.GetWeaponState() == 5)
                fWeaponTimer = DAT_143795ca8;
            YieldRequest(true);
        }
    }
    if (bresult)
        ForceUpdateCachedMovementType();
}
}   // namespace f4m_140efb9d0

// @f4 0x140efbed0
namespace f4m_140efbed0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
};

class Actor
{
public:
    const NiPoint3& GetLocationOnActor() const;
};

namespace HUDMarkerUtils
{
    float GetHostileEnemyMaxDistance();
}

struct ActorHandleArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data != 0)
            base.size = 0;
    }
};

struct ProcessLists
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
    uint64_t f80, f88, f90, f98;
    void* highActorHandles;
};

struct ContextBlock64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct ContextBlock256
{
    ContextBlock64 b0, b1, b2, b3;
};

struct FindHUDActorsFunctor;

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern Actor* DAT_145aa4388;
extern ProcessLists* DAT_1458cee98;
extern "C" void FUN_140f00560(void* apArray, FindHUDActorsFunctor&& arLambda);

struct MemoryContextGuard
{
    uint32_t uiPreviousContext;

    explicit MemoryContextGuard(uint32_t auiContext)
        : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~MemoryContextGuard()
    {
        DAT_146a8c9c0 = uiPreviousContext;
    }
};

struct FindHUDActorsFunctor
{
    FindHUDActorsFunctor(const NiPoint3* apPlayerPos, const float* apfCompassDistSquare, class PlayerCharacter* apPlayer)
        : pPlayerPos(apPlayerPos), pfCompassDistSquare(apfCompassDistSquare), pPlayer(apPlayer)
    {
    }

    const NiPoint3* pPlayerPos;
    const float* pfCompassDistSquare;
    class PlayerCharacter* pPlayer;
};

class PlayerCharacter
{
public:
    void FindActorsToDisplayOnTheHUD();

private:
    ContextBlock256 actorBlock0;
    ContextBlock256 actorBlock1;
    ContextBlock256 actorBlock2;
    ContextBlock256 actorBlock3;
    ContextBlock256 actorBlock4;
    ContextBlock256 actorBlock5;
    uint64_t actorTail0, actorTail1, actorTail2, actorTail3, actorTail4;
    BSSpinLock ActorToDisplayOnHUDLock;
    ContextBlock256 midBlock0;
    ContextBlock256 midBlock1;
    ContextBlock256 midBlock2;
    ContextBlock256 midBlock3;
    ContextBlock256 midBlock4;
    ContextBlock256 midBlock5;
    ContextBlock64 midTail0;
    uint64_t midTail1, midTail2;
    ActorHandleArray ActorsToDisplayOnTheHUDArray;
};

// src: PC_PDB_2019 0x140efbed0
void PlayerCharacter::FindActorsToDisplayOnTheHUD()
{
    MemoryContextGuard contextGuard(0x66);
    BSAutoLock<BSSpinLock> hudLock(ActorToDisplayOnHUDLock);

    ActorsToDisplayOnTheHUDArray.Clear();

    NiPoint3 PlayerPos(DAT_145aa4388->GetLocationOnActor());
    float fcompassDistSquare = HUDMarkerUtils::GetHostileEnemyMaxDistance();
    fcompassDistSquare *= fcompassDistSquare;

    ProcessLists* pLists = DAT_1458cee98;
    FUN_140f00560(pLists->highActorHandles, FindHUDActorsFunctor(&PlayerPos, &fcompassDistSquare, this));
}
}   // namespace f4m_140efbed0

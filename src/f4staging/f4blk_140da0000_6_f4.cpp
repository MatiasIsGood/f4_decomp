// src/f4staging/f4blk_140da0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140da6180
namespace f4m_140da6180 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_1401468f0(void* target, void* value);
void FUN_1409c8d10(void* object, void* value);

struct LockField_140da6180
{
    uint32_t data;                   
};

struct ScopedLock_140da6180
{
    ScopedLock_140da6180(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock_140da6180()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;                      
};

struct SubObject_140da6180
{
    char unk00[0x188];               
    void* field188;                  
};

struct Owner_140da6180
{
    char unk00[0xe0];                
    SubObject_140da6180* subObject;  
    char unke8[0x338];               
    void* ptr420;                    
    char unk428[0xc];                
    LockField_140da6180 lock;        
};

void FUN_140da6180(Owner_140da6180* self, void* value)
{
    ScopedLock_140da6180 scopedLock(&self->lock);

    FUN_1401468f0(&self->subObject->field188, value);

    if (self->ptr420 != 0)
        FUN_1409c8d10(self->ptr420, value);
}
}   // namespace f4m_140da6180

// @f4 0x140da6400
namespace f4m_140da6400 {
struct BSReadWriteLock {
    uint8_t unk[8];
};

extern void FUN_141b109b0(BSReadWriteLock* lock);
extern void FUN_141b10c00(BSReadWriteLock* lock);

struct ScopedWriteLock {
    BSReadWriteLock* lock;
    ScopedWriteLock(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~ScopedWriteLock() { if (lock) FUN_141b10c00(lock); }
};

struct SubDa6400 {
    uint64_t q0;
    uint64_t q8;
    uint64_t q10;
    SubDa6400() : q0(0), q8(0), q10(0) {}
};

struct MsgDa6400 {
    uint16_t w0;
    uint16_t pad2;
    uint32_t id4;
    void* p8;
    uint8_t b10;
    MsgDa6400(uint16_t w, uint32_t id, void* p, uint8_t b) : w0(w), id4(id), p8(p), b10(b) {}
};

struct ObjDa6400 {
    uint8_t unk00[0x28];
    uint32_t flags28;
    uint8_t unk2c[0x19c];
    uint8_t sub1c8[0x258];
    SubDa6400* p420;
    uint8_t unk428[0xc];
    BSReadWriteLock lock434;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce04;
extern void FUN_141b0f450(void* mm, uint32_t* pId);
extern void* FUN_141b0efd0(void* mm, size_t sz, uint32_t align, uint8_t flag);
extern void FUN_1409c8b80(SubDa6400* sub, ObjDa6400* self, void* arg2);
extern void FUN_1400229c0(uint32_t* pOut, ObjDa6400* self);
extern void FUN_140dee080(void* sub, MsgDa6400* msg);

// src: PC_PDB_2019 0x140da6400
void fn_140da6400(ObjDa6400* self, void* arg2) {
    ScopedWriteLock guard(&self->lock434);
    if (!self->p420) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        SubDa6400* mem = (SubDa6400*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, 0);
        if (mem) {
            mem->q0 = 0;
            mem->q8 = 0;
            mem->q10 = 0;
        } else {
            mem = 0;
        }
        self->p420 = mem;
    }
    FUN_1409c8b80(self->p420, self, arg2);
    uint32_t id;
    if ((self->flags28 & 0x3ff) == 0) {
        id = DAT_1438cce04;
    } else {
        uint32_t tmp;
        FUN_1400229c0(&tmp, self);
        id = tmp;
    }
    MsgDa6400 msg(0, id, arg2, 1);
    FUN_140dee080(self->sub1c8, &msg);
}
}   // namespace f4m_140da6400

// @f4 0x140da6a40
namespace f4m_140da6a40 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class TESObjectREFR;
class BGSAction;
class Actor;

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kPriority_Queued = 0,
        kPriority_Try = 1,
        kPriority_Force = 2
    };

    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data akData);

public:
    void* pSource;
    void* pTarget;
    BGSAction* pAction;
    unsigned int uiPriority;
    float fValue;
};

// The animation request fields of an action.  src: PC_PDB_2019 (BGSActionData)
struct BGSActionDataFields
{
    BGSActionDataFields() : uiAnimationFlags(0), uiResult(0), uiFlags(0)
    {
        pProcess[0] = 0;
        pProcess[1] = 0;
    }

    BSFixedString strAnimEvent;
    BSFixedString strTargetAnimEvent;
    unsigned int uiAnimationFlags;
    void* pProcess[2];
    unsigned int uiResult;
    unsigned int uiPad54;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData : public ActionInput, public BGSActionDataFields
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget)
        : ActionInput(aePriority, apSource, apAction, apTarget, Data(0.0f))
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget) : BGSActionData(aePriority, apSource, apAction, apTarget) {}
    virtual ~TESActionData() {}
    virtual bool DoIt();
};


class NiAVObject;
class HitData;
class AIProcess;

// src: PC_PDB_2019 (STAGGER_MAGNITUDE)
enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object and event sinks between the form and the animation graph holder.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x20];
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual bool GetGraphVariableImpl(const BSFixedString& arName, float& arValue) const;

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IAnimationGraphManagerHolder
{
};

// src: PC_PDB_2019 (ActorState)
struct ActorState
{
    void* pVTable;
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiFlags2;

    void SetStaggered() { uiFlags2 |= 0x200; }
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // AIProcess::SetStaggerMagnitude.
    void FUN_140e3baa0(float afMagnitude);
    // AIProcess::StartStaggerTimer.
    void FUN_140e79d90();
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHit);
    bool ShouldBeRagdolled() const;
    bool IsMovementAnimationDriven() const;
    void SetBodyPartHitGraphVariable(const HitData* apHit);

    char pad050[0xd8];
    ActorState kActorState;
    char pad138[0x1c8];
    AIProcess* pCurrentProcess;
};

// The camera mode that blocks staggering the player.
struct StaggerBlockState
{
    char pad000[0x40];
    int iState;
};

// The default stagger action, the player and the camera state.
extern BGSAction* DAT_1459dbf48;
extern Actor* DAT_1459d6fd0;
extern StaggerBlockState* DAT_1458e2a30;
// The stagger graph variables.
extern BSFixedString DAT_1458d5180;
extern BSFixedString DAT_1458d51f8;
extern BSFixedString DAT_1458d52f8;

// src: PC_PDB_2019 0x140da6a40
void Actor::Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHit)
{
    if (Get3D() && pCurrentProcess && !static_cast<bool>((kActorState.uiFlags2 >> 9) & 1) && kActorState.nLifeState != 6 && !ShouldBeRagdolled())
    {
        bool bDirectional = apAction == DAT_1459dbf48 && !IsMovementAnimationDriven();
        if ((aeMagnitude > STAGGER_NONE || bDirectional) && apAction && !(this == DAT_1459d6fd0 && DAT_1458e2a30->iState == 1))
        {
            float fMagnitude = static_cast<float>(aeMagnitude);
            pCurrentProcess->FUN_140e3baa0(fMagnitude);
            SetGraphVariable(DAT_1458d5180, fMagnitude);
            TESActionData actionData(ActionInput::kPriority_Force, this, apAction, 0);
            actionData.uiFlags = 1;
            if (actionData.DoIt())
            {
                if (bDirectional)
                {
                    float fdir = 0.0f;
                    GetGraphVariableImpl(DAT_1458d51f8, fdir);
                    SetGraphVariable(DAT_1458d52f8, fdir);
                }
                SetBodyPartHitGraphVariable(apHit);
                if (actionData.DoIt())
                {
                    kActorState.SetStaggered();
                    if (pCurrentProcess)
                        pCurrentProcess->FUN_140e79d90();
                }
            }
        }
    }
}
}   // namespace f4m_140da6a40

// @f4 0x140da6f10
namespace f4m_140da6f10 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&lRefCount);
        if ((lCount & 0x3ff) == 0)
            DeleteThis();
    }

    long lRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// NiPointer<TESObjectREFR> as the shared symbol map names it
struct SmartPtr_14000ac90
{
    SmartPtr_14000ac90() : pObject(0) {}
    ~SmartPtr_14000ac90()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    TESObjectREFR* pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer
bool ResolveHandle_14000ac90(const unsigned int* phandle, SmartPtr_14000ac90& rptr);

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    SmartPtr_14000ac90 get() const
    {
        SmartPtr_14000ac90 ptr;
        ResolveHandle_14000ac90(&uiHandle, ptr);
        return ptr;
    }

    unsigned int uiHandle;
};

class TESPackage
{
public:
    char pad00[0x24];
    unsigned char ePackageType;
    char pad25[0xc0 - 0x25];
    int eProcedureType;
};

struct ActorPackage
{
    void* pad00;
    TESPackage* pPackage;
    char pad10[0x14];
    unsigned int uiFlags;

    bool GetFollowFlag() const { return (uiFlags >> 4) & 1; }
};

class AIProcess
{
public:
    ActorPackage* GetRunningPackage() { return currentPackage.pPackage ? &currentPackage : 0; }
    BSPointerHandle<TESObjectREFR> GetFollowTarget();
    // the running package's target handle (no map name)
    BSPointerHandle<TESObjectREFR> FUN_140e2a230();

    char pad00[0x18];
    ActorPackage currentPackage;
};

class PlayerCharacter;
// the player singleton
extern PlayerCharacter* DAT_1459d6fd0;

class Actor : public TESObjectREFR
{
public:
    bool IsFollowing(Actor* pTarget);

    char pad30[0x300 - 0x30];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140da6f10
bool Actor::IsFollowing(Actor* pTarget)
{
    bool bFollowing = false;
    if (currentProcess)
    {
        TESPackage* pPackage = currentProcess->currentPackage.pPackage;
        ActorPackage* pRunning = currentProcess->GetRunningPackage();
        if ((pTarget == (Actor*)DAT_1459d6fd0 && pRunning && pRunning->GetFollowFlag()) ||
            (pPackage && ((pPackage->ePackageType == 1 && pPackage->eProcedureType != 0x2b) || pPackage->ePackageType == 7) &&
             currentProcess->FUN_140e2a230().get().pObject == pTarget))
            bFollowing = true;
        else
            bFollowing = currentProcess->GetFollowTarget().get().pObject == pTarget;
    }
    return bFollowing;
}
}   // namespace f4m_140da6f10

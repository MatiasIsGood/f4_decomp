// src/f4staging/f4blk_140db0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140db1730
namespace f4m_140db1730 {
// src: PC_PDB_2019 0x140db1730 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// src: PDB 1.10.155 (member, constructor and its parameters, destructor): files the thread's allocations under one
// context while it lives (the thread's context is the shared Setting.h's placeholder)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

// src: PDB 1.10.155 (enumerators)
enum BUMP_TYPE
{
    BUMP_TYPE_NONE = -1,
    BUMP_TYPE_SMALL = 0,
    BUMP_TYPE_LARGE = 1
};

// src: PDB 1.10.155 (enumerator)
enum PLAYER_ACTION
{
    PLAYER_ACTION_ACTOR_COLLISION = 14
};

// src: PDB 1.10.155 (enumerator)
enum PTYPE
{
    PTYPE_BUMP_REACTION = 0x20
};

// src: PDB 1.10.155 (members, the constructor and the copy constructor it declares, GetZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructor, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned loads show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (DecRefCount): the low ten bits of the count word are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion, operator->)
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
};

class Actor;
class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the actor the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor>& ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class MovementMessage
{
public:
    virtual ~MovementMessage();

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base, member, QOtherActor)
class MovementMessageActorCollision : public MovementMessage
{
public:
    BSPointerHandle<Actor> QOtherActor() const { return hOtherActor; }

private:
    BSPointerHandle<Actor> hOtherActor;
};

// src: PDB 1.10.155 (member)
struct PACKAGE_DATA
{
    uint8_t unknown000[0x4];
    char cPackType;  // 04
};

class TESObjectREFR;
class TESPackage;

// src: PDB 1.10.155 (GetBumped, SetBumped, SetLastBumpDirection, SetPlayerActionReactionType, RespondToSmallBump)
class AIProcess
{
public:
    BUMP_TYPE GetBumped() const;
    void SetBumped(BUMP_TYPE);
    void SetLastBumpDirection(float);
    void SetPlayerActionReactionType(PLAYER_ACTION);
    void RespondToSmallBump(Actor*, Actor*);
};

// AIProcess::GetRunOncePackage (src: PDB 1.10.155)
TESPackage* FUN_140e72bb0(AIProcess* process);

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20); the other slots of the form and its component base by
// their offset (slot 1 as unknownVirtual008, the name of the field at 08)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, GetPackType)
class TESPackage : public TESForm
{
public:
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }

private:
    PACKAGE_DATA PackData;
};

// src: PDB 1.10.155 (member)
struct OBJ_REFR
{
    uint8_t unknown000[0x10];
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member; the size, 0x110); its slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetMovementSpeed in slot 5, DoGetSprinting in slot 31,
// GetMovementSpeed, GetSprinting); the other slots by their offset
struct IMovementState
{
    virtual ~IMovementState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual float DoGetMovementSpeed() const = 0;
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual bool DoGetSprinting() const = 0;

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool GetSprinting() const { return DoGetSprinting(); }
};

// src: PDB 1.10.155 (base; the size, 0x10)
class ActorState : public IMovementState
{
private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, GetHeading in slot 199, ShouldRespondToActorCollision in slot 304, OnActorCollision
// and the methods it calls); the other slots by their offset; the size, 0x490
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void unknown890();
    virtual void unknown898();
    virtual void unknown8A0();
    virtual void unknown8A8();
    virtual void unknown8B0();
    virtual void unknown8B8();
    virtual void unknown8C0();
    virtual void unknown8C8();
    virtual void unknown8D0();
    virtual void unknown8D8();
    virtual void unknown8E0();
    virtual void unknown8E8();
    virtual void unknown8F0();
    virtual void unknown8F8();
    virtual void unknown900();
    virtual void unknown908();
    virtual void unknown910();
    virtual void unknown918();
    virtual void unknown920();
    virtual void unknown928();
    virtual void unknown930();
    virtual void unknown938();
    virtual void unknown940();
    virtual void unknown948();
    virtual void unknown950();
    virtual void unknown958();
    virtual void unknown960();
    virtual void unknown968();
    virtual void unknown970();
    virtual void unknown978();
    virtual bool ShouldRespondToActorCollision(
        const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;

    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision& arCollision);

    bool IsBeingRidden() const;
    bool GetMount(NiPointer<Actor>&) const;
    bool IsEscortingPlayer();
    bool IsFollowing(Actor*);
    void InitiateBumpReactionPackage(TESObjectREFR*, bool, bool);

private:
    uint8_t unknown138[0x1C8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// src: PDB 1.10.155 (base, members)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x96E];
    bool bAiControlledFromPos : 1;  // DFE
    bool bAiControlledPackage : 1;
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;  // pPlayer (src: PDB 1.10.155)

extern SettingT<GameSettingCollection> fBigBumpSpeed;

// Another actor ran into this one. When this actor responds to it and the two positions differ in the plane, the AI
// process records a small bump (unless a bump is already set), the bump's direction relative to this actor's heading
// and the collision as the player's action. If the other actor is the player (not on an AI-controlled package, with
// this actor not escorting the player) or the player's mount: when this actor moves at the big-bump speed or faster,
// or the other sprints, and this actor does not follow the player, it starts the large bump reaction; otherwise it
// responds to a small bump, unless it already runs the bump reaction package. The memory context's other arguments
// do not reach the code: written false, __FILE__ and __LINE__.
BSContainer::ForEachResult Actor::OnActorCollision(const MovementMessageActorCollision& arCollision)
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
    BSPointerHandle<Actor> hotherActor = arCollision.QOtherActor();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spotherActor(hotherActor);
    if (spotherActor)
    {
        if (ShouldRespondToActorCollision(arCollision, spotherActor))
        {
            NiPoint3 deltaVec = spotherActor->data.Location - data.Location;
            if (deltaVec.x != 0.0f || deltaVec.y != 0.0f)
            {
                float bumpDirection = deltaVec.GetZAngleFromVector() - GetHeading();
                if (pCurrentProcess)
                {
                    TESPackage* runOncePackage = FUN_140e72bb0(pCurrentProcess);
                    if (pCurrentProcess->GetBumped() == BUMP_TYPE_NONE)
                        pCurrentProcess->SetBumped(BUMP_TYPE_SMALL);
                    pCurrentProcess->SetLastBumpDirection(bumpDirection);
                    pCurrentProcess->SetPlayerActionReactionType(PLAYER_ACTION_ACTOR_COLLISION);

                    NiPointer<Actor> spplayerMount;
                    if (spotherActor->IsBeingRidden())
                        DAT_145aa4388->GetMount(spplayerMount);

                    if ((spotherActor == DAT_145aa4388 && !DAT_145aa4388->bAiControlledPackage && !IsEscortingPlayer()) ||
                        spotherActor == spplayerMount)
                    {
                        if ((GetMovementSpeed() >= fBigBumpSpeed.uValue.f || spotherActor->GetSprinting()) &&
                            !IsFollowing(DAT_145aa4388))
                        {
                            pCurrentProcess->SetBumped(BUMP_TYPE_LARGE);
                            InitiateBumpReactionPackage(spotherActor, true, false);
                        }
                        else if (!runOncePackage || runOncePackage->GetPackType() != PTYPE_BUMP_REACTION)
                        {
                            pCurrentProcess->RespondToSmallBump(this, spotherActor);
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140db1730

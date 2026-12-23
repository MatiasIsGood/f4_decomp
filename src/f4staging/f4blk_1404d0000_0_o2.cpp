// src/f4staging/f4blk_1404d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>
#include "Actor.h"

// @f4 0x1404d0090
namespace f4m_1404d0090 {
class Actor;

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    ObjectRefHandle FUN_140411410();    // the handle of this reference
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    virtual bool vf600(bool arg);       // whether the actor is dead

    uint8_t pad20[0x384 - 0x20];
    ObjectRefHandle m_killer;           // 384
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsKiller, condition function)
bool Cmd_IsKiller_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    TESObjectREFR* killer = (TESObjectREFR*)param1;
    if (actor) {
        if (actor->vf600(false) && killer) {
            const uint32_t killerHandle = actor->m_killer.m_handle;
            if (killer->FUN_140411410().m_handle == killerHandle)
                result = 1.0f;
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("IsKiller >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404d0090

// @f4 0x1404d0150
namespace f4m_1404d0150 {
struct Actor;
struct ActorProcess;
struct ExtraDataList;
struct Weapon;
struct WeaponInstance;
struct ConditionLogger;

struct ActorVtable
{
    void (*baseMethods[192])();
    bool (*isCombatReady)(Actor* actor, bool allowPending);
};

struct Actor
{
    const ActorVtable* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    ActorProcess* GetProcess() const
    {
        const size_t processOffset = 0x300;
        return *reinterpret_cast<ActorProcess* const*>(reinterpret_cast<const char*>(this) + processOffset);
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct KillerReference
{
    Actor* reference;
};

struct KillerData
{
    void* vtable;
    KillerData* next;
    uint8_t extraType;
    uint32_t flags;
    void* cause;
    void* source;
    void* projectile;
    void* attackData;
    WeaponInstance* instance;
};

KillerData* FUN_1400971c0(ExtraDataList* list);
int32_t FUN_1404b07c0(const Weapon* weapon, const WeaponInstance* instance);
void FUN_141262e90(ConditionLogger* logger, const char* format, ...);

extern __declspec(thread) bool DAT_146a8c830;
extern ConditionLogger* DAT_1458e0ae0;

bool FUN_1404d0150(const KillerReference* killer, const Weapon* weapon, const void* conditionContext, float* result)
{
    Actor* reference = killer->reference;
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? reference : 0;
        if (actor && actor->GetProcess() && actor->vtable->isCombatReady(actor, false) && weapon)
        {
            WeaponInstance* instance = FUN_1400971c0(actor->GetExtraData())->instance;
            if (instance && FUN_1404b07c0(weapon, instance) >= 0)
            {
                *result = 1.0f;
            }
        }
    }

    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "IsKillerObject >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d0150

// @f4 0x1404d0220
namespace f4m_1404d0220 {
extern "C" int FUN_140165ba0(void* self, void* param);

extern "C" bool FUN_1404d0220(void* unused_rcx, void* rdx, void* r8, float* r9)
{
    if (r8 != nullptr && rdx != nullptr) {
        int result = FUN_140165ba0(reinterpret_cast<uint8_t*>(rdx) + 0x30, r8);
        *r9 = static_cast<float>(result);
    }
    return true;
}
}   // namespace f4m_1404d0220

// @f4 0x1404d0260
namespace f4m_1404d0260 {
class TESQuest;
class BGSStoryEvent;
class BGSPackageDataList;
class Actor;
namespace BGSMod { namespace Template {
    class Item;
}}

// src: PC_PDB_2019 0x1404d0260
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

extern const NiPoint3 DAT_145c08da0;

// src: RTTI. The movement queries are named for the speed and rotation they return.
struct IMovementState
{
    virtual void UnresolvedSlot0();
    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual float DoGetMovementSpeed() const;
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void DoGetMovementRotation(NiPoint3& rotation) const;

    // src: reasoned name for querying the rotation with its default value.
    NiPoint3 GetMovementRotation() const
    {
        NiPoint3 rotation = DAT_145c08da0;
        DoGetMovementRotation(rotation);
        return rotation;
    }
};

// src: RTTI. The movement interface is the primary base of ActorState.
class ActorState : public IMovementState
{
};

// src: RTTI. Partial layout through the next Actor base.
class MagicTarget
{
public:
    virtual ~MagicTarget();
private:

    uintptr_t unresolvedDispelState;
    uintptr_t unresolvedEffectState;
};

// src: RTTI. Partial declaration through the movement interface.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 0x1404d0260
class Script : public TESForm
{
public:
    static bool GetIsMovingConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

extern const float DAT_142c4b1b8;
extern const float DAT_142c49dd8;
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;
extern const float DAT_142c97374;
extern const float DAT_142c97378;
extern const float DAT_142c97384;

// src: PC_PDB_2019 0x1404d0260
bool Script::GetIsMovingConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    const unsigned char actorFormType = 0x41; // src: modding community, ACHR.
    Actor* actor = 0;
    afReturnValue = 0.0f;

    // Q14: Keep the action reference load after initializing the condition result.
    const uintptr_t actionRefAddress = reinterpret_cast<uintptr_t>(arData.pActionRef);
    TESObjectREFR* actionRef = reinterpret_cast<TESObjectREFR*>(actionRefAddress);
    if (actionRef)
        actor = actionRef->cFormType == actorFormType ? static_cast<Actor*>(actionRef) : actor;
    if (!actor)
        return true;

    const IMovementState& movement = *static_cast<Actor*>(actionRef);
    if (!(movement.DoGetMovementSpeed() >= DAT_142c4b1b8))
        return true;

    // src: reasoned names for the direction results selected by the rotation angle.
    enum MovingDirection
    {
        movingForward = 1,
        movingBackward = 2,
        movingLeft = 3,
        movingRight = 4
    };

    float movAngle = movement.GetMovementRotation().z;
    if (movAngle > DAT_142c49dd8)
        movAngle = fmodf(movAngle - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    else if (!(movAngle >= DAT_142c49ddc))
        movAngle = fmodf(movAngle - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;

    const float absAngle = movAngle < 0.0f ? -movAngle : movAngle;
    if (!(absAngle >= DAT_142c97374))
    {
        afReturnValue = movingForward;
        return true;
    }

    if (movAngle > 0.0f)
    {
        if (movAngle >= DAT_142c97378)
        {
            afReturnValue = movingBackward;
            return true;
        }
        afReturnValue = movingRight;
        return true;
    }
    else if (movAngle > DAT_142c97384)
    {
        afReturnValue = movingLeft;
        return true;
    }

    afReturnValue = movingBackward;
    return true;
}
}   // namespace f4m_1404d0260

// @f4 0x1404d0450
namespace f4m_1404d0450 {
struct Object;
struct Arg3;

struct Object
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};



unsigned char FUN_1404d0450(Object* apThis, unsigned __int64 auiArg1, void*, Arg3* apArg3)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (v0 != auiArg1)
	{
	apArg3->u0 = 0x3f800000;
	return 1;
	}
	}
	apArg3->u0 = 0;
	return 1;
}
}   // namespace f4m_1404d0450

// @f4 0x1404d0480
namespace f4m_1404d0480 {
// Reasoned: a script condition: 1 when the reference is empty, else 0.
bool FUN_1404d0480(void* const* reference, void* unk2, void* unk3, float* result)
{
    if (*reference)
        *result = 0.0f;
    else
        *result = 1.0f;
    return true;
}
}   // namespace f4m_1404d0480

// @f4 0x1404d04a0
namespace f4m_1404d04a0 {
struct ActorStats {
    uint8_t unk00[0x30];
    uint32_t level;
};

class TESObjectREFR {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual void v8e();
    virtual void v8f();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v9a();
    virtual void v9b();
    virtual void v9c();
    virtual void v9d();
    virtual void v9e();
    virtual void v9f();
    virtual void va0();
    virtual void va1();
    virtual void va2();
    virtual void va3();
    virtual void va4();
    virtual void va5();
    virtual void va6();
    virtual void va7();
    virtual void va8();
    virtual void va9();
    virtual void vaa();
    virtual void vab();
    virtual void vac();
    virtual void vad();
    virtual void vae();
    virtual void vaf();
    virtual void vb0();
    virtual void vb1();
    virtual void vb2();
    virtual void vb3();
    virtual void vb4();
    virtual void vb5();
    virtual void vb6();
    virtual void vb7();
    virtual void vb8();
    virtual void vb9();
    virtual void vba();
    virtual void vbb();
    virtual void vbc();
    virtual void vbd();
    virtual void vbe();
    virtual void vbf();
    virtual void vc0();
    virtual void vc1();
    virtual void vc2();
    virtual void vc3();
    virtual void vc4();
    virtual void vc5();
    virtual void vc6();
    virtual void vc7();
    virtual void vc8();
    virtual void vc9();
    virtual void vca();
    virtual void vcb();
    virtual void vcc();
    virtual void vcd();
    virtual void vce();
    virtual void vcf();
    virtual void vd0();
    virtual void vd1();
    virtual void vd2();
    virtual void vd3();
    virtual void vd4();
    virtual void vd5();
    virtual void vd6();
    virtual void vd7();
    virtual void vd8();
    virtual void vd9();
    virtual void vda();
    virtual void vdb();
    virtual void vdc();
    virtual void vdd();
    virtual void vde();
    virtual void vdf();
    virtual void ve0();
    virtual void ve1();
    virtual void ve2();
    virtual void ve3();
    virtual void ve4();
    virtual void ve5();
    virtual void ve6();
    virtual void ve7();
    virtual void ve8();
    virtual void ve9();
    virtual void vea();
    virtual void veb();
    virtual void vec();
    virtual void ved();
    virtual void vee();
    virtual void vef();
    virtual void vf0();
    virtual void vf1();
    virtual ActorStats* GetStats();

    uint8_t unk08[0x12];
    uint8_t formType;
};

__forceinline TESObjectREFR* AsActor(TESObjectREFR* ref) {
    return ref->formType == 0x41 ? ref : 0;
}

// Script condition: the subject actor's level.
bool FUN_1404d04a0(TESObjectREFR* const& subject, void* param1, void* param2, float& result) {
    result = 0;
    TESObjectREFR* actor = subject ? AsActor(subject) : 0;
    if (actor) {
        ActorStats* stats = actor->GetStats();
        if (stats) {
            result = static_cast<float>(stats->level);
        }
    }
    return true;
}
}   // namespace f4m_1404d04a0

// @f4 0x1404d0500
namespace f4m_1404d0500 {
// The object the value is read from.  src: reasoned name
struct SourceObject;

// The part of the vtable this function uses.  src: reasoned name
struct SourceVtable
{
    void* m_pUnused[0x790 / 8];
    void* (*m_pGetValue)(SourceObject* aSelf);
};

struct SourceObject
{
    SourceVtable* m_pVtable;    // +0x00
    char pad08[0x12];           // +0x08
    unsigned char m_ucField1A;  // +0x1A
};

// The object that holds the source.  src: reasoned name
struct ValueOwner
{
    SourceObject* m_pField0;  // +0x00
};

// The record the value is read from.  src: reasoned name
struct ValueRecord
{
    char pad0[0x18];
    unsigned int m_uiField18;  // +0x18
};

// Reads the source's value into the caller's slot when it is the wanted kind.
// src: reasoned name
bool FUN_1404d0500(ValueOwner* self, void* aArg2, void* aArg3, float* aOut)
{
    *(int*)aOut = 0;

    SourceObject* source = self->m_pField0;
    if (source)
    {
        SourceObject* match = (source->m_ucField1A == 0x41) ? source : NULL;
        if (match)
        {
            ValueRecord* record = (ValueRecord*)match->m_pVtable->m_pGetValue(match);
            if (record)
                *aOut = (float)record->m_uiField18;
        }
    }
    return true;
}
}   // namespace f4m_1404d0500

// @f4 0x1404d0560
namespace f4m_1404d0560 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess (the actor's current process)
class AIProcess {
public:
    bool FUN_140e3c420();               // whether the actor has planted an explosive
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetPlantedExplosive, condition function)
bool Cmd_GetPlantedExplosive_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            result = (float)actor->m_currentProcess->FUN_140e3c420();
    }
    return true;
}
}   // namespace f4m_1404d0560

// @f4 0x1404d05b0
namespace f4m_1404d05b0 {
// Tag byte read from the object held at +0xe0 of the reference.
struct ExtraData {
    char reserved[0x1a];
    uint8_t code;           // +0x1a
};

// The reference's +0xe0 field points at that extra data.
struct Reference {
    void* vtbl;             // +0x00
    char pad08[0xd8];
    ExtraData* extra;       // +0xe0
};

struct Query {
    Reference* reference;   // +0x00
};

// Object returned by the lookup; its sixth virtual slot yields a form type.
struct TypeInfo {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual uint32_t formType() = 0;    // vtable + 0x28
};

extern "C" TypeInfo* FUN_140151b70(uint8_t code);
extern "C" void FUN_141262e90(void* sink, const char* format, ...);
extern "C" void* DAT_1458e0ae0;
extern __declspec(thread) char g_146a8c830;

bool FUN_1404d05b0(Query* query, uint64_t type, void* unused, float* out)
{
    *(uint32_t*)out = 0;
    Reference* reference = query->reference;
    if (reference) {
        TypeInfo* info = FUN_140151b70(reference->extra->code);
        if (info && info->formType() == (uint32_t)type) {
            *out = 1.0f;
        }
    }
    if (g_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "GetIsObjectType is  >> %0.2f", (double)*out);
    }
    return true;
}
}   // namespace f4m_1404d05b0

// @f4 0x1404d0650
namespace f4m_1404d0650 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t FUN_140da2fb0(Actor* other);    // the faction relation of the actor to another
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFactionRelation, condition function)
bool Cmd_GetFactionRelation_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        Actor* other = param1 ? ((TESObjectREFR*)param1)->AsActor() : 0;
        if (actor && other)
            result = (float)actor->FUN_140da2fb0(other);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Faction Relation  >> %u", (uint32_t)result);
    }
    return true;
}
}   // namespace f4m_1404d0650

// @f4 0x1404d06f0
namespace f4m_1404d06f0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess (the actor's current process)
class AIProcess {
public:
    void* FUN_140e73910();              // the idle the actor played last
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLastIdlePlayed, condition function)
bool Cmd_IsLastIdlePlayed_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess->FUN_140e73910() == param1)
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("The last idle played was  >> %u", (uint32_t)result);
        }
    }
    return true;
}
}   // namespace f4m_1404d06f0

// @f4 0x1404d0780
namespace f4m_1404d0780 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

class BGSPerk;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t FUN_140da6600(BGSPerk* perk);    // the rank the actor has in a perk
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasPerk, condition function)
bool Cmd_HasPerk_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            const uint32_t rank = actor->FUN_140da6600((BGSPerk*)param1);
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Perk Rank >> %u", rank);
            if (rank)
                result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404d0780

// @f4 0x1404d0810
namespace f4m_1404d0810 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsPlayerTeammate() const { return (m_flags2D0 >> 26) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_flags2D0;                // 2d0 (bit 26: player teammate)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerTeammate, condition function)
bool Cmd_GetPlayerTeammate_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->IsPlayerTeammate())
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("Player teammate  >> %d", (int)result);
        }
    }
    return true;
}
}   // namespace f4m_1404d0810

// @f4 0x1404d0890
namespace f4m_1404d0890 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// stand-in: the player character (only the teammate count is used here)
struct PlayerCharacter {
    uint8_t pad00[0xcb0];
    uint32_t m_teammateCount;           // cb0
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: GetPlayerTeammateCount, condition function)
bool Cmd_GetPlayerTeammateCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_145aa4388->m_teammateCount;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Player teammate count  >> %d", (int)result);
    return true;
}
}   // namespace f4m_1404d0890

// @f4 0x1404d0b40
namespace f4m_1404d0b40 {
// Clears the result and returns true.
bool FUN_1404d0b40(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}
}   // namespace f4m_1404d0b40

// @f4 0x1404d0c90
namespace f4m_1404d0c90 {
// stand-in: HitData (what the actor was last hit by)
struct HitData {
    bool IsCritical() const { return (m_flags >> 3) & 1; }

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t pad0c8[0xd0 - 0xc8];
    int32_t m_location;                 // d0
};
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    HitData* FUN_140e006e0();           // the data of the last hit the actor took
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetLastHitCritical, condition function)
bool Cmd_GetLastHitCritical_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140e006e0())
            result = actor->FUN_140e006e0()->IsCritical() ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d0c90

// @f4 0x1404d0d10
namespace f4m_1404d0d10 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140dff960(void* target);   // whether a reference is the actor's combat target
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCombatTarget, condition function)
bool Cmd_IsCombatTarget_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef && params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140dff960(param1))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsCombatTarget >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d0d10

// @f4 0x1404d0db0
namespace f4m_1404d0db0 {
class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    float GetVATSAreaFree(TESObjectREFR* apTarget, float afAngle);
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetVATSRightAreaFreeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d0db0
bool Script::GetVATSRightAreaFreeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef && arData.pActionRef->AsActor()) {
        afReturnValue = static_cast<Actor*>(arData.pActionRef)->GetVATSAreaFree(static_cast<TESObjectREFR*>(apParam1), 1.5707964f);
    }
    if (DAT_146a8c830) {
        ConsoleLog::GetSingleton()->PrintLine("VATSRightAreaFree >> %.2f", afReturnValue);
    }
    return true;
}
}   // namespace f4m_1404d0db0

// @f4 0x1404d0e30
namespace f4m_1404d0e30 {
// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

extern "C" const char DAT_142c94fa8[];  // "VATSLeftAreaFree >> %.2f"
extern "C" void* DAT_1458e0ae0;         // ConsoleLog instance  // src: PDB 1.10.155
extern "C" __declspec(thread) char DAT_146a8c830;  // console output enabled  // src: PDB 1.10.155

// Actor::GetVATSAreaFree  // src: PDB 1.10.155
extern "C" float FUN_140da7720(Actor* apActor, TESObjectREFR* apTarget, float aAngle);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void FUN_141262e90(void* apLog, const char* fmt, ...);

// Script::GetVATSLeftAreaFreeConditionFunction  // src: PDB 1.10.155
char FUN_1404d0e30(ConditionCheckParams* arData, TESObjectREFR* apParam1, void* apParam2, float* afReturnValue)
{
    Actor* v4 = nullptr;
    *afReturnValue = 0.0f;

    if (arData->pActionRef != nullptr)
    {
        Actor* pActionRef = reinterpret_cast<Actor*>(arData->pActionRef);
        v4 = (pActionRef->cFormType == 65) ? pActionRef : nullptr;
        if (v4 != nullptr)
            *afReturnValue = FUN_140da7720(pActionRef, apParam1, 4.712389f);
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c94fa8, (double)*afReturnValue);

    return 1;
}
}   // namespace f4m_1404d0e30

// @f4 0x1404d0eb0
namespace f4m_1404d0eb0 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;

    bool IsActor() const { return type == 0x41; }
};

struct Actor : Form {};
struct VATSContext;
struct VATSLogger;

extern float DAT_1459d9d7c;
extern float DAT_1459d9d80;
extern VATSLogger* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

float FUN_140da7720(const Actor* actor, const VATSContext* context, float angle);
void FUN_141262e90(VATSLogger* logger, const char* format, ...);

bool FUN_1404d0eb0(const Form* const* subject, const VATSContext* context, const void*, float* result)
{
    memset(result, 0, sizeof(*result));
    const Form* form = *subject;
    if (form)
    {
        const Actor* actor = form->IsActor() ? static_cast<const Actor*>(form) : nullptr;
        if (actor)
        {
            *result = FUN_140da7720(static_cast<const Actor*>(form), context, DAT_1459d9d7c - DAT_1459d9d80);
        }
    }

    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "VATSBackRightAreaFree >> %.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404d0eb0

// @f4 0x1404d0f40
namespace f4m_1404d0f40 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float FUN_140da7720(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
};

extern float DAT_1459d9d7c;             // VATS camera angle offset
extern float DAT_1459d9d80;             // VATS back-left camera angle

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackLeftAreaFree, condition function)
bool Cmd_GetVATSBackLeftAreaFree_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7720((TESObjectREFR*)param1, DAT_1459d9d7c + DAT_1459d9d80);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSBackLeftAreaFree >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d0f40

// @f4 0x1404d0fd0
namespace f4m_1404d0fd0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float FUN_140da7720(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackAreaFree, condition function)
bool Cmd_GetVATSBackAreaFree_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        if (params.m_actionRef->AsActor())
            result = ((Actor*)params.m_actionRef)->FUN_140da7720((TESObjectREFR*)param1, 3.14159265f);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("VATSBackAreaFree >> %.2f", result);
    return true;
}
}   // namespace f4m_1404d0fd0

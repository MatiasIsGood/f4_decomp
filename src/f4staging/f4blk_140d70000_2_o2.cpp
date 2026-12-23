// src/f4staging/f4blk_140d70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140d72050
namespace f4m_140d72050 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x130];
    int m130; // +0x130
    uint8_t pad134[0x19c];
    unsigned int m2d0; // +0x2d0
    uint8_t pad2d4[0x44];
    Object2* m318; // +0x318
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual unsigned char vf4();
};

extern unsigned char DAT_1465946b8[];

bool FUN_140d72050(Object* apArg1)
{
    Object3* result;
    unsigned char result2;
    if ((((uint8_t)(apArg1->m2d0 >> 4) & 1)) == 0)
    {
        if (!((((unsigned int)apArg1->m130 >> 0x15) & 0xf) != 0 && (((unsigned int)apArg1->m130 >> 0x15) & 0xf) != 7))
        {
            goto L_4f;
        }
    }
    if (apArg1->m318 != 0)
    {
        result = (Object3*)apArg1->m318->vf3(DAT_1465946b8);
        if (result != 0)
        {
            result2 = result->vf4();
            if (result2 == 0)
            {
                L_4f: ;
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140d72050

// @f4 0x140d72200
namespace f4m_140d72200 {
extern "C" void FUN_140d720c0(void* self, float value);

struct VTable_140d72200 {
    uint64_t unk_field_1[199];
    float (*func638)(void* self);
};

struct Object_140d72200 {
    VTable_140d72200* vtable;
};

extern "C" void FUN_140d72200(Object_140d72200* self, float delta)
{
    float base = self->vtable->func638(self);
    FUN_140d720c0(self, base + delta);
}
}   // namespace f4m_140d72200

// @f4 0x140d72240
namespace f4m_140d72240 {
struct Object_140d72240
{
    char pad[0x128];
    char sub[0x1d8];
    void* target;               // 0x300
};

uint16_t FUN_140e23040(void* sub) throw();

bool FUN_140d72240(Object_140d72240* self)
{
    return self->target ? (FUN_140e23040(self->sub) & 0x481) == 0x81 : false;
}
}   // namespace f4m_140d72240

// @f4 0x140d72290
namespace f4m_140d72290 {
extern float DAT_14371b6d8;
extern float DAT_142c48d60;
extern float DAT_142c4b1a0;
extern char DAT_146594b18[];

struct Query_140d72290 {
    float value[0x1c];
};

struct Source_140d72290 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Cast(const void* type);
};

struct Target_140d72290 {
    virtual void Slot0();
    virtual float Value();
};

struct Provider_140d72290 {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual bool Fill(Query_140d72290* out);
};

struct Owner_140d72290 {
    char pad000[0x128];
    Provider_140d72290 provider;
    char pad130[0x318 - 0x128 - sizeof(void*)];
    Source_140d72290* source;

    bool FUN_140d72290();
};

bool Owner_140d72290::FUN_140d72290()
{
    Target_140d72290* target;
    if (source)
        target = (Target_140d72290*)source->Cast(DAT_146594b18);
    else
        target = 0;
    Query_140d72290 query;
    for (int i = 0; i < 0x1c; i++)
        query.value[i] = 0.0f;
    bool result = false;
    if (target && provider.Fill(&query)) {
        float a = DAT_14371b6d8;
        float one = DAT_142c48d60;
        float blend = (a + one) * DAT_142c4b1a0;
        float threshold = (one - blend) * query.value[9] + query.value[10] * blend;
        result = target->Value() >= threshold;
    }
    return result;
}
}   // namespace f4m_140d72290

// @f4 0x140d72510
namespace f4m_140d72510 {
extern "C" {
    extern void FUN_140e04f60(void* rcx, uint32_t rdx, uint32_t r8);
}

struct FUN_140d72510_Object
{
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" void FUN_140d72510(FUN_140d72510_Object* self)
{
    if ((self->flags & 0x3800) == 0x800)
    {
        FUN_140e04f60(self, 0x30, 0);
    }
}
}   // namespace f4m_140d72510

// @f4 0x140d72540
namespace f4m_140d72540 {
// The follow-up action.  src: traced callee
extern "C" void FUN_140e04f60(void* self, uint32_t a2, uint32_t a3);

// The sub-object's virtual table; slot 18 is the query.  src: reasoned name
struct InnerVTable {
    void* m_pad000[18];
    void (*m_pMethod18)(void* self, uint32_t a2, int* a3);   // +0x90
};

// The sub-object.  src: reasoned name
struct Inner {
    InnerVTable* m_pVTable;   // +0x00
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x48];
    Inner m_inner;   // +0x48
};

// Queries the sub-object and runs the follow-up when positive.  src: reasoned name
void FUN_140d72540(Self* self)
{
    bool positive;

    {
        int local = 0;
        self->m_inner.m_pVTable->m_pMethod18(&self->m_inner, 14, &local);
        positive = local > 0;
    }

    if (positive)
        FUN_140e04f60(self, 0x37, 0);
}
}   // namespace f4m_140d72540

// @f4 0x140d72590
namespace f4m_140d72590 {
struct CombatStyle {
    uint8_t unk00[0x24];
    uint8_t type;
};

struct CombatController {
    uint8_t unk00[0x20];
    CombatStyle* style;
};

class CombatActor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual void UnkC7();
    virtual void UnkC8();
    virtual void UnkC9();
    virtual void UnkCA();
    virtual void UnkCB();
    virtual void UnkCC();
    virtual void UnkCD();
    virtual void UnkCE();
    virtual void UnkCF();
    virtual void UnkD0();
    virtual void UnkD1();
    virtual void UnkD2();
    virtual void UnkD3();
    virtual void UnkD4();
    virtual void UnkD5();
    virtual void UnkD6();
    virtual void UnkD7();
    virtual void UnkD8();
    virtual void UnkD9();
    virtual void UnkDA();
    virtual void UnkDB();
    virtual void UnkDC();
    virtual void UnkDD();
    virtual void UnkDE();
    virtual void UnkDF();
    virtual void UnkE0();
    virtual void UnkE1();
    virtual void UnkE2();
    virtual void UnkE3();
    virtual void UnkE4();
    virtual void UnkE5();
    virtual void UnkE6();
    virtual void UnkE7();
    virtual void UnkE8();
    virtual void UnkE9();
    virtual void UnkEA();
    virtual void UnkEB();
    virtual void UnkEC();
    virtual void UnkED();
    virtual void UnkEE();
    virtual void UnkEF();
    virtual void UnkF0();
    virtual void UnkF1();
    virtual void UnkF2();
    virtual void UnkF3();
    virtual void UnkF4();
    virtual void UnkF5();
    virtual void UnkF6();
    virtual void UnkF7();
    virtual void UnkF8();
    virtual void UnkF9();
    virtual void UnkFA();
    virtual void UnkFB();
    virtual void UnkFC();
    virtual void UnkFD();
    virtual bool IsInCombatOverride();

    uint8_t unk08[0x2f8];
    CombatController* combat;

    bool FUN_140d72590();
};

bool CombatActor::FUN_140d72590() {
    bool result = false;
    if (IsInCombatOverride()) {
        result = true;
    } else {
        CombatController* controller = combat;
        if (controller && controller->style && controller->style->type == 0x15)
            result = true;
    }
    return result;
}
}   // namespace f4m_140d72590

// @f4 0x140d72600
namespace f4m_140d72600 {
class BSHandleRefObject : public NiRefObject {};
class TESFile;
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESBoundObject;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};
template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
};
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess

    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }
};

class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class Perks;

class TESPackage;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

class ActorPackage
{
public:
    uint32_t uiUnknown0;            // meaning unknown
    uint32_t uiUnknown4;            // meaning unknown
    TESPackage* pPackage;           // +08 guess
    uint64_t uiUnknown10;           // meaning unknown
    uint32_t uiUnknown18;           // meaning unknown
    uint32_t uiUnknown1C;           // meaning unknown
    float fUnknown20;               // meaning unknown
    uint32_t uiPackageFlags;        // +24, copied from the base package (guess)

    // bit 18: allow swimming (name guessed from the package flag list)
    bool GetAllowSwimming() const { return (uiPackageFlags & 0x40000) != 0; }
};

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;    // +00
    MiddleHighProcessData* pMiddleHigh;  // +08
    HighProcessData* pHigh;              // +10
    ActorPackage CurrentPackage;         // +18
};

class CombatController
{
public:
    bool IsFleeing() const;
};

struct RACE_DATA
{
    uint64_t uiUnknown0;    // meaning unknown
    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t iFlags;        // +20 guess
};

class TESRace
{
public:
    virtual ~TESRace();
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    RACE_DATA Data;          // +180

    // flag names guessed from the race flag list (bit 6 swims, 7 flies, 8 walks, 11 no combat in water)
    bool GetSwims() const { return (Data.iFlags & 0x40) != 0; }
    bool GetFlies() const { return (Data.iFlags & 0x80) != 0; }
    bool GetWalks() const { return (Data.iFlags & 0x100) != 0; }
    bool GetNoCombatInWater() const { return (Data.iFlags & 0x800) != 0; }
    bool CanCombatInWater() const
    {
        bool bCan = false;
        if (GetSwims())
            bCan = !GetNoCombatInWater();
        return bCan;
    }
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;   // +300
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;  // +328
    TESFaction* pVendorFaction;  // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;  // +370
    uint32_t eCriticalStage;  // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    uint32_t hDialogueItemTarget;  // +37C BSPointerHandle, simplified to its 4 bytes
    uint32_t hCurrentCombatTarget;  // +380 BSPointerHandle, simplified to its 4 bytes
    uint32_t hMyKiller;  // +384 BSPointerHandle, simplified to its 4 bytes
    float fCheckMyDeadBodyTimer;  // +388
    float fVoiceTimer;  // +38C
    float fVoiceLengthTotal;  // +390
    float fUnderWaterTimer;  // +394
    int iThiefCrimeStamp;  // +398
    int iActionValue;  // +39C
    float fTimeronAction;  // +3A0
    uint32_t fCalculateVendorFactionTimer;  // +3A4 AITimeStamp, simplified to its 4 bytes
    unsigned int iIntimidateBribeDayStamp;  // +3A8
    float fEquippedWeight;  // +3AC
    // +3B0 AddedSpellsA (24 bytes, BSTSmallArray)
    uint64_t uiUnknown3B0;  // meaning unknown
    uint64_t uiUnknown3B8;  // meaning unknown
    uint64_t uiUnknown3C0;  // meaning unknown
    // +3C8 pMagicCastersA (32 bytes, ActorMagicCaster*[32B])
    uint64_t uiUnknown3C8;  // meaning unknown
    uint64_t uiUnknown3D0;  // meaning unknown
    uint64_t uiUnknown3D8;  // meaning unknown
    uint64_t uiUnknown3E0;  // meaning unknown
    // +3E8 pSelectedSpell (32 bytes, MagicItem*[32B])
    uint64_t uiUnknown3E8;  // meaning unknown
    uint64_t uiUnknown3F0;  // meaning unknown
    uint64_t uiUnknown3F8;  // meaning unknown
    uint64_t uiUnknown400;  // meaning unknown
    CastPowerItem* pCastPowerItems;  // +408
    TESForm* pSelectedPower;  // +410
    TESRace* pRace;  // +418
    Perks* pPerks;  // +420
    void* spBiped;  // +428 BSTSmartPointer<BipedAnim> simplified
    uint32_t AddingToOrRemovingFromScene;  // +430 BSNonReentrantSpinLock, simplified to its 4 bytes
    // +434 PerkArrayLock (8 bytes, BSReadWriteLock)
    uint32_t uiUnknown434;  // meaning unknown
    uint32_t uiUnknown438;  // meaning unknown
    unsigned int uiFlags;  // +43C
    unsigned int uiMoreFlags;  // +440

    bool IsFightingOrAlarmed() const;
    bool IsAllowedToSwim() const;

    // name guessed: bit test on uiMoreFlags
    bool IsMoreFlagSet(unsigned int uiMask) const { return (uiMoreFlags & uiMask) != 0; }
};

// src: PC_PDB_2019 0x140d72600
bool Actor::IsAllowedToSwim() const
{
    bool bResult = pRace->GetSwims();

    if (m_uFlags.GetBit(0x40000) || IsMoreFlagSet(0x800) ||
        (!pRace->GetWalks() && bResult && !pRace->GetFlies()))
    {
        bResult = true;
    }
    else if (IsFightingOrAlarmed())
    {
        if (pCombatController && !pRace->CanCombatInWater() && !pCombatController->IsFleeing())
            bResult = false;
    }
    else if (bResult)
    {
        if (pCurrentProcess && pCurrentProcess->CurrentPackage.pPackage)
        {
            const ActorPackage* pActorPackage = &pCurrentProcess->CurrentPackage;
            if (pActorPackage)
                bResult = pActorPackage->GetAllowSwimming();
        }
    }
    return bResult;
}
}   // namespace f4m_140d72600

// @f4 0x140d72700
namespace f4m_140d72700 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_145a013e0;
uint64_t FUN_14006b2a0();

uint8_t FUN_140d72700(int64_t argument1)

{
  char value1;
  int64_t value2;
  
  value2 = FUN_14006b2a0();
  value1 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(*(uint64_t *)(value2 + 0x660)), (uint64_t)(0)));
  if (value1 == '\0') {
    value1 = (char)((*reinterpret_cast<const StoredCallback2*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(DAT_145a013e0), (uint64_t)(0)));
    if (value1 == '\0') {
      return 0;
    }
  }
  return 1;
}
}   // namespace f4m_140d72700

// @f4 0x140d72760
namespace f4m_140d72760 {
extern char* DAT_145a01418;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d72760(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x50));
    char* value2 = DAT_145a01418;
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((arg0 + 0x50)))[1]((arg0 + 0x50), value2, 0);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace f4m_140d72760

// @f4 0x140d72790
namespace f4m_140d72790 {
// Resolves the object behind +0x300 (its +0x20 member, or FUN_14008b6a0 of +0x100 when that is missing or fails
// FUN_14071c7d0) and reports whether its flag bit 19 is set. Real name unknown.

struct FlaggedObject
{
    bool HasFlag19() const { return (flags >> 19) & 1; }

    char unk00[0x20];
    uint32_t flags;   // 20
};

struct Holder300
{
    char unk00[0x20];
    FlaggedObject* object;   // 20
};

bool FUN_14071c7d0(FlaggedObject* object);
FlaggedObject* FUN_14008b6a0(void* source);

struct ObjectD72790
{
    bool FUN_140d72790();

    char unk000[0x100];
    void* source;          // 100
    char unk108[0x300 - 0x108];
    Holder300* holder;     // 300
};

bool ObjectD72790::FUN_140d72790()
{
    bool result = false;
    if (holder) {
        FlaggedObject* object = holder->object;
        if (!object || FUN_14071c7d0(object))
            object = FUN_14008b6a0(source);
        if (object && object->HasFlag19())
            result = true;
    }
    return result;
}
}   // namespace f4m_140d72790

// @f4 0x140d72820
namespace f4m_140d72820 {
enum PROCEDURE { kProcedureWait = 12 };

class TESPackage
{
public:
    enum { kNoProcedureType = -1 };
    char formData[0x20];
    uint32_t : 16;
    uint32_t waiting : 1;
    uint32_t : 15;
    char packageData[0x9c];
    int procedureType;
};

class AIProcess
{
public:
    int GetProcedureIndexRunning() const;
};

// The running package can override the process's current package.
extern "C" TESPackage* FUN_140e2a710(AIProcess* process);
// Procedure sequences indexed by package procedure type.
extern "C" const PROCEDURE* DAT_143797790[];

class Actor
{
public:
    bool IsWaiting();
private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d72820
bool Actor::IsWaiting()
{
    if (pCurrentProcess) {
        const TESPackage* package = FUN_140e2a710(pCurrentProcess);
        if (package) {
            const int procedureType = package->procedureType;
            if (procedureType != TESPackage::kNoProcedureType && (package->waiting ||
                DAT_143797790[procedureType][pCurrentProcess->GetProcedureIndexRunning()] == kProcedureWait))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140d72820

// @f4 0x140d728a0
namespace f4m_140d728a0 {
// The base object: its form type at +0x24 and a table row index at +0xc0.
struct BaseObject_140d728a0
{
    char pad00[0x24];
    uint8_t formType;       // 0x24
    char pad25[0xc0 - 0x25];
    int32_t row;            // 0xc0
};

struct Item_140d728a0
{
    // The base object when it is of form type 3, else null.
    BaseObject_140d728a0* GetTypedBase() const { return base && base->formType == 3 ? base : 0; }

    char pad00[0x20];
    BaseObject_140d728a0* base;     // 0x20
};

bool FUN_140e73bb0(Item_140d728a0* item);
int32_t FUN_140e2a740(Item_140d728a0* item);

extern int32_t* DAT_143797790[];

struct Owner_140d728a0
{
    bool FUN_140d728a0();

    char pad000[0x300];
    Item_140d728a0* item;   // 0x300
};

// True when the held item passes FUN_140e73bb0, or when its base is of form type 3 and its table entry is 5.
bool Owner_140d728a0::FUN_140d728a0()
{
    if (item)
    {
        bool result = FUN_140e73bb0(item);
        if (!result)
        {
            if (BaseObject_140d728a0* typed = item->GetTypedBase())
            {
                int32_t row = typed->row;
                if (DAT_143797790[row][FUN_140e2a740(item)] == 5)
                    result = true;
                return result;
            }
        }
        return result;
    }
    return false;
}
}   // namespace f4m_140d728a0

// @f4 0x140d72930
namespace f4m_140d72930 {
struct Actor;

struct ActorVTable
{
    uint8_t pad0[0x2d0];
    bool (*check)(Actor*);
};

struct ReleaseObject
{
    void** vtable;
    long refCount;
};

struct ControllerContext
{
    uint8_t pad0[0x2a0];
    uint8_t stateContext;
};

struct Actor
{
    uint8_t pad0[0x20];
    void** refVtable;
    long refCount;
    uint8_t pad2c[0x2d4];
    void* aiProcess;

    bool FUN_140d72930();
};

extern "C" bool FUN_140e0f810(Actor*, Actor**);
extern "C" ControllerContext* FUN_140e72d50(void*);
extern "C" int FUN_1416a60d0(void*);

bool Actor::FUN_140d72930()
{
    bool bJumping = false;
    Actor* controller = 0;
    if (FUN_140e0f810(this, &controller))
    {
        bool bState = false;
        if (controller->aiProcess != 0)
        {
            ControllerContext* context = FUN_140e72d50(controller->aiProcess);
            if (context == 0)
                goto L_false;
            void* stateContext = &context->stateContext;
            if (FUN_1416a60d0(stateContext) == 2)
                goto L_true;
            if (FUN_1416a60d0(stateContext) == 1)
                goto L_true;
            if (FUN_1416a60d0(stateContext) != 6)
                goto L_false;
            if (((ActorVTable*)*(void**)this)->check(this))
                goto L_false;
        }
        else
        {
            goto L_false;
        }
    L_true:
        bState = true;
        goto L_after;
    L_false:
        bState = false;
    L_after:
        bJumping = bState;
    }
    if (controller != 0)
    {
        ReleaseObject* ref = (ReleaseObject*)((uint8_t*)controller + 0x20);
        long oldCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((oldCount & 0x3ff) == 0)
            ((void (**)(ReleaseObject*))ref->vtable)[1](ref);
    }
    return bJumping;
}
}   // namespace f4m_140d72930

// @f4 0x140d72a90
namespace f4m_140d72a90 {
struct Owner_140d72a90
{
    char unk000[0x300];
    void* linkedObject;
};

struct LinkedObject_140d72a90
{
    char unk00[0x24];
    uint8_t kind;
};

LinkedObject_140d72a90* FUN_140e2a710(void* object);

bool FUN_140d72a90(Owner_140d72a90* owner)
{
    bool result = false;
    void* object = owner->linkedObject;
    if (object != 0)
    {
        LinkedObject_140d72a90* linked = FUN_140e2a710(object);
        if (linked != 0)
        {
            if (linked->kind == 0x1d)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140d72a90

// @f4 0x140d72c90
namespace f4m_140d72c90 {
struct PackageFlags {
    void *owner, *active;
    char packageData[0x18];
    unsigned short flags;
    bool blocked(unsigned bit) const { return (flags >> bit) & 1; }
};
struct ActorProcess {
    char processState[0x18];
    PackageFlags package;
};
struct Actor;
struct ActorMethods {
    void *slots[0x2e0 / sizeof(void*)];
    void *(*getTarget)(Actor *);
};
struct Actor {
    const ActorMethods *methods;
    char referenceState[0x2f8];
    ActorProcess *process;
    char actorState[0x43e - 0x308];
    unsigned char flags;
    char playerState[0xe01 - 0x43f];
    unsigned char playerFlags;
};
extern Actor *DAT_145aa4388;
extern bool FUN_140e3b010(ActorProcess *);
extern PackageFlags *FUN_140e72d30(ActorProcess *);
extern bool FUN_140da6f10(Actor *, Actor *);

bool FUN_140d72c90(Actor *actor, int action) {
    bool allowed = false;
    if (actor->process && FUN_140e3b010(actor->process))
        allowed = true;
    else if (actor->process) {
        PackageFlags *package = actor->process->package.active ? &actor->process->package : 0;
        if (actor->flags & 1)
            package = FUN_140e72d30(actor->process);
        if (package) {
            switch (action) {
            case 0:
                if (!package->blocked(0))
                    allowed = true;
                break;
            case 1:
                if (!package->blocked(1))
                    allowed = true;
                break;
            case 2:
                if (!package->blocked(2))
                    allowed = true;
                break;
            case 3:
                if (!package->blocked(3))
                    allowed = true;
                break;
            case 4:
                if (!package->blocked(4))
                    allowed = true;
                break;
            case 5:
                if (!package->blocked(5))
                    allowed = true;
                break;
            case 6:
                if (!package->blocked(6))
                    allowed = true;
                break;
            case 7:
                if (!package->blocked(7) || (!package->blocked(10) && DAT_145aa4388->methods->getTarget(DAT_145aa4388)) ||
                    (FUN_140da6f10(actor, DAT_145aa4388) && (DAT_145aa4388->playerFlags & 0x80)))
                    allowed = true;
                break;
            case 8:
                if (!package->blocked(8))
                    allowed = true;
                break;
            case 9:
                if (!package->blocked(9))
                    allowed = true;
                break;
            }
        } else {
            allowed = false;
        }
    }
    return allowed;
}
}   // namespace f4m_140d72c90

// @f4 0x140d72f00
namespace f4m_140d72f00 {
// Reasoned: FUN_1403f7980 while bit 3 of the flags at 0x2d0 is set, else NULL.
struct FUN_140d72f00_Object
{
    void* FUN_1403f7980();
    void* FUN_140d72f00();
    bool IsBit3() const { return ((flags >> 3) & 1) ? true : false; }

    uint8_t  unk000[0x2d0];
    uint32_t flags; // 0x2d0
};

void* FUN_140d72f00_Object::FUN_140d72f00()
{
    if (IsBit3())
        return FUN_1403f7980();
    return NULL;
}
}   // namespace f4m_140d72f00

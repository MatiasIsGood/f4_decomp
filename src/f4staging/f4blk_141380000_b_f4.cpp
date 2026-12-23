// src/f4staging/f4blk_141380000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14138b150
namespace f4m_14138b150 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class TESActorBase : public TESForm
{
};

class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
    TESNPC* GetNPC() const;
    void AddRemoveRelationsonOwnershipFactionsToPlayer(bool abAdd, unsigned int auiRank);
    void ClearCachedFactionFightReaction(Actor* apOther);
};

class PlayerCharacter : public Actor
{
};

// src: PC_PDB_2019 (BGSRelationship)
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
        LOVER,
        ALLY,
        CONFIDANT,
        FRIEND,
        ACQUAINTANCE,
        RIVAL,
        FOE,
        ENEMY,
        ARCHNEMESIS
    };

    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC* apNPC1, const TESNPC* apNPC2);
    static RELATIONSHIP_LEVEL NumericValueToRelationship(int aiValue);
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);
};

// src: PC_PDB_2019 (BGSRelationshipChangeRankEvent)
class BGSRelationshipChangeRankEvent
{
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR* apRef1, TESObjectREFR* apRef2, unsigned int auiOldRank, unsigned int auiNewRank);

    unsigned int hRef1;
    unsigned int hRef2;
    unsigned int uiOldRank;
    unsigned int uiNewRank;
};

extern unsigned int DAT_14374ab18;

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BGSStoryEventManager)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int AddRelationshipChangeRankEvent(const BGSRelationshipChangeRankEvent& arEvent) { return AddEvent(DAT_14374ab18, &arEvent); }

protected:
    unsigned int AddEvent(unsigned int auiEventIndex, const void* apEvent);
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern PlayerCharacter* DAT_145aa4388;
extern const unsigned int DAT_143714428[];

namespace GameScript
{
// src: PC_PDB_2019 0x14138b150
void mem_Actor_SetRelationshipRank(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1, int arg2)
{
    if (arg1)
    {
        TESActorBase* pSelfBase = apSelf->GetActorBase();
        TESActorBase* pOtherBase = arg1->GetActorBase();
        TESNPC* pPlayerBase = DAT_145aa4388->GetNPC();
        Actor* pNonPlayer = 0;
        if (pSelfBase == pPlayerBase)
            pNonPlayer = arg1->cFormType == 0x41 ? arg1 : 0;
        else if (pOtherBase == pPlayerBase)
            pNonPlayer = apSelf->cFormType == 0x41 ? apSelf : 0;

        if (pSelfBase && pOtherBase)
        {
            TESNPC* pSelfNPC = static_cast<TESNPC*>(pSelfBase);
            TESNPC* pOtherNPC = static_cast<TESNPC*>(pOtherBase);
            BGSRelationship::RELATIONSHIP_LEVEL eOldLevel = BGSRelationship::GetRelationshipLevel(pSelfNPC, pOtherNPC);
            BGSRelationship::RELATIONSHIP_LEVEL eNewLevel = BGSRelationship::NumericValueToRelationship(arg2);
            if (pNonPlayer)
            {
                if (eOldLevel < BGSRelationship::ACQUAINTANCE)
                    pNonPlayer->AddRemoveRelationsonOwnershipFactionsToPlayer(false, eOldLevel);
                if (eNewLevel < BGSRelationship::ACQUAINTANCE)
                    pNonPlayer->AddRemoveRelationsonOwnershipFactionsToPlayer(true, eNewLevel);
            }
            BGSRelationship::SetRelationshipLevel(pSelfNPC, pOtherNPC, eNewLevel);
            apSelf->ClearCachedFactionFightReaction(arg1);
            if (eNewLevel != eOldLevel)
            {
                BGSRelationshipChangeRankEvent changerelationshipEvent(apSelf, arg1, DAT_143714428[eOldLevel], DAT_143714428[eNewLevel]);
                BGSStoryEventManager::QInstance().AddRelationshipChangeRankEvent(changerelationshipEvent);
            }
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot set relationship rank with a None actor"), auiStackID, BSScript::Severity_Error);
    }
}
} // namespace GameScript
}   // namespace f4m_14138b150

// @f4 0x14138b8a0
namespace f4m_14138b8a0 {
// Papyrus native: start combat between two actors. Reports why it cannot start (target is
// None, actor is the player, dead, has no AI process, or is in a dialogue) and otherwise hands
// the pair to the combat manager.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_FUN_141b41ca0 cached;      // +0x10
};
}
}

class Actor {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual bool IsDead(bool notEssential);
};

struct ActorFields {
    uint8_t unk000[0x300];
    void* currentProcess;   // +0x300
};



class IVirtualMachine {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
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
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>& err, uint32_t stackID, int severity);
};

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* initState);
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
    BSString() : data(0), length(0), capacity(0) {}
};

extern Actor* DAT_1459d6fd0;
extern "C" const char DAT_142d94b98[];
extern void* DAT_145ac64f0;
void FUN_140044040(BSString* s, const char* text, uint32_t maxLength);
void FUN_141359110(Actor* who, const char* message, IVirtualMachine* vm, uint32_t stackID, int severity);
bool FUN_140da8e80(Actor* actor);
void FUN_140d59c60(void* combatManager, Actor* actor, Actor* target, bool flag);

static inline void FreeString(BSString& s)
{
    char* data = s.data;
    if (data) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
    }
}

void FUN_14138b8a0(IVirtualMachine* vm, uint32_t stackID, Actor* actor, Actor* target, bool flag)
{
    if (target) {
        if (actor == DAT_1459d6fd0 || actor->IsDead(false) || target->IsDead(false)
            || !((ActorFields*)actor)->currentProcess || !((ActorFields*)target)->currentProcess) {
            BSString msg;
            FUN_140044040(&msg, "Cannot start combat: ", 0);
            if (actor == DAT_1459d6fd0)
                FUN_141359110(actor, DAT_142d94b98, vm, stackID, 2);
            else if (actor->IsDead(false))
                FUN_141359110(actor, "Actor is dead, cannot start combat", vm, stackID, 2);
            else if (target->IsDead(false))
                FUN_141359110(target, "Actor is dead, cannot start combat", vm, stackID, 2);
            else if (!((ActorFields*)actor)->currentProcess)
                FUN_141359110(actor, "Actor has no AI process, cannot start combat", vm, stackID, 2);
            else
                FUN_141359110(target, "Actor has no AI process, cannot start combat", vm, stackID, 2);
            FreeString(msg);
        } else if (FUN_140da8e80(actor) && target != DAT_1459d6fd0) {
            FUN_141359110(actor, "Actor is in a dialogue, cannot start combat", vm, stackID, 2);
        } else {
            FUN_140d59c60(DAT_145ac64f0, actor, target, flag);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> err("Cannot start combat with a None actor");
        vm->PostError(err, stackID, 2);
    }
}
}   // namespace f4m_14138b8a0

// @f4 0x14138bb60
namespace f4m_14138bb60 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

class Actor;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm, Actor vtable slots)
class TESForm
{
public:
    virtual void Unk000();  // 0x0
    virtual void Unk008();  // 0x8
    virtual void Unk010();  // 0x10
    virtual void Unk018();  // 0x18
    virtual void Unk020();  // 0x20
    virtual void Unk028();  // 0x28
    virtual void CopyComponent();  // 0x30
    virtual void InitializeData();  // 0x38
    virtual void ClearData();  // 0x40
    virtual void Load();  // 0x48
    virtual void Unk050();  // 0x50
    virtual void LoadEdit();  // 0x58
    virtual void Unk060();  // 0x60
    virtual void AddChange();  // 0x68
    virtual void Unk070();  // 0x70
    virtual void Unk078();  // 0x78
    virtual void CheckSaveGame();  // 0x80
    virtual void SaveGame();  // 0x88
    virtual void LoadGame();  // 0x90
    virtual void InitLoadGame();  // 0x98
    virtual void FinishLoadGame();  // 0xa0
    virtual void Revert();  // 0xa8
    virtual void Unk0B0();  // 0xb0
    virtual void TESForm_GetLastSourceFile();  // 0xb8
    virtual void GetFile();  // 0xc0
    virtual void Unk0C8();  // 0xc8
    virtual void GetFormDetailedString();  // 0xd0
    virtual void Unk0D8();  // 0xd8
    virtual void Unk0E0();  // 0xe0
    virtual void Unk0E8();  // 0xe8
    virtual void Unk0F0();  // 0xf0
    virtual void Unk0F8();  // 0xf8
    virtual void Unk100();  // 0x100
    virtual void IsFlagged();  // 0x108
    virtual void GetObstacle();  // 0x110
    virtual void Unk118();  // 0x118
    virtual void Unk120();  // 0x120
    virtual void Unk128();  // 0x128
    virtual void SetOnLocalMap();  // 0x130
    virtual void Unk138();  // 0x138
    virtual void Unk140();  // 0x140
    virtual void SetAltered();  // 0x148
    virtual void Unk150();  // 0x150
    virtual void Unk158();  // 0x158
    virtual void Unk160();  // 0x160
    virtual void Unk168();  // 0x168
    virtual void Unk170();  // 0x170
    virtual void Unk178();  // 0x178
    virtual void Unk180();  // 0x180
    virtual void IsWater();  // 0x188
    virtual void Unk190();  // 0x190
    virtual void Unk198();  // 0x198
    virtual void Unk1A0();  // 0x1a0
    virtual void GetTextForParsedSubTag();  // 0x1a8
    virtual void Copy();  // 0x1b0
    virtual void BelongsInGroup();  // 0x1b8
    virtual void Unk1C0();  // 0x1c0
    virtual void Unk1C8();  // 0x1c8
    virtual void Unk1D0();  // 0x1d0
    virtual void Unk1D8();  // 0x1d8
    virtual void Unk1E0();  // 0x1e0
    virtual void Unk1E8();  // 0x1e8
    virtual void Unk1F0();  // 0x1f0
    virtual void Unk1F8();  // 0x1f8
    virtual void Unk200();  // 0x200
    virtual void SetFormID();  // 0x208
    virtual void Unk210();  // 0x210
    virtual void Unk218();  // 0x218
    virtual void Unk220();  // 0x220
    virtual void Unk228();  // 0x228
    virtual void Unk230();  // 0x230
    virtual void Unk238();  // 0x238
    virtual void Unk240();  // 0x240
    virtual void Unk248();  // 0x248
    virtual void Predestroy();  // 0x250
    virtual void Unk258();  // 0x258
    virtual void Unk260();  // 0x260
    virtual void GetEditorLocation();  // 0x268
    virtual void Unk270();  // 0x270
    virtual void Unk278();  // 0x278
    virtual void Update3DPosition();  // 0x280
    virtual void UpdateSoundCallBack();  // 0x288
    virtual void SetDialoguewithPlayer();  // 0x290
    virtual void Unk298();  // 0x298
    virtual void Unk2A0();  // 0x2a0
    virtual void Unk2A8();  // 0x2a8
    virtual void Unk2B0();  // 0x2b0
    virtual void Unk2B8();  // 0x2b8
    virtual void Unk2C0();  // 0x2c0
    virtual void Unk2C8();  // 0x2c8
    virtual void DoesFloat();  // 0x2d0
    virtual void Unk2D8();  // 0x2d8
    virtual void Unk2E0();  // 0x2e0
    virtual void SetCurrentScene();  // 0x2e8
    virtual void UpdateInDialogue();  // 0x2f0
    virtual void Unk2F8();  // 0x2f8
    virtual void Unk300();  // 0x300
    virtual void StopCurrentDialogue();  // 0x308
    virtual void FadeCurrentDialogue();  // 0x310
    virtual void Unk318();  // 0x318
    virtual void Unk320();  // 0x320
    virtual void SetActorCause();  // 0x328
    virtual void Unk330();  // 0x330
    virtual void Unk338();  // 0x338
    virtual void GetActorHeightOrRefBound();  // 0x340
    virtual void Unk348();  // 0x348
    virtual void CopyDword2D8To0And2DCTo4And2E0To8();  // 0x350
    virtual void SetStartingPosition();  // 0x358
    virtual void UpdateRefLight();  // 0x360
    virtual void RemoveItem();  // 0x368
    virtual void AddWornOutfitImpl();  // 0x370
    virtual void AddWornItem();  // 0x378
    virtual void ApplyBuildData();  // 0x380
    virtual void DoTrap();  // 0x388
    virtual void SetEquipStateLocked();  // 0x390
    virtual void Unk398();  // 0x398
    virtual void UnequipArmorFromSlot();  // 0x3a0
    virtual void RemoveAllObjectsWorn();  // 0x3a8
    virtual void PostRemoveWornObject();  // 0x3b0
    virtual void Unk3B8();  // 0x3b8
    virtual void Unk3C0();  // 0x3c0
    virtual void AdjustItemWeight();  // 0x3c8
    virtual void AddObjecttoContainer();  // 0x3d0
    virtual void GetLookingAtLocation();  // 0x3d8
    virtual void GetMagicCaster();  // 0x3e0
    virtual void Unk3E8();  // 0x3e8
    virtual void Unk3F0();  // 0x3f0
    virtual void Unk3F8();  // 0x3f8
    virtual void Unk400();  // 0x400
    virtual void GetFaceNodeSkinned();  // 0x408
    virtual void Unk410();  // 0x410
    virtual void Unk418();  // 0x418
    virtual void DetachHavok();  // 0x420
    virtual void InitHavok();  // 0x428
    virtual void Load3D();  // 0x430
    virtual void Release3DRelatedData();  // 0x438
    virtual void Set3D();  // 0x440
    virtual void ShouldBackgroundClone();  // 0x448
    virtual void Unk450();  // 0x450
    virtual void Get3D();  // 0x458
    virtual void Unk460();  // 0x460
    virtual void Unk468();  // 0x468
    virtual void Unk470();  // 0x470
    virtual void PopulateGraphProjectsToLoad();  // 0x478
    virtual void GetTESModel();  // 0x480
    virtual void Unk488();  // 0x488
    virtual void GetPhysicsTransform();  // 0x490
    virtual void GetBoundMin();  // 0x498
    virtual void GetBoundMax();  // 0x4a0
    virtual void Unk4A8();  // 0x4a8
    virtual void Unk4B0();  // 0x4b0
    virtual void GetBehaviorRootData();  // 0x4b8
    virtual void Unk4C0();  // 0x4c0
    virtual void InitNonNPCAnimation();  // 0x4c8
    virtual void CheckAndFixSkinAndBoneOrder();  // 0x4d0
    virtual void ModifyAnimationUpdateData();  // 0x4d8
    virtual void Unk4E0();  // 0x4e0
    virtual void ShouldSaveAnimationOnSaving();  // 0x4e8
    virtual void Unk4F0();  // 0x4f0
    virtual void UpdateAnimation();  // 0x4f8
    virtual void Unk500();  // 0x500
    virtual void Unk508();  // 0x508
    virtual void Unk510();  // 0x510
    virtual void GetCurrentBiped();  // 0x518
    virtual void Unk520();  // 0x520
    virtual void AttachWeapon();  // 0x528
    virtual void RemoveWeapon();  // 0x530
    virtual void CreateInventoryList();  // 0x538
    virtual void Unk540();  // 0x540
    virtual void Unk548();  // 0x548
    virtual void Unk550();  // 0x550
    virtual void MoveHavok();  // 0x558
    virtual void GetLinearVelocity();  // 0x560
    virtual void Unk568();  // 0x568
    virtual void Unk570();  // 0x570
    virtual void Unk578();  // 0x578
    virtual void Unk580();  // 0x580
    virtual void ResetInventory();  // 0x588
    virtual void GetCurrent3D();  // 0x590
    virtual void Unk598();  // 0x598
    virtual void Unk5A0();  // 0x5a0
    virtual void Unk5A8();  // 0x5a8
    virtual void Unk5B0();  // 0x5b0
    virtual void Unk5B8();  // 0x5b8
    virtual void Unk5C0();  // 0x5c0
    virtual void TryMoveToMiddleLow();  // 0x5c8
    virtual void TryChangeSkyCellActorsProcessLevel();  // 0x5d0
    virtual void Unk5D8();  // 0x5d8
    virtual void Unk5E0();  // 0x5e0
    virtual void SaveGameTest();  // 0x5e8
    virtual void Unk5F0();  // 0x5f0
    virtual void SetParentCell();  // 0x5f8
    virtual bool IsDead(bool abNotEssential) const;  // 0x600
    virtual void ProcessInWater();  // 0x608
    virtual void ApplyCurrent();  // 0x610
    virtual void Unk618();  // 0x618
    virtual void InitDefaultWornImpl();  // 0x620
    virtual void Unk628();  // 0x628
    virtual void Unk630();  // 0x630
    virtual void Unk638();  // 0x638
    virtual void Unk640();  // 0x640
    virtual void DrawWeaponMagicHands();  // 0x648
    virtual void SetPosition();  // 0x650
    virtual void KillDying();  // 0x658
    virtual void Resurrect();  // 0x660
    virtual void PutActorInChairBedQuick();  // 0x668
    virtual void PutActorOnMountQuick();  // 0x670
    virtual void Update();  // 0x678
    virtual void UpdateNoAI();  // 0x680
    virtual void UpdateMotionDrivenState();  // 0x688
    virtual void Unk690();  // 0x690
    virtual void PotentiallyFixRagdollState();  // 0x698
    virtual void UpdateNonRenderSafe();  // 0x6a0
    virtual void ShouldHandleEquipNow();  // 0x6a8
    virtual void Unk6B0();  // 0x6b0
    virtual void Unk6B8();  // 0x6b8
    virtual void Unk6C0();  // 0x6c0
    virtual void Unk6C8();  // 0x6c8
    virtual void Unk6D0();  // 0x6d0
    virtual void Unk6D8();  // 0x6d8
    virtual void Unk6E0();  // 0x6e0
    virtual void GetCurrentEyeLevel();  // 0x6e8
    virtual void SetDwordBitAt440Mask8();  // 0x6f0
    virtual void Unk6F8();  // 0x6f8
    virtual void Unk700();  // 0x700
    virtual void Unk708();  // 0x708
    virtual void Unk710();  // 0x710
    virtual void InitiateVampireFeedPackage(Actor* apTarget, TESObjectREFR* apFurniture);  // 0x718

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e753a0() const;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    char pad030[0x2d0];
    AIProcess* pCurrentProcess;
};

namespace BSScript
{
namespace ErrorLogger
{
enum Severity
{
    kInfo,
    kWarning,
    kError,
    kFatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

extern const char DAT_142d94c48[];
extern const char DAT_142d94c80[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// Resolves a reference handle into a smart pointer.
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x14138bb60
void mem_Actor_StartVampireFeed(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, Actor* arg1)
{
    if (arg1 && (arg1->cFormType == 0x41 ? arg1 : 0))
    {
        if (!arg1->IsDead(false) && arg1->pCurrentProcess)
        {
            NiPointer<TESObjectREFR> spFurniture = LookupRefByHandle(arg1->pCurrentProcess->FUN_140e753a0());
            apSelf->InitiateVampireFeedPackage(arg1, spFurniture);
        }
        else if (arg1->IsDead(false))
        {
            LogFormError(arg1, DAT_142d94c48, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
        else if (!arg1->pCurrentProcess)
        {
            LogFormError(apSelf, DAT_142d94c80, apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot start vampire feed with a None actor"), auiStackID, BSScript::Severity_Error);
    }
}
} // namespace GameScript
}   // namespace f4m_14138bb60

// @f4 0x14138bdf0
namespace f4m_14138bdf0 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer(T* apObject = 0) { (void)apObject; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    unsigned int GetFormID() const { return iFormID; }

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char cPad1B;
    unsigned int uiPad1C;
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const TESForm* apKeyword, const void* apData) const;
};

class ExtraDataList
{
public:
    char GetPowerArmorState() const;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    const IKeywordFormBase& GetKeywordBase() const { return *(const IKeywordFormBase*)((const char*)this + 0x50); }
    ExtraDataList* GetExtraList() const { return *(ExtraDataList* const*)((const char*)this + 0x100); }
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void InitiateClearPowerArmorExit();
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

class HandleManager;

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

namespace PowerArmor
{
BSPointerHandle<TESObjectREFR> GetArmorFurnitureHandle(const Actor& arActor);
bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appBlocker);
void SwitchFromPowerArmorStart(Actor& arActor);
void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
} // namespace PowerArmor

TESForm* FUN_1401e29d0();
void FUN_14138bda0(Actor* apActor);

extern Actor* DAT_1459d6fd0;
extern const char DAT_142d94cf0[];

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript


namespace BSScript
{
namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript


// src: PC_PDB_2019 0x14138bdf0 (inlined resolver wrapper)
template <class T>
static inline bool ResolveAfter_14138bdf0(BSPointerHandle<T> aHandle, NiPointer<T>& spOut)
{
    spOut.m_pObject = 0;
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spOut);
}

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x14138bdf0
void mem_Actor_SwitchToPowerArmor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    NiPointer<TESObjectREFR> sppreviousArmorFurniture;
    ResolveAfter_14138bdf0(PowerArmor::GetArmorFurnitureHandle(*apSelf), sppreviousArmorFurniture);
    if (sppreviousArmorFurniture)
    {
        if (arg1)
        {
            if (sppreviousArmorFurniture != arg1)
            {
                char ptemp[1024];
                FormatTextBuffer(ptemp, sizeof(ptemp), DAT_142d94cf0, arg1->GetFormID(), sppreviousArmorFurniture->GetFormID());
                LogFormError(apSelf, ptemp, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
            }
        }
        else if (PowerArmor::IsExitLocationClear(*apSelf, 0))
        {
            PowerArmor::SwitchFromPowerArmorStart(*apSelf);
        }
        else if (apSelf != DAT_1459d6fd0)
        {
            apSelf->InitiateClearPowerArmorExit();
        }
        return;
    }
    if (arg1)
    {
        if (arg1->IsFurniture() && arg1->GetKeywordBase().HasKeyword(FUN_1401e29d0(), 0))
        {
            PowerArmor::SwitchToPowerArmor(*apSelf, arg1, false);
            return;
        }
    }
    else if (apSelf->GetExtraList()->GetPowerArmorState() == 2)
    {
        FUN_14138bda0(apSelf);
        return;
    }
    LogFormError(arg1, "is not valid power armor furniture", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
}
} // namespace GameScript
}   // namespace f4m_14138bdf0

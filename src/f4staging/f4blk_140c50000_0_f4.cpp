// src/f4staging/f4blk_140c50000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <limits.h>

// @f4 0x140c50080
namespace f4m_140c50080 {
struct ActiveEffect;
struct Object2;
struct Object3;

struct ActiveEffect
{
    uint8_t pad0[0x50];
    Object2* pEffect;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object3
{
    uint8_t pad0[0x198];
    unsigned char m198;
};

struct ReplaceTagsFunc
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
};

extern int DAT_1438cce00;
extern bool DAT_1438cc980[];
extern __declspec(thread) int DAT_146a8c9c0;

char* FUN_1401b2e10(void*) throw();
bool FUN_140044040(void*, char*, uint64_t) throw();
__declspec(noalias) void FUN_140c51460(void*, ReplaceTagsFunc*) throw();
__declspec(noalias) void FUN_141b0f450(void*, void*) throw();
void FUN_141b0f2e0(void*, void*, int);

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void FUN_140c50080(ActiveEffect* apThis, void* arBuffer, char* apBeginTagFormat, uint8_t* apEndTagFormat)
{
    ReplaceTagsFunc func;
    ContextGuard guard(0x5c);

    
    func.m0 = 0;
    func.m8 = 0;
    func.m10 = apThis;
    func.m18 = apBeginTagFormat;
    func.m20 = apEndTagFormat;
    {

    char* text = FUN_1401b2e10(&apThis->pEffect->m10->m198);
    FUN_140044040(arBuffer, text, 0);
    }
    FUN_140c51460(arBuffer, &func);

    void* allocated = func.m0;
    if (allocated != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, allocated, 0);
    }
}
}   // namespace f4m_140c50080

// @f4 0x140c50a00
namespace f4m_140c50a00 {
class EffectItem;
class HandleManager;
class MagicItem;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: RTTI (numbered stand-ins for the virtual functions in front of UseSkill)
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
    virtual void Unk0c0();
    virtual void Unk0c1();
    virtual void Unk0c2();
    virtual void Unk0c3();
    virtual void Unk0c4();
    virtual void Unk0c5();
    virtual void Unk0c6();
    virtual void Unk0c7();
    virtual void Unk0c8();
    virtual void Unk0c9();
    virtual void Unk0ca();
    virtual void Unk0cb();
    virtual void Unk0cc();
    virtual void Unk0cd();
    virtual void Unk0ce();
    virtual void Unk0cf();
    virtual void Unk0d0();
    virtual void Unk0d1();
    virtual void Unk0d2();
    virtual void Unk0d3();
    virtual void Unk0d4();
    virtual void Unk0d5();
    virtual void Unk0d6();
    virtual void Unk0d7();
    virtual void Unk0d8();
    virtual void Unk0d9();
    virtual void Unk0da();
    virtual void Unk0db();
    virtual void Unk0dc();
    virtual void Unk0dd();
    virtual void Unk0de();
    virtual void Unk0df();
    virtual void Unk0e0();
    virtual void Unk0e1();
    virtual void Unk0e2();
    virtual void Unk0e3();
    virtual void Unk0e4();
    virtual void Unk0e5();
    virtual void Unk0e6();
    virtual void Unk0e7();
    virtual void Unk0e8();
    virtual void Unk0e9();
    virtual void Unk0ea();
    virtual void Unk0eb();
    virtual void Unk0ec();
    virtual void Unk0ed();
    virtual void Unk0ee();
    virtual void Unk0ef();
    virtual void Unk0f0();
    virtual void Unk0f1();
    virtual void Unk0f2();
    virtual void Unk0f3();
    virtual void Unk0f4();
    virtual void Unk0f5();
    virtual void Unk0f6();
    virtual void Unk0f7();
    virtual void Unk0f8();
    virtual void Unk0f9();
    virtual void Unk0fa();
    virtual void Unk0fb();
    virtual void Unk0fc();
    virtual void Unk0fd();
    virtual void Unk0fe();
    virtual void Unk0ff();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    // src: reasoned name (virtual slot 264: lets the actor use a skill by an amount, for a spell)
    virtual void UseSkill(void* apSkill, float afAmount, MagicItem* apSpell);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (MagicItem::SkillUsageData)
struct SkillUsageData
{
    EffectItem* pEffect;            // 00
    void* pSkill;                   // 08  ActorValueInfo
    float fMagnitude;               // 10
    bool bCustom;                   // 14
};

// src: RTTI (MagicItem; numbered stand-ins for the virtual functions in front of the casting type getter)
class MagicItem
{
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
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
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
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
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
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    // src: reasoned name (virtual slot 105: how the spell is cast; 2 is the concentration type)
    virtual int GetCastingType() const;
    virtual void Unk6a();
    virtual void Unk6b();
    virtual void Unk6c();
    virtual void Unk6d();
    virtual void Unk6e();
    virtual void Unk6f();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    // src: PC_PDB_2019 (MagicItem::GetSkillUsageData; virtual slot 116)
    virtual bool GetSkillUsageData(SkillUsageData& arData) const;
};

// src: PC_PDB_2019 (ActiveEffect: the members; the count of its BSIntrusiveRefCounted base sits at 08)
// src: RTTI (numbered stand-ins for the virtual functions in front of CheckCustomSkillUseConditions)
class ActiveEffect
{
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
    // src: PC_PDB_2019 (ActiveEffect::CheckCustomSkillUseConditions, overridden by ValueModifierEffect;
    // virtual slot 25)
    virtual bool CheckCustomSkillUseConditions() const;
    // src: PC_PDB_2019 (ActiveEffect::GetCustomSkillUseMagnitudeMultiplier; virtual slot 26)
    virtual float GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed) const;

    // src: reasoned name (the handle of the caster, by value)
    BSPointerHandle<Actor> GetCasterHandle() const { return hCaster; }

protected:
    bool CheckSkillUseConditions() const;
    void DoStandardCustomSkillUsage(float afSecondsElapsed);

public:
    uint32_t uiRefCount;                // 08
    uint32_t unk0C;                     // 0c
    // src: PC_PDB_2019 (HitEffectController, an ActiveEffectReferenceEffectController, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t PersistentSound;           // 30  sound handle
    BSPointerHandle<Actor> hCaster;     // 38
    void* spSourceNode;                 // 40
    MagicItem* pSpell;                  // 48
    EffectItem* pEffect;                // 50
    void* pTarget;                      // 58
    void* pSource;                      // 60
    void* pHitEffects;                  // 68
    MagicItem* pDisplacementSpell;      // 70
    float fElapsedSeconds;              // 78
    float fDuration;                    // 7c
    float fMagnitude;                   // 80
    uint32_t uiFlags;                   // 84
};

// src: PC_PDB_2019 0x140c50a00
void ActiveEffect::DoStandardCustomSkillUsage(float afSecondsElapsed)
{
    // Only a spell whose skill use conditions hold gives skill use.
    if (pSpell && CheckSkillUseConditions()) {
        // Ask the spell which skill it trains and by how much.
        SkillUsageData data;
        data.pEffect = pEffect;
        data.fMagnitude = 0.0f;
        data.pSkill = 0;
        data.bCustom = false;
        if (pSpell->GetSkillUsageData(data) && data.bCustom) {
            // A concentration spell gives skill use for the time it was held.
            if (pSpell->GetCastingType() == 2)
                data.fMagnitude *= afSecondsElapsed;
            data.fMagnitude *= GetCustomSkillUseMagnitudeMultiplier(afSecondsElapsed);
            // Hand the skill use to the caster; the reference is dropped at the end.
            // Q14: the lookup goes through an inline helper that returns the pointer; a holder handed straight to
            // GetSmartPointer changes which saved registers hold this and the caster.
            BSScopedHandleRef<Actor> spcaster(LookupActorByHandle(GetCasterHandle()));
            if (spcaster)
                spcaster->UseSkill(data.pSkill, data.fMagnitude, pSpell);
            // Mark the effect as having given its custom skill use.
            uiFlags |= 0x80000;
        }
    }
}
}   // namespace f4m_140c50a00

// @f4 0x140c50b30
namespace f4m_140c50b30 {
class HandleManager;
class MagicItem;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140e13750
    bool IsCasting(MagicItem* apSpell);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (EffectArchetypes: the archetype ids and their flag table)
namespace EffectArchetypes
{
    enum ArchetypeID
    {
    };

    // src: PC_PDB_2019 0x14006c3c0
    bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlag);
}

// src: RTTI (EffectSetting: TESForm at 0; the members up to its archetype are not used here)
// src: modding-community layout (the archetype at d0)
class EffectSetting : public TESForm
{
public:
    // src: reasoned name (the archetype of the effect)
    EffectArchetypes::ArchetypeID GetArchetype() const { return eArchetype; }

    uint64_t unk20;         // 20
    uint64_t unk28;         // 28
    uint64_t unk30;         // 30
    uint64_t unk38;         // 38
    uint64_t unk40;         // 40
    uint64_t unk48;         // 48
    uint64_t unk50;         // 50
    uint64_t unk58;         // 58
    uint64_t unk60;         // 60
    uint64_t unk68;         // 68
    uint64_t unk70;         // 70
    uint64_t unk78;         // 78
    uint64_t unk80;         // 80
    uint64_t unk88;         // 88
    uint64_t unk90;         // 90
    uint64_t unk98;         // 98
    uint64_t unka0;         // a0
    uint64_t unka8;         // a8
    uint64_t unkb0;         // b0
    uint64_t unkb8;         // b8
    uint64_t unkc0;         // c0
    uint64_t unkc8;         // c8
    EffectArchetypes::ArchetypeID eArchetype;   // d0
};

// src: PC_PDB_2019 (EffectItem)
// src: modding-community layout (magnitude, area and duration, then the base effect at 10)
class EffectItem
{
public:
    // src: reasoned name (the base effect of the item)
    EffectSetting* GetBaseObject() const { return pEffectSetting; }

    float fMagnitude;               // 00
    uint32_t uiArea;                // 04
    uint32_t uiDuration;            // 08
    uint32_t unk0C;                 // 0c
    EffectSetting* pEffectSetting;  // 10
};

// src: RTTI (MagicItem; numbered stand-ins for the virtual functions in front of the casting type getter)
class MagicItem
{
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
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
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
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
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
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    // src: reasoned name (virtual slot 105: how the spell is cast; 2 is the concentration type)
    virtual int GetCastingType() const;
};

// src: PC_PDB_2019 (ActiveEffect: the members; the count of its BSIntrusiveRefCounted base sits at 08)
// src: RTTI (numbered stand-ins for the virtual functions in front of CheckCustomSkillUseConditions)
class ActiveEffect
{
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
    // src: PC_PDB_2019 (ActiveEffect::CheckCustomSkillUseConditions, overridden by ValueModifierEffect;
    // virtual slot 25)
    virtual bool CheckCustomSkillUseConditions() const;

    // src: reasoned name (the handle of the caster, by value)
    BSPointerHandle<Actor> GetCasterHandle() const { return hCaster; }

    // src: reasoned name (flag 0x80000 of the effect's flags)
    bool IsFlag80000Set() const { return (uiFlags >> 19) & 1; }

protected:
    bool CheckSkillUseConditions() const;

public:
    uint32_t uiRefCount;                // 08
    uint32_t unk0C;                     // 0c
    // src: PC_PDB_2019 (HitEffectController, an ActiveEffectReferenceEffectController, 10 to 30)
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t PersistentSound;           // 30  sound handle
    BSPointerHandle<Actor> hCaster;     // 38
    void* spSourceNode;                 // 40
    MagicItem* pSpell;                  // 48
    EffectItem* pEffect;                // 50
    void* pTarget;                      // 58
    void* pSource;                      // 60
    void* pHitEffects;                  // 68
    MagicItem* pDisplacementSpell;      // 70
    float fElapsedSeconds;              // 78
    float fDuration;                    // 7c
    float fMagnitude;                   // 80
    uint32_t uiFlags;                   // 84
};

// src: PC_PDB_2019 0x140c50b30
bool ActiveEffect::CheckSkillUseConditions() const
{
    // Only effects whose archetype has flag 0x80 are tied to a skill.
    if (EffectArchetypes::IsFlagSet(pEffect->GetBaseObject()->GetArchetype(), 0x80)) {
        // Look up the caster; the reference is dropped at the end.
        // Q14: the lookup goes through an inline helper that returns the pointer; a holder handed straight to
        // GetSmartPointer swaps the saved registers of this and the caster.
        BSScopedHandleRef<Actor> spcaster(LookupActorByHandle(GetCasterHandle()));
        // The caster must still be casting a concentration spell, or flag 0x80000 must be clear for the others,
        // and the derived effect's own conditions must hold.
        if (spcaster
            && (pSpell->GetCastingType() == 2 ? spcaster->IsCasting(pSpell) : !IsFlag80000Set())
            && CheckCustomSkillUseConditions())
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_140c50b30

// @f4 0x140c50c40
namespace f4m_140c50c40 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The shared array-base declaration does not expose its constructor, destructor, or reservation routine.
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int capacity, unsigned int itemSize);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int capacity)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        FUN_141b10d50(this, allocator, capacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    const T* GetData() const { return static_cast<const T*>(this->data); }
};

template <class T, class Allocator>
void QuickSort(BSTArray<T, Allocator>& array);

typedef BSTArray<unsigned short, BSScrapArrayAllocator> EffectIDArray;
class ActiveEffectList;
extern "C" bool FUN_140c512f0(ActiveEffectList* effects, EffectIDArray& ids);

class ActiveEffectList {
public:
    void CollectEffectIDs(EffectIDArray& ids)
    {
        ++iterationDepth;
        FUN_140c512f0(this, ids);
        --iterationDepth;
    }

private:
    char beforeIterationDepth[0x18];
    unsigned char iterationDepth;
};

class MagicTarget {
public:
    ActiveEffectList* GetActiveEffectList()
    {
        return (*reinterpret_cast<const Dispatch* const*>(this))->getActiveEffectList(this);
    }

private:
    struct Dispatch {
        const void* precedingEntries[7];
        ActiveEffectList* (*getActiveEffectList)(MagicTarget*);
    };
};

class ActiveEffect {
private:
    unsigned short FindNextUniqueID() const;

    char beforeTarget[0x58];
    MagicTarget* pTarget;
};

// src: PC_PDB_2019 0x140c50c40
unsigned short ActiveEffect::FindNextUniqueID() const
{
    if (pTarget) {
        EffectIDArray ids(256);
        if (ActiveEffectList* effects = pTarget->GetActiveEffectList())
            effects->CollectEffectIDs(ids);
        QuickSort(ids);

        const unsigned int count = ids.size;
        const unsigned short* idsData = ids.GetData();
        unsigned short nextID = 0;
        unsigned short lastID = 0;
        for (unsigned int i = 0; i < count && !nextID; ++i) {
            if (idsData[i] > lastID + 1)
                nextID = static_cast<unsigned short>(lastID + 1);
            else
                lastID = idsData[i];
        }
        if (!nextID && lastID < USHRT_MAX)
            nextID = static_cast<unsigned short>(lastID + 1);
        return nextID;
    }
    return 0;
}
}   // namespace f4m_140c50c40

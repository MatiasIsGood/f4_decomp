// src/f4staging/f4blk_140d70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140d7e080
namespace f4m_140d7e080 {
// Actor::ClearAttackStates  // src: PDB 1.10.155

class AIProcess;

// Callback object the per-item iteration hands to each equipped item.
struct AttackFunctor
{
	char dummy;
};

// Reference wrapper the iteration stores the address of the callback in.
struct EquippedItemFunctor
{
	const AttackFunctor* arFunctor;
};

class Actor
{
public:
	char pad_0000[0x130];
	unsigned int nMoveMode : 14;        // src: PDB 1.10.155
	unsigned int nFlyState : 3;         // src: PDB 1.10.155
	unsigned int nLifeState : 4;        // src: PDB 1.10.155
	unsigned int nKnockState : 4;       // src: PDB 1.10.155
	unsigned int nMeleeAttackState : 3; // src: PDB 1.10.155
	char pad_0134[0x300 - 0x134];
	AIProcess* pCurrentProcess;         // src: PDB 1.10.155

	void ClearAttackStates();
};

void FUN_140dd7710(AIProcess* pProcess, unsigned char eFormType, EquippedItemFunctor* pFunctor);
void FUN_140e04f00(Actor* pActor, int eGunState, bool bEquip);

void Actor::ClearAttackStates()
{
	if ( pCurrentProcess != nullptr )
	{
		AttackFunctor functor = {};
		EquippedItemFunctor wrapper;
		wrapper.arFunctor = &functor;
		FUN_140dd7710(pCurrentProcess, 0x2B, &wrapper);
	}
	nMeleeAttackState = 0;
	FUN_140e04f00(this, 0, true);
}
}   // namespace f4m_140d7e080

// @f4 0x140d7e5d0
namespace f4m_140d7e5d0 {
void FUN_140e3ce90(char*, float, void*, void*);
extern float DAT_14371b198;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d7e5d0(char* arg0, void* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    float value2 = DAT_14371b198;
    FUN_140e3ce90(value1, value2, arg2, arg3);
}
}   // namespace f4m_140d7e5d0

// @f4 0x140d7e5f0
namespace f4m_140d7e5f0 {
class AIProcess;
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

namespace PackageNS {
enum CRIME_TYPE { CRIME_NONE = -1 };
}
enum DIALOGUE_TYPE { DIALOGUE_TYPE_NONE = -1 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_NONE = -1 };

class TESForm {
public:
    virtual void FormMethod0();
    virtual void FormMethod1();
    virtual void FormMethod2();
    virtual void FormMethod3();
    virtual void FormMethod4();
    virtual void FormMethod5();
    virtual void FormMethod6();
    virtual void FormMethod7();
    virtual void FormMethod8();
    virtual void FormMethod9();
    virtual void FormMethod10();
    virtual void FormMethod11();
    virtual void FormMethod12();
    virtual void FormMethod13();
    virtual void FormMethod14();
    virtual void FormMethod15();
    virtual void FormMethod16();
    virtual void FormMethod17();
    virtual void FormMethod18();
    virtual void FormMethod19();
    virtual void FormMethod20();
    virtual void FormMethod21();
    virtual void FormMethod22();
    virtual void FormMethod23();
    virtual void FormMethod24();
    virtual void FormMethod25();
    virtual void FormMethod26();
    virtual void FormMethod27();
    virtual void FormMethod28();
    virtual void FormMethod29();
    virtual void FormMethod30();
    virtual void FormMethod31();
    virtual void FormMethod32();
    virtual void FormMethod33();
    virtual void FormMethod34();
    virtual void FormMethod35();
    virtual void FormMethod36();
    virtual void FormMethod37();
    virtual void FormMethod38();
    virtual void FormMethod39();
    virtual void FormMethod40();
    virtual void FormMethod41();
    virtual void FormMethod42();
    virtual void FormMethod43();
    virtual void FormMethod44();
    virtual void FormMethod45();
    virtual void FormMethod46();
    virtual void FormMethod47();
    virtual void FormMethod48();
    virtual void FormMethod49();
    virtual void FormMethod50();
    virtual void FormMethod51();
    virtual void FormMethod52();
    virtual void FormMethod53();
    virtual void FormMethod54();
    virtual void FormMethod55();
    virtual void FormMethod56();
    virtual void FormMethod57();
    virtual void FormMethod58();
    virtual void FormMethod59();
    virtual void FormMethod60();
    virtual void FormMethod61();
    virtual void FormMethod62();
    virtual void FormMethod63();
    virtual void FormMethod64();
    virtual void FormMethod65();
    virtual void FormMethod66();
    virtual void FormMethod67();
    virtual void FormMethod68();
    virtual void FormMethod69();
    virtual void FormMethod70();
    virtual void FormMethod71();
    virtual void FormMethod72();
    virtual void FormMethod73();
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESBoundObject : public TESForm {
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void StopCurrentDialogue(bool abForce);
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual void RefMethod140();
    virtual void RefMethod141();
    virtual void RefMethod142();
    virtual void RefMethod143();
    virtual void RefMethod144();
    virtual void RefMethod145();
    virtual void RefMethod146();
    virtual void RefMethod147();
    virtual void RefMethod148();
    virtual void RefMethod149();
    virtual void RefMethod150();
    virtual void RefMethod151();
    virtual void RefMethod152();
    virtual void RefMethod153();
    virtual void RefMethod154();
    virtual void RefMethod155();
    virtual void RefMethod156();
    virtual void RefMethod157();
    virtual void RefMethod158();
    virtual void RefMethod159();
    virtual void RefMethod160();
    virtual void RefMethod161();
    virtual void RefMethod162();
    virtual void RefMethod163();
    virtual void RefMethod164();
    virtual void RefMethod165();
    virtual void RefMethod166();
    virtual void RefMethod167();
    virtual void RefMethod168();
    virtual void RefMethod169();
    virtual void RefMethod170();
    virtual void RefMethod171();
    virtual void RefMethod172();
    virtual void RefMethod173();
    virtual void RefMethod174();
    virtual void RefMethod175();
    virtual void RefMethod176();
    virtual void RefMethod177();
    virtual void RefMethod178();
    virtual void RefMethod179();
    virtual void RefMethod180();
    virtual void RefMethod181();
    virtual void RefMethod182();
    virtual void RefMethod183();
    virtual void RefMethod184();
    virtual void RefMethod185();
    virtual void RefMethod186();
    virtual void RefMethod187();
    virtual void RefMethod188();
    virtual void RefMethod189();
    virtual void RefMethod190();
    virtual void RefMethod191();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void RefMethod193();
    virtual void RefMethod194();
    virtual void RefMethod195();
    virtual void RefMethod196();
    virtual void RefMethod197();
    TESForm* GetOwner() const;
    char refData[0xe0 - 0x30];
    TESBoundObject* pObjectReference;
    char refTail[0x110 - 0xe8];
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
template <int I, int J>
BSUntypedPointerHandle<I, J>::BSUntypedPointerHandle() : iBits(DAT_1438cce04.iBits) {}

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
    template <class U>
    BSPointerHandle& operator=(const BSPointerHandle<U, Handle>& aRhs)
    {
        this->iBits = aRhs.iBits;
        return *this;
    }
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static HandleType CreateHandle(T* apPtr);
    static HandleType GetHandle(T* apPtr)
    {
        if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0)
            return HandleType();
        return CreateHandle(apPtr);
    }
};

class AIProcess {
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

class Actor : public TESObjectREFR {
public:
    TESFaction* GetCrimeTrackingFaction() const;
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE eSubType);
    bool GetFlag13() const { return (uiFlags >> 13) & 1; }
    char actorData[0x300 - 0x110];
    AIProcess* pCurrentProcess;
    char actorData2[0x37c - 0x308];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDialogueItemTarget;
    char actorData3[0x43c - 0x380];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

extern __declspec(thread) TESForm* DAT_146a8c890;

static inline TESForm*& GetSpeaker() { return DAT_146a8c890; }
// src: PC_PDB_2019 0x140d7e5f0
void Actor::SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apTarget, DIALOGUE_SUBTYPE eSubType)
{
    if (IsDead(true) || !GetFlag13() || !GetCrimeTrackingFaction())
        return;
    if (apTarget) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcriminal = ActorManager::GetHandle(apCriminal);
        Actor* ptarget = apTarget->formType == 0x41 ? static_cast<Actor*>(apTarget) : 0;
        if (ptarget)
            DAT_146a8c890 = ptarget->pObjectReference;
        else
            DAT_146a8c890 = apTarget->GetOwner();
        if (aeType == 3 || aeType == 4) {
            if (ptarget) {
                DAT_146a8c890 = ptarget->pObjectReference;
                hDialogueItemTarget = ActorManager::GetHandle(ptarget);
            }
        } else {
            hDialogueItemTarget = hcriminal;
        }
    }
    StopCurrentDialogue(true);
    pCurrentProcess->ProcessGreet(this, static_cast<DIALOGUE_TYPE>(3), eSubType, apTarget, 0, false, false, true, false);
    DAT_146a8c890 = 0;
}
}   // namespace f4m_140d7e5f0

// @f4 0x140d7e7a0
namespace f4m_140d7e7a0 {
struct Object;
struct Type1_e0;
struct Arg2;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x70];
	unsigned int u70;
};

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

extern unsigned __int64 DAT_145aa4388;
float FUN_140097bf0(unsigned __int64);
unsigned char FUN_140eb3d10(unsigned __int64, Object*, unsigned int);

unsigned char FUN_140d7e7a0(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	Type1_e0* v0 = apThis->pe0;
	if (v0)
	{
	if (((unsigned char)(v0->u70 >> 5) & 1))
	{
	unsigned int v1;
	v1 = (unsigned int)auiArg1;
	if (apArg2)
	{
	float r0 = FUN_140097bf0(apArg2->u100);
	v1 = (unsigned int)auiArg1 + (int)(r0);
	}
	unsigned char r1 = FUN_140eb3d10(DAT_145aa4388, apThis, (int)v1 < 1 ? 1 : v1);
	return !(unsigned char)r1;
	}
	}
	return 0;
}
}   // namespace f4m_140d7e7a0

// @f4 0x140d7e820
namespace f4m_140d7e820 {
uint64_t FUN_140dbb280(uint64_t, uint8_t);

uint8_t FUN_140d7e820(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x2d0);
    if (!((value1 & 1) == 0)) {
        FUN_140dbb280(arg1, 1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x2d0) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x2d0) & 0xfffffffeu);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140d7e820

// @f4 0x140d7e860
namespace f4m_140d7e860 {
void FUN_140e2c630(char*, char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7e860(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e2c630(value1, arg0, arg1, 0);
    }
}
}   // namespace f4m_140d7e860

// @f4 0x140d7ec20
namespace f4m_140d7ec20 {
void FUN_140d5b120(char*, char*, char*, uint32_t, uint8_t);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7ec20(char* arg0, char* arg1, uint32_t arg2, uint8_t arg3)
{
    if (arg1 != 0) {
        char* value1 = DAT_145ac64f0;
        FUN_140d5b120(value1, arg0, arg1, arg2, arg3);
    }
}
}   // namespace f4m_140d7ec20

// @f4 0x140d7ec50
namespace f4m_140d7ec50 {
void FUN_1405a5c90(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7ec50(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        FUN_1405a5c90(arg1, value1, arg3);
    }
}
}   // namespace f4m_140d7ec50

// @f4 0x140d7ec80
namespace f4m_140d7ec80 {
void FUN_1405a5eb0(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d7ec80(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        FUN_1405a5eb0(arg1, value1, arg3);
    }
    return arg3;
}
}   // namespace f4m_140d7ec80

// @f4 0x140d7ecc0
namespace f4m_140d7ecc0 {
void FUN_1405a5eb0(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d7ecc0(char* arg0, char* arg1, char* arg2, uint32_t arg3)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
        FUN_1405a5eb0(arg1, value1, arg3);
    }
}
}   // namespace f4m_140d7ecc0

// @f4 0x140d7ecf0
namespace f4m_140d7ecf0 {
struct Item;
struct Data;
uint32_t FUN_1405a5fe0(Item* item, Data* data);

// src: reasoned name
struct Object {
    char unknown000[0xe0];
    Data* data;

    uint32_t FUN_140d7ecf0(Item* item);
};

// Checks the item against the object's data; false for no item.
uint32_t Object::FUN_140d7ecf0(Item* item)
{
    if (item) return FUN_1405a5fe0(item, data); return 0;
}
}   // namespace f4m_140d7ecf0

// @f4 0x140d7ed10
namespace f4m_140d7ed10 {
class ExtraDataList;
class TESFaction;

// src: RTTI (class name)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw();
    char pad08[0x18 - 8];
    uint8_t flag;                   // 0x18
    char pad19[0x38 - 0x19];
    TESFaction* faction;            // 0x38
};

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);

struct ActorProcess_140d7ed10
{
    char pad00[0x2c8];
    TESFaction* faction;            // 0x2c8
};

class Actor_140d7ed10
{
public:
    TESFaction* FUN_140d7ed10();

    char pad00[0xe0];
    ActorProcess_140d7ed10* process;    // 0xe0
    char padE8[0x100 - 0xe8];
    ExtraDataList* extraList;           // 0x100
    char pad108[0x43e - 0x108];
    uint8_t flags43e;                   // 0x43e
};

int FUN_140da3a30(Actor_140d7ed10* actor, TESFaction* faction, void* extra);

TESFaction* Actor_140d7ed10::FUN_140d7ed10()
{
    TESFaction* result = 0;
    if (!(flags43e & 1))
    {
        BSExtraData* extra = GetFactionChangesExtraData(extraList);
        if (extra)
            result = extra->faction;
        if (!result && !(extra && extra->flag != 0))
        {
            ActorProcess_140d7ed10* p = process;
            if (p)
                result = p->faction;
        }
        if (result && FUN_140da3a30(this, result, 0) < 0)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140d7ed10

// @f4 0x140d7eda0
namespace f4m_140d7eda0 {
// src: PC_PDB_2019 0x140d7eda0

struct TESFaction {
    char pad_0000[0x58];
    uint32_t flags58raw;
};

struct ExtraDataList;

struct Actor {
    virtual void vfunc_0000();
    virtual void vfunc_0001();
    virtual void vfunc_0002();
    virtual void vfunc_0003();
    virtual void vfunc_0004();
    virtual void vfunc_0005();
    virtual void vfunc_0006();
    virtual void vfunc_0007();
    virtual void vfunc_0008();
    virtual void vfunc_0009();
    virtual void vfunc_0010();
    virtual void vfunc_0011();
    virtual void vfunc_0012();
    virtual void vfunc_0013();
    virtual void vfunc_0014();
    virtual void vfunc_0015();
    virtual void vfunc_0016();
    virtual void vfunc_0017();
    virtual void vfunc_0018();
    virtual void vfunc_0019();
    virtual void vfunc_0020();
    virtual void vfunc_0021();
    virtual void vfunc_0022();
    virtual void vfunc_0023();
    virtual void vfunc_0024();
    virtual void vfunc_0025();
    virtual void vfunc_0026();
    virtual void vfunc_0027();
    virtual void vfunc_0028();
    virtual void vfunc_0029();
    virtual void vfunc_0030();
    virtual void vfunc_0031();
    virtual void vfunc_0032();
    virtual void vfunc_0033();
    virtual void vfunc_0034();
    virtual void vfunc_0035();
    virtual void vfunc_0036();
    virtual void vfunc_0037();
    virtual void vfunc_0038();
    virtual void vfunc_0039();
    virtual void vfunc_0040();
    virtual void vfunc_0041();
    virtual void vfunc_0042();
    virtual void vfunc_0043();
    virtual void vfunc_0044();
    virtual void vfunc_0045();
    virtual void vfunc_0046();
    virtual void vfunc_0047();
    virtual void vfunc_0048();
    virtual void vfunc_0049();
    virtual void vfunc_0050();
    virtual void vfunc_0051();
    virtual void vfunc_0052();
    virtual void vfunc_0053();
    virtual void vfunc_0054();
    virtual void vfunc_0055();
    virtual void vfunc_0056();
    virtual void vfunc_0057();
    virtual void vfunc_0058();
    virtual void vfunc_0059();
    virtual void vfunc_0060();
    virtual void vfunc_0061();
    virtual void vfunc_0062();
    virtual void vfunc_0063();
    virtual void vfunc_0064();
    virtual void vfunc_0065();
    virtual void vfunc_0066();
    virtual void vfunc_0067();
    virtual void vfunc_0068();
    virtual void vfunc_0069();
    virtual void vfunc_0070();
    virtual void vfunc_0071();
    virtual void vfunc_0072();
    virtual void vfunc_0073();
    virtual void vfunc_0074();
    virtual void vfunc_0075();
    virtual void vfunc_0076();
    virtual void vfunc_0077();
    virtual void vfunc_0078();
    virtual void vfunc_0079();
    virtual void vfunc_0080();
    virtual void vfunc_0081();
    virtual void vfunc_0082();
    virtual void vfunc_0083();
    virtual void vfunc_0084();
    virtual void vfunc_0085();
    virtual void vfunc_0086();
    virtual void vfunc_0087();
    virtual void vfunc_0088();
    virtual void vfunc_0089();
    virtual void vfunc_0090();
    virtual void vfunc_0091();
    virtual void vfunc_0092();
    virtual void vfunc_0093();
    virtual void vfunc_0094();
    virtual void vfunc_0095();
    virtual void vfunc_0096();
    virtual void vfunc_0097();
    virtual void vfunc_0098();
    virtual void vfunc_0099();
    virtual void vfunc_0100();
    virtual void vfunc_0101();
    virtual void vfunc_0102();
    virtual void vfunc_0103();
    virtual void vfunc_0104();
    virtual void vfunc_0105();
    virtual void vfunc_0106();
    virtual void vfunc_0107();
    virtual void vfunc_0108();
    virtual void vfunc_0109();
    virtual void vfunc_0110();
    virtual void vfunc_0111();
    virtual void vfunc_0112();
    virtual void vfunc_0113();
    virtual void vfunc_0114();
    virtual void vfunc_0115();
    virtual void vfunc_0116();
    virtual void vfunc_0117();
    virtual void vfunc_0118();
    virtual void vfunc_0119();
    virtual void vfunc_0120();
    virtual void vfunc_0121();
    virtual void vfunc_0122();
    virtual void vfunc_0123();
    virtual void vfunc_0124();
    virtual void vfunc_0125();
    virtual void vfunc_0126();
    virtual void vfunc_0127();
    virtual void vfunc_0128();
    virtual void vfunc_0129();
    virtual void vfunc_0130();
    virtual void vfunc_0131();
    virtual void vfunc_0132();
    virtual void vfunc_0133();
    virtual void vfunc_0134();
    virtual void vfunc_0135();
    virtual void vfunc_0136();
    virtual void vfunc_0137();
    virtual void vfunc_0138();
    virtual void vfunc_0139();
    virtual void vfunc_0140();
    virtual void vfunc_0141();
    virtual void vfunc_0142();
    virtual void vfunc_0143();
    virtual void vfunc_0144();
    virtual void vfunc_0145();
    virtual void vfunc_0146();
    virtual void vfunc_0147();
    virtual void vfunc_0148();
    virtual void vfunc_0149();
    virtual void vfunc_0150();
    virtual void vfunc_0151();
    virtual void vfunc_0152();
    virtual void vfunc_0153();
    virtual void vfunc_0154();
    virtual void vfunc_0155();
    virtual void vfunc_0156();
    virtual void vfunc_0157();
    virtual void vfunc_0158();
    virtual void vfunc_0159();
    virtual void vfunc_0160();
    virtual void vfunc_0161();
    virtual void vfunc_0162();
    virtual void vfunc_0163();
    virtual void vfunc_0164();
    virtual void vfunc_0165();
    virtual void vfunc_0166();
    virtual void vfunc_0167();
    virtual void vfunc_0168();
    virtual void vfunc_0169();
    virtual void vfunc_0170();
    virtual void vfunc_0171();
    virtual void vfunc_0172();
    virtual void vfunc_0173();
    virtual void vfunc_0174();
    virtual void vfunc_0175();
    virtual void vfunc_0176();
    virtual void vfunc_0177();
    virtual void vfunc_0178();
    virtual void vfunc_0179();
    virtual void vfunc_0180();
    virtual void vfunc_0181();
    virtual void vfunc_0182();
    virtual void vfunc_0183();
    virtual void vfunc_0184();
    virtual void vfunc_0185();
    virtual void vfunc_0186();
    virtual void vfunc_0187();
    virtual void vfunc_0188();
    virtual void vfunc_0189();
    virtual void vfunc_0190();
    virtual void vfunc_0191();
    virtual void vfunc_0192();
    virtual void vfunc_0193();
    virtual void vfunc_0194();
    virtual void vfunc_0195();
    virtual void vfunc_0196();
    virtual void vfunc_0197();
    virtual void vfunc_0198();
    virtual void vfunc_0199();
    virtual void vfunc_0200();
    virtual void vfunc_0201();
    virtual void vfunc_0202();
    virtual void vfunc_0203();
    virtual void vfunc_0204();
    virtual void vfunc_0205();
    virtual void vfunc_0206();
    virtual void vfunc_0207();
    virtual void vfunc_0208();
    virtual void vfunc_0209();
    virtual void vfunc_0210();
    virtual void vfunc_0211();
    virtual void vfunc_0212();
    virtual void vfunc_0213();
    virtual void vfunc_0214();
    virtual void vfunc_0215();
    virtual void vfunc_0216();
    virtual void vfunc_0217();
    virtual void vfunc_0218();
    virtual void vfunc_0219();
    virtual void vfunc_0220();
    virtual void vfunc_0221();
    virtual void vfunc_0222();
    virtual void vfunc_0223();
    virtual void vfunc_0224();
    virtual void vfunc_0225();
    virtual void vfunc_0226();
    virtual void vfunc_0227();
    virtual void vfunc_0228();
    virtual void vfunc_0229();
    virtual void vfunc_0230();
    virtual void vfunc_0231();
    virtual void vfunc_0232();
    virtual void vfunc_0233();
    virtual void vfunc_0234();
    virtual void vfunc_0235();
    virtual void vfunc_0236();
    virtual void vfunc_0237();
    virtual void vfunc_0238();
    virtual void vfunc_0239();
    virtual void vfunc_0240();
    virtual void vfunc_0241();
    virtual void vfunc_0242();
    virtual void vfunc_0243();
    virtual void vfunc_0244();
    virtual void vfunc_0245();
    virtual void vfunc_0246();
    virtual void vfunc_0247();
    virtual void vfunc_0248();
    virtual void vfunc_0249();
    virtual void vfunc_0250();
    virtual void vfunc_0251();
    virtual void vfunc_0252();
    virtual void vfunc_0253();
    virtual void vfunc_0254();
    virtual void vfunc_0255();
    virtual void vfunc_0256();
    virtual void vfunc_0257();
    virtual void vfunc_0258();
    virtual void vfunc_0259();
    virtual void vfunc_0260();
    virtual void vfunc_0261();
    virtual void vfunc_0262();
    virtual void vfunc_0263();
    virtual void vfunc_0264();
    virtual void vfunc_0265();
    virtual uint8_t IsCrimeFactionBlocked();
    char pad_0008[0x100 - 8];
    ExtraDataList* pExtraDataList;
    void SetCrimeTrackingFaction(TESFaction* apFaction);
};

void FUN_140096dd0(ExtraDataList* apList, TESFaction* apFaction);
void FUN_140da4600(Actor* apActor, TESFaction* apFaction, uint32_t auFlag);

void Actor::SetCrimeTrackingFaction(TESFaction* apFaction)
{
    if (apFaction) {
        bool uShifted = ((apFaction->flags58raw >> 6) & 1) != 0;
        if (!uShifted) {
            return;
        }
        if (!IsCrimeFactionBlocked()) {
            FUN_140da4600(this, apFaction, 1);
        }
    }
    FUN_140096dd0(pExtraDataList, apFaction);
}
}   // namespace f4m_140d7eda0

// @f4 0x140d7ee00
namespace f4m_140d7ee00 {
class BGSListForm;
class BGSComponent;
class Actor;
template <class T, class Allocator> class BSTArray;
class BSTArrayHeapAllocator;

class TESForm {
public:
    enum FormType : uint8_t { kMisc = 0x23, kVendorExcluded = 0x2f };
    virtual ~TESForm();
    unsigned char beforeFormType[0x12];
    FormType formType;
};

class TESBoundObject : public TESForm {};
struct ComponentCount {
    BGSComponent* component;
    uint64_t count;
};
class TESObjectMISC : public TESBoundObject {
    unsigned char beforeComponents[0x138];
public:
    BSTArray<ComponentCount, BSTArrayHeapAllocator>* components;
};

class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* form);
};

class TESFaction {
    unsigned char beforeVendorOptions[0xb0];
public:
    uint8_t buysStolen;
    uint8_t notBuySell;
    uint8_t sellsStolen;
private:
    unsigned char beforeBuySellList[0x15];
public:
    BGSListForm* vendorBuySellList;
};

struct VendorKeywordVisitor {
    bool& matches;
    Actor& vendor;
};
struct VendorComponentVisitor {
    Actor& vendor;
    bool& matches;
};
extern "C" void FUN_140dd9570(BGSKeywordForm* form, const VendorKeywordVisitor& visitor);
extern "C" void FUN_140dd9880(const VendorComponentVisitor& visitor,
    BSTArray<ComponentCount, BSTArrayHeapAllocator>* components);

class Actor {
public:
    bool CalculateSellsBuysObject(TESBoundObject* object, bool stolen, bool buying,
        bool ignoreStolenRestrictions, bool ignoreKeywords);
    void CalculateCurrentVendorFaction();
private:
    unsigned char beforeVendorFaction[0x330];
    TESFaction* vendorFaction;
};

// src: PC_PDB_2019 0x140d7ee00
bool Actor::CalculateSellsBuysObject(TESBoundObject* object, bool stolen, bool buying,
    bool ignoreStolenRestrictions, bool ignoreKeywords) {
    bool eligible = false;
    if (object && object->formType != TESForm::kVendorExcluded) {
        bool checkComponents = true;
        CalculateCurrentVendorFaction();
        if (vendorFaction && (vendorFaction->vendorBuySellList || vendorFaction->notBuySell)) {
            if (BGSKeywordForm* keywords = BGSKeywordForm::GetFormAsKeywordForm(object)) {
                if (ignoreKeywords) {
                    eligible = true;
                    checkComponents = false;
                } else {
                    if (vendorFaction->vendorBuySellList) {
                        VendorKeywordVisitor visitor = {eligible, *this};
                        FUN_140dd9570(keywords, visitor);
                        checkComponents = !eligible;
                    }
                    if (vendorFaction->notBuySell)
                        eligible = !eligible;
                }
            }
            const bool hasBuySellList = vendorFaction->vendorBuySellList != 0;
            if ((checkComponents & hasBuySellList) && object->formType == TESForm::kMisc) {
                VendorComponentVisitor visitor = {*this, eligible};
                FUN_140dd9880(visitor, static_cast<TESObjectMISC*>(object)->components);
            }
            if (eligible && stolen && !ignoreStolenRestrictions)
                eligible = (buying && vendorFaction->buysStolen) || (!buying && vendorFaction->sellsStolen);
        }
    }
    return eligible;
}
}   // namespace f4m_140d7ee00

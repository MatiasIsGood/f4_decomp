// src/f4staging/f4blk_140c80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c880d0
namespace f4m_140c880d0 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x130];
	unsigned int u130;
};

Result0* FUN_140c6cc60(unsigned __int64);
unsigned char FUN_140c8aa70(Object*);
unsigned short FUN_140d79e90(Result0*);
unsigned char FUN_140c4e230(unsigned int, Object*);

unsigned char FUN_140c880d0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	Result0* r0 = FUN_140c6cc60(v0);
	if (r0)
	{
	unsigned char r1 = FUN_140c8aa70(apThis);
	if ((unsigned char)r1)
	{
	if ((r0->u130 & 0x1e0000) != 0x20000)
	{
	unsigned short r2 = FUN_140d79e90(r0);
	unsigned char r3 = FUN_140c4e230((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c880d0

// @f4 0x140c88150
namespace f4m_140c88150 {
class TargetValueModifierEffect;

bool FUN_140c88150(const TargetValueModifierEffect*)
{
    return false;
}
}   // namespace f4m_140c88150

// @f4 0x140c88160
namespace f4m_140c88160 {
class ActorValueInfo
{
public:
    bool IsFlag2() const { return (flags >> 2) & 1; }

    char pad00[0x16c];
    uint32_t flags;                 // 0x16c
};

class ActorValueOwner
{
public:
    virtual void V0();
    virtual float GetValue(const ActorValueInfo* apInfo);   // 0x08
};

class Actor
{
public:
    char pad00[0x58];
    ActorValueOwner avOwner;        // 0x58
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual void Start();           // slot 22 (+0xb0)
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual bool V27();             // 0xd8
    virtual void V28();             // 0xe0
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33();
    virtual float V34();            // 0x110

    char pad08[0x50];
    MagicTarget* pTarget;           // 0x58
    char pad60[0x7c - 0x60];
    float f7c;                      // 0x7c
    float f80;                      // 0x80
    char pad84[0x98 - 0x84];
};

class ValueModifierEffect : public ActiveEffect
{
public:
    const ActorValueInfo* pWhichActorValue;     // 0x98
    float fLastAVDelta;                         // 0xa0
};

class TargetValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void Start();
};

// src: PC_PDB_2019 0x140c88160
void TargetValueModifierEffect::Start()
{
    Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    const ActorValueInfo* pAV = pWhichActorValue;
    float fDelta = V34() - pActor->avOwner.GetValue(pAV);
    if (V27())
    {
        f80 = fDelta;
        V28();
    }
    else if (!pWhichActorValue->IsFlag2())
    {
        f80 = fDelta / f7c;
    }
}
}   // namespace f4m_140c88160

// @f4 0x140c88220
namespace f4m_140c88220 {
extern float DAT_142c4b1b4;

float FUN_140c88220()
{
    return DAT_142c4b1b4;
}
}   // namespace f4m_140c88220

// @f4 0x140c88230
namespace f4m_140c88230 {
// No result yet, so the value starts at zero.
float FUN_140c88230()
{
    return 0.0f;
}
}   // namespace f4m_140c88230

// @f4 0x140c88240
namespace f4m_140c88240 {
// The object whose state is checked.  src: reasoned name
struct CheckedThing
{
    void* object;  // +0x00
};

extern "C" bool FUN_140c880d0(CheckedThing* self);
extern "C" void* FUN_140c6cc60(void* apObject);
extern "C" bool FUN_140db6020(void* apObject);

// True when the thing passes its own check and the object it holds passes both
// of its checks.  src: reasoned name
bool CheckedThing_Check(CheckedThing* self)
{
    bool result = FUN_140c880d0(self);
    if (result)
    {
        void* object = FUN_140c6cc60(self->object);
        if (object && FUN_140db6020(object))
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace f4m_140c88240

// @f4 0x140c88290
namespace f4m_140c88290 {
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void* FUN_140e15360(void* self, uint8_t flag);
extern "C" void FUN_140c88160(void* self);

extern "C" void FUN_140c88290(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x58);
    void* result;
    if (obj != nullptr) {
        result = FUN_140c6cc60(obj);
    } else {
        result = nullptr;
    }
    void* found = FUN_140e15360(result, 1);
    if (found != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x80) = 0;
        return;
    }
    FUN_140c88160(self);
}
}   // namespace f4m_140c88290

// @f4 0x140c882e0
namespace f4m_140c882e0 {
extern float DAT_142c4b1f0;

float FUN_140c882e0()
{
    return DAT_142c4b1f0;
}
}   // namespace f4m_140c882e0

// @f4 0x140c882f0
namespace f4m_140c882f0 {
class MagicTarget;
class CombatManagerLike;

// src: reasoned layout from this function: the object FUN_140e72bb0 gives (a kind byte at +0x24; 0x16 is the kind)
struct CalmPackage {
    uint8_t unk00[0x24];
    uint8_t kind;   // 24
};

// src: RTTI (.?AVActor@@); fields from this function; slot 256 is called when +0x328 is set
class CalmTargetActor {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();

    uint8_t unk008[0x2f8];
    void* unk300;   // 300
    uint8_t unk308[0x20];
    void* unk328;   // 328
};

// src: RTTI (.?AVCalmEffect@@, an ActiveEffect); fields from this function
struct CalmEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
};

extern CombatManagerLike* DAT_1459d9dc8;                                 // the manager told about the actor
CalmTargetActor* FUN_140c6cc60(MagicTarget* target);                     // the target's actor
void FUN_141084dc0(CombatManagerLike* manager, CalmTargetActor* actor);  // tells the manager about the actor
bool FUN_140d97220(CalmTargetActor* actor);                              // a state test
CalmPackage* FUN_140e72bb0(void* value);                                 // the actor's current package
void FUN_140d892e0(CalmTargetActor* actor, uint32_t value);              // an actor update
void FUN_140c88160(CalmEffectView* effect);                              // the base effect's step

// src: RTTI (slot 22 of CalmEffect's vtable); the function's name is not known. For a target actor with +0x328 set,
// calls its slot 256 and tells DAT_1459d9dc8; otherwise, with +0x300 set, the state test passing and a kind-0x16
// package, updates the actor with 0. Then runs the base step.
void FUN_140c882f0(CalmEffectView* effect)
{
    if (effect->target) {
        CalmTargetActor* actor = FUN_140c6cc60(effect->target);
        if (actor) {
            if (actor->unk328) {
                actor->v256();
                FUN_141084dc0(DAT_1459d9dc8, actor);
            } else if (actor->unk300 && FUN_140d97220(actor)) {
                CalmPackage* package = FUN_140e72bb0(actor->unk300);
                if (package && package->kind == 0x16) {
                    FUN_140d892e0(actor, 0);
                }
            }
        }
    }
    FUN_140c88160(effect);
}
}   // namespace f4m_140c882f0

// @f4 0x140c883a0
namespace f4m_140c883a0 {
extern float DAT_142c4b1b0;

float FUN_140c883a0()
{
    return DAT_142c4b1b0;
}
}   // namespace f4m_140c883a0

// @f4 0x140c883b0
namespace f4m_140c883b0 {
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_140c88160(void* self);

struct Cls_140c883b0 {
    uint8_t unk00[0x58];
    void* ptr58;
};

extern "C" void FUN_140c883b0(Cls_140c883b0* self)
{
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = FUN_140c6cc60(p);
        if (r != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x328) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*)>(vtbl[0x100])(r);
        }
    }
    FUN_140c88160(self);
}
}   // namespace f4m_140c883b0

// @f4 0x140c88400
namespace f4m_140c88400 {
class MagicTarget;
class TESObjectREFR;
class Actor;
class CombatManager;
class ProcessLists;

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int Bits1, int Bits2>
class BSUntypedPointerHandle {};

class HandleManager {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESForm {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual void VFunc83();
    virtual void VFunc84();
    virtual void VFunc85();
    virtual void VFunc86();
    virtual void VFunc87();
    virtual void VFunc88();
    virtual void VFunc89();
    virtual void VFunc90();
    virtual void VFunc91();
    virtual void VFunc92();
    virtual void VFunc93();
    virtual void VFunc94();
    virtual void VFunc95();
    virtual void VFunc96();
    virtual void VFunc97();
    virtual void VFunc98();
    virtual void VFunc99();
    virtual void VFunc100();
    virtual void VFunc101();
    virtual void VFunc102();
    virtual void VFunc103();
    virtual void VFunc104();
    virtual void VFunc105();
    virtual void VFunc106();
    virtual void VFunc107();
    virtual void VFunc108();
    virtual void VFunc109();
    virtual void VFunc110();
    virtual void VFunc111();
    virtual void VFunc112();
    virtual void VFunc113();
    virtual void VFunc114();
    virtual void VFunc115();
    virtual void VFunc116();
    virtual void VFunc117();
    virtual void VFunc118();
    virtual void VFunc119();
    virtual void VFunc120();
    virtual void VFunc121();
    virtual void VFunc122();
    virtual void VFunc123();
    virtual void VFunc124();
    virtual void VFunc125();
    virtual void VFunc126();
    virtual void VFunc127();
    virtual void VFunc128();
    virtual void VFunc129();
    virtual void VFunc130();
    virtual void VFunc131();
    virtual void VFunc132();
    virtual void VFunc133();
    virtual void VFunc134();
    virtual void VFunc135();
    virtual void VFunc136();
    virtual void VFunc137();
    virtual void VFunc138();
    virtual void VFunc139();
    virtual void VFunc140();
    virtual void VFunc141();
    virtual void VFunc142();
    virtual void VFunc143();
    virtual void VFunc144();
    virtual void VFunc145();
    virtual void VFunc146();
    virtual void VFunc147();
    virtual void VFunc148();
    virtual void VFunc149();
    virtual void VFunc150();
    virtual void VFunc151();
    virtual void VFunc152();
    virtual void VFunc153();
    virtual void VFunc154();
    virtual void VFunc155();
    virtual void VFunc156();
    virtual void VFunc157();
    virtual void VFunc158();
    virtual void VFunc159();
    virtual void VFunc160();
    virtual void VFunc161();
    virtual void VFunc162();
    virtual void VFunc163();
    virtual void VFunc164();
    virtual void VFunc165();
    virtual void VFunc166();
    virtual void VFunc167();
    virtual void VFunc168();
    virtual void VFunc169();
    virtual void VFunc170();
    virtual void VFunc171();
    virtual void VFunc172();
    virtual void VFunc173();
    virtual void VFunc174();
    virtual void VFunc175();
    virtual void VFunc176();
    virtual void VFunc177();
    virtual void VFunc178();
    virtual void VFunc179();
    virtual void VFunc180();
    virtual void VFunc181();
    virtual void VFunc182();
    virtual void VFunc183();
    virtual void VFunc184();
    virtual void VFunc185();
    virtual void VFunc186();
    virtual void VFunc187();
    virtual void VFunc188();
    virtual void VFunc189();
    virtual void VFunc190();
    virtual void VFunc191();
    virtual void VFunc192();
    virtual void VFunc193();
    virtual void VFunc194();
    virtual void VFunc195();
    virtual void VFunc196();
    virtual void VFunc197();
    virtual void VFunc198();
    virtual void VFunc199();
    virtual void VFunc200();
    virtual void VFunc201();
    virtual void VFunc202();
    virtual void VFunc203();
    virtual void VFunc204();
    virtual void VFunc205();
    virtual void VFunc206();
    virtual void VFunc207();
    virtual void VFunc208();
    virtual void VFunc209();
    virtual void VFunc210();
    virtual void VFunc211();
    virtual void VFunc212();
    virtual void VFunc213();
    virtual void VFunc214();
    virtual void VFunc215();
    virtual void VFunc216();
    virtual void VFunc217();
    virtual void VFunc218();
    virtual void VFunc219();
    virtual void VFunc220();
    virtual void VFunc221();
    virtual void VFunc222();
    virtual void VFunc223();
    virtual void VFunc224();
    virtual void VFunc225();
    virtual void VFunc226();
    virtual void VFunc227();
    virtual void VFunc228();
    virtual void VFunc229();
    virtual void VFunc230();
    virtual void VFunc231();
    virtual void VFunc232();
    virtual void VFunc233();
    virtual void VFunc234();
    virtual void VFunc235();
    virtual void VFunc236();
    virtual void VFunc237();
    virtual void VFunc238();
    virtual void VFunc239();
    virtual void VFunc240();
    virtual void VFunc241();
    virtual void VFunc242();
    virtual void VFunc243();
    virtual void VFunc244();
    virtual void VFunc245();
    virtual void VFunc246();
    virtual void VFunc247();
    virtual void VFunc248();
    virtual void VFunc249();
    virtual void VFunc250();
    virtual void VFunc251();
    virtual void VFunc252();
    virtual void VFunc253();
    virtual void VFunc254();
    virtual void VFunc255();
    virtual void VFunc256();
    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xE0];
};

class Actor : public TESObjectREFR {
public:
    void RemoveFleeTarget(TESObjectREFR* apTarget);

    uint8_t pad110[0x218];
    void* currentProcess;
};

class CombatManager {
public:
    void StopCombatWithActor(Actor* apActor);
};

class ProcessLists {
public:
    uint8_t pad00[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;
};

extern CombatManager* DAT_1459d9dc8;
extern ProcessLists* DAT_1458cee98;

class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint8_t pad08[0x50];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Finish();
};

class TargetValueModifierEffect : public ValueModifierEffect {
};

class FrenzyEffect : public TargetValueModifierEffect {
protected:
    virtual void Finish();
};

// src: PC_PDB_2019 0x140c88400
void FrenzyEffect::Finish() {
    if (target) {
        Actor* pkActor = target->GetTargetAsActor();
        if (pkActor && pkActor->currentProcess) {
            pkActor->VFunc256();
            DAT_1459d9dc8->StopCombatWithActor(pkActor);

            pkActor->IncRefCount();
            ProcessLists* pkProcessLists = DAT_1458cee98;
            for (uint32_t i = 0; i < pkProcessLists->highActorHandles.size; ++i) {
                NiPointer<Actor> spOther;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pkProcessLists->highActorHandles[i], spOther);
                Actor* pkOther = spOther.m_pObject;
                if (pkOther) {
                    if (pkOther != pkActor) {
                        pkOther->RemoveFleeTarget(pkActor);
                    }
                    pkOther->DecRefCount();
                }
            }
            pkActor->DecRefCount();
        }
    }
    ValueModifierEffect::Finish();
}
}   // namespace f4m_140c88400

// @f4 0x140c88540
namespace f4m_140c88540 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c88540(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c88540

// @f4 0x140c88570
namespace f4m_140c88570 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c88570(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c88570

// @f4 0x140c885a0
namespace f4m_140c885a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c885a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c885a0

// @f4 0x140c88620
namespace f4m_140c88620 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c88620(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c88620

// @f4 0x140c886a0
namespace f4m_140c886a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c886a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c886a0

// @f4 0x140c88730
namespace f4m_140c88730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c88730(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c88730

// @f4 0x140c88780
namespace f4m_140c88780 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c88780(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c88780

// @f4 0x140c88800
namespace f4m_140c88800 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c88800(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c88800

// @f4 0x140c88820
namespace f4m_140c88820 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c88820(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c88820

// @f4 0x140c88870
namespace f4m_140c88870 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c88870 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c88870 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c88870* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c88870* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c88870(void* context, Entry140c88870** item)
{
    EntryManager140c88870* manager = DAT_1458cd0a0;
    Entry140c88870* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c88870

// @f4 0x140c888c0
namespace f4m_140c888c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c888c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c888c0

// @f4 0x140c88940
namespace f4m_140c88940 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c88940(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c88940

// @f4 0x140c88980
namespace f4m_140c88980 {
void FUN_1400115b0(void* apArg1);

int FUN_140c88980(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c88980

// @f4 0x140c889c0
namespace f4m_140c889c0 {
struct Form_140c889c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c889c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140c889c0** form);

struct Functor_140c889c0
{
    const uint8_t* formType;
    Collector_140c889c0** collector;

    uint32_t operator()(Form_140c889c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140c889c0(Functor_140c889c0* self, Form_140c889c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c889c0

// @f4 0x140c88a80
namespace f4m_140c88a80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d33528[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c88a80();
};
// Base class constructor.
void FUN_140c8a820(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c88a80()
{
    FUN_140c8a820(this);
    vftable = DAT_142d33528;
    return this;
}
}   // namespace f4m_140c88a80

// @f4 0x140c88ab0
namespace f4m_140c88ab0 {
struct DispatchObject140c88ab0 { const void* dispatch; };
extern const char DAT_142d33648[];
void FUN_140c8a820(DispatchObject140c88ab0* self);

DispatchObject140c88ab0* FUN_140c88ab0(DispatchObject140c88ab0* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d33648;
    return self;
}
}   // namespace f4m_140c88ab0

// @f4 0x140c88ae0
namespace f4m_140c88ae0 {
struct DispatchObject140c88ae0 { const void* dispatch; };
extern const char DAT_142d332e8[];
void FUN_140c8a820(DispatchObject140c88ae0* self);

DispatchObject140c88ae0* FUN_140c88ae0(DispatchObject140c88ae0* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d332e8;
    return self;
}
}   // namespace f4m_140c88ae0

// @f4 0x140c88b30
namespace f4m_140c88b30 {
struct DispatchObject140c88b30 { const void* dispatch; };
extern const char DAT_142d33768[];
void FUN_140c8a820(DispatchObject140c88b30* self);

DispatchObject140c88b30* FUN_140c88b30(DispatchObject140c88b30* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d33768;
    return self;
}
}   // namespace f4m_140c88b30

// @f4 0x140c88b60
namespace f4m_140c88b60 {
struct DispatchObject140c88b60 { const void* dispatch; };
extern const char DAT_142d331c8[];
void FUN_140c8a820(DispatchObject140c88b60* self);

DispatchObject140c88b60* FUN_140c88b60(DispatchObject140c88b60* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d331c8;
    return self;
}
}   // namespace f4m_140c88b60

// @f4 0x140c88b90
namespace f4m_140c88b90 {
struct DispatchObject140c88b90 { const void* dispatch; };
extern const char DAT_142d330a8[];
void FUN_140c8a820(DispatchObject140c88b90* self);

DispatchObject140c88b90* FUN_140c88b90(DispatchObject140c88b90* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d330a8;
    return self;
}
}   // namespace f4m_140c88b90

// @f4 0x140c88bc0
namespace f4m_140c88bc0 {
struct DispatchObject140c88bc0 { const void* dispatch; };
extern const char DAT_142d33408[];
void FUN_140c8a820(DispatchObject140c88bc0* self);

DispatchObject140c88bc0* FUN_140c88bc0(DispatchObject140c88bc0* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d33408;
    return self;
}
}   // namespace f4m_140c88bc0

// @f4 0x140c88c90
namespace f4m_140c88c90 {
struct Object_140c88c90;
struct Object2_140c88c90;
struct Object3_140c88c90;

struct Object_140c88c90
{
    void* m0; // +0x0
};

struct Object2_140c88c90
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3_140c88c90
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* FUN_140023870(void*, void*);
void* FUN_140d9a020(void*, void*);

bool FUN_140c88c90(Object_140c88c90* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    FUN_140023870(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object2_140c88c90* value4 = (Object2_140c88c90*)tmp;
        if ((void*)tmp != (void*)apArg1->m0)
        {
            void* value2 = tmp;
            FUN_140d9a020(tmp, apArg1->m0);
            value4 = (Object2_140c88c90*)value2;
        }
        Object3_140c88c90* sub = (Object3_140c88c90*)&value4->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
        value8 = value4;
    }
    return true;
}
}   // namespace f4m_140c88c90

// @f4 0x140c88d00
namespace f4m_140c88d00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BanishEffect;

void FUN_140c4e550(BanishEffect* object);  // BanishEffect's destructor

// src: RTTI (slot 0 of BanishEffect's vtable, .?AVBanishEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BanishEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88d00

// @f4 0x140c88d60
namespace f4m_140c88d60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CalmEffect;

void FUN_140c4e550(CalmEffect* object);  // CalmEffect's destructor

// src: RTTI (slot 0 of CalmEffect's vtable, .?AVCalmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CalmEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88d60

// @f4 0x140c88dc0
namespace f4m_140c88dc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DemoralizeEffect;

void FUN_140c4e550(DemoralizeEffect* object);  // DemoralizeEffect's destructor

// src: RTTI (slot 0 of DemoralizeEffect's vtable, .?AVDemoralizeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DemoralizeEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88dc0

// @f4 0x140c88e20
namespace f4m_140c88e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FrenzyEffect;

void FUN_140c4e550(FrenzyEffect* object);  // FrenzyEffect's destructor

// src: RTTI (slot 0 of FrenzyEffect's vtable, .?AVFrenzyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FrenzyEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88e20

// @f4 0x140c88e80
namespace f4m_140c88e80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class RallyEffect;

void FUN_140c4e550(RallyEffect* object);  // RallyEffect's destructor

// src: RTTI (slot 0 of RallyEffect's vtable, .?AVRallyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RallyEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88e80

// @f4 0x140c88ee0
namespace f4m_140c88ee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TargetValueModifierEffect;

void FUN_140c4e550(TargetValueModifierEffect* object);  // TargetValueModifierEffect's destructor

// src: RTTI (slot 0 of TargetValueModifierEffect's vtable, .?AVTargetValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TargetValueModifierEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88ee0

// @f4 0x140c88f40
namespace f4m_140c88f40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TurnUndeadEffect;

void FUN_140c4e550(TurnUndeadEffect* object);  // TurnUndeadEffect's destructor

// src: RTTI (slot 0 of TurnUndeadEffect's vtable, .?AVTurnUndeadEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TurnUndeadEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c88f40

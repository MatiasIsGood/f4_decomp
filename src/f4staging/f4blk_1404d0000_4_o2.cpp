// src/f4staging/f4blk_1404d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x1404d4080
namespace f4m_1404d4080 {
class Actor;
class TESForm {
public:
  virtual ~TESForm();
  Actor *AsActor() throw();
  char pad08[0x12];
  unsigned char formType;
  char pad1b[5];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void DoDeleteThis() throw() { DeleteThis(); }

  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DoDeleteThis();
  }

  unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }

  T *m_pObject;
};

class Actor : public TESForm, public BSHandleRefObject {
public:
  bool IsOnFlyingMount() const throw();
  bool GetMount(NiPointer<Actor> &arspMount) const throw();

  char pad30[0x130 - 0x30];
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
};

inline Actor *TESForm::AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }

struct ConditionCheckParams {
  TESForm *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

class Script {
public:
  static bool GetFlyingStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d4080
bool Script::GetFlyingStateConditionFunction(ConditionCheckParams &arData, void *, void *, float &afReturnValue) {
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor) {
      NiPointer<Actor> spmount;
      if (pActor->IsOnFlyingMount() && pActor->GetMount(spmount))
        afReturnValue = static_cast<float>(static_cast<int>(spmount->nFlyState));
      else
        afReturnValue = static_cast<float>(static_cast<int>(pActor->nFlyState));
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("GetFlyingState >> %0.2f", afReturnValue);
    } else {
      DAT_1458e0ae0->PrintLine("GetFlyingState: Reference is not an actor");
    }
  } else {
    DAT_1458e0ae0->PrintLine("GetFlyingState: No reference passed in");
  }
  return true;
}
}   // namespace f4m_1404d4080

// @f4 0x1404d46f0
namespace f4m_1404d46f0 {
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
    uint32_t FUN_140e14c30();           // the ward state of the actor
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

// src: string in the executable (console command table: IsWardState, condition function)
bool Cmd_IsWardState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    const uint32_t wardState = (uint32_t)(uintptr_t)param1;
    if (wardState > 2 || !actor)
        return false;
    result = (float)(actor->FUN_140e14c30() == wardState);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsWardState>> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d46f0

// @f4 0x1404d47a0
namespace f4m_1404d47a0 {
class Actor;
class TESFaction;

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
    TESFaction* FUN_140d7ed10();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0();
    virtual uint32_t vf6C8(TESFaction* faction);  // the crime gold the player owes a faction
};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: GetCrimeGold, condition function)
bool Cmd_GetCrimeGold_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        TESFaction* faction = 0;
        if (param1)
            faction = (TESFaction*)param1;
        if (actor) {
            if (faction) {
                result = (float)DAT_145aa4388->vf6C8(faction);
            } else {
                TESFaction* crimeFaction = actor->FUN_140d7ed10();
                result = (float)DAT_145aa4388->vf6C8(crimeFaction);
            }
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Actor Crime Gold is %.02f ", result);
    }
    return true;
}
}   // namespace f4m_1404d47a0

// @f4 0x1404d4860
namespace f4m_1404d4860 {
struct ConditionValue
{
    float value;
};

class TESFaction;

class Actor : public TESObjectREFR
{
public:
    TESFaction* FUN_140d7ed10();
};

class PlayerCharacter
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);

    uint32_t FUN_1403fa8d0();
};

extern PlayerCharacter* DAT_145aa4388;
extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141262e90(void* log, const char* format, ...);

// src: STRING "Can Pay Crime Gold >> %0.2f"
bool CanPayCrimeGold(TESObjectREFR** subject, void* param1, void* param2, ConditionValue* result)
{
    ConditionValue cleared = {0.0f};
    *result = cleared;
    TESObjectREFR* ref = *subject;
    if (!ref)
        return true;
    Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
    TESFaction* faction = 0;
    if (param1)
        faction = static_cast<TESFaction*>(param1);
    if (actor)
    {
        uint32_t gold = DAT_145aa4388->FUN_1403fa8d0();
        if (!faction)
            faction = actor->FUN_140d7ed10();
        if (gold >= DAT_145aa4388->GetCrimeGold(faction))
            result->value = 1.0f;
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Can Pay Crime Gold >> %0.2f", result->value);
    return true;
}
}   // namespace f4m_1404d4860

// @f4 0x1404d4940
namespace f4m_1404d4940 {
struct TESForm {
    char header[0x1a];
    uint8_t formType;
};

struct ConditionTarget1404d4940 {
    TESForm* subject;
};

extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern TESForm* FUN_140d7ed10(TESForm* actor);
extern void FUN_141262e90(void* console, const char* format, ...);

class PlayerCharacter1404d4940 {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual void Slot223();
    virtual void Slot224();
    virtual void Slot225();
    virtual void Slot226();
    virtual void Slot227();
    virtual void Slot228();
    virtual void Slot229();
    virtual void Slot230();
    virtual void Slot231();
    virtual void Slot232();
    virtual void Slot233();
    virtual void Slot234();
    virtual void Slot235();
    virtual void Slot236();
    virtual void Slot237();
    virtual void Slot238();
    virtual void Slot239();
    virtual void Slot240();
    virtual void Slot241();
    virtual void Slot242();
    virtual void Slot243();
    virtual void Slot244();
    virtual void Slot245();
    virtual void Slot246();
    virtual void Slot247();
    virtual void Slot248();
    virtual void Slot249();
    virtual void Slot250();
    virtual void Slot251();
    virtual void Slot252();
    virtual void Slot253();
    virtual void Slot254();
    virtual void Slot255();
    virtual void Slot256();
    virtual void Slot257();
    virtual void Slot258();
    virtual void Slot259();
    virtual void Slot260();
    virtual void Slot261();
    virtual void Slot262();
    virtual void Slot263();
    virtual void Slot264();
    virtual void Slot265();
    virtual void Slot266();
    virtual void Slot267();
    virtual void Slot268();
    virtual void Slot269();
    virtual void Slot270();
    virtual void Slot271();
    virtual void Slot272();
    virtual void Slot273();
    virtual void Slot274();
    virtual void Slot275();
    virtual void Slot276();
    virtual void Slot277();
    virtual void Slot278();
    virtual void Slot279();
    virtual void Slot280();
    virtual void Slot281();
    virtual void Slot282();
    virtual void Slot283();
    virtual void Slot284();
    virtual void Slot285();
    virtual void Slot286();
    virtual void Slot287();
    virtual void Slot288();
    virtual void Slot289();
    virtual void Slot290();
    virtual void Slot291();
    virtual void Slot292();
    virtual void Slot293();
    virtual void Slot294();
    virtual void Slot295();
    virtual void Slot296();
    virtual void Slot297();
    virtual void Slot298();
    virtual void Slot299();
    virtual void Slot300();
    virtual void Slot301();
    virtual void Slot302();
    virtual void Slot303();
    virtual void Slot304();
    virtual void Slot305();
    virtual void Slot306();
    virtual void Slot307();
    virtual uint32_t GetViolentCrimeGold(TESForm* faction);
};
extern PlayerCharacter1404d4940* DAT_145aa4388;

// src: STRING "Actor violent Crime Gold is %.02f "
bool GetCrimeGoldViolent(ConditionTarget1404d4940* target, TESForm* factionArg, void* unused, float* result)
{
    *result = 0;
    if (target->subject) {
        TESForm* form = target->subject;
        TESForm* actor = form->formType == 0x41 ? form : 0;
        TESForm* faction = 0;
        if (factionArg) {
            faction = factionArg;
        }
        if (actor) {
            uint32_t gold;
            if (faction) {
                gold = DAT_145aa4388->GetViolentCrimeGold(faction);
            } else {
                TESForm* crimeFaction = FUN_140d7ed10(actor);
                gold = DAT_145aa4388->GetViolentCrimeGold(crimeFaction);
            }
            *result = static_cast<float>(gold);
        }
        if (DAT_146a8c830) {
            FUN_141262e90(DAT_1458e0ae0, "Actor violent Crime Gold is %.02f ", *result);
        }
    }
    return true;
}
}   // namespace f4m_1404d4940

// @f4 0x1404d4a00
namespace f4m_1404d4a00 {
class Actor;
class TESFaction;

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
    TESFaction* FUN_140d7ed10();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void vf6E0(); virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8();
    virtual void vf700(); virtual void vf708(); virtual void vf710(); virtual void vf718();
    virtual void vf720(); virtual void vf728(); virtual void vf730(); virtual void vf738();
    virtual void vf740(); virtual void vf748(); virtual void vf750(); virtual void vf758();
    virtual void vf760(); virtual void vf768(); virtual void vf770(); virtual void vf778();
    virtual void vf780(); virtual void vf788(); virtual void vf790(); virtual void vf798();
    virtual void vf7A0(); virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8();
    virtual void vf7C0(); virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8();
    virtual void vf7E0(); virtual void vf7E8(); virtual void vf7F0(); virtual void vf7F8();
    virtual void vf800(); virtual void vf808(); virtual void vf810(); virtual void vf818();
    virtual void vf820(); virtual void vf828(); virtual void vf830(); virtual void vf838();
    virtual void vf840(); virtual void vf848(); virtual void vf850(); virtual void vf858();
    virtual void vf860(); virtual void vf868(); virtual void vf870(); virtual void vf878();
    virtual void vf880(); virtual void vf888(); virtual void vf890(); virtual void vf898();
    virtual void vf8A0(); virtual void vf8A8(); virtual void vf8B0(); virtual void vf8B8();
    virtual void vf8C0(); virtual void vf8C8(); virtual void vf8D0(); virtual void vf8D8();
    virtual void vf8E0(); virtual void vf8E8(); virtual void vf8F0(); virtual void vf8F8();
    virtual void vf900(); virtual void vf908(); virtual void vf910(); virtual void vf918();
    virtual void vf920(); virtual void vf928(); virtual void vf930(); virtual void vf938();
    virtual void vf940(); virtual void vf948(); virtual void vf950(); virtual void vf958();
    virtual void vf960(); virtual void vf968(); virtual void vf970(); virtual void vf978();
    virtual void vf980(); virtual void vf988(); virtual void vf990(); virtual void vf998();
    virtual void vf9A0();
    virtual uint32_t vf9A8(TESFaction* faction);  // the crime gold the player owes a faction
};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: GetCrimeGoldNonviolent, condition function)
bool Cmd_GetCrimeGoldNonviolent_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        TESFaction* faction = 0;
        if (param1)
            faction = (TESFaction*)param1;
        if (actor) {
            if (faction) {
                result = (float)DAT_145aa4388->vf9A8(faction);
            } else {
                TESFaction* crimeFaction = actor->FUN_140d7ed10();
                result = (float)DAT_145aa4388->vf9A8(crimeFaction);
            }
        }
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Actor non violent Crime Gold is %.02f ", result);
    }
    return true;
}
}   // namespace f4m_1404d4a00

// @f4 0x1404d4ac0
namespace f4m_1404d4ac0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool FUN_14047f770(Actor* actor, bool checkFaction, bool checkCrime);  // whether an actor owns the reference

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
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

// src: string in the executable (console command table: IsOwnedBy, condition function)
bool Cmd_IsOwnedBy_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* owner = param1 ? ((TESObjectREFR*)param1)->AsActor() : 0;
    if (params.m_actionRef && owner && params.m_actionRef->FUN_14047f770(owner, true, true))
        result = 1.0f;
    else
        result = 0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsOwnedBy >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d4ac0

// @f4 0x1404d4b60
namespace f4m_1404d4b60 {
struct PackageSubject
{
    void* dispatch;
    uint64_t formState;
    uint32_t formId;
    uint32_t editorState;
    uint16_t loadOrder;
    uint8_t type;
};

struct ConditionSubject
{
    PackageSubject* subject;
};

struct PackageData;
struct PackageDataList;
struct Console;
struct PackageParameters;
struct PackageDataDispatch
{
    void (*destroy)(PackageData*);
    void (*clear)(PackageData*);
    void (*load)(PackageData*);
    void (*save)(PackageData*);
    void (*copy)(PackageData*);
    bool (*hasData)(PackageData*, const PackageParameters*);
};

struct PackageData
{
    const PackageDataDispatch* dispatch;
};

struct PackageParameters
{
    PackageSubject* subject;
    void* runtimeState;
};

extern __declspec(thread) bool DAT_146a8c830;
extern __declspec(thread) void* DAT_146a8c850;
extern __declspec(thread) PackageDataList* DAT_146a8c870;
extern __declspec(thread) PackageSubject* DAT_146a8c880;
extern Console* DAT_1458e0ae0;

PackageData* FUN_1406a7120(PackageDataList* data, uint8_t index);
PackageParameters* FUN_1406a94d0(PackageParameters* parameters, PackageSubject* subject, void* runtimeState);
void FUN_141262e90(Console* console, const char* format, ...);

bool FUN_1404d4b60(const ConditionSubject* condition, uint8_t index, void*, void* result)
{
    const float noResult = 0.0f;
    memcpy(result, &noResult, sizeof(noResult));
    PackageSubject* subject = DAT_146a8c880;
    if (!subject)
    {
        PackageSubject* candidate = condition->subject;
        if (candidate && candidate->type == 0x41)
        {
            subject = candidate;
        }
    }
    if (subject && DAT_146a8c870)
    {
        PackageData* data = FUN_1406a7120(DAT_146a8c870, index);
        if (data)
        {
            PackageParameters parameters;
            FUN_1406a94d0(&parameters, subject, DAT_146a8c850);
            if (!data->dispatch->hasData(data, &parameters))
            {
                const float nullData = 1.0f;
                memcpy(result, &nullData, sizeof(nullData));
            }
        }
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "IsNullPackageData >> %0.2f", *static_cast<const float*>(result));
    }
    return true;
}
}   // namespace f4m_1404d4b60

// @f4 0x1404d4c50
namespace f4m_1404d4c50 {
class TESObjectREFR;

// stand-in: BSFixedString (an interned string, compared by its data pointer)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }

    const char* m_data;                 // 00
};

// stand-in: IPackageData (one data slot of a package)
class IPackageData {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050();
    virtual const BSFixedString& GetTypeName() const;
};

// stand-in: the int / float package data (the value follows the base)
class BGSPackageDataNumeric : public IPackageData {
public:
    bool GetBool() const { return (m_flags >> 1) & 1; }

    uint16_t m_flags;                   // 08
    uint8_t pad0a[0x10 - 0x0a];
    union {
        int32_t m_int;                  // 10
        float m_float;                  // 10
    };
};

// stand-in: TESPackage
class TESPackage {
public:
    IPackageData* FUN_1406a7120(uint32_t index);   // the package data in this slot
};

extern const BSFixedString DAT_145a02fc0;           // the type name of int package data
extern const BSFixedString DAT_145a02fb0;           // the type name of float package data
extern const BSFixedString DAT_145a02fb8;           // the type name of bool package data
extern __declspec(thread) TESPackage* DAT_146a8c870;    // the package whose conditions are being evaluated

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

// src: string in the executable (console command table: GetNumericPackageData, condition function)
bool Cmd_GetNumericPackageData_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c870) {
        BGSPackageDataNumeric* data = (BGSPackageDataNumeric*)DAT_146a8c870->FUN_1406a7120((uint32_t)(uintptr_t)param1);
        if (data) {
            const BSFixedString& type = data->GetTypeName();
            if (type == DAT_145a02fc0)
                result = (float)data->m_int;
            else if (type == DAT_145a02fb0)
                result = data->m_float;
            else if (type == DAT_145a02fb8)
                result = data->GetBool() ? 1.0f : 0.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetNumericPackageData >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d4c50

// @f4 0x1404d4d30
namespace f4m_1404d4d30 {
// src: PDB 1.10.155
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

struct BGSPackageDataList;  // src: PDB 1.10.155
struct TESQuest;            // src: PDB 1.10.155

// src: PDB 1.10.155
struct AIWorldLocationContext {
    TESObjectREFR* rUser;
    const BGSPackageDataList* rPackageData;
    const TESQuest* pQuest;
};

// src: PDB 1.10.155
struct IPackageData {
    virtual void Destroy() {}
    virtual void InitItem() {}
    virtual void Load() {}
    virtual bool Copy(AIWorldLocationContext* aContext, TESObjectREFR* aActionRef) { return false; }
};

extern void* DAT_1458e0ae0;  // ConsoleLog instance // src: PDB 1.10.155

extern const char DAT_142c95dc0[];  // "GetNumericPackageData >> %0.2f"

// Thread-local package/action data // src: PDB 1.10.155
extern __declspec(thread) TESObjectREFR* DAT_146a8c880;
extern __declspec(thread) BGSPackageDataList* DAT_146a8c870;
extern __declspec(thread) TESQuest* DAT_146a8c850;
extern __declspec(thread) char DAT_146a8c830;

// BGSPackageDataList::GetByUID // src: PDB 1.10.155
extern IPackageData* FUN_1406a7120(BGSPackageDataList* aList, void* aUid);

// ConsoleLog::PrintLine // src: PDB 1.10.155
extern void FUN_141262e90(void* apLog, const char* fmt, ...);

// Script::GetWithinPackageLocationConditionFunction // src: PDB 1.10.155
char FUN_1404d4d30(ConditionCheckParams* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    TESObjectREFR* actionRef = DAT_146a8c880;

    if (actionRef != nullptr ||
        ((actionRef = arData->pActionRef) != nullptr && actionRef->cFormType == 0x41))
    {
        BGSPackageDataList* packageList = DAT_146a8c870;
        if (packageList != nullptr)
        {
            IPackageData* found = FUN_1406a7120(packageList, apParam1);
            if (found != nullptr)
            {
                TESObjectREFR* pActionRef = arData->pActionRef;
                IPackageData* package = found - 1;
                AIWorldLocationContext context;
                context.rPackageData = DAT_146a8c870;
                TESQuest* quest = DAT_146a8c850;
                context.rUser = actionRef;
                context.pQuest = quest;
                if (package->Copy(&context, pActionRef))
                    *afReturnValue = 1.0f;
            }
        }
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, "GetNumericPackageData >> %0.2f", (double)*afReturnValue);
    return 1;
}
}   // namespace f4m_1404d4d30

// @f4 0x1404d4e30
namespace f4m_1404d4e30 {
// The float the radio flag answers with when it is on.  src: reasoned name
extern "C" float DAT_142c48d60;

// The debug print context and its format text.  src: reasoned name
extern "C" void* DAT_1458e0ae0;
extern "C" char DAT_142c95de0[];

// The per-thread debug-print switch, at TLS offset 0x830.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// Reads the radio state.  src: reasoned name
extern "C" bool FUN_140cc1cf0(void* first, void* second, void* third);

// Writes a debug line.  src: reasoned name
extern "C" void FUN_141262e90(void* context, const char* format, ...);

// Stores the player-radio value in the caller's slot.  src: reasoned name
bool FUN_1404d4e30(void* first, void* second, void* third, float* value)
{
    float result;
    if (FUN_140cc1cf0(first, second, third))
        result = DAT_142c48d60;
    else
        result = 0.0F;

    *value = result;

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c95de0, result);

    return true;
}
}   // namespace f4m_1404d4e30

// @f4 0x1404d4f20
namespace f4m_1404d4f20 {
// Console logging enabled for the calling thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) unsigned char DAT_146a8c830;

// The ConsoleLog singleton.  // src: PDB 1.10.155
extern void* DAT_1458e0ae0;

extern const char DAT_142c95e28[];  // "GetMovementSpeed >> %0.2f"
extern const char DAT_142c95e48[];  // "GetMovementSpeed: Reference is not an actor"
extern const char DAT_142c95e78[];  // "GetMovementSpeed: No reference passed in"

// ConsoleLog::PrintLine  // src: PDB 1.10.155
void FUN_141262e90(void* console, const char* format, ...);

// Interface exposing the actor's current movement speed.  // src: PDB 1.10.155
struct MovementSpeedVTable
{
    void* reserved[5];
    float(__fastcall* getSpeed)(void* self, void* param1, void* param2);
};

// src: PDB 1.10.155
struct MovementSpeedSource
{
    MovementSpeedVTable* vtable;
};

// TESObjectREFR layout used here.  // src: PDB 1.10.155
struct ActionReference
{
    unsigned char reserved0[0x1a];
    unsigned char formType;  // cFormType; 0x41 marks an Actor
    unsigned char reserved1[0x10d];
    MovementSpeedSource speedSource;  // +0x128
};

// ConditionCheckParams layout used here.  // src: PDB 1.10.155
struct ConditionCheckParams
{
    ActionReference* actionRef;
};

// Script::GetMovementSpeedConditionFunction  // src: PDB 1.10.155
struct Script
{
    static bool GetMovementSpeedConditionFunction(ConditionCheckParams* arData, void* apParam1, void* apParam2, float* afReturnValue);
};

bool Script::GetMovementSpeedConditionFunction(ConditionCheckParams* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    ActionReference* actionRef = arData->actionRef;
    if (actionRef)
    {
        ActionReference* actor = actionRef->formType == 0x41 ? actionRef : nullptr;
        if (actor)
        {
            float speed = actor->speedSource.vtable->getSpeed(&actor->speedSource, apParam1, apParam2);
            *afReturnValue = speed;

            if (DAT_146a8c830)
                FUN_141262e90(DAT_1458e0ae0, DAT_142c95e28, static_cast<double>(speed));

            return true;
        }
        FUN_141262e90(DAT_1458e0ae0, DAT_142c95e48, apParam2);
    }
    else
    {
        FUN_141262e90(DAT_1458e0ae0, DAT_142c95e78, apParam2);
    }
    return true;
}
}   // namespace f4m_1404d4f20

// @f4 0x1404d4fc0
namespace f4m_1404d4fc0 {
class Actor;

// stand-in: AIProcess (only the pathing target queries are used here)
class AIProcess {
public:
    const NiPoint3& FUN_140e48dd0();    // the pathing target offset
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    int32_t FUN_140db8920();            // the process level (0: high)

    uint8_t pad20[0x300 - 0x20];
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

// src: string in the executable (console command table: GetPathingTargetOffset, condition function)
bool Cmd_GetPathingTargetOffset_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->FUN_140db8920() == 0) {
                const NiPoint3 offset = process->FUN_140e48dd0();
                const int32_t axis = (int32_t)(intptr_t)param1;
                switch (axis) {
                case 'X':
                    result = offset.x;
                    break;
                case 'Y':
                    result = offset.y;
                    break;
                case 'Z':
                    result = offset.z;
                    break;
                default:
                    DAT_1458e0ae0->FUN_141262e90("GetPathingOffset: Wrong axis value");
                    result = 0;
                    break;
                }
                if (DAT_146a8c830)
                    DAT_1458e0ae0->FUN_141262e90("GetPathingOffset: %c >> %0.2f", axis, result);
            } else {
                DAT_1458e0ae0->FUN_141262e90("GetPathingOffset: actor is not in High Process");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("GetPathingOffset: Reference is not an actor");
        }
    } else {
        DAT_1458e0ae0->FUN_141262e90("GetPathingOffset: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d4fc0

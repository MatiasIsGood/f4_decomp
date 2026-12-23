// src/f4staging/f4blk_140f40000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <windows.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140f48930
namespace f4m_140f48930 {
// src: PC_PDB_2019 0x140f48930
// AttackBlockHandler::CheckForDualAttackInput: turns the second button of a dual-attack chord into a DualAttack
// event, and remembers when the chord started so the event carries the held-down time.

// The input event hierarchy this function reads (0x28 / 0x38 / 0x40 bytes; src: PDB 1.10.155).
class InputEvent
{
public:
    virtual void dtr_InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString* QUserEvent() const;

    int eDevice;
    int _DeviceID;
    int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    int eHandled;
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

// The handler's own state, which sits on top of HeldStateHandler (src: PDB 1.10.155).
class AttackBlockHandler
{
protected:
    unsigned char baseHeldStateHandler[0x28];
    unsigned __int64 uiDualAttackStartTime;

    void CheckForDualAttackInput(const ButtonEvent* apInputEvent, ButtonEvent& arOutInputEvent);
};

// File-scope statics of this function and of the string accessors it uses.
extern unsigned __int64 DAT_145ad45c0;   // uifirstButtonPressTime_S
extern BSFixedString DAT_145ad45c8;      // strFirstButtonEvent
extern unsigned int DAT_145ad45d0;       // init guard of strFirstButtonEvent
extern BSFixedString DAT_1458d4170;      // BSFixedString::QEmptyString's empty string
extern unsigned int DAT_1458d4178;       // init guard of that empty string
extern BSFixedString DAT_145ad42c0;      // UserEvents::QDualAttack's "DualAttack" string
extern unsigned int DAT_145ad42c8;       // init guard of that string
extern const char DAT_142c4bb83[];       // ""
extern const char DAT_142d490a0[];       // "DualAttack"
extern float DAT_14379a918;              // fDualCastChordTime

void FUN_141b41d40(BSFixedString* apThis, const char* apString);
void FUN_141b41d70(BSFixedString* apThis, const BSFixedString* apRHS);
BSFixedString* FUN_141b41ed0(BSFixedString* apThis, const BSFixedString* apRHS);
const BSFixedString* FUN_140158810();
void FUN_141b2d050(ButtonEvent* apThis, int aeDevice, int aiDeviceID, int aiIDCode, float afValue, float afHeldDownSecs);
void FUN_142b57d10();
void FUN_142be64d0();
void FUN_142be58d0();

void AttackBlockHandler::CheckForDualAttackInput(const ButtonEvent* apInputEvent, ButtonEvent& arOutInputEvent)
{
    if ((DAT_145ad45d0 & 1) == 0)
    {
        DAT_145ad45d0 |= 1;
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            atexit(FUN_142b57d10);
        }
        FUN_141b41d70(&DAT_145ad45c8, &DAT_1458d4170);
        atexit(FUN_142be64d0);
    }

    float fValue = apInputEvent->fValue;
    if (fValue != 0.0f && apInputEvent->fHeldDownSecs == 0.0f)
    {
        if (DAT_145ad45c0 == 0)
        {
            DAT_145ad45c0 = GetTickCount64();
            FUN_141b41ed0(&DAT_145ad45c8, apInputEvent->QUserEvent());
            FUN_141b41ed0(&arOutInputEvent.strUserEvent, FUN_140158810());
        }
        else if (apInputEvent->QUserEvent()->pData != DAT_145ad45c8.pData)
        {
            uiDualAttackStartTime = GetTickCount64();
            DAT_145ad45c0 = 0;
            FUN_141b41ed0(&DAT_145ad45c8, FUN_140158810());
        }
    }
    else if (DAT_145ad45c0 != 0
             && (fValue != 0.0f && DAT_14379a918 <= apInputEvent->fHeldDownSecs
                 && apInputEvent->QUserEvent()->pData == DAT_145ad45c8.pData
                 || apInputEvent->fValue == 0.0f && apInputEvent->fHeldDownSecs >= 0.0f))
    {
        float afValue = apInputEvent->fValue;
        if (afValue != 0.0f && apInputEvent->fHeldDownSecs >= 0.0f)
        {
            FUN_141b2d050(&arOutInputEvent, apInputEvent->eDevice, apInputEvent->_DeviceID, apInputEvent->iIDCode,
                          afValue, 0.0f);
            FUN_141b41ed0(&arOutInputEvent.strUserEvent, apInputEvent->QUserEvent());
        }
        DAT_145ad45c0 = 0;
        FUN_141b41ed0(&DAT_145ad45c8, FUN_140158810());
    }

    if (uiDualAttackStartTime != 0)
    {
        float afHeldDownSecs;
        if (apInputEvent->fValue == 0.0f || apInputEvent->fHeldDownSecs != 0.0f)
            afHeldDownSecs = (float)(GetTickCount64() - uiDualAttackStartTime) * 0.001f;
        else
            afHeldDownSecs = 0.0f;
        FUN_141b2d050(&arOutInputEvent, apInputEvent->eDevice, apInputEvent->_DeviceID, apInputEvent->iIDCode,
                      apInputEvent->fValue, afHeldDownSecs);
        if ((DAT_145ad42c8 & 1) == 0)
        {
            DAT_145ad42c8 |= 1;
            FUN_141b41d40(&DAT_145ad42c0, DAT_142d490a0);
            atexit(FUN_142be58d0);
        }
        FUN_141b41ed0(&arOutInputEvent.strUserEvent, &DAT_145ad42c0);
        if (apInputEvent->fValue == 0.0f && apInputEvent->fHeldDownSecs >= 0.0f)
            uiDualAttackStartTime = 0;
    }
}
}   // namespace f4m_140f48930

// @f4 0x140f48d00
namespace f4m_140f48d00 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class TESBoundObject
{
};

class TESObjectWEAP : public TESBoundObject
{
};

// src: PC_PDB_2019 (TBO_InstanceData: intrusively counted, count at +8, virtual destructor in slot 0)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT: the object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    TBO_InstanceData* spInstanceData;
};

class PlayerControls
{
};

class ProcessLists
{
};

// src: PC_PDB_2019 (PlayerCharacter; IsInCombat is vftable slot 254, +0x7f0)
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    virtual void unknown_1();
    virtual void unknown_2();
    virtual void unknown_3();
    virtual void unknown_4();
    virtual void unknown_5();
    virtual void unknown_6();
    virtual void unknown_7();
    virtual void unknown_8();
    virtual void unknown_9();
    virtual void unknown_10();
    virtual void unknown_11();
    virtual void unknown_12();
    virtual void unknown_13();
    virtual void unknown_14();
    virtual void unknown_15();
    virtual void unknown_16();
    virtual void unknown_17();
    virtual void unknown_18();
    virtual void unknown_19();
    virtual void unknown_20();
    virtual void unknown_21();
    virtual void unknown_22();
    virtual void unknown_23();
    virtual void unknown_24();
    virtual void unknown_25();
    virtual void unknown_26();
    virtual void unknown_27();
    virtual void unknown_28();
    virtual void unknown_29();
    virtual void unknown_30();
    virtual void unknown_31();
    virtual void unknown_32();
    virtual void unknown_33();
    virtual void unknown_34();
    virtual void unknown_35();
    virtual void unknown_36();
    virtual void unknown_37();
    virtual void unknown_38();
    virtual void unknown_39();
    virtual void unknown_40();
    virtual void unknown_41();
    virtual void unknown_42();
    virtual void unknown_43();
    virtual void unknown_44();
    virtual void unknown_45();
    virtual void unknown_46();
    virtual void unknown_47();
    virtual void unknown_48();
    virtual void unknown_49();
    virtual void unknown_50();
    virtual void unknown_51();
    virtual void unknown_52();
    virtual void unknown_53();
    virtual void unknown_54();
    virtual void unknown_55();
    virtual void unknown_56();
    virtual void unknown_57();
    virtual void unknown_58();
    virtual void unknown_59();
    virtual void unknown_60();
    virtual void unknown_61();
    virtual void unknown_62();
    virtual void unknown_63();
    virtual void unknown_64();
    virtual void unknown_65();
    virtual void unknown_66();
    virtual void unknown_67();
    virtual void unknown_68();
    virtual void unknown_69();
    virtual void unknown_70();
    virtual void unknown_71();
    virtual void unknown_72();
    virtual void unknown_73();
    virtual void unknown_74();
    virtual void unknown_75();
    virtual void unknown_76();
    virtual void unknown_77();
    virtual void unknown_78();
    virtual void unknown_79();
    virtual void unknown_80();
    virtual void unknown_81();
    virtual void unknown_82();
    virtual void unknown_83();
    virtual void unknown_84();
    virtual void unknown_85();
    virtual void unknown_86();
    virtual void unknown_87();
    virtual void unknown_88();
    virtual void unknown_89();
    virtual void unknown_90();
    virtual void unknown_91();
    virtual void unknown_92();
    virtual void unknown_93();
    virtual void unknown_94();
    virtual void unknown_95();
    virtual void unknown_96();
    virtual void unknown_97();
    virtual void unknown_98();
    virtual void unknown_99();
    virtual void unknown_100();
    virtual void unknown_101();
    virtual void unknown_102();
    virtual void unknown_103();
    virtual void unknown_104();
    virtual void unknown_105();
    virtual void unknown_106();
    virtual void unknown_107();
    virtual void unknown_108();
    virtual void unknown_109();
    virtual void unknown_110();
    virtual void unknown_111();
    virtual void unknown_112();
    virtual void unknown_113();
    virtual void unknown_114();
    virtual void unknown_115();
    virtual void unknown_116();
    virtual void unknown_117();
    virtual void unknown_118();
    virtual void unknown_119();
    virtual void unknown_120();
    virtual void unknown_121();
    virtual void unknown_122();
    virtual void unknown_123();
    virtual void unknown_124();
    virtual void unknown_125();
    virtual void unknown_126();
    virtual void unknown_127();
    virtual void unknown_128();
    virtual void unknown_129();
    virtual void unknown_130();
    virtual void unknown_131();
    virtual void unknown_132();
    virtual void unknown_133();
    virtual void unknown_134();
    virtual void unknown_135();
    virtual void unknown_136();
    virtual void unknown_137();
    virtual void unknown_138();
    virtual void unknown_139();
    virtual void unknown_140();
    virtual void unknown_141();
    virtual void unknown_142();
    virtual void unknown_143();
    virtual void unknown_144();
    virtual void unknown_145();
    virtual void unknown_146();
    virtual void unknown_147();
    virtual void unknown_148();
    virtual void unknown_149();
    virtual void unknown_150();
    virtual void unknown_151();
    virtual void unknown_152();
    virtual void unknown_153();
    virtual void unknown_154();
    virtual void unknown_155();
    virtual void unknown_156();
    virtual void unknown_157();
    virtual void unknown_158();
    virtual void unknown_159();
    virtual void unknown_160();
    virtual void unknown_161();
    virtual void unknown_162();
    virtual void unknown_163();
    virtual void unknown_164();
    virtual void unknown_165();
    virtual void unknown_166();
    virtual void unknown_167();
    virtual void unknown_168();
    virtual void unknown_169();
    virtual void unknown_170();
    virtual void unknown_171();
    virtual void unknown_172();
    virtual void unknown_173();
    virtual void unknown_174();
    virtual void unknown_175();
    virtual void unknown_176();
    virtual void unknown_177();
    virtual void unknown_178();
    virtual void unknown_179();
    virtual void unknown_180();
    virtual void unknown_181();
    virtual void unknown_182();
    virtual void unknown_183();
    virtual void unknown_184();
    virtual void unknown_185();
    virtual void unknown_186();
    virtual void unknown_187();
    virtual void unknown_188();
    virtual void unknown_189();
    virtual void unknown_190();
    virtual void unknown_191();
    virtual void unknown_192();
    virtual void unknown_193();
    virtual void unknown_194();
    virtual void unknown_195();
    virtual void unknown_196();
    virtual void unknown_197();
    virtual void unknown_198();
    virtual void unknown_199();
    virtual void unknown_200();
    virtual void unknown_201();
    virtual void unknown_202();
    virtual void unknown_203();
    virtual void unknown_204();
    virtual void unknown_205();
    virtual void unknown_206();
    virtual void unknown_207();
    virtual void unknown_208();
    virtual void unknown_209();
    virtual void unknown_210();
    virtual void unknown_211();
    virtual void unknown_212();
    virtual void unknown_213();
    virtual void unknown_214();
    virtual void unknown_215();
    virtual void unknown_216();
    virtual void unknown_217();
    virtual void unknown_218();
    virtual void unknown_219();
    virtual void unknown_220();
    virtual void unknown_221();
    virtual void unknown_222();
    virtual void unknown_223();
    virtual void unknown_224();
    virtual void unknown_225();
    virtual void unknown_226();
    virtual void unknown_227();
    virtual void unknown_228();
    virtual void unknown_229();
    virtual void unknown_230();
    virtual void unknown_231();
    virtual void unknown_232();
    virtual void unknown_233();
    virtual void unknown_234();
    virtual void unknown_235();
    virtual void unknown_236();
    virtual void unknown_237();
    virtual void unknown_238();
    virtual void unknown_239();
    virtual void unknown_240();
    virtual void unknown_241();
    virtual void unknown_242();
    virtual void unknown_243();
    virtual void unknown_244();
    virtual void unknown_245();
    virtual void unknown_246();
    virtual void unknown_247();
    virtual void unknown_248();
    virtual void unknown_249();
    virtual void unknown_250();
    virtual void unknown_251();
    virtual void unknown_252();
    virtual void unknown_253();
    virtual bool IsInCombat();

    unsigned char pad_008[0x130 - 0x08];
    unsigned int uiMoveState;       // 0x130
    unsigned int uiWeaponState;     // 0x134 (bit 4: want blocking)
    unsigned char pad_138[0xce0 - 0x138];
    float fFireWeaponEventTimer;    // 0xce0
};

int FUN_140ca5b80(PlayerCharacter* player);
bool FUN_140f42fe0(PlayerControls* controls, int action, int tryAction);
bool FUN_140f0e900(ProcessLists* processLists, void* target);
void FUN_140438a10(TESBoundObject* object);
void FUN_140dffd00(PlayerCharacter* player, BGSObjectInstanceT<TESObjectWEAP>* result, unsigned int equipIndex);

// src: PDB 1.10.155 (NiPointer: the player pointer object)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() { return m_pObject; }
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern PlayerControls* DAT_1459da218;
extern ProcessLists* DAT_1458cee98;
extern unsigned int DAT_1458e2998;
extern float DAT_14372a8c0;
extern SettingT<INISettingCollection> DAT_14379a5e0;
extern SettingT<INISettingCollection> DAT_14379a5f8;
extern SettingT<INISettingCollection> DAT_14379a610;
extern SettingT<INISettingCollection> DAT_14379a628;


// src: PDB 1.10.155 (AttackBlockHandler layout)
class AttackBlockHandler
{
    unsigned char pad_000[0x38];

public:
    enum POWER_ATTACK_STATE
    {
        PAS_NONE = 0,
        PAS_LEFT = 1,
        PAS_RIGHT = 2,
        PAS_DUAL = 3
    };

    POWER_ATTACK_STATE eCheckForPowerAttack;   // 0x38
    unsigned char pad_03c[0x40 - 0x3c];
    SettingT<INISettingCollection>* pInitialDelay;      // 0x40
    SettingT<INISettingCollection>* pSubsequentDelay;   // 0x48
    float fAttackTimer;                                 // 0x50
    unsigned char pad_054[0x58 - 0x54];
    unsigned __int64 uiRightAttackTimestamp;            // 0x58
    float fRightAttackHeldSeconds;                      // 0x60
    float fRightAttackLastHeldSeconds;                  // 0x64
    float fRightAttackLatchEngage;                      // 0x68
    float fRightAttackLatchRelease;                     // 0x6c
    unsigned char pad_070[0x74 - 0x70];
    bool bRightAttackQueued;                            // 0x74
    bool bRightAttackPrevFrame;                         // 0x75
    bool bSetAttackTimer;                               // 0x76

protected:
    void DoRightAttack();
};

// src: PC_PDB_2019 0x140f48d00
void AttackBlockHandler::DoRightAttack()
{
    if (!(0.0f < fAttackTimer) && !bRightAttackPrevFrame)
    {
        bRightAttackQueued = false;

        int attackAction = FUN_140ca5b80(DAT_145aa4388.m_pObject);

        if (FUN_140f42fe0(DAT_1459da218, attackAction, 2))
        {
            unsigned __int64 tickCount = GetTickCount64();
            fRightAttackLastHeldSeconds = -1.0f;
            bRightAttackPrevFrame = true;
            bSetAttackTimer = true;
            uiRightAttackTimestamp = tickCount;

            if (!(0.0f < DAT_145aa4388->fFireWeaponEventTimer) && !DAT_145aa4388->IsInCombat() && !FUN_140f0e900(DAT_1458cee98, nullptr))
            {
                BGSObjectInstanceT<TESObjectWEAP> currentWeapon;
                FUN_140dffd00(DAT_145aa4388.m_pObject, &currentWeapon, DAT_1458e2998);
                FUN_140438a10((TESBoundObject*)currentWeapon.pObject);
                TBO_InstanceData* instanceData = currentWeapon.spInstanceData;
                if (instanceData != nullptr && _InterlockedDecrement(&instanceData->uiRefCount) == 0)
                    delete instanceData;
                DAT_145aa4388->fFireWeaponEventTimer = DAT_14372a8c0;
            }
        }

        if (eCheckForPowerAttack == PAS_NONE)
        {
            unsigned char wantBlocking = (unsigned char)((DAT_145aa4388->uiWeaponState >> 4) & 1);
            if (!wantBlocking)
            {
                pInitialDelay = &DAT_14379a5e0;
                pSubsequentDelay = &DAT_14379a5f8;
            }
            else
            {
                pInitialDelay = &DAT_14379a610;
                pSubsequentDelay = &DAT_14379a628;
            }
            eCheckForPowerAttack = PAS_RIGHT;
        }
    }
}
}   // namespace f4m_140f48d00

// @f4 0x140f48e80
namespace f4m_140f48e80 {
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}

class MagicItem {
public:
  bool IsSelfTargetedOnly();
};

class MagicCaster {
public:
  virtual ~MagicCaster();
  virtual void CasterVirtual1(); virtual void CasterVirtual2(); virtual void CasterVirtual3(); virtual void CasterVirtual4(); virtual void CasterVirtual5(); virtual void CasterVirtual6(); virtual void CasterVirtual7(); virtual void CasterVirtual8(); virtual void CasterVirtual9(); virtual void CasterVirtual10(); virtual void CasterVirtual11(); virtual void CasterVirtual12(); virtual void CasterVirtual13(); virtual void CasterVirtual14(); virtual void CasterVirtual15(); virtual void CasterVirtual16(); virtual void CasterVirtual17(); virtual void CasterVirtual18(); virtual void CasterVirtual19(); virtual void CasterVirtual20(); virtual void CasterVirtual21();
  virtual MagicSystem::CastingSource GetCastingSource() const;
};
class ActorMagicCaster : public MagicCaster {};
class TESObjectREFR;

class ActorState {
public:
  virtual void ActorStateVirtual0();
  unsigned movement;
  unsigned weaponFlags : 1;
  unsigned weaponState : 3;
};

class Actor {
public:
  virtual void ActorVirtual0(); virtual void ActorVirtual1(); virtual void ActorVirtual2(); virtual void ActorVirtual3(); virtual void ActorVirtual4(); virtual void ActorVirtual5(); virtual void ActorVirtual6(); virtual void ActorVirtual7(); virtual void ActorVirtual8(); virtual void ActorVirtual9(); virtual void ActorVirtual10(); virtual void ActorVirtual11(); virtual void ActorVirtual12(); virtual void ActorVirtual13(); virtual void ActorVirtual14(); virtual void ActorVirtual15(); virtual void ActorVirtual16(); virtual void ActorVirtual17(); virtual void ActorVirtual18(); virtual void ActorVirtual19(); virtual void ActorVirtual20(); virtual void ActorVirtual21(); virtual void ActorVirtual22(); virtual void ActorVirtual23(); virtual void ActorVirtual24(); virtual void ActorVirtual25(); virtual void ActorVirtual26(); virtual void ActorVirtual27(); virtual void ActorVirtual28(); virtual void ActorVirtual29(); virtual void ActorVirtual30(); virtual void ActorVirtual31(); virtual void ActorVirtual32(); virtual void ActorVirtual33(); virtual void ActorVirtual34(); virtual void ActorVirtual35(); virtual void ActorVirtual36(); virtual void ActorVirtual37(); virtual void ActorVirtual38(); virtual void ActorVirtual39(); virtual void ActorVirtual40(); virtual void ActorVirtual41(); virtual void ActorVirtual42(); virtual void ActorVirtual43(); virtual void ActorVirtual44(); virtual void ActorVirtual45(); virtual void ActorVirtual46(); virtual void ActorVirtual47(); virtual void ActorVirtual48(); virtual void ActorVirtual49(); virtual void ActorVirtual50(); virtual void ActorVirtual51(); virtual void ActorVirtual52(); virtual void ActorVirtual53(); virtual void ActorVirtual54(); virtual void ActorVirtual55(); virtual void ActorVirtual56(); virtual void ActorVirtual57(); virtual void ActorVirtual58(); virtual void ActorVirtual59(); virtual void ActorVirtual60(); virtual void ActorVirtual61(); virtual void ActorVirtual62(); virtual void ActorVirtual63(); virtual void ActorVirtual64(); virtual void ActorVirtual65(); virtual void ActorVirtual66(); virtual void ActorVirtual67(); virtual void ActorVirtual68(); virtual void ActorVirtual69(); virtual void ActorVirtual70(); virtual void ActorVirtual71(); virtual void ActorVirtual72(); virtual void ActorVirtual73(); virtual void ActorVirtual74(); virtual void ActorVirtual75(); virtual void ActorVirtual76(); virtual void ActorVirtual77(); virtual void ActorVirtual78(); virtual void ActorVirtual79(); virtual void ActorVirtual80(); virtual void ActorVirtual81(); virtual void ActorVirtual82(); virtual void ActorVirtual83(); virtual void ActorVirtual84(); virtual void ActorVirtual85(); virtual void ActorVirtual86(); virtual void ActorVirtual87(); virtual void ActorVirtual88(); virtual void ActorVirtual89(); virtual void ActorVirtual90(); virtual void ActorVirtual91(); virtual void ActorVirtual92(); virtual void ActorVirtual93(); virtual void ActorVirtual94(); virtual void ActorVirtual95(); virtual void ActorVirtual96(); virtual void ActorVirtual97(); virtual void ActorVirtual98(); virtual void ActorVirtual99(); virtual void ActorVirtual100(); virtual void ActorVirtual101(); virtual void ActorVirtual102(); virtual void ActorVirtual103(); virtual void ActorVirtual104(); virtual void ActorVirtual105(); virtual void ActorVirtual106(); virtual void ActorVirtual107(); virtual void ActorVirtual108(); virtual void ActorVirtual109(); virtual void ActorVirtual110(); virtual void ActorVirtual111(); virtual void ActorVirtual112(); virtual void ActorVirtual113(); virtual void ActorVirtual114(); virtual void ActorVirtual115(); virtual void ActorVirtual116(); virtual void ActorVirtual117(); virtual void ActorVirtual118(); virtual void ActorVirtual119(); virtual void ActorVirtual120(); virtual void ActorVirtual121(); virtual void ActorVirtual122(); virtual void ActorVirtual123();
  virtual ActorMagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  virtual void ActorVirtual125(); virtual void ActorVirtual126(); virtual void ActorVirtual127(); virtual void ActorVirtual128(); virtual void ActorVirtual129(); virtual void ActorVirtual130(); virtual void ActorVirtual131(); virtual void ActorVirtual132(); virtual void ActorVirtual133(); virtual void ActorVirtual134(); virtual void ActorVirtual135(); virtual void ActorVirtual136(); virtual void ActorVirtual137(); virtual void ActorVirtual138(); virtual void ActorVirtual139(); virtual void ActorVirtual140(); virtual void ActorVirtual141(); virtual void ActorVirtual142(); virtual void ActorVirtual143(); virtual void ActorVirtual144(); virtual void ActorVirtual145(); virtual void ActorVirtual146(); virtual void ActorVirtual147(); virtual void ActorVirtual148(); virtual void ActorVirtual149(); virtual void ActorVirtual150(); virtual void ActorVirtual151(); virtual void ActorVirtual152(); virtual void ActorVirtual153(); virtual void ActorVirtual154(); virtual void ActorVirtual155(); virtual void ActorVirtual156(); virtual void ActorVirtual157(); virtual void ActorVirtual158(); virtual void ActorVirtual159(); virtual void ActorVirtual160(); virtual void ActorVirtual161(); virtual void ActorVirtual162(); virtual void ActorVirtual163(); virtual void ActorVirtual164(); virtual void ActorVirtual165(); virtual void ActorVirtual166(); virtual void ActorVirtual167(); virtual void ActorVirtual168(); virtual void ActorVirtual169(); virtual void ActorVirtual170(); virtual void ActorVirtual171(); virtual void ActorVirtual172(); virtual void ActorVirtual173(); virtual void ActorVirtual174(); virtual void ActorVirtual175(); virtual void ActorVirtual176(); virtual void ActorVirtual177(); virtual void ActorVirtual178(); virtual void ActorVirtual179(); virtual void ActorVirtual180(); virtual void ActorVirtual181(); virtual void ActorVirtual182(); virtual void ActorVirtual183(); virtual void ActorVirtual184(); virtual void ActorVirtual185(); virtual void ActorVirtual186(); virtual void ActorVirtual187(); virtual void ActorVirtual188(); virtual void ActorVirtual189(); virtual void ActorVirtual190(); virtual void ActorVirtual191(); virtual void ActorVirtual192(); virtual void ActorVirtual193(); virtual void ActorVirtual194(); virtual void ActorVirtual195(); virtual void ActorVirtual196(); virtual void ActorVirtual197(); virtual void ActorVirtual198(); virtual void ActorVirtual199(); virtual void ActorVirtual200();
  virtual void DrawWeaponMagicHands(bool abDraw);
  char pad08[0x120];
  ActorState actorState;
  char pad138[0x3e8 - 0x138];
  MagicItem *selectedSpell[4];
  MagicItem *GetSelectedSpell(MagicSystem::CastingSource aeSource) { return selectedSpell[aeSource]; }
  bool HasCastableSpell(MagicSystem::CastingSource aeWhichHand) const;
  bool DualCastSpell(TESObjectREFR *apTarget);
};
enum PLAYER_ACTION { kPlayerActionNone, kCast = 2, kSelf = 12 };
enum DEFAULT_OBJECT { kDefaultObjectNone };
namespace ActionInput {
enum ACTIONPRIORITY { kPriorityNone };
}
class PlayerCharacter : public Actor {
public:
  void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR *apActObject);
};

class PlayerControls {
public:
  bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  char pad08[0x30];
  float value;
  float heldDownSecs;
  bool QJustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool QHeldDown(float afSeconds) const {
    return value != 0.0f && heldDownSecs >= afSeconds;
  }
};

namespace SpellAttack {
struct Event {
  MagicItem *spell;
};
}
template <class T> class BSTEventSource;

extern BSTEventSource<SpellAttack::Event> &FUN_140f45d10();
extern void FUN_140f4b4f0(BSTEventSource<SpellAttack::Event> *self,
                          SpellAttack::Event const &arEvent);

extern PlayerCharacter *DAT_145aa4388;
extern PlayerControls *DAT_1459da218;
extern SettingT<INISettingCollection> fInitialPowerBashDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerBashDelay_G;

class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  enum POWER_ATTACK_STATE { kNone, kState1, kState2, kCheck };
  unsigned __int64 uiDualAttackStartTime;
  const char *strDebounceEvent;
  POWER_ATTACK_STATE eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  SettingT<INISettingCollection> *pInitialDelay;
  SettingT<INISettingCollection> *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;

protected:
  void HandleMagicEvent(const ButtonEvent &arEvent,
                        MagicSystem::CastingSource aeHand);
  void HandlePowerAttacks(float afHeldTime);
  void HandleDualAttackEvent(const ButtonEvent &arEvent);
};

// src: PC_PDB_2019 0x140f48e80
void AttackBlockHandler::HandleDualAttackEvent(const ButtonEvent &arEvent) {
  if (DAT_145aa4388->HasCastableSpell(MagicSystem::LEFT_HAND) &&
      DAT_145aa4388->HasCastableSpell(MagicSystem::RIGHT_HAND)) {
    if (arEvent.QJustPressed()) {
      if (static_cast<int>(DAT_145aa4388->actorState.weaponState) >= 3) {
        ActorMagicCaster *caster = DAT_145aa4388->GetMagicCaster(MagicSystem::LEFT_HAND);
        PlayerCharacter *player = DAT_145aa4388;
        MagicItem *spell = player->selectedSpell[caster->GetCastingSource()];
        DAT_145aa4388->DualCastSpell(0);
        bCastAttemptMade = true;
        if (spell->IsSelfTargetedOnly())
          DAT_145aa4388->AddPlayerAction(kSelf, 0);
        else
          DAT_145aa4388->AddPlayerAction(kCast, 0);
        SpellAttack::Event event = {spell};
        FUN_140f4b4f0(&FUN_140f45d10(), event);
      } else {
        DAT_145aa4388->DrawWeaponMagicHands(true);
      }
    } else {
      HandleMagicEvent(arEvent, MagicSystem::LEFT_HAND);
    }
  } else if (arEvent.QJustPressed()) {
    DAT_1459da218->DoAction(static_cast<DEFAULT_OBJECT>(0x29),
                            static_cast<ActionInput::ACTIONPRIORITY>(2));
    if (eCheckForPowerAttack == kNone) {
      eCheckForPowerAttack = kCheck;
      pInitialDelay = &fInitialPowerBashDelay_G;
      pSubsequentDelay = &fSubsequentPowerBashDelay_G;
    }
  } else if (eCheckForPowerAttack == kCheck && arEvent.QHeldDown(0.0f)) {
    HandlePowerAttacks(arEvent.heldDownSecs);
  } else if (arEvent.QReleased()) {
    DAT_1459da218->DoAction(static_cast<DEFAULT_OBJECT>(0x2a),
                            static_cast<ActionInput::ACTIONPRIORITY>(2));
    if (eCheckForPowerAttack == kCheck) {
      eCheckForPowerAttack = kNone;
      uiNumPowerAttacks = 0;
    }
  }
}
}   // namespace f4m_140f48e80

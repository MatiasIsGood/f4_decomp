// src/f4staging/f4blk_1404f0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x1404f1270
namespace f4m_1404f1270 {
extern __declspec(thread) bool DAT_146a8c830;

class Actor;
class ActorValueInfo;
class BGSAction;
class BGSBodyPart;
class BGSBodyPartData;
class HitData;
class ScriptLocals;
struct SCRIPT_PARAMETER;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

enum STAGGER_MAGNITUDE {
    STAGGER_NONE = 0,
    STAGGER_SMALL = 1,
    STAGGER_MEDIUM = 2,
    STAGGER_LARGE = 3,
    STAGGER_EXTRA_LARGE = 4
};

class ConsoleLog {
public:
    void PrintLine(const char* apFmt, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern BGSAction* DAT_1459dbed8;

class ActorValueInfo : public TESForm {
public:
    bool IsNonScriptModifiable() const { return (uiAVFlags >> 3) & 1; }
    bool IsAllowPositiveDamage() const { return (uiAVFlags >> 26) & 1; }

    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t unk_060;
    uint64_t unk_068;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    uint64_t unk_0f8;
    uint64_t unk_100;
    uint64_t unk_108;
    uint64_t unk_110;
    uint64_t unk_118;
    uint64_t unk_120;
    uint64_t unk_128;
    uint64_t unk_130;
    uint64_t unk_138;
    uint64_t unk_140;
    uint64_t unk_148;
    uint64_t unk_150;
    uint64_t unk_158;
    uint64_t unk_160;
    uint32_t unk_168;
    uint32_t uiAVFlags;
    uint32_t eAVType;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModValue(uint32_t aeMod, const ActorValueInfo& arInfo, float afDelta);
};

class BSHandleRefObject : public NiRefObject {
};

class BSTEventSinkBase0 {
public:
    virtual ~BSTEventSinkBase0();
};
class BSTEventSinkBase1 {
public:
    virtual ~BSTEventSinkBase1();
};
class BSTEventSinkBase2 {
public:
    virtual ~BSTEventSinkBase2();
};
class IAnimationGraphManagerHolderBase {
public:
    virtual ~IAnimationGraphManagerHolderBase();
};
class IKeywordFormBaseBase {
public:
    virtual ~IKeywordFormBaseBase();
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSinkBase0
    , public BSTEventSinkBase1
    , public BSTEventSinkBase2
    , public IAnimationGraphManagerHolderBase
    , public IKeywordFormBaseBase
    , public ActorValueOwner
{
public:
    uint64_t ActorValueEventSource[11];
    void* pParentCell;
    uint64_t objRefrData[6];
    void* pLoadedData;
    void* pInventoryList;
    void* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class BGSBodyPart {
public:
    uint64_t unk_000;
    uint64_t unk_008;
    uint64_t unk_010;
    uint64_t unk_018;
    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t unk_060;
    uint64_t unk_068;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    uint64_t unk_0f8;
    ActorValueInfo* pActorValue;
    uint64_t unk_108;
    uint32_t unk_110;
    uint8_t cFlags;
};

class BGSBodyPartData : public TESForm {
public:
    template <class Functor>
    void ForEachBodyPart(Functor aFunctor) {
        for (int i = 0; i < 26; ++i) {
            if (pParts[i]) {
                aFunctor(pParts[i]);
            }
        }
    }

    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    BGSBodyPart* pParts[26];
};

class Actor : public TESObjectREFR {
public:
    virtual void ActorVFunc_4a();
    virtual void ActorVFunc_4b();
    virtual void ActorVFunc_4c();
    virtual void ActorVFunc_4d();
    virtual void ActorVFunc_4e();
    virtual void ActorVFunc_4f();
    virtual void ActorVFunc_50();
    virtual void ActorVFunc_51();
    virtual void ActorVFunc_52();
    virtual void ActorVFunc_53();
    virtual void ActorVFunc_54();
    virtual void ActorVFunc_55();
    virtual void ActorVFunc_56();
    virtual void ActorVFunc_57();
    virtual void ActorVFunc_58();
    virtual void ActorVFunc_59();
    virtual void ActorVFunc_5a();
    virtual void ActorVFunc_5b();
    virtual void ActorVFunc_5c();
    virtual void ActorVFunc_5d();
    virtual void ActorVFunc_5e();
    virtual void ActorVFunc_5f();
    virtual void ActorVFunc_60();
    virtual void ActorVFunc_61();
    virtual void ActorVFunc_62();
    virtual void ActorVFunc_63();
    virtual void ActorVFunc_64();
    virtual void ActorVFunc_65();
    virtual void ActorVFunc_66();
    virtual void ActorVFunc_67();
    virtual void ActorVFunc_68();
    virtual void ActorVFunc_69();
    virtual void ActorVFunc_6a();
    virtual void ActorVFunc_6b();
    virtual void ActorVFunc_6c();
    virtual void ActorVFunc_6d();
    virtual void ActorVFunc_6e();
    virtual void ActorVFunc_6f();
    virtual void ActorVFunc_70();
    virtual void ActorVFunc_71();
    virtual void ActorVFunc_72();
    virtual void ActorVFunc_73();
    virtual void ActorVFunc_74();
    virtual void ActorVFunc_75();
    virtual void ActorVFunc_76();
    virtual void ActorVFunc_77();
    virtual void ActorVFunc_78();
    virtual void ActorVFunc_79();
    virtual void ActorVFunc_7a();
    virtual void ActorVFunc_7b();
    virtual void ActorVFunc_7c();
    virtual void ActorVFunc_7d();
    virtual bool IsInPowerArmor() const;
    virtual void ActorVFunc_7f();
    virtual void ActorVFunc_80();
    virtual void ActorVFunc_81();
    virtual void ActorVFunc_82();
    virtual void ActorVFunc_83();
    virtual void ActorVFunc_84();
    virtual void ActorVFunc_85();
    virtual void ActorVFunc_86();
    virtual void ActorVFunc_87();
    virtual void ActorVFunc_88();
    virtual void ActorVFunc_89();
    virtual void ActorVFunc_8a();
    virtual void ActorVFunc_8b();
    virtual void ActorVFunc_8c();
    virtual void ActorVFunc_8d();
    virtual void ActorVFunc_8e();
    virtual void ActorVFunc_8f();
    virtual void ActorVFunc_90();
    virtual void ActorVFunc_91();
    virtual void ActorVFunc_92();
    virtual void ActorVFunc_93();
    virtual void ActorVFunc_94();
    virtual void ActorVFunc_95();
    virtual void ActorVFunc_96();
    virtual void ActorVFunc_97();
    virtual void ActorVFunc_98();
    virtual void ActorVFunc_99();
    virtual void ActorVFunc_9a();
    virtual void ActorVFunc_9b();
    virtual void ActorVFunc_9c();
    virtual void ActorVFunc_9d();
    virtual void ActorVFunc_9e();
    virtual void ActorVFunc_9f();
    virtual void ActorVFunc_a0();
    virtual void ActorVFunc_a1();
    virtual void ActorVFunc_a2();
    virtual void ActorVFunc_a3();
    virtual void ActorVFunc_a4();
    virtual void ActorVFunc_a5();
    virtual void ActorVFunc_a6();
    virtual void ActorVFunc_a7();
    virtual void ActorVFunc_a8();
    virtual void ActorVFunc_a9();
    virtual void ActorVFunc_aa();
    virtual void ActorVFunc_ab();
    virtual void ActorVFunc_ac();
    virtual void ActorVFunc_ad();
    virtual void ActorVFunc_ae();
    virtual void ActorVFunc_af();
    virtual void ActorVFunc_b0();
    virtual void ActorVFunc_b1();
    virtual void ActorVFunc_b2();
    virtual void ActorVFunc_b3();
    virtual void ActorVFunc_b4();
    virtual void ActorVFunc_b5();
    virtual void ActorVFunc_b6();
    virtual void ActorVFunc_b7();
    virtual void ActorVFunc_b8();
    virtual void ActorVFunc_b9();
    virtual void ActorVFunc_ba();
    virtual void ActorVFunc_bb();
    virtual void ActorVFunc_bc();
    virtual void ActorVFunc_bd();
    virtual void ActorVFunc_be();
    virtual void ActorVFunc_bf();
    virtual void ActorVFunc_c0();
    virtual void ActorVFunc_c1();
    virtual void ActorVFunc_c2();
    virtual void ActorVFunc_c3();
    virtual void ActorVFunc_c4();
    virtual void ActorVFunc_c5();
    virtual void ActorVFunc_c6();
    virtual void ActorVFunc_c7();
    virtual void ActorVFunc_c8();
    virtual void ActorVFunc_c9();
    virtual void ActorVFunc_ca();
    virtual void ActorVFunc_cb();
    virtual void ActorVFunc_cc();
    virtual void ActorVFunc_cd();
    virtual void ActorVFunc_ce();
    virtual void ActorVFunc_cf();
    virtual void ActorVFunc_d0();
    virtual void ActorVFunc_d1();
    virtual void ActorVFunc_d2();
    virtual void ActorVFunc_d3();
    virtual void ActorVFunc_d4();
    virtual void ActorVFunc_d5();
    virtual void ActorVFunc_d6();
    virtual void ActorVFunc_d7();
    virtual void ActorVFunc_d8();
    virtual void ActorVFunc_d9();
    virtual void ActorVFunc_da();
    virtual void ActorVFunc_db();
    virtual void ActorVFunc_dc();
    virtual void ActorVFunc_dd();
    virtual void ActorVFunc_de();
    virtual void ActorVFunc_df();
    virtual void ActorVFunc_e0();
    virtual void ActorVFunc_e1();
    virtual void ActorVFunc_e2();
    virtual void ActorVFunc_e3();
    virtual void ActorVFunc_e4();
    virtual void ActorVFunc_e5();
    virtual void ActorVFunc_e6();
    virtual void ActorVFunc_e7();
    virtual void ActorVFunc_e8();
    virtual void ActorVFunc_e9();
    virtual void ActorVFunc_ea();
    virtual void ActorVFunc_eb();
    virtual void ActorVFunc_ec();
    virtual void ActorVFunc_ed();
    virtual void ActorVFunc_ee();
    virtual void ActorVFunc_ef();
    virtual void ActorVFunc_f0();
    virtual void ActorVFunc_f1();
    virtual void ActorVFunc_f2();
    virtual void ActorVFunc_f3();
    virtual void ActorVFunc_f4();
    virtual void ActorVFunc_f5();
    virtual void ActorVFunc_f6();
    virtual void ActorVFunc_f7();
    virtual void ActorVFunc_f8();
    virtual void ActorVFunc_f9();
    virtual void ActorVFunc_fa();
    virtual void ActorVFunc_fb();
    virtual void ActorVFunc_fc();
    virtual void ActorVFunc_fd();
    virtual void ActorVFunc_fe();
    virtual void ActorVFunc_ff();
    virtual void ActorVFunc_100();
    virtual void ActorVFunc_101();
    virtual void ActorVFunc_102();
    virtual void ActorVFunc_103();
    virtual void ActorVFunc_104();
    virtual void ActorVFunc_105();
    virtual void ActorVFunc_106();
    virtual void ActorVFunc_107();
    virtual void ActorVFunc_108();
    virtual void ActorVFunc_109();
    virtual void ActorVFunc_10a();
    virtual void ActorVFunc_10b();
    virtual void ActorVFunc_10c();
    virtual void ActorVFunc_10d();
    virtual void ActorVFunc_10e();
    virtual void ActorVFunc_10f();
    virtual void DamageHealth(uint32_t auiMode, float afDelta);

    BGSBodyPartData* GetBodyPartData() const;
    bool CanMove() const;
    bool IsKnockedDown() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);
    void OnCrippleLimb(BGSBodyPart* apPart);
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint64_t unk_000;
    uint64_t unk_008;
    uint64_t unk_010;
    uint64_t unk_018;
    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t unk_060;
    uint64_t unk_068;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    ActorValueInfo* pHealth;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    ActorValueInfo* pIgnoreCrippledLimbs;
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    uint64_t unk_000;
    uint64_t unk_008;
    uint64_t unk_010;
    uint64_t unk_018;
    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t unk_060;
    uint64_t unk_068;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    uint64_t unk_0f8;
    uint64_t unk_100;
    uint64_t unk_108;
    uint64_t unk_110;
    uint64_t unk_118;
    uint64_t unk_120;
    uint64_t unk_128;
    uint64_t unk_130;
    uint64_t unk_138;
    uint64_t unk_140;
    uint64_t unk_148;
    uint64_t unk_150;
    uint64_t unk_158;
    uint64_t unk_160;
    uint64_t unk_168;
    uint64_t unk_170;
    uint64_t unk_178;
    uint64_t unk_180;
    uint64_t unk_188;
    uint64_t unk_190;
    uint64_t unk_198;
    uint64_t unk_1a0;
    uint64_t unk_1a8;
    uint64_t unk_1b0;
    uint64_t unk_1b8;
    uint64_t unk_1c0;
    uint64_t unk_1c8;
    uint64_t unk_1d0;
    uint64_t unk_1d8;
    uint64_t unk_1e0;
    uint64_t unk_1e8;
    uint64_t unk_1f0;
    uint64_t unk_1f8;
    uint64_t unk_200;
    uint64_t unk_208;
    uint64_t unk_210;
    uint64_t unk_218;
    uint64_t unk_220;
    uint64_t unk_228;
    uint64_t unk_230;
    uint64_t unk_238;
    uint64_t unk_240;
    uint64_t unk_248;
    uint64_t unk_250;
    uint64_t unk_258;
    uint64_t unk_260;
    uint64_t unk_268;
    uint64_t unk_270;
    uint64_t unk_278;
    uint64_t unk_280;
    uint64_t unk_288;
    uint64_t unk_290;
    uint64_t unk_298;
    uint64_t unk_2a0;
    uint64_t unk_2a8;
    uint64_t unk_2b0;
    uint64_t unk_2b8;
    uint64_t unk_2c0;
    uint64_t unk_2c8;
    uint64_t unk_2d0;
    uint64_t unk_2d8;
    uint64_t unk_2e0;
    uint64_t unk_2e8;
    uint64_t unk_2f0;
    uint64_t unk_2f8;
    uint64_t unk_300;
    uint64_t unk_308;
    uint64_t unk_310;
    uint64_t unk_318;
    uint64_t unk_320;
    uint64_t unk_328;
    uint64_t unk_330;
    uint64_t unk_338;
    uint64_t unk_340;
    uint64_t unk_348;
    uint64_t unk_350;
    uint64_t unk_358;
    uint64_t unk_360;
    uint64_t unk_368;
    uint64_t unk_370;
    uint64_t unk_378;
    uint64_t unk_380;
    uint64_t unk_388;
    uint64_t unk_390;
    uint64_t unk_398;
    uint64_t unk_3a0;
    uint64_t unk_3a8;
    uint64_t unk_3b0;
    uint64_t unk_3b8;
    uint64_t unk_3c0;
    uint64_t unk_3c8;
    uint64_t unk_3d0;
    uint64_t unk_3d8;
    uint64_t unk_3e0;
    uint64_t unk_3e8;
    uint64_t unk_3f0;
    uint64_t unk_3f8;
    uint64_t unk_400;
    uint64_t unk_408;
    uint64_t unk_410;
    uint64_t unk_418;
    uint64_t unk_420;
    uint64_t unk_428;
    uint64_t unk_430;
    uint64_t unk_438;
    uint64_t unk_440;
    uint64_t unk_448;
    uint64_t unk_450;
    uint64_t unk_458;
    uint64_t unk_460;
    uint64_t unk_468;
    uint64_t unk_470;
    uint64_t unk_478;
    uint64_t unk_480;
    uint64_t unk_488;
    uint64_t unk_490;
    uint64_t unk_498;
    uint64_t unk_4a0;
    uint64_t unk_4a8;
    uint64_t unk_4b0;
    uint64_t unk_4b8;
    uint64_t unk_4c0;
    uint64_t unk_4c8;
    uint64_t unk_4d0;
    BGSAction* pStaggerAction;
};

class ActionInput {
public:
    enum ACTIONPRIORITY {
        PRIORITY_0 = 0,
        PRIORITY_1 = 1,
        PRIORITY_2 = 2
    };

    struct Data {
        Data() : usDataLow(0), usDataHigh(0) {}
        uint16_t usDataLow;
        uint16_t usDataHigh;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class ActionOutput {
public:
    ActionOutput() : iResult(0) {}
    BSFixedString cEvent;
    BSFixedString cTargetEvent;
    uint32_t iResult;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData, int)
        : ActionInput(aePriority, apRef, apAction, apTarget, aData)
        , pUnk40(0)
        , pUnk48(0)
        , uiUnk50(0)
        , uiUnk58(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt();

    void* pUnk40;
    void* pUnk48;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
    uint32_t uiUnk58;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData, int aTag)
        : BGSActionData(aePriority, apRef, apAction, apTarget, aData, aTag)
    {
    }
    virtual bool DoIt();
};

class Script : public TESForm {
public:
    static bool ParseParameters(
        const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams,
        unsigned int& auiOffset,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        ...);

    static bool DamageActorValueFunction(
        const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

struct CrippleLimbFunctor {
    Actor* pActor;
    ActorValueInfo* pInfo;

    CrippleLimbFunctor(Actor* apActor, ActorValueInfo* apInfo)
        : pActor(apActor)
        , pInfo(apInfo)
    {
    }

    void operator()(BGSBodyPart* apPart) const {
        if (apPart->pActorValue == pInfo && (apPart->cFlags & 0x20)) {
            pActor->OnCrippleLimb(apPart);
        }
    }
};

// src: PC_PDB_2019 0x1404f1270
bool Script::DamageActorValueFunction(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    ActorValueInfo* pinfo = 0;
    float fvalue = 0.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo, &fvalue)) {
        return false;
    }

    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (apRefObject && pinfo) {
        if (!pinfo->IsNonScriptModifiable()) {
            if (pActor && pinfo == ActorValue::QInstance().pHealth && pActor->IsInPowerArmor()) {
                pActor->DamageHealth(0, -fvalue);
                return true;
            }
            float fMod = fvalue;
            if (!pinfo->IsAllowPositiveDamage()) {
                fMod = -fabsf(fMod);
            }

            float fPrev = apRefObject->GetValue(*pinfo);
            apRefObject->ModValue(2, *pinfo, fMod);

            if (pinfo->eAVType != 5 || fPrev <= 0.0f || apRefObject->GetValue(*pinfo) > 0.0f || !pActor) {
                return true;
            }
            ActorValueInfo* pIgnoreAV = ActorValue::QInstance().pIgnoreCrippledLimbs;
            if (pActor->GetValue(*pIgnoreAV) != 0.0f) {
                return true;
            }
            if (pActor->IsKnockedDown()) {
                TESActionData action(ActionInput::PRIORITY_2, apRefObject, DAT_1459dbed8, 0, ActionInput::Data(), 0);
                action.DoIt();
            } else if (pActor->CanMove()) {
                pActor->Stagger(STAGGER_EXTRA_LARGE, BGSDefaultObjectManager::QInstance().pStaggerAction, 0);
            }

            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
            pBodyPartData->ForEachBodyPart(CrippleLimbFunctor(pActor, pinfo));
        } else if (DAT_146a8c830) {
            ConsoleLog* pConsole = DAT_1458e0ae0;
            pConsole->PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", pinfo->GetFormEditorID());
        }
    }

    return true;
}
}   // namespace f4m_1404f1270

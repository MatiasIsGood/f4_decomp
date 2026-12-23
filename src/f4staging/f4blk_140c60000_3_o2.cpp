// src/f4staging/f4blk_140c60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x140c63050
namespace f4m_140c63050 {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSLocation;
class TESObjectREFR;
class MagicItem;
namespace MagicUtilities {
struct QuickReleaseParameters {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  void *pWeapon;
  unsigned int uiCount;
  bool bLoadCast;
};
}
class TESObjectREFR : public TESForm {
public:
  char refrData[0x50];
  BGSLocation *GetCurrentLocation() const;
  void QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams);
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
  bool GetIsDualCasting() const;
  bool IsInActiveCombat() const;
};
class MagicItem : public TESForm {
public:
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void LoadCastPermanent();
  float GetCost(Actor *apActor) const;
  bool IsDisabled() const;
  bool IsPermanent() const;
};
class MagicFormulas {
public:
  static float CalcDualCastCost(ActorValueOwner *, float afSpellCost);
};
class BGSCastMagicEvent {
public:
  BGSCastMagicEvent(TESObjectREFR *apCaster, TESObjectREFR *apTarget,
                    BGSLocation *apLocation, TESForm *apSpell);
  char eventData[0x28];
};
class BGSStoryEventManager;
extern unsigned int DAT_14374ab48;
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self,
                                  unsigned int auiIndex, const void *apEvent);

class MagicCaster {
public:
  enum State {
    STATE_NONE,
    STATE_START,
    STATE_DISABLED = 7,
    STATE_BUSY = 8
  };
  virtual ~MagicCaster();
  virtual void vpadA0();
  virtual void vpadA1();
  virtual void vpadA2();
  virtual void StartCast();
  virtual void vpadB0();
  virtual void vpadB1();
  virtual void vpadB2();
  virtual void vpadB3();
  virtual void vpadB4();
  virtual void vpadB5();
  virtual void vpadB6();
  virtual void vpadB7();
  virtual Actor *GetCasterAsActor();
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appActor);
  virtual void vpadC0();
  virtual void vpadC1();
  virtual void vpadC2();
  virtual void vpadC3();
  virtual void vpadC4();
  virtual void vpadC5();
  virtual void vpadC6();
  virtual void vpadC7();
  virtual bool GetIsDualCasting();
  virtual void SetDualCasting(bool abDualCasting);
  bool CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                 bool abLoadCast);
  void SetCurrentSpell(MagicItem *apSpell);
  void SetDesiredTarget(TESObjectREFR *apDesiredTarget);

  char hSounds[0x18];
  unsigned int hDesiredTarget;
  MagicItem *pCurrentSpell;
  State eState;
  float fCastingTimer;
  float fCurrentSpellCost;
  float fMagnitudeOverride;
  float fNextTargetUpdate;
  float fProjectileTimer;
};

struct CastPermanentMagic {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  unsigned short usCount;
  bool bLoadCast : 1;
  bool bCast : 1;
  bool bUnused : 1;
};

// src: PC_PDB_2019 0x140c63050
bool MagicCaster::CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                            bool abLoadCast) {
  fCurrentSpellCost = apSpell->GetCost(GetCasterAsActor());
  SetDualCasting(GetCasterAsActor() && GetCasterAsActor()->GetIsDualCasting());
  if (GetIsDualCasting())
    fCurrentSpellCost =
        MagicFormulas::CalcDualCastCost(GetCasterAsActor(), fCurrentSpellCost);
  if (apSpell->IsDisabled()) {
    eState = STATE_DISABLED;
    return false;
  }
  CastPermanentMagic castPermanentMagic;
  castPermanentMagic.pSpell = apSpell;
  castPermanentMagic.pTarget = apDesiredTarget;
  castPermanentMagic.pSource = 0;
  castPermanentMagic.bLoadCast = abLoadCast;
  castPermanentMagic.bCast = false;
  castPermanentMagic.bUnused = false;
  if (apSpell && apSpell->IsPermanent()) {
    apSpell->LoadCastPermanent();
    TESObjectREFR *pcaster = GetCasterObjectReference(0);
    if (pcaster) {
      MagicUtilities::QuickReleaseParameters params;
      params.pSpell = castPermanentMagic.pSpell;
      params.pTarget = castPermanentMagic.pTarget;
      params.pSource = castPermanentMagic.pSource;
      params.uiCount = 0;
      params.bLoadCast = castPermanentMagic.bLoadCast;
      params.pWeapon = 0;
      pcaster->QuickRelease(params);
    }
    castPermanentMagic.bCast = true;
  }
  if (castPermanentMagic.bCast)
    return true;
  if (pCurrentSpell) {
    eState = STATE_BUSY;
    return false;
  }
  SetCurrentSpell(apSpell);
  SetDesiredTarget(apDesiredTarget);
  eState = STATE_START;
  StartCast();
  if (pCurrentSpell) {
    Actor *pactor = GetCasterAsActor();
    if (pactor && !pactor->IsInActiveCombat()) {
      BGSCastMagicEvent castMagicEvent(pactor, apDesiredTarget,
                                       pactor->GetCurrentLocation(), apSpell);
      FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab48, &castMagicEvent);
    }
  }
  return pCurrentSpell != 0;
}
}   // namespace f4m_140c63050

// @f4 0x140c63250
namespace f4m_140c63250 {
// addr: 0x140c632f0

class TESObjectREFR_140c632f0;
class Actor_140c632f0;

enum SpellType_140c632f0
{
    kAddiction = 4
};

// src: PC_PDB_2019 (MagicItem_140c632f0, reduced): slot 103 returns the spell type
class MagicItem_140c632f0
{
public:
    virtual ~MagicItem_140c632f0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType_140c632f0 GetSpellType() const;

    bool FUN_1400779a0() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters_140c632f0)
struct QuickReleaseParameters_140c632f0
{
    MagicItem_140c632f0* pSpell;          // 00
    TESObjectREFR_140c632f0* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR_140c632f0, reduced)
class TESObjectREFR_140c632f0
{
public:
    void FUN_140402270(const QuickReleaseParameters_140c632f0& params);
};

// src: PC_PDB_2019 (MagicCaster_140c632f0, reduced)
class MagicCaster_140c632f0
{
public:
    virtual ~MagicCaster_140c632f0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR_140c632f0* GetCasterObjectReference(Actor_140c632f0** appActor) const;

    void FUN_140c63250(MagicItem_140c632f0* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags_140c632f0
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster_140c632f0::FUN_140c63250(MagicItem_140c632f0* apSpell, bool abLoadCast)
{
    CastFlags_140c632f0 flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->FUN_1400779a0() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR_140c632f0* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters_140c632f0 params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->FUN_140402270(params);
            }
        }
    }
}
}   // namespace f4m_140c63250

// @f4 0x140c632f0
namespace f4m_140c632f0 {
// addr: 0x140c632f0

class TESObjectREFR_140c632f0;
class Actor_140c632f0;

enum SpellType_140c632f0
{
    kAddiction = 10
};

// src: PC_PDB_2019 (MagicItem_140c632f0, reduced): slot 103 returns the spell type
class MagicItem_140c632f0
{
public:
    virtual ~MagicItem_140c632f0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType_140c632f0 GetSpellType() const;

    bool FUN_1400779a0() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters_140c632f0)
struct QuickReleaseParameters_140c632f0
{
    MagicItem_140c632f0* pSpell;          // 00
    TESObjectREFR_140c632f0* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR_140c632f0, reduced)
class TESObjectREFR_140c632f0
{
public:
    void FUN_140402270(const QuickReleaseParameters_140c632f0& params);
};

// src: PC_PDB_2019 (MagicCaster_140c632f0, reduced)
class MagicCaster_140c632f0
{
public:
    virtual ~MagicCaster_140c632f0();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR_140c632f0* GetCasterObjectReference(Actor_140c632f0** appActor) const;

    void FUN_140c632f0(MagicItem_140c632f0* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags_140c632f0
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster_140c632f0::FUN_140c632f0(MagicItem_140c632f0* apSpell, bool abLoadCast)
{
    CastFlags_140c632f0 flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->FUN_1400779a0() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR_140c632f0* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters_140c632f0 params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->FUN_140402270(params);
            }
        }
    }
}
}   // namespace f4m_140c632f0

// @f4 0x140c63390
namespace f4m_140c63390 {
class MagicItem;
class TESObjectREFR;
class TESBoundObject;
class Actor;

class MagicCaster
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void PrepareSpell(MagicItem* apSpell);
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void ResetCastValues();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
        bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*);

    void SetDesiredTarget(TESObjectREFR* apTarget);
    bool FindTargets(float afEffectivenessMult, unsigned int& auiTargetCount, TESBoundObject* apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness);

    char pad08[0x20];
    MagicItem* pCurrentSpell;
    unsigned int uiState;
    float fCastingTimer;
    float fPowerMult;
    float fMagnitudeOverride;
    unsigned int uiFlags40;
};

// src: PC_PDB_2019 0x140c63390
void MagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*)
{
    if (apDesiredTarget)
        SetDesiredTarget(apDesiredTarget);
    pCurrentSpell = apSpell;
    if (apSpell)
        ResetCastValues();
    else
    {
        uiFlags40 = 0;
        fCastingTimer = 0.0f;
        fPowerMult = 1.0f;
    }
    uiState = 0;
    PrepareSpell(apSpell);
    fMagnitudeOverride = afMagnitudeOverride;
    unsigned int& uitargetCount = reinterpret_cast<unsigned int&>(afMagnitudeOverride);
    uitargetCount = 0;
    FindTargets(afEffectivenessMult, uitargetCount, 0, abLoadCast, abAdjustOnlyHostileEffectiveness);
    fMagnitudeOverride = 0.0f;
}
}   // namespace f4m_140c63390

// @f4 0x140c63450
namespace f4m_140c63450 {
void FUN_140c63ac0(char*, float, uint32_t*, char*, uint8_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c63450(char* arg0, char* arg1, char* arg2, uint8_t arg3)
{
    uint32_t out1;
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[21](arg0);
        char* value3 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 0;
        (*reinterpret_cast<void (***)(char*, char*)>(arg0))[17](arg0, arg1);
        out1 = 0x0;
        FUN_140c63ac0(arg0, 0.0f, &out1, arg2, arg3, 0x0);
    }
}
}   // namespace f4m_140c63450

// @f4 0x140c63700
namespace f4m_140c63700 {
namespace MagicSystem
{
    enum CannotCastReason : int
    {
        NOCAST_OK = 0,
        NOCAST_MAGICKA = 1,
        NOCAST_POWERUSED = 2,
        NOCAST_RANGEDUNDERWATER = 3,
        NOCAST_MULTIPLECAST = 4,
        NOCAST_ITEM_CHARGE = 5,
        NOCAST_CASTWHILESHOUTING = 6,
        NOCAST_SHOUTWHILECASTING = 7,
        NOCAST_SHOUTWHILERECOVERING = 8,
        NOCAST_CUSTOMREASON_START = 100
    };
}

struct BSSoundHandle;

struct Object6;
struct MagicCaster_140c544a0;
struct CastCaster;

class MagicCaster
{
public:
    enum State : int
    {
        FIND_TARGETS = 6,
        RELEASE = 5
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(int8_t);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float&, MagicSystem::CannotCastReason&, bool);
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual bool GetIsDualCasting();

    bool FUN_140c63700(TESBoundObject* apSource, bool abPlayReleaseSound);

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;
    MagicItem* pCurrentSpell;
    State eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

extern void* DAT_1459d6fd0;

void FUN_140c66750(MagicCaster_140c544a0*);
void FUN_141ac8110(void*);
bool FUN_140c63ac0(MagicCaster*, float, unsigned int&, TESBoundObject*, bool, bool);
void FUN_140c67cf0(MagicCaster*, MagicItem*);
float FUN_14007ba80(void);
Object6* FUN_140078040(void*);
TESForm* FUN_14007b8c0(unsigned int);
struct BSSoundHandle { unsigned int soundID; bool assumeSuccess; unsigned int state; };
BSSoundHandle* FUN_140da9650(Actor*, BSSoundHandle*, TESForm*, bool);
const char* FUN_14007ba90(MagicSystem::CannotCastReason);
void FUN_140ae1e90(const char*, const char*, bool, bool);
void FUN_140c63910(CastCaster*, bool);

typedef unsigned int (*MagicItemSpellTypeFunction)(MagicItem*);
typedef bool (*MagicItemFlagFunction)(MagicItem*);


bool MagicCaster::FUN_140c63700(TESBoundObject* apSource, bool abPlayReleaseSound)
{
    bool success = true;
    MagicItem* spell = this->pCurrentSpell;
    if (spell == nullptr)
    {
        FUN_140c66750(reinterpret_cast<MagicCaster_140c544a0*>(this));
        success = false;
    }
    else
    {
        FUN_141ac8110(static_cast<uint8_t*>(hSounds.data) + 0x10);

        bool release = eState != FIND_TARGETS;
        eState = RELEASE;
        MagicSystem::CannotCastReason ereason = MagicSystem::NOCAST_OK;
        float feffectStrength = 1.0f;

        bool canCast = CheckCast(spell, GetIsDualCasting(), feffectStrength, ereason, false) ||
            (!release && ereason == MagicSystem::NOCAST_SHOUTWHILERECOVERING);
        union { unsigned int uitargetCount; BSSoundHandle soundHandle; };
        uitargetCount = 0;
        if (canCast && FUN_140c63ac0(this, feffectStrength, uitargetCount, apSource, false, false))
        {
            if (release)
            {
                SpellCast(true, uitargetCount, spell);
                if (abPlayReleaseSound)
                    FUN_140c67cf0(this, spell);
                float timer = fCastingTimer;
                fNextTargetUpdate = timer + FUN_14007ba80();
            }
        }
        else
        {
            Actor* caster = GetCasterAsActor();
            Object6* effect = FUN_140078040(spell);
            uint8_t* vtable = *reinterpret_cast<uint8_t**>(spell);
            unsigned int spellType = (*reinterpret_cast<MagicItemSpellTypeFunction*>(vtable + 0x338))(spell);
            bool isShout = spellType == 8;
            if (caster && effect && !isShout)
            {
                TESForm* sound = FUN_14007b8c0(spellType);
                if (sound)
                    FUN_140da9650(caster, new (&soundHandle) BSSoundHandle, sound, true);
            }
            const char* message = FUN_14007ba90(ereason);
            if (caster && caster == DAT_1459d6fd0)
            {
                if (!isShout || (*reinterpret_cast<MagicItemFlagFunction*>(
                    *reinterpret_cast<uint8_t**>(spell) + 0x388))(spell))
                    FUN_140ae1e90(message, nullptr, true, true);
            }
            FUN_140c63910(reinterpret_cast<CastCaster*>(this), true);
            success = false;
        }
    }
    return success;
}
}   // namespace f4m_140c63700

// @f4 0x140c63910
namespace f4m_140c63910 {
void FUN_141ac8110(char*);
void FUN_140c66750(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c63910(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[9](arg0);
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
        FUN_141ac8110((value4 + 0x8));
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        FUN_141ac8110((value6 + 0x10));
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        FUN_141ac8110((value8 + 0x20));
        char* value10 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x30)) = 9;
        (*reinterpret_cast<void (***)(char*, uint32_t, uint32_t, uint32_t)>(arg0))[10](arg0, 0, 0, 0);
        FUN_140c66750(arg0);
    }
}
}   // namespace f4m_140c63910

// @f4 0x140c63980
namespace f4m_140c63980 {
extern "C" float DAT_142c48d60;
extern "C" bool FUN_1400779a0(void* target);
extern "C" void FUN_140c66310(void* self, void* source);
extern "C" bool FUN_140c6b9b0(void* object, void* target);
extern "C" bool FUN_140c63ac0(void* self, float scale, int* state, void* data, bool flag, bool preserve);
extern "C" void FUN_140c63910(void* self, int value);
extern "C" bool FUN_140c63700(void* self, void* data, int value);

struct SelfState_140c63980
{
    void** unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    float unk38;
    uint32_t pad3c;
    uint32_t unk40;
};

struct CallParams_140c63980
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
};

struct VTableObject_140c63980
{
    void** unk00;
};

typedef void (__fastcall* SelfCallFn)(SelfState_140c63980* self);
typedef void (__fastcall* SelfCallArgFn)(SelfState_140c63980* self, void* arg);
typedef SelfState_140c63980* (__fastcall* SelfFetchFn)(SelfState_140c63980* self);
typedef uint32_t (__fastcall* TargetCheckFn)(VTableObject_140c63980* target);
typedef VTableObject_140c63980* (__fastcall* ProviderGetFn)(VTableObject_140c63980* provider);
typedef void (__fastcall* CompletionFn)(void* target, void* provider, uint32_t arg);

void FUN_140c63980(SelfState_140c63980* self, CallParams_140c63980* params)
{
    if (params->unk00 == 0)
        return;

    uint32_t zero = 0;
    void* spell = params->unk00;
    self->unk28 = spell;
    if (spell != 0)
        ((SelfCallFn)self->unk00[0x15])(self);
    else {
        self->unk40 = zero;
        self->unk34 = zero;
        self->unk38 = 1.0f;
    }
    self->unk30 = zero;
    ((SelfCallArgFn)self->unk00[0x11])(self, spell);
    FUN_140c66310(self, params->unk08);

    void* provider = params->unk08;
    if (FUN_1400779a0(params->unk00))
    {
        if (provider == 0)
        {
            VTableObject_140c63980* targetObject = (VTableObject_140c63980*)params->unk00;
            if (((TargetCheckFn)targetObject->unk00[0x6b])(targetObject) != 0)
                goto failure;
            provider = ((SelfFetchFn)self->unk00[0xc])(self);
            if (provider == 0)
                goto failure;
        }
        VTableObject_140c63980* providerObject = (VTableObject_140c63980*)provider;
        void* candidate = ((ProviderGetFn)providerObject->unk00[0x7d])(providerObject);
        if (candidate == 0)
            goto failure;
        if (FUN_140c6b9b0(candidate, params->unk00))
            goto failure;
        bool flag = params->unk24;
        void* data = params->unk10;
        float scale = DAT_142c48d60;
        int state = (int)zero;
        if (FUN_140c63ac0(self, scale, &state, data, flag, zero != 0))
            goto accepted;
        goto failure;
    }
    else
    {
        if (!FUN_140c63700(self, params->unk10, 0))
            goto exit;
    }
accepted:
    {
        CompletionFn completion = (CompletionFn)params->unk18;
        if (completion != 0)
            completion(params->unk00, provider, params->unk20);
    }
    goto exit;
failure:
    FUN_140c63910(self, 0);
exit:
    ;
}
}   // namespace f4m_140c63980

// src/f4staging/f4blk_140c60000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c686b0
namespace f4m_140c686b0 {
// MagicCaster::FindTargetsInAreaFunctor  // src: PDB 1.10.155
struct MagicCaster;
struct MagicTarget;
struct EffectItem;
struct MagicItem;
struct TESBoundObject;
struct Projectile;
struct NiPoint3;
struct Actor;

struct MagicCaster
{
    virtual void pad_0() {}  virtual void pad_1() {}  virtual void pad_2() {}  virtual void pad_3() {}
    virtual void pad_4() {}  virtual void pad_5() {}  virtual void pad_6() {}  virtual void pad_7() {}
    virtual void pad_8() {}  virtual void pad_9() {}  virtual void pad_10() {} virtual void pad_11() {}
    virtual void pad_12() {}
    virtual Actor* GetCasterAsActor() { return nullptr; }
};

extern int FUN_14006d230(EffectItem* pEffectItem);
extern float DAT_14372d328;

struct FUN_140c686b0  // src: PDB 1.10.155
{
    MagicCaster* rCaster;
    MagicTarget* pTarget;
    EffectItem* pEffectItem;
    EffectItem* pDominantEffect;
    MagicItem* pSpell;
    TESBoundObject* pSource;
    Actor* pActorCaster;
    float fEffectivenessMult;
    const NiPoint3* rLocation;
    float fAreaSq;
    Projectile* pProjectile;
    unsigned int uiTargetCount;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bSkipAreaCheck;
    bool bProjectileCollision;

    FUN_140c686b0(MagicCaster* arCaster, MagicTarget* apTarget, bool abLoadCast,
                  EffectItem* apEffectItem, EffectItem* apDominantEffect, MagicItem* apSpell,
                  TESBoundObject* apSource, float afEffectivenessMult,
                  bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                  const NiPoint3* arExplosionLocation, bool abSkipAreaCheck, Projectile* apProjectile);
};

FUN_140c686b0::FUN_140c686b0(
    MagicCaster* arCaster,
    MagicTarget* apTarget,
    bool abLoadCast,
    EffectItem* apEffectItem,
    EffectItem* apDominantEffect,
    MagicItem* apSpell,
    TESBoundObject* apSource,
    float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness,
    bool abTargetLocationEffectAppliedToCaster,
    const NiPoint3* arExplosionLocation,
    bool abSkipAreaCheck,
    Projectile* apProjectile)
    : rCaster(arCaster),
      pTarget(apTarget),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pSpell(apSpell),
      pSource(apSource),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      pProjectile(apProjectile),
      uiTargetCount(0),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bSkipAreaCheck(abSkipAreaCheck),
      bProjectileCollision(false)
{
    float f = DAT_14372d328;
    int Area = FUN_14006d230(apEffectItem);
    float scaled = (float)Area * f;
    fAreaSq = scaled * scaled;
    pActorCaster = rCaster->GetCasterAsActor();
}
}   // namespace f4m_140c686b0

// @f4 0x140c68a80
namespace f4m_140c68a80 {
// addr: 0x140c68a80
// src: reasoned name from PC_PDB_2019 0x140c68a80

struct MagicCaster_140c68a80;

struct MagicCasterVtbl_140c68a80 {
    void* slots[13];
    void* (*GetCasterActor)(MagicCaster_140c68a80* self);
};

struct MagicCaster_140c68a80 {
    MagicCasterVtbl_140c68a80* vtable;
};

struct PostCreationCallback_140c68a80 {
    void* vtable;
    MagicCaster_140c68a80* rCaster;
    void* pEffectItem;
    void* pDominantEffect;
    void* pActorCaster;
    void* pProjectile;
    float fEffectivenessMult;
    const void* rLocation;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bFlag43;
    bool bFlag44;
};

extern void* DAT_142d300e8[];

PostCreationCallback_140c68a80* FUN_140c68a80(PostCreationCallback_140c68a80* self,
    MagicCaster_140c68a80* arCaster, bool abLoadCast, void* apEffectItem,
    void* apDominantEffect, float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
    const void* arExplosionLocation, void* apProjectile)
{
    self->vtable = DAT_142d300e8;
    self->rCaster = arCaster;
    self->pEffectItem = apEffectItem;
    self->pDominantEffect = apDominantEffect;
    self->pProjectile = apProjectile;
    self->fEffectivenessMult = afEffectivenessMult;
    self->rLocation = arExplosionLocation;
    self->bLoadCast = abLoadCast;
    self->bAdjustOnlyHostileEffectiveness = abAdjustOnlyHostileEffectiveness;
    self->bTargetLocationEffectAppliedToCaster = abTargetLocationEffectAppliedToCaster;
    self->bFlag43 = false;
    self->bFlag44 = false;
    self->pActorCaster = arCaster->vtable->GetCasterActor(arCaster);
    return self;
}
}   // namespace f4m_140c68a80

// @f4 0x140c68c20
namespace f4m_140c68c20 {
uint8_t FUN_140c68ca0();
void FUN_140402270(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c68c20(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t f10;
        char* f18;
        uint32_t f20;
        uint8_t f24;
    };
    Local20 out1;
    uint8_t result1 = FUN_140c68ca0();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>(value2);
        char* result4 = (*reinterpret_cast<char* (***)(char*, uint32_t)>(value2))[14](value2, 0);
        if (result4 != 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
            out1.f0 = arg1;
            out1.f8 = value5;
            out1.f10 = 0;
            out1.f20 = 0;
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
            out1.f18 = value6;
            uint8_t value7 = *reinterpret_cast<uint8_t*>((arg0 + 0x1A));
            uint8_t value8 = value7 & 1;
            out1.f24 = value8;
            FUN_140402270(result4, &out1);
        }
        *reinterpret_cast<uint8_t*>((arg0 + 0x1A)) |= 0x2;
    }
    return 1;
}
}   // namespace f4m_140c68c20

// @f4 0x140c68ca0
namespace f4m_140c68ca0 {
// True when the reference passes FUN_1400779a0 and its value from virtual slot 103 equals the required value
// (+0x18), or, when no value is required, differs from the excluded one (+0x19). 0xff in either byte means "none"
// (14). Real names unknown.

class Reference140c68ca0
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
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual uint32_t GetKind();   // slot 103
};

bool FUN_1400779a0(Reference140c68ca0* reference);

struct KindFilter140c68ca0
{
    bool Accepts(Reference140c68ca0* reference) const;

    uint32_t GetRequired() const { return required == 0xff ? 14 : required; }
    uint32_t GetExcluded() const { return excluded == 0xff ? 14 : excluded; }

    char unk00[0x18];
    uint8_t required;   // 18
    uint8_t excluded;   // 19
};

bool KindFilter140c68ca0::Accepts(Reference140c68ca0* reference) const
{
    if (reference && FUN_1400779a0(reference)) {
        uint32_t kind = reference->GetKind();
        uint32_t requiredKind = GetRequired();
        uint32_t excludedKind = GetExcluded();
        if (kind == requiredKind || (requiredKind == 14 && kind != excludedKind))
            return true;
    }
    return false;
}
}   // namespace f4m_140c68ca0

// @f4 0x140c68d30
namespace f4m_140c68d30 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c68d30(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c68d30

// @f4 0x140c68d60
namespace f4m_140c68d60 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c68d60(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c68d60

// @f4 0x140c68e80
namespace f4m_140c68e80 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c68e80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68e80

// @f4 0x140c68f00
namespace f4m_140c68f00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c68f00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68f00

// @f4 0x140c68f80
namespace f4m_140c68f80 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c68f80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c68f80

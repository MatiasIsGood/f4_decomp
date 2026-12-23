// src/f4staging/f4blk_140bd0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bd4430
namespace f4m_140bd4430 {
class ActorValueInfo;

struct Block64 {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7;
};

class ActorValue {
public:
    Block64 b000, b040, b080, b0C0, b100, b140, b180, b1C0, b200;
    uint64_t unk240, unk248, unk250, unk258, unk260;
    ActorValueInfo* pVANS;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class MagicItem;
class Actor;

class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void VFunc08();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abNoHitEffectArt, Actor* apTarget, float afEffectiveness, bool abHostileEffectivenessOnly, float afMagnitudeOverride, Actor* apCause);

    void InterruptCast(bool abRefund);
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* apSpell);
};

class ActorBase {
public:
    virtual ~ActorBase();
    virtual void VF001(); virtual void VF002(); virtual void VF003(); virtual void VF004();
    virtual void VF005(); virtual void VF006(); virtual void VF007(); virtual void VF008();
    virtual void VF009(); virtual void VF010(); virtual void VF011(); virtual void VF012();
    virtual void VF013(); virtual void VF014(); virtual void VF015(); virtual void VF016();
    virtual void VF017(); virtual void VF018(); virtual void VF019(); virtual void VF020();
    virtual void VF021(); virtual void VF022(); virtual void VF023(); virtual void VF024();
    virtual void VF025(); virtual void VF026(); virtual void VF027(); virtual void VF028();
    virtual void VF029(); virtual void VF030(); virtual void VF031(); virtual void VF032();
    virtual void VF033(); virtual void VF034(); virtual void VF035(); virtual void VF036();
    virtual void VF037(); virtual void VF038(); virtual void VF039(); virtual void VF040();
    virtual void VF041(); virtual void VF042(); virtual void VF043(); virtual void VF044();
    virtual void VF045(); virtual void VF046(); virtual void VF047(); virtual void VF048();
    virtual void VF049(); virtual void VF050(); virtual void VF051(); virtual void VF052();
    virtual void VF053(); virtual void VF054(); virtual void VF055(); virtual void VF056();
    virtual void VF057(); virtual void VF058(); virtual void VF059(); virtual void VF060();
    virtual void VF061(); virtual void VF062(); virtual void VF063(); virtual void VF064();
    virtual void VF065(); virtual void VF066(); virtual void VF067(); virtual void VF068();
    virtual void VF069(); virtual void VF070(); virtual void VF071(); virtual void VF072();
    virtual void VF073(); virtual void VF074(); virtual void VF075(); virtual void VF076();
    virtual void VF077(); virtual void VF078(); virtual void VF079(); virtual void VF080();
    virtual void VF081(); virtual void VF082(); virtual void VF083(); virtual void VF084();
    virtual void VF085(); virtual void VF086(); virtual void VF087(); virtual void VF088();
    virtual void VF089(); virtual void VF090(); virtual void VF091(); virtual void VF092();
    virtual void VF093(); virtual void VF094(); virtual void VF095(); virtual void VF096();
    virtual void VF097(); virtual void VF098(); virtual void VF099(); virtual void VF100();
    virtual void VF101(); virtual void VF102(); virtual void VF103(); virtual void VF104();
    virtual void VF105(); virtual void VF106(); virtual void VF107(); virtual void VF108();
    virtual void VF109(); virtual void VF110(); virtual void VF111(); virtual void VF112();
    virtual void VF113(); virtual void VF114(); virtual void VF115(); virtual void VF116();
    virtual void VF117(); virtual void VF118(); virtual void VF119(); virtual void VF120();
    virtual void VF121(); virtual void VF122(); virtual void VF123();
    virtual MagicCaster* GetMagicCaster(int aeSource);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class Actor : public ActorBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8, unkF0, unkF8, unk100, unk108;
    MagicTarget kMagicTarget;
};

extern MagicItem* DAT_1459dc370;
extern Actor* DAT_145aa4388;

namespace VANS {

// src: PC_PDB_2019 0x140bd4430
void SetShowEffect(bool abShow) {
    MagicItem* pSpell = DAT_1459dc370;
    MagicCaster* pCaster = DAT_145aa4388->GetMagicCaster(2);
    if (pSpell && pCaster) {
        Actor* pPlayer = DAT_145aa4388;
        const ActorValueInfo& rAV = *BSTSingletonImplicit<ActorValue>::QInstance().pVANS;
        if (pPlayer->GetActorValue(rAV) != 0.0f) {
            if (!DAT_145aa4388->kMagicTarget.IsSpellTarget(pSpell) && abShow) {
                pCaster->CastSpellImmediate(pSpell, false, DAT_145aa4388, 1.0f, false, 0.0f, 0);
            } else if (!abShow) {
                pCaster->InterruptCast(false);
            }
        }
    }
}

} // namespace VANS
}   // namespace f4m_140bd4430

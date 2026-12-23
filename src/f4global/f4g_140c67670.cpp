// src: FUN_140c67670

#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"

class EffectSetting;
class BGSProjectile;
class bhkPickData;
class CombatController;

class EffectItem {
public:
    char pad00[0x10];
    EffectSetting* effectSetting; // +0x10

    int GetArea() const;
};

class EffectSetting {
public:
    BGSProjectile* GetProjectile(bool a_isDualCast);
};

class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual TESObjectREFR* GetCasterStats(Actor*& a_actor); // +0x70 (14)
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual bool IsDualCasting(); // +0xb8 (23)

protected:
    static bool TestProjectilePlacement(const EffectItem& a_item, const bhkPickData& a_pickData);
    bool FireProjectile(
        BGSProjectile* a_projectile,
        TESObjectREFR* a_casterRef,
        CombatController* a_combatController,
        const NiPoint3& a_origin,
        float a_heading,
        float a_pitch,
        int a_area,
        const bhkPickData* a_pickData);

    bool FireProjectile(EffectItem* a_item, const NiPoint3& a_origin, const bhkPickData* a_pickData);
};

extern float FUN_140d98240(const Actor* a_actor);

bool MagicCaster::FireProjectile(EffectItem* a_item, const NiPoint3& a_origin, const bhkPickData* a_pickData)
{
    Actor* actor = nullptr;
    TESObjectREFR* refr = GetCasterStats(actor);
    CombatController* combat = nullptr;
    float heading;
    float pitch;
    if (actor) {
        combat = actor->pCombatController;
        heading = (*(float(**)(Actor*))(*(unsigned __int64*)actor + 0x638))(actor);
        pitch = FUN_140d98240(actor);
    } else {
        heading = refr->data.Angle.z;
        pitch = refr->data.Angle.x;
    }

    EffectSetting* setting;
    return a_item &&
           (!a_pickData || TestProjectilePlacement(*a_item, *a_pickData)) &&
           ((setting = a_item->effectSetting),
            FireProjectile(
                setting->GetProjectile(IsDualCasting()),
                refr,
                combat,
                a_origin,
                heading,
                pitch,
                a_item->GetArea(),
                a_pickData));
}

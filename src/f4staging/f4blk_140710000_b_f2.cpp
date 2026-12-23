// src/f4staging/f4blk_140710000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14071b6f0
namespace f4m_14071b6f0 {
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a();
    virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d();
    virtual bool vf1e() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* DAT_1459d6f18;

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint8_t pad20[0x40 - 0x20];
    uint16_t cCellFlags;        // 40
};

class TESObjectREFR : public TESForm
{
public:
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual void vr8b();
    virtual void vr8c();
    virtual void vr8d();
    virtual void vr8e();
    virtual void vr8f();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    virtual void vr94();
    virtual void vr95();
    virtual void vr96();
    virtual void vr97();
    virtual void vr98();
    virtual void vr99();
    virtual void vr9a();
    virtual void vr9b();
    virtual void vr9c();
    virtual void vr9d();
    virtual void vr9e();
    virtual void vr9f();
    virtual void vra0();
    virtual void vra1();
    virtual void vra2();
    virtual void vra3();
    virtual void vra4();
    virtual void vra5();
    virtual void vra6();
    virtual void vra7();
    virtual void vra8();
    virtual void vra9();
    virtual void vraa();
    virtual void vrab();
    virtual void vrac();
    virtual void vrad();
    virtual void vrae();
    virtual void vraf();
    virtual void vrb0();
    virtual void vrb1();
    virtual void vrb2();
    virtual void vrb3();
    virtual void vrb4();
    virtual void vrb5();
    virtual void vrb6();
    virtual void vrb7();
    virtual void vrb8();
    virtual void vrb9();
    virtual void vrba();
    virtual void vrbb();
    virtual void vrbc();
    virtual void vrbd();
    virtual void vrbe();
    virtual void vrbf();
    virtual void vrc0();
    virtual void vrc1();
    virtual void vrc2();
    virtual void vrc3();
    virtual void vrc4();
    virtual void vrc5();
    virtual void vrc6();
    virtual void vrc7();
    virtual void vrc8();
    virtual void vrc9();
    virtual void vrca();
    virtual void vrcb();
    virtual void vrcc();
    virtual void vrcd();
    virtual void vrce();
    virtual void vrcf();
    virtual void vrd0();
    virtual void vrd1();
    virtual void vrd2();
    virtual void vrd3();
    virtual void vrd4();
    virtual void vrd5();
    virtual void vrd6();
    virtual void vrd7();
    virtual void vrd8();
    virtual void vrd9();
    virtual void vrda();
    virtual void vrdb();
    virtual void vrdc();
    virtual void vrdd();
    virtual void vrde();
    virtual void vrdf();
    virtual void vre0();
    virtual void vre1();
    virtual void vre2();
    virtual void vre3();
    virtual void vre4();
    virtual void vre5();
    virtual void vre6();
    virtual void vre7();
    virtual void vre8();
    virtual void vre9();
    virtual void vrea();
    virtual void vreb();
    virtual void vrec();
    virtual void vred();
    virtual void vree();
    virtual void vref();
    virtual void vrf0();
    virtual void vrf1();
    virtual void vrf2();
    virtual void vrf3();
    virtual void vrf4();
    virtual void vrf5();
    virtual void vrf6();
    virtual void vrf7();
    virtual void vrf8();
    virtual void vrf9();
    virtual void vrfa();
    virtual void vrfb();
    virtual void vrfc();
    virtual void vrfd();
    virtual void vrfe();
    virtual void vrff();
    virtual void vr100();
    virtual void vr101();
    virtual void vr102();
    virtual void vr103();
    virtual void vr104();
    virtual void vr105();
    virtual void vr106();
    virtual void vr107();
    virtual void vr108();
    // src: reasoned name (slot 265, whether the reference is within the radius of a point)
    virtual bool IsInRange(const NiPoint3& arPoint, float afRadius, bool abUseBounds, bool abUseZ);

    bool IsFurniture() const;
    TESWorldSpace* GetWorldspace();
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float FUN_140408390();

    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* parentCell;  // b8
    NiPoint3 angle;             // c0
    uint8_t padcc[0xd0 - 0xcc];
    NiPoint3 location;          // d0
    uint8_t paddc[0xe0 - 0xdc];
    TESForm* pObjectReference;  // e0
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
};

// src: symbol map (ActorState)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01(); virtual void vs02(); virtual void vs03(); virtual void vs04(); virtual void vs05();
    virtual void vs06(); virtual void vs07(); virtual void vs08(); virtual void vs09(); virtual void vs0a();
    virtual void vs0b(); virtual void vs0c(); virtual void vs0d(); virtual void vs0e(); virtual void vs0f();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs1a(); virtual void vs1b(); virtual void vs1c(); virtual void vs1d(); virtual void vs1e();
    virtual void vs1f(); virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetFurnitureEntryPosition)
    const NiPoint3* FUN_140e75620();
    // src: symbol map (AIProcess::GetActorMountEntryPosition)
    const NiPoint3* FUN_140e760f0();
};

class Actor : public TESObjectREFR
{
public:
    bool HasEditorLocation();
    // src: symbol map (Actor::GetProcessLevel)
    int FUN_140db8920();

    // src: reasoned name (bit 3 of the actor's flag word, checked before using the mount entry position)
    bool IsMountingActor() const { return (uiBoolBits >> 3) & 1; }
    // src: reasoned name (bit 1 of the actor's flag word, the actor others can mount)
    bool IsMountable() const { return (uiBoolBits >> 1) & 1; }

    uint8_t pade8[0x128 - 0xe8];
    ActorState actorState;      // 128
    uint8_t pad130[0x300 - 0x130];
    AIProcess* currentProcess;  // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t uiBoolBits;        // 43c
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectCELL* GetAsInteriorCell(Actor& arActor) const;
    bool IsRefAtLocationTrigger(Actor* apActor, TESObjectREFR* apRef, bool& abTriggered);

private:
    uint32_t GetRadius() const;

    friend class TESPackage;
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);

    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // src: symbol map (TESPackage::GetLocationCell; the map binds the name to 0x14071aed0)
    TESObjectCELL* FUN_14071a3c0(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    uint32_t GetLocationRadius(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071b6f0
bool TESPackage::IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture)
{
    bool bResult = false;
    if (pPackLoc && apActor) {
        const SIT_SLEEP_STATE eState = apActor->actorState.GetSitSleepState();
        if (!bInfurniture && (eState == 3 || eState == 7))
            bInfurniture = true;
        if (pPackLoc->GetLocType() == 3 && !apActor->HasEditorLocation()) {
            bResult = true;
        } else {
            TESWorldSpace* pWorld = GetLocationWorld(apActor);
            TESObjectCELL* pCell = FUN_14071a3c0(apActor);
            if (pCell && !pCell->IsInterior())
                pCell = 0;
            TESWorldSpace* pActorWorld = apActor->GetWorldspace();
            TESObjectCELL* pActorCell = apActor->parentCell;
            bool bSameArea = false;
            bool bInteriorHit = false;
            if (pActorCell && pActorCell->IsInterior()) {
                if (pActorCell == pCell) {
                    if (pPackLoc && pPackLoc->GetAsInteriorCell(*apActor))
                        bInteriorHit = true;
                    else
                        bSameArea = true;
                }
            } else if (!pCell) {
                bSameArea = pActorWorld == pWorld;
            }
            if (bInteriorHit) {
                bResult = true;
            } else if (!bSameArea) {
                bResult = false;
            } else {
                bool btriggered = false;
                if (pPackLoc && (float)pPackLoc->GetRadius() == 0.0f && pPackLoc->IsRefAtLocationTrigger(apActor, apActor, btriggered)) {
                    bResult = btriggered;
                } else {
                    int iRadius = GetLocationRadius(apActor);
                    if (bignoredistance) {
                        iRadius = 0;
                    } else {
                        if (afExtraRadius != -1.0f)
                            iRadius += (int)afExtraRadius;
                        if (iRadius > 0)
                            bInfurniture = false;
                    }
                    bool bExactRadius = false;
                    NiPoint3 loccoord = GetLocationCoord(apActor);
                    TESObjectREFR* pRef = 0;
                    if (pPackLoc)
                        pRef = GetLocationReference(apActor);
                    if (!iRadius && pPackLoc) {
                        if (pRef) {
                            if (pRef->IsFurniture() && pRef->pObjectReference && apActor->currentProcess) {
                                if (apActor->FUN_140db8920() == 0)
                                    loccoord = *apActor->currentProcess->FUN_140e75620();
                                iRadius = 20;
                                bExactRadius = true;
                            } else if (pRef->pObjectReference->vf1e() || pRef->pObjectReference == DAT_1459d6f18) {
                                iRadius = 20;
                                bExactRadius = true;
                            } else {
                                Actor* pRefActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                                if (pRefActor) {
                                    if (apActor->FUN_140db8920() == 0 && apActor->IsMountingActor() && pRefActor->IsMountable()) {
                                        loccoord = *apActor->currentProcess->FUN_140e760f0();
                                        iRadius = 20;
                                        bExactRadius = true;
                                    } else if (pRefActor->actorState.GetSitSleepState() == 7) {
                                        iRadius = 90;
                                        bExactRadius = true;
                                    } else {
                                        iRadius = (int)pRef->FUN_140408390() + 20;
                                    }
                                } else {
                                    iRadius = (int)pRef->FUN_140408390();
                                    const int type = pRef->pObjectReference->cFormType;
                                    if (type != 0x1b && type != 0x1f && type != 0x24 && type != 0x25)
                                        iRadius += 20;
                                    if (iRadius < 0)
                                        iRadius = 0;
                                }
                            }
                        } else if (pPackLoc->GetLocType() == 3) {
                            iRadius = 10;
                            bExactRadius = true;
                        }
                    }
                    if (GetLocationRadius(apActor) <= 20 && pRef && (pRef->pObjectReference->vf1e() || pRef->pObjectReference == DAT_1459d6f18))
                        bExactRadius = true;
                    float fRadius;
                    if (iRadius)
                        fRadius = (float)iRadius;
                    else
                        fRadius = 100.0f;
                    if (bInfurniture && pRef && pRef->IsFurniture() && apActor->currentProcess) {
                        const float fDX = loccoord.x - apActor->location.x;
                        const float fDY = loccoord.y - apActor->location.y;
                        if (!(sqrtf(fDX * fDX + fDY * fDY) >= 100.0f) && (eState == 3 || eState == 7))
                            bResult = true;
                    } else {
                        bResult = apActor->IsInRange(loccoord, fRadius, !bExactRadius, true);
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_14071b6f0

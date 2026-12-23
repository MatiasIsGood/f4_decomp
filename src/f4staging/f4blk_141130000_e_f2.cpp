// src/f4staging/f4blk_141130000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14113e060
namespace f4m_14113e060 {
// src: PC_PDB_2019 0x14113e060  <lambda_074c1d2b3d0e4cfbe2e3b96685d91d9d>::operator()
// (CombatBehaviorFleeToAlly::Enter, Game/AI/Combat/CombatBehaviorFlee.cpp:247); layouts from the PDB facts via hklayout, trimmed

extern const float DAT_143722c40;
extern const float DAT_143722c58;
extern const float DAT_143722c70;
class CombatGroup;
class ActorValueInfo;
class Actor;
class CombatManager;
class CombatController;
class CombatThreatMap;

template<unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    unsigned int iBits;
};
template<class T, class H> class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& o) : handle(o.handle) {}
    H handle;
};
template<class A, class B> struct BSTTuple { A first; B second; };

class ActorValue {
public:
    unsigned char pad[0x98];
    ActorValueInfo* pTarget;   // 0x98
};
template<class T> struct BSTSingletonImplicit { static T& QInstance(); };

class BGSWorldLocation {
public:
    NiPoint3 Point;   // 0x0
    void* pSpace;     // 0x10
    BGSWorldLocation() {}
    BGSWorldLocation(const BGSWorldLocation& o) { Point.x = o.Point.x; Point.y = o.Point.y; Point.z = o.Point.z; pSpace = o.pSpace; }
    float GetDistanceSquared(const BGSWorldLocation& o) const;
};

class ActorValueOwner {
public:
    virtual void v0();
    virtual float GetValue(const ActorValueInfo& a);
};

class TESObjectREFR {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual bool IsDead(bool abNoCache);
    unsigned char pad08[8];
    unsigned int flags;   // 0x10
    unsigned char pad14[6];
    unsigned char formType;   // 0x1a
    unsigned char pad1b[0x58 - 0x1b];
    BGSWorldLocation GetWorldLocation() const;
    bool IsDisabled() const { return (flags >> 11) & 1; }
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

class Actor : public TESObjectREFR {
public:
    ActorValueOwner owner;   // 0x58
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
    virtual CombatGroup* GetCombatGroup();
    bool IsFleeing();
    bool IsInCombatWithActor(Actor* apOther) const;
    bool GetShouldAttackActor(Actor* apOther, char acFlags);
    float GetRadius() const;
};

class CombatController {
public:
    unsigned char pad[0x40];
    CombatGroup* pGroup;   // 0x40
    unsigned char pad48[0x20];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x68
    bool FUN_1408a1120(const BGSWorldLocation& aLoc, float afRadius);
};
struct CombatCtlHolder { unsigned char pad[0x68]; CombatController* pController; };
struct CombatTlsRoot { unsigned char pad[0x158]; CombatCtlHolder* pHolder; };

class CombatManager { public: bool GetWanttoHelpGroup(Actor* apA, Actor* apB); };
class CombatThreatMap {
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > aActor, const NiPoint3& aLoc, float afA, float afB) const;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    template<class U, class V> unsigned int Add(U, V);
};

extern CombatManager* DAT_1459d9dc8;
extern CombatThreatMap* DAT_1458d3478;
extern __declspec(thread) CombatTlsRoot* DAT_146a8c8f0;

struct ActorPtr { Actor* p; operator Actor*() const { return p; } };
struct ActorHolder { void* pad; ActorPtr pActor; };

struct FleeToAllyLambda {
    ActorHolder* pSelfHolder;      // 0x0
    ActorHolder* pTargetHolder;    // 0x8
    BGSWorldLocation* pLocA;       // 0x10
    BGSWorldLocation* pLocB;       // 0x18
    float* pfRadius;               // 0x20
    float* pfScale;                // 0x28
    BSTArray<BSTTuple<BGSWorldLocation, float>, BSScrapArrayAllocator>* pResults;   // 0x30
};

int FUN_14113e060(FleeToAllyLambda* self, TESObjectREFR& arRef)
{
    if (!arRef.IsDisabled() && !arRef.IsDeleted()) {
        Actor* pActor = arRef.formType == 0x41 ? (Actor*)&arRef : 0;
        if (pActor && !arRef.IsDead(false) && &arRef != (TESObjectREFR*)(Actor*)self->pSelfHolder->pActor && &arRef != (TESObjectREFR*)(Actor*)self->pTargetHolder->pActor) {
            pActor = arRef.formType == 0x41 ? (Actor*)&arRef : 0;
            if (!pActor->IsFleeing()) {
                const ActorValueInfo& rAV = *BSTSingletonImplicit<ActorValue>::QInstance().pTarget;
                if (pActor->owner.GetValue(rAV) > 0.0f) {
                    BGSWorldLocation allyWorldLoc = pActor->GetWorldLocation();
                    float fDist = self->pLocA->GetDistanceSquared(allyWorldLoc);
                    if (fDist >= DAT_143722c40 * DAT_143722c40 && fDist <= DAT_143722c58 * DAT_143722c58) {
                        float fAllyDist = self->pLocB->GetDistanceSquared(allyWorldLoc);
                        if (!(self->pLocB->GetDistanceSquared(*self->pLocA) > fAllyDist)) {
                            CombatGroup* pCtrlGroup = DAT_146a8c8f0->pHolder->pController->pGroup;
                            if (pActor->GetCombatGroup() != pCtrlGroup
                                && !pActor->IsInCombatWithActor(self->pTargetHolder->pActor)
                                && DAT_146a8c8f0->pHolder->pController->FUN_1408a1120(allyWorldLoc, 0.0f)
                                && (pActor->GetShouldAttackActor(self->pTargetHolder->pActor, -1) || DAT_1459d9dc8->GetWanttoHelpGroup(pActor, self->pSelfHolder->pActor))
                                && !pActor->GetShouldAttackActor(self->pSelfHolder->pActor, -1)) {
                                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = DAT_146a8c8f0->pHolder->pController->hTarget;
                                if (!DAT_1458d3478->CheckLocationForThreats(hTarget, allyWorldLoc.Point, *self->pfRadius, sqrtf(fDist) / *self->pfScale)) {
                                    BGSWorldLocation loc = allyWorldLoc;
                                    float fExtra = DAT_143722c70;
                                    self->pResults->Add(loc, pActor->GetRadius() + *self->pfRadius + fExtra);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14113e060

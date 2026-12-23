// src/f4staging/f4blk_140e20000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140e2d170
namespace f4m_140e2d170 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask40(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x40;
    } else {
        fields[222] &= ~0x40;
    }
}
}   // namespace f4m_140e2d170

// @f4 0x140e2d190
namespace f4m_140e2d190 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class TESObjectREFR
{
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
    virtual void StopPathing();     // slot 249
    char pad08[0x110 - 8];
};

class MagicTarget
{
public:
    virtual void m0();
    char pad08[16];
};

class ActorState
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual int GetSitSleepState();     // slot 36
    char pad08[16];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool SetPathfindingGoal(const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
};

class AIProcess
{
public:
    bool SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
};

// src: PC_PDB_2019 0x140e2d190
bool AIProcess::SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool result = false;
    int state = apActor->GetSitSleepState();
    if (state == 3 || state == 7)
        apActor->StopPathing();
    else
        result = apActor->SetPathfindingGoal(aDestPoint, apDestIntCell, apDestWorld, -1.0f, 0);
    return result;
}
}   // namespace f4m_140e2d190

// @f4 0x140e2d220
namespace f4m_140e2d220 {
struct SortItem
{
    uint8_t unknown000[0x20];
    int32_t key;
};

struct ListNode
{
    SortItem* value;
    ListNode* next;
};

struct SortOwner
{
    uint8_t unknown000[0x68];
    ListNode head;
};

void FUN_140e2d220(SortOwner* owner)
{
    ListNode* list = &owner->head;
    if (list == NULL)
        return;

    int count = 0;
    for (ListNode* node = list; node != NULL; node = node->next)
    {
        if (node->value != NULL)
            ++count;
    }

    bool swapped = true;
    if (count == 0)
        return;

    ListNode* current = list;
    do
    {
        if (!swapped)
            break;
        swapped = false;
        ListNode* scan = current;
        if (current != NULL)
        {
            do
            {
                SortItem* currentItem = current->value;
                SortItem* scanItem = scan->value;
                if (currentItem->key > scanItem->key)
                {
                    current->value = scanItem;
                    swapped = true;
                    scan->value = currentItem;
                }
                scan = scan->next;
            } while (scan != NULL);
            current = current->next;
        }
        --count;
    } while (count != 0);
}
}   // namespace f4m_140e2d220

// @f4 0x140e2d2a0
namespace f4m_140e2d2a0 {
// src: PC_PDB_2019 0x140e2d2a0 (ObjectstoAcquire, field read only)
struct Acquire_140e2d2a0 {
    uint8_t pad[0x14];  // src: reasoned
    int32_t iDistance;  // src: reasoned
};

// src: PC_PDB_2019 0x140e2d2a0 (BSSimpleList<ObjectstoAcquire*>)
struct List_140e2d2a0 {
    Acquire_140e2d2a0* item;
    List_140e2d2a0* next;
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess, ObjectList only)
struct AIProcess_140e2d2a0 {
    uint8_t pad[0x68];        // src: reasoned
    List_140e2d2a0 ObjectList;  // src: PC_PDB_2019 0x140e2d2a0
    void FUN_140e2d2a0();
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess::SortObjectListByDistance)
void AIProcess_140e2d2a0::FUN_140e2d2a0() {
    List_140e2d2a0* outer = &ObjectList;
    if (outer) {
        bool swapped = true;
        while (outer && swapped) {
            swapped = false;
            List_140e2d2a0* inner = outer;
            while (inner) {
                Acquire_140e2d2a0* b = outer->item;
                Acquire_140e2d2a0* a = inner->item;
                if (b->iDistance > a->iDistance) {
                    outer->item = a;
                    swapped = true;
                    inner->item = b;
                }
                inner = inner->next;
            }
            outer = outer->next;
        }
    }
}
}   // namespace f4m_140e2d2a0

// @f4 0x140e2d660
namespace f4m_140e2d660 {
class Actor;
class BGSListForm;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class TESNPC;
extern "C" TESPackage* FUN_1405b3970(TESNPC* npc, Actor* actor);

class TESObjectREFR {
public:
    float GetDistanceFromReference(const TESObjectREFR*, bool, bool) const;
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetPackage();
    TESNPC* GetNPC() const;
    bool IsInSittingSleepingState(bool);
    bool IsFollowing(Actor*);
    TESPackage* GetCurrentEditorPackage();
    TESPackage* InitiateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, TESPackage*, float,
                                             float, bool, bool);
    bool IsInActiveCombat() const;
    void ClearLookAtTarget();
    void UpdatePackageStartLocation();

    uint8_t precedingActorFlags[0x2d0];
    unsigned int precedingFollowerFlag : 26;
    unsigned int followerFlags : 6;
};

class PlayerCharacter : public Actor {
public:
    uint8_t precedingScheduleFlags[0xe02 - sizeof(Actor)];
    uint8_t scheduleFlags;
};

class AIProcess;
class PlayerCamera {
    friend class AIProcess;
    bool QCameraEquals(unsigned int) const;
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" const float DAT_14371b570;
extern "C" const float DAT_142c49180;
extern "C" const float DAT_14371c248;
extern "C" const float DAT_14371c260;

class AIProcess {
public:
    void SetCurrentPackage(TESPackage*, Actor*);
    void SetupNewPackage();
    void SetSandboxLocation(const IAIWorldLocation*);

private:
    bool SetCurrentPackageFromSchedule(Actor*);

    uint8_t precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t precedingProcessLevel[0xdf - 0x28];
    uint8_t processLevel;
};

// src: PC_PDB_2019 0x140e2d660
bool AIProcess::SetCurrentPackageFromSchedule(Actor* actor)
{
    TESPackage* package = actor->GetPackage();
    if (DAT_145aa4388->scheduleFlags & 4) {
        if (TESPackage* scheduled = FUN_1405b3970(actor->GetNPC(), actor))
            package = scheduled;
    } else if (processLevel <= 1 && !actor->IsInSittingSleepingState(false)) {
        if (!actor->IsFollowing(DAT_145aa4388)) {
            if (!(static_cast<uint8_t>(actor->followerFlags) & 1))
                goto applyPackage;
            float followDistance = DAT_14371b570;
            const float distance = actor->GetDistanceFromReference(DAT_145aa4388, false, false);
            followDistance *= 2.0f;
            if (distance > followDistance)
                goto applyPackage;
        }
        if (DAT_1458ceb28->QCameraEquals(12)) {
            PlayerCharacter* player = DAT_145aa4388;
            TESPackage* editorPackage = actor->GetCurrentEditorPackage();
            package = actor->InitiateEscortFollowerPackage(*player, nullptr, editorPackage, DAT_14371c248,
                                                          DAT_14371c260, false, false);
        }
    }
applyPackage:
    if (package != currentPackage) {
        SetCurrentPackage(package, actor);
        SetupNewPackage();
        if (!actor->IsInActiveCombat())
            actor->ClearLookAtTarget();
        if (currentPackage)
            actor->UpdatePackageStartLocation();
        SetSandboxLocation(nullptr);
        return true;
    }
    return false;
}
}   // namespace f4m_140e2d660

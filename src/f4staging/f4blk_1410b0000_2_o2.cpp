// src/f4staging/f4blk_1410b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <malloc.h>
#include "Setting.h"

// @f4 0x1410b2080
namespace f4m_1410b2080 {
extern "C" void FUN_1410bdbb0(void* self, uint8_t flag, void* out);

extern "C" uint8_t FUN_1410b2080(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x300);
    uint8_t result = 0;
    if (obj != nullptr) {
        void* inner = &result;
        void* outer = &inner;
        FUN_1410bdbb0(obj, 0x2B, &outer);
        return result;
    }
    return 0;
}
}   // namespace f4m_1410b2080

// @f4 0x1410b20d0
namespace f4m_1410b20d0 {
struct Actor;
struct DetectionProcess;
struct Reference;
struct PlayerTargeting;

struct Position
{
    float x;
    float y;
    float z;
};

struct ReferenceHandle
{
    uint32_t value;

    explicit ReferenceHandle(uint32_t id) : value(id) {}
};

struct Reference
{
    uint8_t referenceHeader[0xd0];
    Position position;

    ReferenceHandle FUN_140d89690();
};

struct ActorDispatch
{
    void* actorOperations[0x790 / sizeof(void*)];
    PlayerTargeting* (*GetTargeting)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
    uint8_t actorHeader[0x320];
    DetectionProcess* process;
    uint8_t processState[0x50];
    uint32_t targetHandle;

    bool FUN_1410b20d0(Reference* target);
};

extern Actor* DAT_1459d6fd0;
extern float DAT_145ad87f4;
bool FUN_141025f90(PlayerTargeting* targeting, Reference* target);
bool FUN_140dab700(Actor* actor, const Position* position, float range);
bool FUN_14089e230(DetectionProcess* process);

bool Actor::FUN_1410b20d0(Reference* target)
{
    bool found = false;
    if (this == DAT_1459d6fd0)
    {
        PlayerTargeting* targeting = dispatch->GetTargeting(this);
        if (targeting && FUN_141025f90(targeting, target) &&
            FUN_140dab700(this, &target->position, DAT_145ad87f4))
        {
            found = true;
        }
    }
    else if (process && FUN_14089e230(process))
    {
        uint32_t selectedHandle = targetHandle;
        if (selectedHandle == target->FUN_140d89690().value)
            found = true;
    }
    return found;
}
}   // namespace f4m_1410b20d0

// @f4 0x1410b21b0
namespace f4m_1410b21b0 {
struct Inner_1410b21b0
{
    char pad00[0x48];
    void* handle;           // 0x48
};

struct Object_1410b21b0
{
    char pad00[0x328];
    Inner_1410b21b0* inner; // 0x328
};

bool FUN_1410b20d0(Object_1410b21b0* self, void* arg);
bool FUN_140daa4c0(Object_1410b21b0* self, void* arg, int mode);
bool FUN_14108d8d0(void* handle);
extern Object_1410b21b0* DAT_1459d6fd0;

bool FUN_1410b21b0(Object_1410b21b0* self, void* arg)
{
    bool result = false;
    if (FUN_1410b20d0(self, arg))
    {
        if (self != DAT_1459d6fd0 || !FUN_140daa4c0(self, arg, 2))
        {
            if (self->inner)
            {
                if (FUN_14108d8d0(self->inner->handle))
                    result = true;
            }
        }
        else
            result = true;
    }
    return result;
}
}   // namespace f4m_1410b21b0

// @f4 0x1410b2260
namespace f4m_1410b2260 {
extern const float DAT_145ad87f8;
extern float DAT_14371ce68;
extern float DAT_145ac7a08;
extern float DAT_14371ce38;

struct AITimeStamp {
    float fTimeStamp;

    float GetTimeSince() const {
        return DAT_145ac7a08 - fTimeStamp;
    }
};

class DetectionState {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    AITimeStamp lastSeenTime;

    AITimeStamp GetLastSeenTime() const {
        return lastSeenTime;
    }
};

class Actor;

class CombatGroup {
public:
    bool IsTarget(Actor* apActor) const;
};

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_VERY_LOW = 1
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
    virtual CombatGroup* GetCombatGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 position;
};

class Actor : public TESObjectREFR {
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afAngle) const;
    DetectionState* RequestDetectionState(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

class CombatUtilities {
public:
    static bool IsInAttackRange(Actor* apActor, TESObjectREFR* apTarget, float afRangeMultiplier);
    static bool IsActorThreateningTarget(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x1410b2260
bool CombatUtilities::IsActorThreateningTarget(Actor* apActor, Actor* apTarget) {
    bool result = false;
    CombatGroup* group = apActor->GetCombatGroup();
    if (group && group->IsTarget(apTarget)) {
        if (apActor->IsPointInAimCone(apTarget->position, DAT_145ad87f8)) {
            if (IsInAttackRange(apActor, apTarget, DAT_14371ce68)) {
                DetectionState* state = apActor->RequestDetectionState(apTarget, DETECTION_PRIORITY_VERY_LOW);
                if (state && state->GetLastSeenTime().GetTimeSince() < DAT_14371ce38) {
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410b2260

// @f4 0x1410b2350
namespace f4m_1410b2350 {
extern "C" void* FUN_14040bcb0(void* self, void* out);
extern "C" bool FUN_1403f4da0(void* self);
extern "C" bool FUN_140390d40(void* self);

extern "C" bool FUN_1410b2350(void* self, void* arg)
{
    uint8_t buf[0x20];
    void* result = FUN_14040bcb0(arg, buf);
    if (FUN_1403f4da0(self)) {
        return true;
    }
    return FUN_140390d40(result) != 0;
}
}   // namespace f4m_1410b2350

// @f4 0x1410b23b0
namespace f4m_1410b23b0 {
uint8_t FUN_140390d40(void*);
uint8_t FUN_1403f4da0();

bool FUN_1410b23b0(void*, void* object)
{
    if (FUN_1403f4da0() != 0) {
        return true;
    }
    return FUN_140390d40(object) != 0;
}
}   // namespace f4m_1410b23b0

// @f4 0x1410b23f0
namespace f4m_1410b23f0 {
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage;
extern SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius;

class BGSExplosion
{
public:
    char beforeDamage[0x120];
    float damage;
    float innerRadius;
    float outerRadius;
};

class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float innerRadius, float outerRadius,
                                             float damage, float minimumDamage);
};

class CombatUtilities
{
public:
    static bool IsDangerousExplosion(BGSExplosion* explosion);
};

// src: PC_PDB_2019 0x1410b23f0
bool CombatUtilities::IsDangerousExplosion(BGSExplosion* explosion)
{
    if (!explosion)
        return false;

    const float damage = explosion->damage;
    const float minimumDamage = fDangerousProjectileExplosionDamage.uValue.f;
    if (!(damage >= minimumDamage))
        return false;

    const float distance = CombatFormulas::CalcExplosionDamageDistance(
        explosion->innerRadius, explosion->outerRadius, damage, minimumDamage);
    if (distance < fDangerousProjectileExplosionRadius.uValue.f)
        return false;
    return true;
}
}   // namespace f4m_1410b23f0

// @f4 0x1410b2d80
#pragma push_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma push_macro("BSNavmesh_1410b2d80")
#pragma push_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")
namespace f4m_1410b2d80 {
// addr: 0x1410b2d80
// src: public symbol name, PC_PDB_2019 0x1410b2d80

struct BSNavmeshTriangle_1410b2d80
{
    char pad[0x14];
    uint8_t ucTraversalFlags;
    char pad2[3];
};

struct NavmeshData_1410b2d80
{
    char pad[0x28];
    BSNavmeshTriangle_1410b2d80* pTriangles;
};

struct BSFastNavmeshTriHandle_1410b2d80
{
    NavmeshData_1410b2d80* pNavmesh;
    uint16_t usTriangle;
};

#define BSFastNavmeshEdgeHandle_1410b2d80 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle_1410b2d80 : BSFastNavmeshTriHandle_1410b2d80
{
    int iEdgeIndex;
};

#define EDGE_EXTRA_INFO_TYPE_1410b2d80 EDGE_EXTRA_INFO_TYPE
enum EDGE_EXTRA_INFO_TYPE_1410b2d80 { E0 };
#define BSNavmesh_1410b2d80 BSNavmesh
class BSNavmesh_1410b2d80
{
public:
    static EDGE_EXTRA_INFO_TYPE_1410b2d80 GetEdgeType(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, BSFastNavmeshEdgeHandle_1410b2d80& arMatching);
};
bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

bool FUN_1410b2d80(const BSFastNavmeshEdgeHandle_1410b2d80& arEdge, unsigned char aucTraversalFlags, BSFastNavmeshEdgeHandle_1410b2d80& arMatchingEdge)
{
    unsigned int type = BSNavmesh_1410b2d80::GetEdgeType(arEdge);
    BSFastNavmeshEdgeHandle_1410b2d80 matchingEdge;
    if (type - 1 > 1 && BSNavmesh_1410b2d80::GetMatchingEdge(arEdge, matchingEdge))
    {
        uint16_t tri = matchingEdge.usTriangle;
        NavmeshData_1410b2d80* navmesh = matchingEdge.pNavmesh;
        if (TraversalFlagsAreCompatible(aucTraversalFlags, navmesh->pTriangles[tri].ucTraversalFlags))
        {
            arMatchingEdge.pNavmesh = navmesh;
            arMatchingEdge.usTriangle = tri;
            arMatchingEdge.iEdgeIndex = matchingEdge.iEdgeIndex;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1410b2d80
#pragma pop_macro("BSFastNavmeshEdgeHandle_1410b2d80")
#pragma pop_macro("BSNavmesh_1410b2d80")
#pragma pop_macro("EDGE_EXTRA_INFO_TYPE_1410b2d80")

// @f4 0x1410b2e20
namespace f4m_1410b2e20 {
// src: PC_PDB_2019 0x1410b2e20
extern "C" int FUN_1424af6b0(const void* edge);
extern "C" bool FUN_1424af450(const void* edge, void* out);
extern "C" bool FUN_140789170(unsigned char a, unsigned char b);
struct MatchOut { void* nav; unsigned short idx; char pad2[0x10]; };
namespace CombatUtilities {
bool CanTraverseEdge(const void* edge, unsigned char flags) {
    bool result = false;
    int type = FUN_1424af6b0(edge);
    if ((unsigned int)(type - 1) > 1) {
        MatchOut out;
        if (FUN_1424af450(edge, &out)) {
            void* edges = *(void**)((char*)out.nav + 0x28);
            unsigned __int64 n = out.idx;
            unsigned char ef = *(unsigned char*)((char*)edges + n * 24 + 0x14);
            if (FUN_140789170(flags, ef)) result = true;
        }
    }
    return result;
}
}
}   // namespace f4m_1410b2e20

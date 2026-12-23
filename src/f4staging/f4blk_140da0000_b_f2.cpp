// src/f4staging/f4blk_140da0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140dab4d0
namespace f4m_140dab4d0 {
// src: reasoned name; three coordinates passed to the direction calculation.
struct DirectionVector {
    float x;
    float y;
    float z;
};

struct PositionedObject;

// src: reasoned name; the object's table of virtual operations.
struct PositionedObjectVTable {
    float (*operations[230])(PositionedObject*);
};

// src: reasoned name; only the position and virtual orientation are understood.
struct PositionedObject {
    PositionedObjectVTable* vtable;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    DirectionVector position;
};

extern float FUN_141b8f780(const DirectionVector* direction);
extern float FUN_1406c7d90(float orientation, float direction);

// src: reasoned name; absolute horizontal heading difference to a position.
float FUN_140dab4d0(PositionedObject* object, const DirectionVector* target)
{
    DirectionVector direction;
    direction.x = target->x - object->position.x;
    direction.y = target->y - object->position.y;
    direction.z = target->z - object->position.z;
    if (direction.x == 0.0f && direction.y == 0.0f)
        return 0.0f;
    float heading = FUN_141b8f780(&direction);
    float orientation = object->vtable->operations[229](object);
    return fabsf(FUN_1406c7d90(orientation, heading));
}
}   // namespace f4m_140dab4d0

// @f4 0x140dab560
namespace f4m_140dab560 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() throw() {}
    NiPoint3(float afX, float afY, float afZ) throw() : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3 &arPt) const throw() { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
};
extern const NiPoint3 DAT_145c08da0;

class CombatUtilities {
public:
    static void GetAimAnglesFromVector(const NiPoint3 &arVector, float &arfHorizontalAngle, float &arfVerticalAngle) throw();
};
float GetAngleDelta(float afStartAngle, float afTargetAngle) throw();

enum ACTOR_LOS_LOCATION { kLOS_Eye = 1 };

class Actor {
public:
    virtual void Vfunc000() throw();
    virtual void Vfunc001() throw();
    virtual void Vfunc002() throw();
    virtual void Vfunc003() throw();
    virtual void Vfunc004() throw();
    virtual void Vfunc005() throw();
    virtual void Vfunc006() throw();
    virtual void Vfunc007() throw();
    virtual void Vfunc008() throw();
    virtual void Vfunc009() throw();
    virtual void Vfunc00A() throw();
    virtual void Vfunc00B() throw();
    virtual void Vfunc00C() throw();
    virtual void Vfunc00D() throw();
    virtual void Vfunc00E() throw();
    virtual void Vfunc00F() throw();
    virtual void Vfunc010() throw();
    virtual void Vfunc011() throw();
    virtual void Vfunc012() throw();
    virtual void Vfunc013() throw();
    virtual void Vfunc014() throw();
    virtual void Vfunc015() throw();
    virtual void Vfunc016() throw();
    virtual void Vfunc017() throw();
    virtual void Vfunc018() throw();
    virtual void Vfunc019() throw();
    virtual void Vfunc01A() throw();
    virtual void Vfunc01B() throw();
    virtual void Vfunc01C() throw();
    virtual void Vfunc01D() throw();
    virtual void Vfunc01E() throw();
    virtual void Vfunc01F() throw();
    virtual void Vfunc020() throw();
    virtual void Vfunc021() throw();
    virtual void Vfunc022() throw();
    virtual void Vfunc023() throw();
    virtual void Vfunc024() throw();
    virtual void Vfunc025() throw();
    virtual void Vfunc026() throw();
    virtual void Vfunc027() throw();
    virtual void Vfunc028() throw();
    virtual void Vfunc029() throw();
    virtual void Vfunc02A() throw();
    virtual void Vfunc02B() throw();
    virtual void Vfunc02C() throw();
    virtual void Vfunc02D() throw();
    virtual void Vfunc02E() throw();
    virtual void Vfunc02F() throw();
    virtual void Vfunc030() throw();
    virtual void Vfunc031() throw();
    virtual void Vfunc032() throw();
    virtual void Vfunc033() throw();
    virtual void Vfunc034() throw();
    virtual void Vfunc035() throw();
    virtual void Vfunc036() throw();
    virtual void Vfunc037() throw();
    virtual void Vfunc038() throw();
    virtual void Vfunc039() throw();
    virtual void Vfunc03A() throw();
    virtual void Vfunc03B() throw();
    virtual void Vfunc03C() throw();
    virtual void Vfunc03D() throw();
    virtual void Vfunc03E() throw();
    virtual void Vfunc03F() throw();
    virtual void Vfunc040() throw();
    virtual void Vfunc041() throw();
    virtual void Vfunc042() throw();
    virtual void Vfunc043() throw();
    virtual void Vfunc044() throw();
    virtual void Vfunc045() throw();
    virtual void Vfunc046() throw();
    virtual void Vfunc047() throw();
    virtual void Vfunc048() throw();
    virtual void Vfunc049() throw();
    virtual void Vfunc04A() throw();
    virtual void Vfunc04B() throw();
    virtual void Vfunc04C() throw();
    virtual void Vfunc04D() throw();
    virtual void Vfunc04E() throw();
    virtual void Vfunc04F() throw();
    virtual void Vfunc050() throw();
    virtual void Vfunc051() throw();
    virtual void Vfunc052() throw();
    virtual void Vfunc053() throw();
    virtual void Vfunc054() throw();
    virtual void Vfunc055() throw();
    virtual void Vfunc056() throw();
    virtual void Vfunc057() throw();
    virtual void Vfunc058() throw();
    virtual void Vfunc059() throw();
    virtual void Vfunc05A() throw();
    virtual void Vfunc05B() throw();
    virtual void Vfunc05C() throw();
    virtual void Vfunc05D() throw();
    virtual void Vfunc05E() throw();
    virtual void Vfunc05F() throw();
    virtual void Vfunc060() throw();
    virtual void Vfunc061() throw();
    virtual void Vfunc062() throw();
    virtual void Vfunc063() throw();
    virtual void Vfunc064() throw();
    virtual void Vfunc065() throw();
    virtual void Vfunc066() throw();
    virtual void Vfunc067() throw();
    virtual void Vfunc068() throw();
    virtual void Vfunc069() throw();
    virtual void Vfunc06A() throw();
    virtual void Vfunc06B() throw();
    virtual void Vfunc06C() throw();
    virtual void Vfunc06D() throw();
    virtual void Vfunc06E() throw();
    virtual void Vfunc06F() throw();
    virtual void Vfunc070() throw();
    virtual void Vfunc071() throw();
    virtual void Vfunc072() throw();
    virtual void Vfunc073() throw();
    virtual void Vfunc074() throw();
    virtual void Vfunc075() throw();
    virtual void Vfunc076() throw();
    virtual void Vfunc077() throw();
    virtual void Vfunc078() throw();
    virtual void Vfunc079() throw();
    virtual void Vfunc07A() throw();
    virtual void Vfunc07B() throw();
    virtual void Vfunc07C() throw();
    virtual void Vfunc07D() throw();
    virtual void Vfunc07E() throw();
    virtual void Vfunc07F() throw();
    virtual void Vfunc080() throw();
    virtual void Vfunc081() throw();
    virtual void Vfunc082() throw();
    virtual void Vfunc083() throw();
    virtual void Vfunc084() throw();
    virtual void Vfunc085() throw();
    virtual void Vfunc086() throw();
    virtual void Vfunc087() throw();
    virtual void Vfunc088() throw();
    virtual void Vfunc089() throw();
    virtual void Vfunc08A() throw();
    virtual void Vfunc08B() throw();
    virtual void Vfunc08C() throw();
    virtual void Vfunc08D() throw();
    virtual void Vfunc08E() throw();
    virtual void Vfunc08F() throw();
    virtual void Vfunc090() throw();
    virtual void Vfunc091() throw();
    virtual void Vfunc092() throw();
    virtual void Vfunc093() throw();
    virtual void Vfunc094() throw();
    virtual void Vfunc095() throw();
    virtual void Vfunc096() throw();
    virtual void Vfunc097() throw();
    virtual void Vfunc098() throw();
    virtual void Vfunc099() throw();
    virtual void Vfunc09A() throw();
    virtual void Vfunc09B() throw();
    virtual void Vfunc09C() throw();
    virtual void Vfunc09D() throw();
    virtual void Vfunc09E() throw();
    virtual void Vfunc09F() throw();
    virtual void Vfunc0A0() throw();
    virtual void Vfunc0A1() throw();
    virtual void Vfunc0A2() throw();
    virtual void Vfunc0A3() throw();
    virtual void Vfunc0A4() throw();
    virtual void Vfunc0A5() throw();
    virtual void Vfunc0A6() throw();
    virtual void Vfunc0A7() throw();
    virtual void Vfunc0A8() throw();
    virtual void Vfunc0A9() throw();
    virtual void Vfunc0AA() throw();
    virtual void Vfunc0AB() throw();
    virtual void Vfunc0AC() throw();
    virtual void Vfunc0AD() throw();
    virtual void Vfunc0AE() throw();
    virtual void Vfunc0AF() throw();
    virtual void Vfunc0B0() throw();
    virtual void Vfunc0B1() throw();
    virtual void Vfunc0B2() throw();
    virtual void Vfunc0B3() throw();
    virtual void Vfunc0B4() throw();
    virtual void Vfunc0B5() throw();
    virtual void Vfunc0B6() throw();
    virtual void Vfunc0B7() throw();
    virtual void Vfunc0B8() throw();
    virtual void Vfunc0B9() throw();
    virtual void Vfunc0BA() throw();
    virtual void Vfunc0BB() throw();
    virtual void Vfunc0BC() throw();
    virtual void Vfunc0BD() throw();
    virtual void Vfunc0BE() throw();
    virtual void Vfunc0BF() throw();
    virtual void Vfunc0C0() throw();
    virtual void Vfunc0C1() throw();
    virtual void Vfunc0C2() throw();
    virtual void Vfunc0C3() throw();
    virtual void Vfunc0C4() throw();
    virtual void Vfunc0C5() throw();
    virtual void Vfunc0C6() throw();
    virtual void Vfunc0C7() throw();
    virtual void Vfunc0C8() throw();
    virtual void Vfunc0C9() throw();
    virtual void Vfunc0CA() throw();
    virtual void Vfunc0CB() throw();
    virtual void Vfunc0CC() throw();
    virtual void Vfunc0CD() throw();
    virtual void Vfunc0CE() throw();
    virtual void Vfunc0CF() throw();
    virtual void Vfunc0D0() throw();
    virtual void Vfunc0D1() throw();
    virtual void Vfunc0D2() throw();
    virtual void Vfunc0D3() throw();
    virtual void Vfunc0D4() throw();
    virtual void Vfunc0D5() throw();
    virtual void Vfunc0D6() throw();
    virtual void Vfunc0D7() throw();
    virtual void Vfunc0D8() throw();
    virtual void Vfunc0D9() throw();
    virtual void Vfunc0DA() throw();
    virtual void Vfunc0DB() throw();
    virtual void Vfunc0DC() throw();
    virtual void Vfunc0DD() throw();
    virtual void Vfunc0DE() throw();
    virtual void Vfunc0DF() throw();
    virtual void Vfunc0E0() throw();
    virtual void Vfunc0E1() throw();
    virtual void Vfunc0E2() throw();
    virtual void Vfunc0E3() throw();
    virtual void Vfunc0E4() throw();
    virtual void Vfunc0E5() throw();
    virtual void GetEyeAngles(float &arfEyeHeading, float &arfEyeLooking) const throw();
    virtual void Vfunc0E7() throw();
    virtual void Vfunc0E8() throw();
    virtual void Vfunc0E9() throw();
    virtual void Vfunc0EA() throw();
    virtual void Vfunc0EB() throw();
    virtual void Vfunc0EC() throw();
    virtual void Vfunc0ED() throw();
    virtual void Vfunc0EE() throw();
    virtual void Vfunc0EF() throw();
    virtual void Vfunc0F0() throw();
    virtual void Vfunc0F1() throw();
    virtual void Vfunc0F2() throw();
    virtual void Vfunc0F3() throw();
    virtual void Vfunc0F4() throw();
    virtual void Vfunc0F5() throw();
    virtual void Vfunc0F6() throw();
    virtual void Vfunc0F7() throw();
    virtual void Vfunc0F8() throw();
    virtual void Vfunc0F9() throw();
    virtual void Vfunc0FA() throw();
    virtual void Vfunc0FB() throw();
    virtual void Vfunc0FC() throw();
    virtual void Vfunc0FD() throw();
    virtual void Vfunc0FE() throw();
    virtual void Vfunc0FF() throw();
    virtual void Vfunc100() throw();
    virtual void Vfunc101() throw();
    virtual void Vfunc102() throw();
    virtual void Vfunc103() throw();
    virtual void Vfunc104() throw();
    virtual void Vfunc105() throw();
    virtual void Vfunc106() throw();
    virtual void Vfunc107() throw();
    virtual void Vfunc108() throw();
    virtual void Vfunc109() throw();
    virtual void Vfunc10A() throw();
    virtual void Vfunc10B() throw();
    virtual void Vfunc10C() throw();
    virtual void Vfunc10D() throw();
    virtual void Vfunc10E() throw();
    virtual void Vfunc10F() throw();
    virtual void Vfunc110() throw();
    virtual void Vfunc111() throw();
    virtual void Vfunc112() throw();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const throw();

    void CalculateViewDelta(const NiPoint3 &arPoint, float afHeight, float &arfHeadingDelta, float &arfLookingDelta) const;
};

// src: PC_PDB_2019 0x140dab560
void Actor::CalculateViewDelta(const NiPoint3 &arPoint, float afHeight, float &arfHeadingDelta, float &arfLookingDelta) const {
    NiPoint3 eyeAngle = DAT_145c08da0;
    GetEyeAngles(eyeAngle.z, eyeAngle.x);
    NiPoint3 targetAngle = DAT_145c08da0;
    NiPoint3 targetVec = arPoint - CalculateLOSLocation(kLOS_Eye);
    CombatUtilities::GetAimAnglesFromVector(targetVec, targetAngle.z, targetAngle.x);
    arfHeadingDelta = GetAngleDelta(eyeAngle.z, targetAngle.z);
    arfLookingDelta = -GetAngleDelta(eyeAngle.x, targetAngle.x);
    if (arfLookingDelta < 0.0f && afHeight > 0.0f) {
        CombatUtilities::GetAimAnglesFromVector(NiPoint3(targetVec.x, targetVec.y, targetVec.z + afHeight), targetAngle.z, targetAngle.x);
        float fdelta = -GetAngleDelta(eyeAngle.x, targetAngle.x);
        arfLookingDelta = fdelta < 0.0f ? fdelta : 0.0f;
    }
}
}   // namespace f4m_140dab560

// @f4 0x140dab730
namespace f4m_140dab730 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 difference = {x - rhs.x, y - rhs.y, z - rhs.z};
        return difference;
    }
    float GetZAngleFromVector() const;
};

float GetAngleDelta(float first, float second);

class IAnimationGraphManagerHolder {
public:
    enum Variable { kAimLimitLeft = 29, kAimLimitRight, kAimActive, kAimLimitsEnabled };

    bool GetGraphVariable(Variable key, float& value) const { return vtable->GetFloat(this, key, value); }
    bool GetGraphVariable(Variable key, bool& value) const { return vtable->GetBool(this, key, value); }

private:
    struct VTable {
        void (*precedingMethods[0x80 / sizeof(void*)])();
        bool (*GetFloat)(const IAnimationGraphManagerHolder*, Variable, float&);
        bool (*GetBool)(const IAnimationGraphManagerHolder*, Variable, bool&);
    };
    const VTable* vtable;
};

class Actor {
public:
    bool IsPointInCurrentAimCone(const NiPoint3& point) const;

private:
    float GetHeading() const { return vtable->GetHeading(this); }

    struct VTable {
        void (*precedingMethods[0x638 / sizeof(void*)])();
        float (*GetHeading)(const Actor*);
    };
    const VTable* vtable;
    char beforeGraphHolder[0x48 - sizeof(void*)];
    IAnimationGraphManagerHolder graphHolder;
    char beforeLocation[0xd0 - 0x50];
    NiPoint3 location;
};

// src: PC_PDB_2019 0x140dab730
bool Actor::IsPointInCurrentAimCone(const NiPoint3& point) const
{
    const NiPoint3 direction = point - location;
    float delta;
    if (direction.x == 0.0f && direction.y == 0.0f) {
        delta = 0.0f;
    } else {
        const float targetHeading = direction.GetZAngleFromVector();
        delta = GetAngleDelta(GetHeading(), targetHeading);
    }

    float leftDegrees = 0.0f, rightDegrees = 0.0f;
    bool aimActive = false, limitsEnabled = true;
    graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimActive, aimActive);
    graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitsEnabled, limitsEnabled);

    float leftRadians, rightRadians;
    if (aimActive && limitsEnabled &&
        graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitLeft, leftDegrees) &&
        graphHolder.GetGraphVariable(IAnimationGraphManagerHolder::kAimLimitRight, rightDegrees)) {
        const float radiansPerDegree = 0.01745329238474369f;
        leftRadians = leftDegrees * radiansPerDegree;
        rightRadians = rightDegrees * radiansPerDegree;
    } else {
        rightRadians = 0.0f;
        leftRadians = 0.0f;
    }
    if (!(delta >= 0.0f))
        return leftRadians >= -delta;
    return rightRadians >= delta;
}
}   // namespace f4m_140dab730

// @f4 0x140dab8b0
namespace f4m_140dab8b0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }
    float GetZAngleFromVector() const;

    float x, y, z;
};

float GetAngleDelta(float afAngle1, float afAngle2);

class Actor {
public:
    const NiPoint3& GetPosition() const { return kLocation; }
    float GetAimHeading() const;
    float CalculateAimDelta(const NiPoint3& arPoint) const;

    char pad_0[0xd0];
    NiPoint3 kLocation;
};

// src: PC_PDB_2019 0x140dab8b0
float Actor::CalculateAimDelta(const NiPoint3& arPoint) const
{
    NiPoint3 vec = arPoint - GetPosition();
    if (vec.x == 0.0f && vec.y == 0.0f) {
        return 0.0f;
    }
    float fAngle = vec.GetZAngleFromVector();
    float fHeading = GetAimHeading();
    return fabs(GetAngleDelta(fHeading, fAngle));
}
}   // namespace f4m_140dab8b0

// @f4 0x140dab940
namespace f4m_140dab940 {
class Actor
{
public:
    bool GetHeadingFixed() const;
    bool IsPointInCurrentAimCone(const NiPoint3& arPoint) const;
    float CalculateAimDelta(const NiPoint3& arPoint) const;
    bool CanAimAtPoint(const NiPoint3& arPoint, float afMaxRotation) const;
};

// src: PC_PDB_2019 0x140dab940
bool Actor::CanAimAtPoint(const NiPoint3& arPoint, float afMaxRotation) const
{
    if (CalculateAimDelta(arPoint) < afMaxRotation * 2.0f * 0.5f)
    {
        if (!GetHeadingFixed() || IsPointInCurrentAimCone(arPoint))
            return true;
    }
    return false;
}
}   // namespace f4m_140dab940

// @f4 0x140dab9f0
namespace f4m_140dab9f0 {
struct Vec3_140dab9f0
{
    float x, y, z;
};

float FUN_141b8f780(Vec3_140dab9f0* v);
float FUN_1406c7d90(float a, float b);

class Actor_140dab9f0
{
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
    virtual float V199();

    bool FUN_140dab9f0(const Vec3_140dab9f0* target, float minAngle, float maxAngle);

    char pad08[0xd0 - 8];
    float x;                           // 0xd0
    float y;                           // 0xd4
    float z;                           // 0xd8
};

bool Actor_140dab9f0::FUN_140dab9f0(const Vec3_140dab9f0* target, float minAngle, float maxAngle)
{
    Vec3_140dab9f0 delta;
    delta.x = target->x - x;
    delta.y = target->y - y;
    delta.z = target->z - z;
    float result = 0.0f;
    if (delta.x != 0.0f || delta.y != 0.0f)
    {
        float angle = FUN_141b8f780(&delta);
        result = FUN_1406c7d90(V199(), angle);
    }
    return result > -minAngle && result < maxAngle;
}
}   // namespace f4m_140dab9f0

// @f4 0x140dabac0
namespace f4m_140dabac0 {
struct Vec3_140dabac0
{
    float x, y, z;
};

float FUN_141b8f780(Vec3_140dabac0* v);
float FUN_1406c7d90(float a, float b);

class Actor_140dabac0
{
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
    virtual float V199();

    float FUN_140dabac0(const Vec3_140dabac0* target);

    char pad08[0xd0 - 8];
    float x;                           // 0xd0
    float y;                           // 0xd4
    float z;                           // 0xd8
};

float Actor_140dabac0::FUN_140dabac0(const Vec3_140dabac0* target)
{
    Vec3_140dabac0 delta;
    delta.x = target->x - x;
    delta.y = target->y - y;
    delta.z = target->z - z;
    float result = 0.0f;
    if (delta.x != 0.0f || delta.y != 0.0f)
    {
        float angle = FUN_141b8f780(&delta);
        result = FUN_1406c7d90(V199(), angle);
        result = result < 0.0f ? -result : result;
    }
    return result;
}
}   // namespace f4m_140dabac0

// src/f4staging/f4blk_140f00000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140f012f0
namespace f4m_140f012f0 {
// src: PC_PDB_2019 0x140f012f0
// The player's combat evaluation functor: a live combatant that is close enough
// and can detect the player is added to the player's combat list.

extern void* DAT_145aa4388;
extern unsigned int DAT_145aa4390;
extern float DAT_145ac7a08;
extern float DAT_143725a00;
extern float DAT_143725a18;

bool FUN_1410b8420(const void* apActor, const void* apTarget, float afRange);
int FUN_140daa580(const void* apPlayer, void* apActor, int aePriority);
void FUN_140efbc40(const void* apPlayer, void* apActor);

struct CombatValue
{
    char m_pad00[0x48];
    float fValue; // 0x48
};

struct CombatState
{
    char m_pad00[0x48];
    CombatValue* pValue; // 0x48
};

class Actor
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
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual void V242();
    virtual void V243();
    virtual void V244();
    virtual void V245();
    virtual void V246();
    virtual void V247();
    virtual void V248();
    virtual void V249();
    virtual void V250();
    virtual void V251();
    virtual void V252();
    virtual void V253();
    virtual bool V254();

    char m_pad08[0x320];
    CombatState* pState; // 0x328
    char m_pad330[0x50];
    unsigned int uiFormID; // 0x380
};

class PlayerEvaluateCombatFunctor
{
public:
    int iCount; // 0x00

    void operator()(Actor* apCombatant);
};

void PlayerEvaluateCombatFunctor::operator()(Actor* apCombatant)
{
    if (apCombatant->V254())
    {
        if (apCombatant->uiFormID == DAT_145aa4390)
        {
            unsigned int uiValue = *(const unsigned int*)&apCombatant->pState->pValue->fValue;

            float fDistance = DAT_145ac7a08 - *(const float*)&uiValue;
            if (fDistance < DAT_143725a00)
            {
                if (FUN_1410b8420(apCombatant, DAT_145aa4388, DAT_143725a18))
                    ++iCount;
            }

            if (FUN_140daa580(DAT_145aa4388, apCombatant, 3) > 0)
                FUN_140efbc40(DAT_145aa4388, apCombatant);
        }
    }
}
}   // namespace f4m_140f012f0

// @f4 0x140f014f0
namespace f4m_140f014f0 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x));
    }
    float dot(const NiPoint3& p) const { return x*p.x + y*p.y + z*p.z; }
};
struct NiMatrix3 {
    NiPoint3A rows[3];
    NiPoint3 rotate(const NiPoint3& v) const {
        NiPoint3 r = {
            v.x*rows[0].x + v.y*rows[1].x + v.z*rows[2].x,
            v.x*rows[0].y + v.y*rows[1].y + v.z*rows[2].y,
            v.x*rows[0].z + v.y*rows[1].z + v.z*rows[2].z
        };
        return r;
    }
};
struct Actor { char referenceData[0xd0]; NiPoint3A position; };
struct DirectionTest {
    char state[0x10];
    NiPoint3 origin;
    NiPoint3 previous;
    NiPoint3 direction;
    char directionState[0x14];
    bool enabled;
};
extern float DAT_143796ec8, DAT_143796ef8, DAT_143796e38, DAT_143796f10, DAT_143796ee0;
extern float FUN_140d86590(Actor*);
extern void FUN_141b92840(NiMatrix3*, float, float, float);

static float clamp(float const& value, float const& low, float const& high) {
    if (value > high) return high;
    if (value < low) return low;
    return value;
}

void FUN_140f014f0(const DirectionTest& test, float& result, const NiPoint3& angle, Actor* actor, float margin) {
    result = 1.0f;
    if (actor && test.enabled) {
        NiPoint3A delta = actor->position - NiPoint3A(test.origin);
        float distance = sqrtf(delta.dot(delta));
        if (distance > DAT_143796ef8) distance = DAT_143796ef8;
        else if (distance < DAT_143796ec8) distance = DAT_143796ec8;
        float fraction = (distance - DAT_143796ec8) / (DAT_143796ef8 - DAT_143796ec8);
        float scale = fraction * (DAT_143796f10 - DAT_143796ee0) + DAT_143796ee0;
        float minimumRadius = DAT_143796e38;
        float radius = FUN_140d86590(actor);
        float limit = ((minimumRadius > radius ? minimumRadius : radius) * 0.5f + margin) * scale;
        if (limit > 0.0f) {
            NiMatrix3 rotation;
            FUN_141b92840(&rotation, angle.z, angle.x, 0.0f);
            float projection = delta.dot(rotation.rotate(test.direction));
            projection = clamp(projection, -limit, limit);
            result = 1.0f - powf(fabsf(projection) / limit, 0.7f);
        }
    }
}
}   // namespace f4m_140f014f0

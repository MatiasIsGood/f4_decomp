// src/f4staging/f4blk_140700000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14070d8a0
namespace f4m_14070d8a0 {
// A point (NiPoint3).
struct D8A0Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    D8A0Point& operator-=(const D8A0Point& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }
};

// A reference: form flags at +0x10 (bit 11: deleted), its type at +0x1A and its position at +0xD0; slot 192 (vtable
// offset 0x600) says whether it is dead, slot 199 (vtable offset 0x638) gives its heading.
class D8A0Ref {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual bool IsDead(bool unk);   // 192
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual float GetHeading();       // 199

    char unk08[0x08];       // 08
    uint32_t flags;         // 10
    char unk14[0x06];       // 14
    uint8_t formType;       // 1A
    char unk1B[0xB5];       // 1B
    D8A0Point position;     // D0
};

// The search result: its state at +0x10.
struct D8A0Result {
    char unk00[0x10];   // 00
    uint32_t state;     // 10
};

// What the visitor captures: the searching actor, the actor to skip, the squared range and the result.
struct D8A0Capture {
    D8A0Ref* self;          // 00
    D8A0Ref** skip;         // 08
    float* rangeSquared;    // 10
    D8A0Result* result;     // 18
};

extern float DAT_143741b30;  // two pi
extern float DAT_143741b34;  // degrees to radians
extern float DAT_14371b9a8;  // the facing angle setting (degrees)

float FUN_141b8f780(const D8A0Point* direction);  // the heading of a direction

// Whether a bit is set.
inline bool D8A0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// The reference as an actor (form type 0x41), or NULL.
inline D8A0Ref* D8A0AsActor(D8A0Ref* ref)
{
    return ref->formType == 0x41 ? ref : NULL;
}

// Wraps an angle difference into [-pi, pi].
__forceinline float D8A0WrapAngle(float angle)
{
    if (angle != 0.0f) {
        if (angle < 0.0f) {
            if (angle > -3.14159265f) {
                angle = -angle;
            } else {
                angle += DAT_143741b30;
            }
        } else if (angle > 3.14159265f) {
            angle = DAT_143741b30 - angle;
        }
    }
    return angle;
}

// src: reasoned name (a visitor that looks for an actor in front; the real name is not known yet).
// For a live, undeleted actor other than the searcher and the skipped one, within range: when it lies within the
// facing angle of the searcher's heading, marks the result found (state 2) and stops the visit (returns 0, else 1).
uint32_t FUN_14070d8a0(D8A0Capture* capture, D8A0Ref* ref)
{
    uint32_t keepGoing = 1;
    D8A0Ref* actor = D8A0AsActor(ref);
    if (actor && actor != capture->self && actor != *capture->skip && !D8A0Bit(actor->flags, 11) &&
        !actor->IsDead(false)) {
        D8A0Point direction = actor->position;
        direction -= capture->self->position;
        if (!(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z >= *capture->rangeSquared)) {
            if (direction.x != 0.0f || direction.y != 0.0f) {
                const float heading = FUN_141b8f780(&direction);
                const float angle = fabsf(D8A0WrapAngle(heading - capture->self->GetHeading()));
                if (angle < DAT_143741b34 * DAT_14371b9a8) {
                    capture->result->state = 2;
                    keepGoing = 0;
                }
            }
        }
    }
    return keepGoing;
}
}   // namespace f4m_14070d8a0

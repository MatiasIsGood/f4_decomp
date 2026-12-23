// src/f4staging/f4blk_140c50000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c5a150
namespace f4m_140c5a150 {
class MagicTarget;
class NiAVObject;

// src: reasoned layout from this function: the actor's value interface at +0x58 (slot 1 gives a float)
class DarknessValueInterface {
public:
    virtual void v00();
    virtual float v01(void* value);
};

// src: RTTI (.?AVActor@@); slot 140 gives its 3D node
class DarknessTargetActor {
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
    virtual NiAVObject* v140();

    uint8_t unk08[0x50];
    DarknessValueInterface values;   // 58
};

// src: RTTI (.?AVDarknessEffect@@, an ActiveEffect); fields from this function
struct DarknessEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
    uint8_t unk60[0x38];
    void* unk98;           // 98 (the value looked up)
};

extern float DAT_142c48d60;   // 1.0
extern float DAT_142c4b198;   // the scale
DarknessTargetActor* FUN_140c6cc60(MagicTarget* target);  // the target's actor
void FUN_140c8ade0(DarknessEffectView* effect);           // the base effect's finish
void FUN_1427d7010(NiAVObject* node, float value);        // sets the node's value

// src: RTTI (slot 22 of DarknessEffect's vtable); the function's name is not known. Runs the base finish, then sets
// the target actor's node value to 1 minus the scaled +0x98 value, clamped to [0, 1].
void FUN_140c5a150(DarknessEffectView* effect)
{
    DarknessTargetActor* actor = effect->target ? FUN_140c6cc60(effect->target) : 0;
    FUN_140c8ade0(effect);
    if (actor && actor->v140()) {
        float value = DAT_142c48d60 - actor->values.v01(effect->unk98) * DAT_142c4b198;
        if (value < 0.0f) {
            value = 0.0f;
        } else if (value > DAT_142c48d60) {
            value = DAT_142c48d60;
        }
        FUN_1427d7010(actor->v140(), value);
    }
}
}   // namespace f4m_140c5a150

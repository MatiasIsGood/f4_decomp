// src/f4staging/f4blk_141050000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141056350
namespace f4m_141056350 {
extern float DAT_145ac7a08;  // the current game time, in seconds

// src: reasoned layout: the caster's actor (slot 105 reports its state; 2 is the one restoring applies to)
class MagicCasterRestoreActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual int Slot105();  // slot 105
};

// src: reasoned layout from this function: the restore rate at +0x44
struct MagicCasterRestoreData {
    uint8_t unk00[0x44];
    float rate;  // 44
};

// src: RTTI (.?AVCombatMagicCasterRestore@@); fields from this function
struct CombatMagicCasterRestoreView {
    void* vtable;
    void* unk08;
    MagicCasterRestoreData* data;      // 10
    MagicCasterRestoreActor* actor;    // 18
    float startTime;                   // 20 (-FLT_MAX when not running)
    float restored;                    // 24
};

void FUN_141056720(CombatMagicCasterRestoreView* restore, void* target, float amount);  // applies what was restored

// src: RTTI (slot 12 of CombatMagicCasterRestore's vtable); the function's name is not known. When running and the
// actor is in state 2, adds the time since the start times the rate to the restored amount, applies it, and stops.
void FUN_141056350(CombatMagicCasterRestoreView* restore, void* target)
{
    if (restore->startTime != -FLT_MAX && restore->actor->Slot105() == 2) {
        restore->restored += (DAT_145ac7a08 - restore->startTime) * restore->data->rate;
        FUN_141056720(restore, target, 0.0f);
        restore->startTime = -FLT_MAX;
    }
}
}   // namespace f4m_141056350

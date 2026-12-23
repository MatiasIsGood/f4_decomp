// src/f4staging/f4blk_1404f0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404f4690
namespace f4m_1404f4690 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140();
    virtual void vf148(bool arg);       // updates the reference after its 3D changed

    float FUN_1403f8540();              // the scale of the reference
    void FUN_1403f85b0(float scale);    // sets the scale of the reference
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModScale)
bool Cmd_ModScale_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float scale = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scale))
        return false;
    if (thisObj) {
        scale += thisObj->FUN_1403f8540();
        if (scale > 2.0f)
            scale = 2.0f;
        else if (scale < 0.5f)
            scale = 0.5f;
        thisObj->FUN_1403f85b0(scale);
        thisObj->vf148(true);
    }
    return true;
}
}   // namespace f4m_1404f4690

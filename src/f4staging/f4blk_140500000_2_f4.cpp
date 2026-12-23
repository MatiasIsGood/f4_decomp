// src/f4staging/f4blk_140500000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140502610
namespace f4m_140502610 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectCELL;
class TESEffectShader;
class BGSArtObject;
class NiAVObject;

// stand-in: the visuals that override an effect's own hit shader and art
struct EffectSettingVisuals {
    uint8_t pad00[0x20];
    TESEffectShader* m_hitShader;       // 20
    BGSArtObject* m_hitEffectArt;       // 28
};

// stand-in: EffectSetting
class EffectSetting {
public:
    uint8_t pad00[0xa8];
    BGSArtObject* m_hitEffectArt;       // a8
    uint8_t padb0[0x108 - 0xb0];
    TESEffectShader* m_hitShader;       // 108
    uint8_t pad110[0x138 - 0x110];
    EffectSettingVisuals* m_visuals;    // 138
};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    uint8_t pad08[0xb8 - 0x08];
    TESObjectCELL* m_parentCell;        // b8
};

// plays an effect shader on a reference
void FUN_140514e50(TESObjectREFR* ref, TESEffectShader* shader, float duration, TESObjectREFR* facingRef,
    bool faceTarget, bool attachToCamera, NiAVObject* attachNode, bool interfaceEffect);
// plays an art object on a reference
void FUN_140422180(TESObjectREFR* ref, BGSArtObject* art, float duration, TESObjectREFR* facingRef,
    bool faceTarget, bool attachToCamera, NiAVObject* attachNode, bool interfaceEffect);

// stand-in: TES (the loaded world)
class TES {
public:
    bool FUN_1400f73a0(TESObjectCELL* cell, bool a2);       // whether the cell is loaded
};

extern TES* DAT_145aa4288;              // the loaded world singleton
extern TESObjectREFR* DAT_145aa4388;    // the player
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the form type of what plays visuals on this thread

// stand-in: sets the thread's visual effect form type for a scope
struct ScopedVisualFormType {
    ScopedVisualFormType(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    ~ScopedVisualFormType() { DAT_146a8c9c0 = m_saved; }

    uint32_t m_saved;
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlayMagicEffectVisuals)
bool Cmd_PlayMagicEffectVisuals_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    EffectSetting* effect = 0;
    float duration = -1.0f;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &effect, &duration))
        return false;
    if (!thisObj)
        thisObj = DAT_145aa4388;
    if (DAT_145aa4288->FUN_1400f73a0(thisObj->m_parentCell, false) && thisObj->GetCurrent3D()) {
        ScopedVisualFormType formType(0x5c);
        if (effect) {
            TESEffectShader* shader = effect->m_visuals ? effect->m_visuals->m_hitShader : effect->m_hitShader;
            BGSArtObject* art = effect->m_visuals ? effect->m_visuals->m_hitEffectArt : effect->m_hitEffectArt;
            if (shader)
                FUN_140514e50(thisObj, shader, duration, 0, false, false, 0, false);
            if (art)
                FUN_140422180(thisObj, art, duration, 0, false, false, 0, false);
        }
    }
    return true;
}
}   // namespace f4m_140502610

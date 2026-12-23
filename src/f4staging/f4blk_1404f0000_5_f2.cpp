// src/f4staging/f4blk_1404f0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404f55f0
namespace f4m_1404f55f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the sound category the effects fade through
struct BSISoundCategory {
};

// stand-in: a fader of a sound category
struct SoundCategoryFader {
    void FUN_141aee0e0(BSISoundCategory* category);         // sets the fader up for a category
    void FUN_141aee0f0(uint32_t volume, int64_t milliseconds);  // fades the category to a volume

    uint64_t m_data;                    // 00
};

// stand-in: the owner of the sound effect category
struct SFXCategoryOwner {
    uint8_t pad00[0x30];
    BSISoundCategory m_category;        // 30
};

// stand-in: the audio settings
struct AudioSettings {
    uint8_t pad000[0x618];
    SFXCategoryOwner* m_sfx;            // 618
};

AudioSettings* FUN_14006b2a0();         // the audio settings singleton
extern const float DAT_142c4b1c0;       // 60.0f

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: FadeSFX)
bool Cmd_FadeSFX_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float fadeTime = 1.0f;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &fadeTime)) {
        SFXCategoryOwner* sfx = FUN_14006b2a0()->m_sfx;
        if (sfx) {
            if (fadeTime > 60.0f)
                fadeTime = 60.0f;
            else if (fadeTime < 0.0f)
                fadeTime = 0.0f;
            SoundCategoryFader fader;
            fader.FUN_141aee0e0(&sfx->m_category);
            fader.FUN_141aee0f0(0, (int64_t)(fadeTime * 1000.0f));
        }
    }
    return true;
}
}   // namespace f4m_1404f55f0

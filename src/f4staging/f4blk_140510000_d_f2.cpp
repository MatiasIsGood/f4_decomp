// src/f4staging/f4blk_140510000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14051d240
namespace f4m_14051d240 {
struct SCRIPT_PARAMETER {
    const char* pParamName;
    uint32_t eParamType;
    bool bOptional;
};
class TESObjectREFR;
class ScriptLocals;

class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};
class NiCamera {
public:
    void SetViewFrustum(const NiFrustum& kFrustum);
    uint64_t unk00;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    NiFrustum m_kViewFrustum;     // 160
    float m_fMinNearPlaneDist;    // 17c
    float m_fMaxFarNearRatio;     // 180
};
struct CameraOwner {
    uint64_t unk00;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    NiCamera* pCamera;   // 140
};
extern CameraOwner* DAT_145aa4358;
struct ClipFlagHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool bDefaultClip;   // 30
};
struct ClipFlagParent {
    uint64_t unk00;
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
    ClipFlagHolder* pHolder;   // 70
};
struct ClipFlagRoot {
    uint64_t unk00;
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
    ClipFlagParent* pParent;   // 98
};
extern ClipFlagRoot* DAT_145aa4288;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetClipDistFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14051d240
bool Script::SetClipDistFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) {
    float fDist = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fDist))
        return false;
    bool bDefault = false;
    if (fDist <= 0.0f) {
        fDist = 163840.0f;
        bDefault = true;
    } else if (fDist > 163840.0f) {
        fDist = 163840.0f;
    }
    NiCamera* pCamera = DAT_145aa4358->pCamera;
    if (pCamera) {
        NiFrustum kFrustum = pCamera->m_kViewFrustum;
        if (fDist != kFrustum.m_fFar) {
            kFrustum.m_fFar = fDist;
            pCamera->m_fMaxFarNearRatio = fDist / kFrustum.m_fNear;
            pCamera->SetViewFrustum(kFrustum);
            DAT_145aa4288->pParent->pHolder->bDefaultClip = bDefault;
        }
    }
    return true;
}
}   // namespace f4m_14051d240

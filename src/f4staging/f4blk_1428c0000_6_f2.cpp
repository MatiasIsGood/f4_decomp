// src/f4staging/f4blk_1428c0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428c6ef0
namespace f4m_1428c6ef0 {
class NiObject {
public:
    virtual ~NiObject();
private:
    unsigned int m_uiRefCount;
    unsigned int m_uiPad;
};

class NiColorA {
public:
    float m_fRed;
    float m_fGreen;
    float m_fBlue;
    float m_fAlpha;

    bool FUN_14039be20(const NiColorA* pkOther) const;
};

class NiPSysModifier : public NiObject {
private:
    unsigned char m_aucPad[0x20];
};

class BSPSysSimpleColorModifier : public NiPSysModifier {
public:
    NiColorA kColor1;
    NiColorA kColor2;
    NiColorA kColor3;
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;

    // src: PC_PDB_2019 0x1428c6ef0
    virtual bool IsEqual(NiObject* pkObject);
};

bool FUN_141c64ff0(NiPSysModifier* pkThis, NiObject* pkObject);

bool BSPSysSimpleColorModifier::IsEqual(NiObject* pkObject)
{
    BSPSysSimpleColorModifier* pkOther = (BSPSysSimpleColorModifier*)pkObject;

    if (!FUN_141c64ff0(this, pkObject))
        return false;
    if (pkOther->fFadeInPct != fFadeInPct || pkOther->fFadeOutPct != fFadeOutPct ||
        pkOther->fColor1EndPct != fColor1EndPct || pkOther->fColor2StartPct != fColor2StartPct ||
        pkOther->fColor2EndPct != fColor2EndPct || pkOther->fColor3StartPct != fColor3StartPct)
        return false;
    if (!pkOther->kColor1.FUN_14039be20(&kColor1) ||
        !pkOther->kColor2.FUN_14039be20(&kColor2) ||
        !pkOther->kColor3.FUN_14039be20(&kColor3))
        return false;
    return true;
}
}   // namespace f4m_1428c6ef0

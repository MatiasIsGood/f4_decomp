// src/f4staging/f4blk_141cb0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141cbba00
namespace f4m_141cbba00 {
// src: PC_PDB_2019 0x141cbba00
// Wind particle modifier equality: the base modifier comparison must pass,
// then the strength values must be equal.

class NiObject : public NiRefObject
{
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad10[0x20];            // 0x10 .. 0x30
};

class BSWindModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    float fStrength;             // 0x30
};

bool BSWindModifier::IsEqual(NiObject* pkObject)
{
    bool bResult = NiPSysModifier::IsEqual(pkObject);
    if (bResult)
        bResult = fStrength == static_cast<BSWindModifier*>(pkObject)->fStrength;
    return bResult;
}
}   // namespace f4m_141cbba00

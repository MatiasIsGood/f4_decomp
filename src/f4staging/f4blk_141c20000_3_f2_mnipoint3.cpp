// src/f4staging/f4blk_141c20000_3_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141c23380
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c23380 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 NiAnimationKey (key types index the interpolation function tables)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP
    };
    typedef void (*InterpFunction)(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1,
                                   void* pResult);

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
public:
    static InterpFunction GetInterpFunction(KeyType eType);
};

// src: PC_PDB_2019 NiPosData (keys at 0x18, type at 0x20, key size at 0x24)
class NiPosData
{
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    char pad_0000[0x10];
    unsigned int m_uiNumKeys;   // 0x10
    NiPosKey* m_pkKeys;         // 0x18
    NiAnimationKey::KeyType m_eType;   // 0x20
    unsigned char m_ucKeySize;  // 0x24
};

// src: PC_PDB_2019 NiPathInterpolator (path data at 0x28)
class NiPathInterpolator
{
public:
    float PathLength(int iI0, int iI1, float fTime) const;

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* pkKeys = 0;
        if (m_spPathData) {
            pkKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        } else {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            ucSize = 0;
        }
        return pkKeys;
    }

    // src: reasoned (Gamebryo's PathSpeed: length of the path tangent at fTime; inlined here, no kept copy)
    float PathSpeed(int iI0, int iI1, float fTime) const
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = GetPathKeys(uiNumKeys, eType, ucSize);
        NiPoint3 kTangent;
        NiPosKey::GetInterpFunction(eType)(fTime, pkKeys->GetKeyAt(iI0, ucSize), pkKeys->GetKeyAt(iI1, ucSize), &kTangent);
        return sqrtf(kTangent.y * kTangent.y + kTangent.x * kTangent.x + kTangent.z * kTangent.z);
    }

    char pad_0000[0x28];
    NiPosData* m_spPathData;   // 0x28
};

// PathLength's function statics: the 5-point Gauss-Legendre roots and weights on [0, 1] (names not in the map),
// and NiPosKey's interpolation function table (filled at startup; name not in the map)
extern float DAT_14384a690[5];
extern float DAT_14384a6a8[5];
extern NiAnimationKey::InterpFunction DAT_145c0adf0[];

inline NiAnimationKey::InterpFunction NiPosKey::GetInterpFunction(KeyType eType)
{
    return DAT_145c0adf0[eType];
}

// src: PC_PDB_2019 0x141c23380
float NiPathInterpolator::PathLength(int iI0, int iI1, float fTime) const
{
    // Gaussian quadrature of the speed on [0, fTime]
    float fResult = 0.0f;
    for (int i = 0; i < 5; i++)
        fResult += DAT_14384a6a8[i] * PathSpeed(iI0, iI1, fTime * DAT_14384a690[i]);
    return fResult * fTime;
}
}   // namespace f4m_141c23380
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

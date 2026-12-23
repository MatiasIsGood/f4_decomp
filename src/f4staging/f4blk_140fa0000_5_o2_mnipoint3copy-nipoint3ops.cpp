// src/f4staging/f4blk_140fa0000_5_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x140fa5c00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140fa5c00 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiMatrix3; operator*(const NiPoint3&) has the kept copy 0x14000a490)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& kPt) const
    {
        NiPoint3 kResult;
        kResult.x = kPt.x * m_pEntry[0][0] + kPt.y * m_pEntry[1][0] + kPt.z * m_pEntry[2][0];
        kResult.y = kPt.x * m_pEntry[0][1] + kPt.y * m_pEntry[1][1] + kPt.z * m_pEntry[2][1];
        kResult.z = kPt.x * m_pEntry[0][2] + kPt.y * m_pEntry[1][2] + kPt.z * m_pEntry[2][2];
        return kResult;
    }

    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (NiTransform, 0x40 bytes)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

// src: reasoned layout (NiBound, 0x10 bytes: center and radius; the radius slot also has an int view, as the game
// copies it with an integer load and store)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x0
    union
    {
        float m_fRadius;
        int m_iRadius;
    };                    // 0xc
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;      // 0x10
    void* m_spControllers;      // 0x18
    void* m_spExtra;            // 0x20
};

// src: PC_PDB_2019 (NiAVObject; only the members used here are named)
class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* m_pkParent;              // 0x28
    NiTransform m_kLocal;                // 0x30
    NiTransform m_kWorld;                // 0x70
    NiBound m_kWorldBound;               // 0xb0
    NiTransform m_kPreviousWorld;        // 0xc0
    void* m_spCollisionObject;           // 0x100
    unsigned __int64 m_uFlags;           // 0x108
    unsigned __int64 uiUserData;         // 0x110
    float fFadeAmount;                   // 0x118
    unsigned char eMultType;             // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel; // 0x11e
    unsigned char ucPreviousMeshLODLevel;// 0x11f
};

// src: PC_PDB_2019 (BSGeometry; only the model bound is used here)
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;   // 0x120
};

namespace ScaleBeamUtil
{
    void UpdateBound(BSGeometry& arGeometry, float afScale);
}

// Moves the geometry's model bound into world space (rotation and translation only) and scales its radius for the beam.
// src: PC_PDB_2019 0x140fa5c00
void ScaleBeamUtil::UpdateBound(BSGeometry& arGeometry, float afScale)
{
    arGeometry.m_uFlags |= 0x2000;
    NiBound geomBound(arGeometry.kModelBound);
    geomBound.m_kCenter = arGeometry.m_kWorld.m_Rotate * geomBound.m_kCenter + arGeometry.m_kWorld.m_Translate;
    geomBound.m_fRadius *= afScale;
    // Q14: center and radius assigned one by one (a whole-NiBound assignment moves the x store ahead of y)
    arGeometry.m_kWorldBound.m_kCenter = geomBound.m_kCenter;
    arGeometry.m_kWorldBound.m_fRadius = geomBound.m_fRadius;
}
}   // namespace f4m_140fa5c00
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

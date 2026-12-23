// src/f4staging/f4blk_140190000_b_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "OBJ_REFR.h"

// @f4 0x14019b650
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14019b650 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14000a490 (the point product); src: PDB 1.10.155 (class, the entry array, the point product
// and its parameter; the size, 0x30)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[1].v.x * pt.y;
        kResult.x += m_pEntry[0].v.x * pt.x;
        kResult.x += m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x;
        kResult.y += m_pEntry[1].v.y * pt.y;
        kResult.y += m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x;
        kResult.z += m_pEntry[1].v.z * pt.y;
        kResult.z += m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};


// src: PDB 1.10.155 (enumeration and its enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

class TESRace;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (class, members pParentCell to bPredestroyed at their offsets, GetScale and GetOrientation
// with its parameter, the size, 0x110; the bases region and the smart pointer are gaps named by their offset); a
// private stand-in of the flag-only kit class, which does not declare the two accessors
class TESObjectREFR
{
public:
    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    unsigned char unknown000[0xb8];
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
    LOADED_REF_DATA* pLoadedData;   // f0
    BGSInventoryList* pInventoryList;  // f8
    unsigned char unknown100[0x8];
    unsigned short usRefScale;      // 108
    unsigned char eModelState;      // 10a
    bool bPredestroyed;             // 10b
    unsigned char unknown10c[0x4];
};

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019b3f0
    bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef, NiPoint3& arPositionOUT);

    // src: PC_PDB_2019 0x14019b650
    bool GetFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef, NiPoint3& arPositionOUT)
    {
        NiPoint3 exitTranslation;
        if (GetFurnitureExitTranslation(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, arInteractionRef, exitTranslation))
        {
            exitTranslation *= arInteractingRef.GetScale();
            NiMatrix3 myrotation;
            arInteractingRef.GetOrientation(myrotation);
            exitTranslation = myrotation * exitTranslation + arInteractingRef.data.Location;
            arPositionOUT = exitTranslation;
            return true;
        }
        return false;
    }
}
}   // namespace f4m_14019b650
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14019bd80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14019bd80 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x14000a490 (the point product); src: PDB 1.10.155 (class, the entry array, the point product
// and its parameter; the size, 0x30)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[1].v.x * pt.y;
        kResult.x += m_pEntry[0].v.x * pt.x;
        kResult.x += m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x;
        kResult.y += m_pEntry[1].v.y * pt.y;
        kResult.y += m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x;
        kResult.z += m_pEntry[1].v.z * pt.y;
        kResult.z += m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};


// src: PDB 1.10.155 (enumeration and its enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

class TESRace;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (class, members pParentCell to bPredestroyed at their offsets, GetScale and GetOrientation
// with its parameter, the size, 0x110; the bases region and the smart pointer are gaps named by their offset); a
// private stand-in of the flag-only kit class, which does not declare the two accessors
class TESObjectREFR
{
public:
    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    unsigned char unknown000[0xb8];
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
    LOADED_REF_DATA* pLoadedData;   // f0
    BGSInventoryList* pInventoryList;  // f8
    unsigned char unknown100[0x8];
    unsigned short usRefScale;      // 108
    unsigned char eModelState;      // 10a
    bool bPredestroyed;             // 10b
    unsigned char unknown10c[0x4];
};

class TESFurniture;

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019bb20
    bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture, NiPoint3& arPositionOUT);

    // src: PC_PDB_2019 0x14019bd80
    bool GetFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture, NiPoint3& arPositionOUT)
    {
        NiPoint3 exitTranslation;
        if (GetFurnitureExitTranslation(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, arFurniture, exitTranslation))
        {
            exitTranslation *= arInteractingRef.GetScale();
            NiMatrix3 myrotation;
            arInteractingRef.GetOrientation(myrotation);
            exitTranslation = myrotation * exitTranslation + arInteractingRef.data.Location;
            arPositionOUT = exitTranslation;
            return true;
        }
        return false;
    }
}
}   // namespace f4m_14019bd80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

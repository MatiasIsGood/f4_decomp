// src/f4staging/f4blk_1410b0000_7_o2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>
#include "OBJ_REFR.h"

// @f4 0x1410b7100
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410b7100 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1410b7100 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member and parameter names, layouts, bases and virtual slots of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectCELL;
class TESBoundObject;

// The Box shape-type word in the game's data with no name in the shared map (ShapeT<Box>::uiShapeType).
extern const unsigned int DAT_145a5cfcc;

// src: PDB 1.10.155 (class NiMatrix3, the member m_pEntry, the copy constructor and its parameter)
// The shared matrix header declares no copy constructor, so this stand-in carries the type with its recorded layout (the size, 0x30) and copy constructor.
class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(m_pEntry[0].m_pt, _mm_load_ps(aRhs.m_pEntry[0].m_pt));
        _mm_store_ps(m_pEntry[1].m_pt, _mm_load_ps(aRhs.m_pEntry[1].m_pt));
        _mm_store_ps(m_pEntry[2].m_pt, _mm_load_ps(aRhs.m_pEntry[2].m_pt));
    }

    NiPoint4 m_pEntry[3];  // 00
};

// src: PDB 1.10.155 (member Flags, the constructors and their parameter)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // 00
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, the constructor and its parameter)
    class Shape
    {
    public:
        Shape(unsigned int auiType) : usID(0), ucType(static_cast<unsigned char>(auiType)), Flags(static_cast<char>(0)) {}

        unsigned short usID;                 // 00
        unsigned char ucType;                // 02
        CombatFlagsT<char> Flags;            // 03
    };

    // src: PDB 1.10.155 (base, the constructor, the static member uiShapeType)
    template <class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT() : Shape(DAT_145a5cfcc) {}

        static unsigned int uiShapeType;
    };

    // src: PDB 1.10.155 (base, members, the constructor with its parameters; the size, 0x1c)
    class AABB : public ShapeT<AABB>
    {
    public:
        AABB(const NiPoint3& arMin, const NiPoint3& arMax) : Min(arMin), Max(arMax) {}

        NiPoint3 Min;  // 04
        NiPoint3 Max;  // 10
    };

    // src: PDB 1.10.155 (base, members, the constructor with its parameters; the size, 0x60)
    class Box : public ShapeT<Box>
    {
    public:
        Box(const AABB& arAABB, const NiMatrix3& arOrientation)
            : Orientation(arOrientation)
        {
            Center = (arAABB.Min + arAABB.Max) * 0.5f;
            HalfExtents = (arAABB.Max - arAABB.Min) * 0.5f;
        }

        NiMatrix3 Orientation;  // 10
        NiPoint3 Center;        // 40
        NiPoint3 HalfExtents;   // 4c
    };

    // src: PC_PDB_2019 0x1408c6f50 (CalculateDistanceSquared)
    float CalculateDistanceSquared(const Box& arBox, const NiPoint3& arPoint);
}

// src: PDB 1.10.155 (the destructor in slot 0, GetBoundMin in slot 147 and GetBoundMax in slot 148, GetOrientation, members data and pParentCell; the size, 0x110)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual void unknownVirtual458();
    virtual void unknownVirtual460();
    virtual void unknownVirtual468();
    virtual void unknownVirtual470();
    virtual void unknownVirtual478();
    virtual void unknownVirtual480();
    virtual void unknownVirtual488();
    virtual void unknownVirtual490();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

    uint8_t unknown008[0xb0];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    uint8_t unknown0f0[0x20];
};

// src: PC_PDB_2019 0x1410b7100 (the function); src: PDB 1.10.155 (class CombatUtilities, the static member fWorldGravity)
class CombatUtilities
{
public:
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arLocation);

    static float fWorldGravity;
};

float CombatUtilities::CalculateBoundDistanceSquared(const TESObjectREFR& arRef, const NiPoint3& arLocation)
{
    NiMatrix3 orientation;
    CombatMathUtilities::Box bound(CombatMathUtilities::AABB(arRef.GetBoundMin() + arRef.data.Location, arRef.GetBoundMax() + arRef.data.Location), arRef.GetOrientation(orientation));
    return CombatMathUtilities::CalculateDistanceSquared(bound, arLocation);
}
}   // namespace f4m_1410b7100
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

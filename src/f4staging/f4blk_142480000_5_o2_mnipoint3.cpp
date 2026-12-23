// src/f4staging/f4blk_142480000_5_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142485850
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142485850 {
#define NIPOINT3_SPECIAL_MEMBERS

class BSTriShape;
class NiColorA;

class NiPoint2
{
public:
    float x;
    float y;
};

namespace BSGraphics
{
    namespace Utility
    {
        // src: map BSGraphics::Utility::CreateTriShape
        BSTriShape* CreateTriShape(unsigned int, unsigned short*, unsigned int, NiPoint3*, NiPoint2*, NiColorA*, NiPoint3*,
                                   NiPoint3*, NiPoint3*, NiColorA*, NiColorA*, unsigned char*, NiColorA*, NiColorA*, float*,
                                   bool);
    }
}

namespace
{
    // src: PC_PDB_2019 0x142485850
    BSTriShape* CreateScreenQuadShape(float afX, float afY, float afWidth, float afHeight)
    {
        float fLeft = afX * 2.0f - 1.0f;
        float fTop = 1.0f - afY * 2.0f;
        float fRight = afWidth * 2.0f + fLeft;
        float fBottom = fTop - afHeight * 2.0f;

        NiPoint3 posA[4] = { NiPoint3(fLeft, fTop, 0.0f), NiPoint3(fLeft, fBottom, 0.0f), NiPoint3(fRight, fBottom, 0.0f),
                             NiPoint3(fRight, fTop, 0.0f) };
        NiPoint2 texcoordA[4] = { { 0.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f } };
        // Q14: the PDB lists indicesA before texcoordA; declared last, the locals are stored in the game's order.
        unsigned short indicesA[6] = { 0, 1, 2, 0, 2, 3 };

        return BSGraphics::Utility::CreateTriShape(2, indicesA, 4, posA, texcoordA, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
    }
}
}   // namespace f4m_142485850
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

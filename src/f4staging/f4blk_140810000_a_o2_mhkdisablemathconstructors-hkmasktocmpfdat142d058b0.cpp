// src/f4staging/f4blk_140810000_a_o2_mhkdisablemathconstructors-hkmasktocmpfdat142d058b0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142d058b0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
extern "C" { extern __declspec(align(16)) const int DAT_142d058b0[16*4]; }

// @f4 0x14081a1c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14081a1c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142d058b0


// Havok measures in metres, the engine in units of 1/69.99125 m. The unit keeps this factor as a writable float
// (DAT_14374bb64, next to gravity and the frame time) that each call reads once for all three components; written as a
// constant it compiles to that same single load.
// Q14: the factor is applied through a small inlined helper: the vector then stays in one register for the three
// components and the factor's load follows the vector's load, as in the original.
static inline float HavokToGameUnits(float f)
{
    return f * 69.99125f;
}

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const = 0;   // slot 51: pure here, the two controller classes override it

    void GetPosition(NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x14081a1c0
void bhkCharacterController::GetPosition(NiPoint3& arPos) const
{
    hkVector4f hkp;
    GetPositionImpl(hkp, true);
    arPos.x = HavokToGameUnits(hkp.getComponent(0).getReal());
    arPos.y = HavokToGameUnits(hkp.getComponent(1).getReal());
    arPos.z = HavokToGameUnits(hkp.getComponent(2).getReal());
}
}   // namespace f4m_14081a1c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

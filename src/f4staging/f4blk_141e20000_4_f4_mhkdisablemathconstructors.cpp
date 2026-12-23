// src/f4staging/f4blk_141e20000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e24c50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141e24c50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hclAction : public hkReferencedObject
{
public:
    hclAction();  // FUN_141f89d90
};

class hclSimpleWindAction : public hclAction
{
public:
    hclSimpleWindAction(hkVector4f const& windDirection);
    virtual ~hclSimpleWindAction();

    hkVector4f m_windDirection;   // 0x10
    float m_windMinSpeed;         // 0x20
    float m_windMaxSpeed;         // 0x24
    float m_windFrequency;        // 0x28
    float m_maximumDrag;          // 0x2c
    hkVector4f m_airVelocity;     // 0x30
    float m_currentTime;          // 0x40

protected:
    void FUN_141e24ef0();  // _updateAirVelocity
};

// src: PC_PDB_2019 0x141e24c50
hclSimpleWindAction::hclSimpleWindAction(hkVector4f const& windDirection)
    : hclAction()
    , m_windDirection(windDirection)
{
    m_windDirection.normalizeIfNotZero<3>();
    m_currentTime = 0.0f;
    m_windMaxSpeed = 5.0f;
    m_windMinSpeed = -1.0f;
    m_windFrequency = 0.5f;
    m_maximumDrag = 3.0f;
    FUN_141e24ef0();
}
}   // namespace f4m_141e24c50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

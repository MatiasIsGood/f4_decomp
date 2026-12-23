// src/f4staging/f4blk_140820000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14082c130
namespace f4m_14082c130 {
// src: PC_PDB_2019 0x14082c130

class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;               // 0x10
    unsigned char m_numShapeKeyBits;      // 0x12
    unsigned char m_dispatchType;         // 0x13
    float m_convexRadius;                 // 0x14
    unsigned __int64 m_userData;          // 0x18
    void* m_properties;                   // 0x20
};

class bhkCharacterController
{
public:
    char m_pad00[0x354];
    int eShapeType;                       // 0x354
    int eSizedShapeType;                  // 0x358
    hkRefPtr<hknpShape> spShapes[2];      // 0x360

    hknpShape* GetShape() const;
};

hknpShape* bhkCharacterController::GetShape() const
{
    return eShapeType < 2 ? spShapes[eShapeType] : hkRefPtr<hknpShape>(0);
}
}   // namespace f4m_14082c130

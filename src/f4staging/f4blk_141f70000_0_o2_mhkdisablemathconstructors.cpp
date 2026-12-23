// src/f4staging/f4blk_141f70000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f70e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f70e50 {
// src: Havok 2013.2 hkpCogWheelConstraintData.cpp:29 (body); PC_PDB_2019 0x141f70e50 (layouts); Havok 2014.1.0 hkVector4f.inl/hkVector4Util.inl (inlines, in prelude)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpCogWheelConstraintAtom;
class hkpCogWheelConstraintData;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
// havok/source/physics/constraint/atom/hkpconstraintatom.h:32  (size 0x2)
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:1301  (size 0x10)
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
    float m_cogWheelRadiusA;   // 0x4
    float m_cogWheelRadiusB;   // 0x8
    hkBool m_isScrew;   // 0xc
    char m_memOffsetToInitialAngleOffset;   // 0xd
    char m_memOffsetToPrevAngle;   // 0xe
    char m_memOffsetToRevolutionCounter;   // 0xf
};
// havok/source/physics/constraint/data/hkpconstraintdata.h:33  (size 0x18)
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:507  (size 0x90)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
// Havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h:28  (size 0xc0)
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    // Havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h:57  (size 0xa0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpCogWheelConstraintAtom m_cogWheels;   // 0x90
    };
    void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & rotationPivotA, hkVector4f const & rotationAxisA, float radiusA, hkVector4f const & rotationPivotB, hkVector4f const & rotationAxisB, float radiusB);   // the target
    hkpCogWheelConstraintData::Atoms m_atoms;   // 0x20
};



void hkpCogWheelConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & rotationPivotA, hkVector4f const & rotationAxisA, float radiusA, hkVector4f const & rotationPivotB, hkVector4f const & rotationAxisB, float radiusB)
{
    {
        hkVector4f baseA[3];
        hkVector4f baseB[3];

        baseA[0] = rotationAxisA;
        baseB[0] = rotationAxisB;
        hkVector4Util::calculatePerpendicularVector(baseA[0], baseA[1]);
        hkVector4Util::calculatePerpendicularVector(baseB[0], baseB[1]);
        baseA[1].normalize<3>();
        baseB[1].normalize<3>();
        baseA[2].setCross(baseA[0], baseA[1]);
        baseB[2].setCross(baseB[0], baseB[1]);

        hkVector4f* dstRotationA = &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0);
        hkVector4f* dstRotationB = &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0);
        hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), baseA, 3, dstRotationA);
        hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), baseB, 3, dstRotationB);
    }

    // Q14: Express _setTransformedInversePos via transposed rotation columns (loaded 2, 1, 0) and component-wise multiply-add.
    {
        hkVector4f t0; t0.setSub(rotationPivotA, bodyATransform.getTranslation());
        hkVector4f inv[3];
        inv[2] = bodyATransform.getRotation().getColumn<2>();
        inv[1] = bodyATransform.getRotation().getColumn<1>();
        inv[0] = bodyATransform.getRotation().getColumn<0>();
        hkVector4Util::transpose(inv[0], inv[1], inv[2]);
        hkVector4f r0; r0.setMul(inv[0], t0.getComponent<0>());
        hkVector4f r1; r1.setMul(inv[1], t0.getComponent<1>());
        hkVector4f r2; r2.setMul(inv[2], t0.getComponent<2>());
        hkVector4f out; out.setAdd(r0, r1); out.add(r2);
        m_atoms.m_transforms.m_transformA.setTranslation(out);
    }
    {
        hkVector4f t0; t0.setSub(rotationPivotB, bodyBTransform.getTranslation());
        hkVector4f inv[3];
        inv[2] = bodyBTransform.getRotation().getColumn<2>();
        inv[1] = bodyBTransform.getRotation().getColumn<1>();
        inv[0] = bodyBTransform.getRotation().getColumn<0>();
        hkVector4Util::transpose(inv[0], inv[1], inv[2]);
        hkVector4f r0; r0.setMul(inv[0], t0.getComponent<0>());
        hkVector4f r1; r1.setMul(inv[1], t0.getComponent<1>());
        hkVector4f r2; r2.setMul(inv[2], t0.getComponent<2>());
        hkVector4f out; out.setAdd(r0, r1); out.add(r2);
        m_atoms.m_transforms.m_transformB.setTranslation(out);
    }

    m_atoms.m_cogWheels.m_cogWheelRadiusA = radiusA;
    m_atoms.m_cogWheels.m_cogWheelRadiusB = radiusB;
}
}   // namespace f4m_141f70e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// src/f4staging/f4blk_1417b0000_f_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417bfbe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417bfbe0 {
// hkpConstraintDataUtils::getConstraintPivots  // src: PC_PDB_2019 0x1417bfbe0
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkError::messageWarning (src: PDB 1.10.155): the shared map has no name at this address
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// a .rdata string with no name in the shared map
extern const char DAT_142dc6d38[];
// a .rdata string with no name in the shared map
extern const char DAT_142dc6cc8[];

// src: PDB 1.10.155 (class, nested structs, enum, members, methods, parameter names, layouts, virtual slots)
class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: PDB 1.10.155 (struct, nested enums, member)
struct hkpConstraintAtom
{
    enum AtomType
    {
        TYPE_INVALID = 0,
        TYPE_BRIDGE = 1,
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_BALL_SOCKET = 5,
        TYPE_STIFF_SPRING = 6,
        TYPE_LIN = 7,
        TYPE_LIN_SOFT = 8,
        TYPE_LIN_LIMIT = 9,
        TYPE_LIN_FRICTION = 10,
        TYPE_LIN_MOTOR = 11,
        TYPE_2D_ANG = 12,
        TYPE_ANG = 13,
        TYPE_ANG_LIMIT = 14,
        TYPE_TWIST_LIMIT = 15,
        TYPE_CONE_LIMIT = 0x10,
        TYPE_ANG_FRICTION = 0x11,
        TYPE_ANG_MOTOR = 0x12,
        TYPE_RAGDOLL_MOTOR = 0x13,
        TYPE_PULLEY = 0x14,
        TYPE_RACK_AND_PINION = 0x15,
        TYPE_COG_WHEEL = 0x16,
        TYPE_SETUP_STABILIZATION = 0x17,
        TYPE_3D_ANG = 0x18,
        TYPE_DEFORMABLE_3D_LIN = 0x19,
        TYPE_DEFORMABLE_3D_ANG = 0x1a,
        TYPE_OVERWRITE_PIVOT = 0x1b,
        TYPE_WHEEL_FRICTION = 0x1c,
        TYPE_CONTACT = 0x1d,
        FIRST_MODIFIER_TYPE = 0x1e,
        TYPE_MODIFIER_SOFT_CONTACT = 0x1e,
        TYPE_MODIFIER_MASS_CHANGER = 0x1f,
        TYPE_MODIFIER_VISCOUS_SURFACE = 0x20,
        TYPE_MODIFIER_MOVING_SURFACE = 0x21,
        TYPE_MODIFIER_IGNORE_CONSTRAINT = 0x22,
        TYPE_MODIFIER_CENTER_OF_MASS_CHANGER = 0x23,
        LAST_MODIFIER_TYPE = 0x23,
        TYPE_MAX = 0x24,
    };

    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    hkEnum<AtomType, unsigned short> m_type;
};

// src: PDB 1.10.155 (struct, base, members)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    unsigned char unknown002[0xe];
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

// src: PDB 1.10.155 (struct, base, members)
struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    unsigned char unknown002[0xe];
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: PDB 1.10.155 (class, nested structs, enum, members, methods, parameter names, layouts, virtual slots)
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_POINTTOPATH = 3,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_GENERIC = 10,
        CONSTRAINT_TYPE_CONTACT = 11,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_ROTATIONAL = 0x10,
        CONSTRAINT_TYPE_HINGE_LIMITS = 0x12,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 0x13,
        CONSTRAINT_TYPE_CUSTOM = 0x14,
        CONSTRAINT_TYPE_RACK_AND_PINION = 0x15,
        CONSTRAINT_TYPE_COG_WHEEL = 0x16,
        CONSTRAINT_TYPE_FIXED = 0x17,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 0x18,
        CONSTRAINT_TYPE_LINEAR_SLACK = 0x19,
        BEGIN_CONSTRAINT_CHAIN_TYPES = 0x64,
        CONSTRAINT_TYPE_STIFF_SPRING_CHAIN = 0x64,
        CONSTRAINT_TYPE_BALL_SOCKET_CHAIN = 0x65,
        CONSTRAINT_TYPE_POWERED_CHAIN = 0x66,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);
    virtual void setMaximumAngularImpulse(float maxAngularImpulse);
    virtual void setBreachImpulse(float breachImpulse);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIdx);
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const float inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(float& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: PDB 1.10.155 (classes, nested Atoms structs, members and layouts; atoms past the first are gaps by offset)
class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
        unsigned char unknown030[0x20];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x30];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0xc0];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x30];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0x80];
    };
    Atoms m_atoms;
};

// src: PDB 1.10.155 (class, nested Atoms struct, member)
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        unsigned char unknown090[0xf0];
    };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    hkResult getConstraintPivots(const hkpConstraintData* data, hkVector4f& pivotInAOut, hkVector4f& pivotInBOut);
}

// src: PC_PDB_2019 0x1417bfbe0
hkResult hkpConstraintDataUtils::getConstraintPivots(const hkpConstraintData* data, hkVector4f& pivotInAOut, hkVector4f& pivotInBOut)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        {
            const hkpBallAndSocketConstraintData* ballData = static_cast<const hkpBallAndSocketConstraintData*>(data);
            pivotInAOut = ballData->m_atoms.m_pivots.m_translationA;
            pivotInBOut = ballData->m_atoms.m_pivots.m_translationB;
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        {
            const hkpFixedConstraintData* fixedData = static_cast<const hkpFixedConstraintData*>(data);
            pivotInAOut = fixedData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = fixedData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        {
            const hkpDeformableFixedConstraintData* deformableData = static_cast<const hkpDeformableFixedConstraintData*>(data);
            pivotInAOut = deformableData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = deformableData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        {
            const hkpHingeConstraintData* hingeData = static_cast<const hkpHingeConstraintData*>(data);
            pivotInAOut = hingeData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = hingeData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        {
            const hkpLimitedHingeConstraintData* limitedHingeData = static_cast<const hkpLimitedHingeConstraintData*>(data);
            pivotInAOut = limitedHingeData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = limitedHingeData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            const hkpRagdollConstraintData* ragdollData = static_cast<const hkpRagdollConstraintData*>(data);
            pivotInAOut = ragdollData->m_atoms.m_transforms.m_transformA.getTranslation();
            pivotInBOut = ragdollData->m_atoms.m_transforms.m_transformB.getTranslation();
            break;
        }

        default:
        {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << DAT_142dc6d38;
                FUN_1416ddfb0(0xabbabf3b, assertBuf, DAT_142dc6cc8, 185);
            }
            pivotInAOut.setZero();
            pivotInBOut.setZero();
            return HK_FAILURE;
        }
    }

    return HK_SUCCESS;
}
}   // namespace f4m_1417bfbe0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

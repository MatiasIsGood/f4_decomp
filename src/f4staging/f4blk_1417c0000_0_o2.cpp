// src/f4staging/f4blk_1417c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1417c05a0
namespace f4m_1417c05a0 {
struct hkpConstraintRuntime;
// src: Havok (hkpSolverResults; each constraint runtime starts with an array of them)
class hkpSolverResults
{
public:
    float m_impulseApplied;
    float m_internalSolverData;
};

// src: Havok (hkpConstraintData::ConstraintType, the values used here)
class hkpConstraintData
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c05a0
hkVector4f getLargestLinearImpulse(hkpConstraintData::ConstraintType constraintType,
    const hkpConstraintRuntime* runtimeIn, const hkQTransform& transformA,
    const hkQTransform& transformB)
{
    hkVector4f impulse;
    impulse.setZero();
    if (!runtimeIn)
        return impulse;

    const hkpSolverResults* results = reinterpret_cast<const hkpSolverResults*>(runtimeIn);
    switch (constraintType)
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
    {
        impulse.set(results[0].m_impulseApplied, results[1].m_impulseApplied, results[2].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
    {
        // Q14: this case rotates a separate local; the others rotate the result in place (the game has a separate
        // code block for this case only)
        hkVector4f localImpulse;
        localImpulse.set(results[0].m_impulseApplied, results[1].m_impulseApplied, results[2].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), localImpulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
    {
        impulse.set(results[2].m_impulseApplied, results[3].m_impulseApplied, results[4].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
    {
        impulse.set(results[7].m_impulseApplied, results[8].m_impulseApplied, results[9].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        impulse.set(results[15].m_impulseApplied, results[16].m_impulseApplied, results[17].m_impulseApplied, 0.0f);
        impulse._setRotatedDir(transformA.getRotation(), impulse);
        break;
    }
    }
    return impulse;
}
}
}   // namespace f4m_1417c05a0

// @f4 0x1417c0720
namespace f4m_1417c0720 {
class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;
};
namespace hkpConstraintDataUtils { int FUN_1417c0720(const hkpConstraintData* dataIn); }
// src: PC_PDB_2019 0x1417c0720
int hkpConstraintDataUtils::FUN_1417c0720(const hkpConstraintData* dataIn)
{
    switch (dataIn->getType())
    {
    case 0: return 0x18;
    case 9: case 23: case 24: return 0x30;
    case 1: return 0x28;
    case 2: return 0x60;
    case 7: return 0xb0;
    case 18: case 19: return 0x1c;
    case 6: return 0x58;
    case 8: case 14: case 15: return 8;
    case 3: return 0x44;
    default: return 0;
    }
}
}   // namespace f4m_1417c0720

// @f4 0x1417c0820
namespace f4m_1417c0820 {
class hkBool
{
public:
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
	char m_bool;
};

class hkpConstraintData
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int getType() const;  // 20
};

class hkpConstraintDataUtils
{
public:
	static hkBool constraintSupportsPivotGetSet(const hkpConstraintData* data);
};

// src: PC_PDB_2019 0x1417c0820
hkBool hkpConstraintDataUtils::constraintSupportsPivotGetSet(const hkpConstraintData* data)
{
	switch (data->getType()) {
	case 0:
	case 1:
	case 2:
	case 6:
	case 7:
	case 8:
	case 9:
	case 12:
	case 13:
	case 14:
	case 15:
	case 23:
	case 24:
		return true;
	default:
		return false;
	}
}
}   // namespace f4m_1417c0820

// @f4 0x1417c08a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417c08a0 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
struct hkpConstraintRuntime;
class hkpSolverResults;

class hkpConstraintData : public hkReferencedObject {
public:
    enum ConstraintType {
        CONSTRAINT_TYPE_BALLANDSOCKET = 0,
        CONSTRAINT_TYPE_HINGE = 1,
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7,
        CONSTRAINT_TYPE_STIFFSPRING = 8,
        CONSTRAINT_TYPE_WHEEL = 9,
        CONSTRAINT_TYPE_BREAKABLE = 12,
        CONSTRAINT_TYPE_MALLEABLE = 13,
        CONSTRAINT_TYPE_POINTTOPLANE = 14,
        CONSTRAINT_TYPE_PULLEY = 15,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo&) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setBreachImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBodyToNotify(int);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual float getInertiaStabilizationFactor() const;
    virtual unsigned char getNotifiedBodyIndex() const;
    virtual void setInertiaStabilizationFactor(float);
    virtual void setSolvingMethod(int);
    virtual int getSolvingMethod() const;
    virtual void getRuntimeInfo(hkBool, RuntimeInfo&) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void removeInstance(hkpConstraintRuntime*, int) const;
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

protected:
    hkUlong m_userData;
};

class hkpWrappedConstraintData : public hkpConstraintData {
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
};

struct hkpConstraintAtom { hkUint16 m_type; };

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom {
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom {
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; } m_atoms;
};
class hkpStiffSpringConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; } m_atoms;
};
class hkpPulleyConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; } m_atoms;
};
class hkpHingeConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpWheelConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; } m_atoms;
};
class hkpPointToPlaneConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpFixedConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};
class hkpDeformableFixedConstraintData : public hkpConstraintData {
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; } m_atoms;
};

namespace hkpConstraintDataUtils {
// src: PC_PDB_2019 0x1417c08a0
const hkVector4f& getPivotA(const hkpConstraintData* data)
{
    switch (data->getType()) {
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotA(static_cast<const hkpWrappedConstraintData*>(data)->getWrappedConstraintData());
    default:
        return hkVector4f::getZero();
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        return static_cast<const hkpBallAndSocketConstraintData*>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
        return static_cast<const hkpStiffSpringConstraintData*>(data)->m_atoms.m_pivots.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<const hkpPulleyConstraintData*>(data)->m_atoms.m_translations.m_translationA;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<const hkpHingeConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        return static_cast<const hkpLimitedHingeConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<const hkpPrismaticConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<const hkpRagdollConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<const hkpWheelConstraintData*>(data)->m_atoms.m_suspensionBase.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
        return static_cast<const hkpPointToPlaneConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        return static_cast<const hkpFixedConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        return static_cast<const hkpDeformableFixedConstraintData*>(data)->m_atoms.m_transforms.m_transformA.getTranslation();
    }
}
}
}   // namespace f4m_1417c08a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417c0990
namespace f4m_1417c0990 {
class hkClass;
class hkBool;
class hkpSolverResults;
struct hkpConstraintRuntime;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    const hkVector4f& getTranslation() const { return m_translation; }

    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// Shared zero vector returned when a constraint has no pivot.
extern const hkVector4f DAT_143828470;

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    // src: reasoned name
    virtual const hkClass* getClassType() const;

protected:
    virtual void deleteThisReferencedObject() const;

public:
    uint16_t m_memSizeAndFlags; // src: reasoned name
    int16_t m_referenceCount;   // src: reasoned name
};

class hkpConstraintData : public hkReferencedObject
{
public:
    // src: reasoned name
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
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& info) const;
    virtual hkBool isValid() const;
    virtual void setBreachImpulse(float impulse);
    virtual void setMaximumAngularImpulse(float impulse);
    virtual void setBodyToNotify(int bodyIdx);
    virtual float getMaximumLinearImpulse() const;
    virtual void Unk58(); // src: reasoned name
    virtual void Unk60(); // src: reasoned name
    virtual void Unk68(); // src: reasoned name
    virtual uint8_t getNotifiedBodyIndex() const;
    virtual void Unk78(); // src: reasoned name
    virtual void Unk80(); // src: reasoned name
    virtual void Unk88(); // src: reasoned name
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void UnkA8(); // src: reasoned name
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void UnkB8(); // src: reasoned name

    uint64_t m_userData; // src: reasoned name
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    // src: reasoned name
    virtual const hkpConstraintData* getWrappedConstraintData() const;

    hkpConstraintData* m_constraintData; // src: reasoned name
};

struct hkpConstraintAtom
{
    uint16_t m_type; // src: reasoned name
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// Constraints whose pivots are plain translations.
class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
    };

    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_pivots;
    };

    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom m_translations;
    };

    Atoms m_atoms;
};

// Constraints whose pivots are full transforms.
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_suspensionBase;
    };

    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    };

    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    const hkVector4f& getPivotB(const hkpConstraintData* constraintData);
}

// Returns the pivot of the constraint in the space of body B.
// src: PC_PDB_2019 0x1417c0990
const hkVector4f& hkpConstraintDataUtils::getPivotB(const hkpConstraintData* constraintData)
{
    switch (constraintData->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
        return static_cast<const hkpBallAndSocketConstraintData*>(constraintData)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
        return static_cast<const hkpHingeConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
        return static_cast<const hkpLimitedHingeConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
        return static_cast<const hkpPrismaticConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        return static_cast<const hkpRagdollConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
        return static_cast<const hkpStiffSpringConstraintData*>(constraintData)->m_atoms.m_pivots.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:
        return static_cast<const hkpWheelConstraintData*>(constraintData)->m_atoms.m_suspensionBase.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
    case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        return getPivotB(static_cast<const hkpWrappedConstraintData*>(constraintData)->getWrappedConstraintData());
    case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
        return static_cast<const hkpPointToPlaneConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:
        return static_cast<const hkpPulleyConstraintData*>(constraintData)->m_atoms.m_translations.m_translationB;
    case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
        return static_cast<const hkpFixedConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED:
        return static_cast<const hkpDeformableFixedConstraintData*>(constraintData)->m_atoms.m_transforms.m_transformB.getTranslation();
    default:
        return DAT_143828470;
    }
}
}   // namespace f4m_1417c0990

// @f4 0x1417c0a80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0a80 {
// hkpConstraintDataUtils::getPivot  // src: PC_PDB_2019 0x1417c0a80
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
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
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    const hkVector4f& getPivot(const hkpConstraintData* data, int pivotIndex);
}

// Returns the pivot of body index (0 = A, 1 = B) in the constraint's local frames, or zero for constraint types
// without a pivot (the SDK also warns about those in debug builds).
const hkVector4f& hkpConstraintDataUtils::getPivot(const hkpConstraintData* data, int pivotIndex)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { const hkpBallAndSocketConstraintData* d = static_cast<const hkpBallAndSocketConstraintData*>(data); return (&d->m_atoms.m_pivots.m_translationA)[pivotIndex]; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { const hkpFixedConstraintData* d = static_cast<const hkpFixedConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { const hkpDeformableFixedConstraintData* d = static_cast<const hkpDeformableFixedConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { const hkpHingeConstraintData* d = static_cast<const hkpHingeConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { const hkpLimitedHingeConstraintData* d = static_cast<const hkpLimitedHingeConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { const hkpPrismaticConstraintData* d = static_cast<const hkpPrismaticConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:          { const hkpRagdollConstraintData* d = static_cast<const hkpRagdollConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { const hkpStiffSpringConstraintData* d = static_cast<const hkpStiffSpringConstraintData*>(data); return (&d->m_atoms.m_pivots.m_translationA)[pivotIndex]; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { const hkpWheelConstraintData* d = static_cast<const hkpWheelConstraintData*>(data); return (&d->m_atoms.m_suspensionBase.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { const hkpPointToPlaneConstraintData* d = static_cast<const hkpPointToPlaneConstraintData*>(data); return (&d->m_atoms.m_transforms.m_transformA)[pivotIndex].getTranslation(); }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { const hkpPulleyConstraintData* d = static_cast<const hkpPulleyConstraintData*>(data); return (&d->m_atoms.m_translations.m_translationA)[pivotIndex]; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            return getPivot(static_cast<const hkpWrappedConstraintData*>(data)->getWrappedConstraintData(), pivotIndex);
        }

        default:
        {
            return hkVector4f::getZero();
        }
    }
}
}   // namespace f4m_1417c0a80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0ba0 {
// hkpConstraintDataUtils::setPivot  // src: PC_PDB_2019 0x1417c0ba0
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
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
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    void setPivot(hkpConstraintData* data, const hkVector4f& pivot, int index);
}

// Sets the pivot of body index (0 = A, 1 = B) in the constraint's local frames. Constraint types without a pivot are
// left as they are (the SDK warns about them in debug builds).
void hkpConstraintDataUtils::setPivot(hkpConstraintData* data, const hkVector4f& pivot, int index)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { hkpHingeConstraintData* d = static_cast<hkpHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { hkpLimitedHingeConstraintData* d = static_cast<hkpLimitedHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { hkpPrismaticConstraintData* d = static_cast<hkpPrismaticConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:          { hkpRagdollConstraintData* d = static_cast<hkpRagdollConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { hkpWheelConstraintData* d = static_cast<hkpWheelConstraintData*>(data); (&d->m_atoms.m_suspensionBase.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { hkpPointToPlaneConstraintData* d = static_cast<hkpPointToPlaneConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { hkpPulleyConstraintData* d = static_cast<hkpPulleyConstraintData*>(data); (&d->m_atoms.m_translations.m_translationA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { hkpBallAndSocketConstraintData* d = static_cast<hkpBallAndSocketConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { hkpFixedConstraintData* d = static_cast<hkpFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { hkpDeformableFixedConstraintData* d = static_cast<hkpDeformableFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index].setTranslation(pivot); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { hkpStiffSpringConstraintData* d = static_cast<hkpStiffSpringConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot; break; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            setPivot(static_cast<hkpWrappedConstraintData*>(data)->accessWrappedConstraintData(), pivot, index);
            break;
        }
    }
}
}   // namespace f4m_1417c0ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417c0ca0 {
// hkpConstraintDataUtils::setPivotTransform  // src: PC_PDB_2019 0x1417c0ca0
// Written after the Havok 2014.1.0 SDK headers (Physics/Constraint/Data/hkpConstraintData.h, the constraint data
// classes' headers in Physics/Constraint/Data, Physics/Constraint/Atom/hkpConstraintAtom.h).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (private stand-ins until include/ has them)
struct hkpConstraintAtom
{
    enum SolvingMethod
    {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1,
    };

    uint8_t unknown000[0x2];
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkVector4f m_translationA;
    hkVector4f m_translationB;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/hkpConstraintData.h (private stand-in until include/ has it)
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
        CONSTRAINT_TYPE_ROTATIONAL = 16,
        CONSTRAINT_TYPE_HINGE_LIMITS = 18,
        CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
        CONSTRAINT_TYPE_CUSTOM = 20,
        CONSTRAINT_TYPE_RACK_AND_PINION = 21,
        CONSTRAINT_TYPE_COG_WHEEL = 22,
        CONSTRAINT_TYPE_FIXED = 23,
        CONSTRAINT_TYPE_DEFORMABLE_FIXED = 24,
        CONSTRAINT_TYPE_LINEAR_SLACK = 25,
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual ~hkpConstraintData();
    virtual int getType() const = 0;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const = 0;
    virtual hkBool isValid() const = 0;
    virtual void setMaximumLinearImpulse(hkReal maxLinearImpulse);
    virtual void setMaximumAngularImpulse(hkReal maxAngularImpulse);
    virtual void setBreachImpulse(hkReal breachImpulse);
    virtual hkReal getMaximumLinearImpulse() const;
    virtual hkReal getMaximumAngularImpulse() const;
    virtual hkReal getBreachImpulse() const;
    virtual void setBodyToNotify(int bodyIndex);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod method);
    virtual hkResult setInertiaStabilizationFactor(const hkReal inertiaStabilizationFactor);
    virtual hkResult getInertiaStabilizationFactor(hkReal& inertiaStabilizationFactorOut) const;
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const = 0;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime* runtime) const;
    virtual void addInstance(hkpConstraintRuntime* runtime, int sizeOfRuntime) const;
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn& in, const hkpConstraintQueryOut& out);

    hkUlong m_userData;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Data/Wrapper/hkpWrappedConstraintData.h (private stand-in)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual const hkpConstraintData* getWrappedConstraintData() const;
    virtual hkpConstraintData* accessWrappedConstraintData();
};

// src: Havok 2014.1.0 SDK, the headers of these constraint data classes (private stand-ins holding the first atom of
// each class's Atoms, the one this file uses): Physics/Constraint/Data/Hinge/hkpHingeConstraintData.h,
// Physics/Constraint/Data/LimitedHinge/hkpLimitedHingeConstraintData.h,
// Physics/Constraint/Data/Prismatic/hkpPrismaticConstraintData.h, Physics/Constraint/Data/Ragdoll/hkpRagdollConstraintData.h,
// Physics/Constraint/Data/Wheel/hkpWheelConstraintData.h,
// Physics/Constraint/Data/PointToPlane/hkpPointToPlaneConstraintData.h, Physics/Constraint/Data/Pulley/hkpPulleyConstraintData.h,
// Physics/Constraint/Data/BallAndSocket/hkpBallAndSocketConstraintData.h, Physics/Constraint/Data/Fixed/hkpFixedConstraintData.h,
// Physics/Constraint/Data/DeformableFixed/hkpDeformableFixedConstraintData.h,
// Physics/Constraint/Data/StiffSpring/hkpStiffSpringConstraintData.h
class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_suspensionBase; };
    Atoms m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_translations; };
    Atoms m_atoms;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTransformsConstraintAtom m_transforms; };
    Atoms m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms { hkpSetLocalTranslationsConstraintAtom m_pivots; };
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
    void setPivotTransform(hkpConstraintData* data, const hkTransformf& pivot, int index);
}

// Sets the local frame of body index (0 = A, 1 = B) of the constraint; constraint types that only keep pivot points
// take the frame's translation. Constraint types without a pivot are left as they are (the SDK warns about them in
// debug builds).
void hkpConstraintDataUtils::setPivotTransform(hkpConstraintData* data, const hkTransformf& pivot, int index)
{
    switch (data->getType())
    {
        case hkpConstraintData::CONSTRAINT_TYPE_HINGE:            { hkpHingeConstraintData* d = static_cast<hkpHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:     { hkpLimitedHingeConstraintData* d = static_cast<hkpLimitedHingeConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:        { hkpPrismaticConstraintData* d = static_cast<hkpPrismaticConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
        {
            hkpRagdollConstraintData* d = static_cast<hkpRagdollConstraintData*>(data);
            (&d->m_atoms.m_transforms.m_transformA)[index] = pivot;
            break;
        }
        case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:     { hkpPointToPlaneConstraintData* d = static_cast<hkpPointToPlaneConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_WHEEL:            { hkpWheelConstraintData* d = static_cast<hkpWheelConstraintData*>(data); (&d->m_atoms.m_suspensionBase.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_FIXED:            { hkpFixedConstraintData* d = static_cast<hkpFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_DEFORMABLE_FIXED: { hkpDeformableFixedConstraintData* d = static_cast<hkpDeformableFixedConstraintData*>(data); (&d->m_atoms.m_transforms.m_transformA)[index] = pivot; break; }
        case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:    { hkpBallAndSocketConstraintData* d = static_cast<hkpBallAndSocketConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot.getTranslation(); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:      { hkpStiffSpringConstraintData* d = static_cast<hkpStiffSpringConstraintData*>(data); (&d->m_atoms.m_pivots.m_translationA)[index] = pivot.getTranslation(); break; }
        case hkpConstraintData::CONSTRAINT_TYPE_PULLEY:           { hkpPulleyConstraintData* d = static_cast<hkpPulleyConstraintData*>(data); (&d->m_atoms.m_translations.m_translationA)[index] = pivot.getTranslation(); break; }

        case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
        case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
        {
            setPivotTransform(static_cast<hkpWrappedConstraintData*>(data)->accessWrappedConstraintData(), pivot, index);
            break;
        }
    }
}
}   // namespace f4m_1417c0ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417c0dc0
namespace f4m_1417c0dc0 {
struct hkpConstraintAtom
{
    enum SolvingMethod;
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : hkpConstraintAtom
{
    hkTransformf frameA;
    hkTransformf frameB;
};

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom
{
    hkVector4f pivotA;
    hkVector4f pivotB;
};

struct hkpConstraintRuntime;
class hkpSolverResults;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        kBallAndSocket = 0,
        kHinge = 1,
        kLimitedHinge = 2,
        kPrismatic = 6,
        kRagdoll = 7,
        kStiffSpring = 8,
        kWheel = 9,
        kBreakable = 12,
        kMalleable = 13,
        kPointToPlane = 14,
        kPulley = 15,
        kFixed = 23,
        kDeformableFixed = 24
    };

    struct ConstraintInfo;
    struct RuntimeInfo;

    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo&) const;
    virtual hkBool isValid() const;
    virtual void setMaximumLinearImpulse(float);
    virtual void setMaximumAngularImpulse(float);
    virtual void setBreachImpulse(float);
    virtual float getMaximumLinearImpulse() const;
    virtual float getMaximumAngularImpulse() const;
    virtual float getBreachImpulse() const;
    virtual void setBodyToNotify(int);
    virtual hkUint8 getNotifiedBodyIndex() const;
    virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
    virtual hkResult setInertiaStabilizationFactor(float);
    virtual hkResult getInertiaStabilizationFactor(float&) const;
    virtual void getRuntimeInfo(hkBool, RuntimeInfo&) const;
    virtual hkpSolverResults* getSolverResults(hkpConstraintRuntime*) const;
    virtual void addInstance(hkpConstraintRuntime*, int) const;
    virtual void buildJacobian(const hkpConstraintQueryIn&, hkpConstraintQueryOut&);
    virtual hkBool isBuildJacobianCallbackRequired() const;
    virtual void buildJacobianCallback(const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

    hkUlong m_userData;
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* GetWrappedConstraintData() const;  // name inferred from SetWrappedConstraintData
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpPulleyConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTranslationsConstraintAtom pivotAtom;
    } m_atoms;
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

class hkpDeformableFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
    } m_atoms;
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c0dc0
void getPivotTransform(const hkpConstraintData* data, int index, hkTransformf& pivot)
{
    pivot.setIdentity();
    switch (data->getType())
    {
    case hkpConstraintData::kHinge:
    {
        const hkpHingeConstraintData* source = static_cast<const hkpHingeConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kLimitedHinge:
    {
        const hkpLimitedHingeConstraintData* source = static_cast<const hkpLimitedHingeConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kPrismatic:
    {
        const hkpPrismaticConstraintData* source = static_cast<const hkpPrismaticConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kRagdoll:
    {
        const hkpRagdollConstraintData* source = static_cast<const hkpRagdollConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kWheel:
    {
        const hkpWheelConstraintData* source = static_cast<const hkpWheelConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kPointToPlane:
    {
        const hkpPointToPlaneConstraintData* source = static_cast<const hkpPointToPlaneConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kFixed:
    {
        const hkpFixedConstraintData* source = static_cast<const hkpFixedConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kDeformableFixed:
    {
        const hkpDeformableFixedConstraintData* source = static_cast<const hkpDeformableFixedConstraintData*>(data);
        pivot = (&source->m_atoms.m_transforms.frameA)[index];
        break;
    }
    case hkpConstraintData::kBallAndSocket:
    {
        const hkpBallAndSocketConstraintData* source = static_cast<const hkpBallAndSocketConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kStiffSpring:
    {
        const hkpStiffSpringConstraintData* source = static_cast<const hkpStiffSpringConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kPulley:
    {
        const hkpPulleyConstraintData* source = static_cast<const hkpPulleyConstraintData*>(data);
        pivot.setTranslation((&source->m_atoms.pivotAtom.pivotA)[index]);
        break;
    }
    case hkpConstraintData::kBreakable:
    case hkpConstraintData::kMalleable:
        getPivotTransform(static_cast<const hkpWrappedConstraintData*>(data)->GetWrappedConstraintData(), index, pivot);
        break;
    }
}
}
}   // namespace f4m_1417c0dc0

// @f4 0x1417c0f50
namespace f4m_1417c0f50 {
// src: reasoned layout from the motor clone call.
class hkpConstraintMotor : public hkReferencedObject
{
public:
    virtual hkpConstraintMotor* clone() const;
};

// src: PC_PDB_2019 0x1417c0f50
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType
    {
        CONSTRAINT_TYPE_LIMITEDHINGE = 2,
        CONSTRAINT_TYPE_PRISMATIC = 6,
        CONSTRAINT_TYPE_RAGDOLL = 7
    };

    virtual int getType() const;
    hkUlong m_userData;
};

// src: reasoned constraint atom layouts.
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};

struct __declspec(align(16)) hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkBool m_enabled;
    hkReal m_maxLinImpulse;
    hkReal m_maxAngImpulse;
    hkReal m_maxAngle;
};

struct __declspec(align(16)) hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];  // One motor per angular axis.
};

struct __declspec(align(16)) hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_firstFrictionAxis;
    hkUint8 m_numFrictionAxes;
    hkReal m_maxFrictionTorque;
};

struct __declspec(align(16)) hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_twistAxis;
    hkUint8 m_refAxis;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_twistAxisInA;
    hkUint8 m_refAxisInB;
    hkUint8 m_angleMeasurementMode;
    hkUint8 m_memOffsetToAngleOffset;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct __declspec(align(16)) hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_solvingMethod;
    hkUint8 m_bodiesToNotify;
    hkUFloat8 m_velocityStabilizationFactor;
    hkBool m_enableLinearImpulseLimit;
    __declspec(align(16)) hkReal m_breachImpulse;
    hkReal m_inertiaStabilizationFactor;
};

struct __declspec(align(16)) hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetPositionOffset;
    hkReal m_targetPosition;
    hkpConstraintMotor* m_motor;
};

struct __declspec(align(16)) hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_frictionAxis;
    hkReal m_maxFrictionForce;
};

struct __declspec(align(16)) hkpAngConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_firstConstrainedAxis;
    hkUint8 m_numConstrainedAxes;
};

struct __declspec(align(16)) hkpLinConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_axisIndex;
};

struct __declspec(align(16)) hkpLinLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_axisIndex;
    hkReal m_min;
    hkReal m_max;
};

struct __declspec(align(16)) hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
    hkBool m_isEnabled;
    hkUint8 m_motorAxis;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAngleOffset;
    hkInt16 m_correspondingAngLimitSolverResultOffset;
    hkReal m_targetAngle;
    hkpConstraintMotor* m_motor;
};

struct __declspec(align(16)) hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_isEnabled;
    hkUint8 m_limitAxis;
    hkReal m_minAngle;
    hkReal m_maxAngle;
    hkReal m_angularLimitsTauFactor;
};

struct __declspec(align(16)) hkp2dAngConstraintAtom : public hkpConstraintAtom
{
    hkUint8 m_freeRotationAxis;
};

// src: PC_PDB_2019 0x14192fa20
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit;
        hkpConeLimitConstraintAtom m_planesLimit;
        hkpBallSocketConstraintAtom m_ballSocket;
        Atoms& operator=(const Atoms& other);
    };

    hkpRagdollConstraintData() throw();
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192f020
class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpLinMotorConstraintAtom m_motor;
        hkpLinFrictionConstraintAtom m_friction;
        hkpAngConstraintAtom m_ang;
        hkpLinConstraintAtom m_lin0;
        hkpLinConstraintAtom m_lin1;
        hkpLinLimitConstraintAtom m_linLimit;
        Atoms& operator=(const Atoms& other);
    };

    hkpPrismaticConstraintData() throw();
    Atoms m_atoms;
};

// src: PC_PDB_2019 0x14192a700
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkpSetupStabilizationAtom m_setupStabilization;
        hkpAngMotorConstraintAtom m_angMotor;
        hkpAngFrictionConstraintAtom m_angFriction;
        hkpAngLimitConstraintAtom m_angLimit;
        hkp2dAngConstraintAtom m_2dAng;
        hkpBallSocketConstraintAtom m_ballSocket;
        Atoms& operator=(const Atoms& other);
    };

    hkpLimitedHingeConstraintData() throw();
    Atoms m_atoms;
};

namespace hkpConstraintDataUtils
{
// src: PC_PDB_2019 0x1417c0f50
hkpConstraintData* cloneIfCanHaveMotors(const hkpConstraintData* data)
{
    switch (data->getType())
    {
    case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
    {
        const hkpRagdollConstraintData* source = static_cast<const hkpRagdollConstraintData*>(data);
        hkpRagdollConstraintData* result = new hkpRagdollConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        for (int axis = 0; axis < 3; ++axis)
        {
            hkpConstraintMotor*& motor = result->m_atoms.m_ragdollMotors.m_motors[axis];
            if (motor)
                motor = motor->clone();
        }
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
    {
        const hkpPrismaticConstraintData* source = static_cast<const hkpPrismaticConstraintData*>(data);
        hkpPrismaticConstraintData* result = new hkpPrismaticConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        hkpConstraintMotor*& motor = result->m_atoms.m_motor.m_motor;
        if (motor)
            motor = motor->clone();
        return result;
    }
    case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
    {
        const hkpLimitedHingeConstraintData* source = static_cast<const hkpLimitedHingeConstraintData*>(data);
        hkpLimitedHingeConstraintData* result = new hkpLimitedHingeConstraintData;
        result->m_atoms = source->m_atoms;
        result->m_userData = source->m_userData;
        hkpConstraintMotor*& motor = result->m_atoms.m_angMotor.m_motor;
        if (motor)
            motor = motor->clone();
        return result;
    }
    default:
        return 0;
    }
}
}
}   // namespace f4m_1417c0f50

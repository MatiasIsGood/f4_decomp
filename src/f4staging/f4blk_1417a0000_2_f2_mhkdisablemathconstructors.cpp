// src/f4staging/f4blk_1417a0000_2_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1417a2080
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a2080 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct ConstraintIdDiscriminant {};
typedef hkHandle<hkUint32, 0xffffffff, ConstraintIdDiscriminant> ConstraintId;
struct ImmediateIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, ImmediateIdDiscriminant> ImmediateId;

namespace hkBlockStreamBase {
struct Block { unsigned char m_header[32]; unsigned char m_data[4064]; };
class Range { public: Block* m_startBlock; unsigned short m_startByteLocation; unsigned short m_startBlockNumElements; int m_numElements; };
class LinkedRange : public Range { public: LinkedRange* m_next; void* m_linkData; };
class Reader {
public:
    void setToRange(const Range*);
protected:
    const void* advanceToNewBlock();
public:
    const Block* m_currentBlock;
    const unsigned char* m_currentByteLocation;
    int m_numElementsToRead;
    int m_numElementsToReadInThisBlock;
    const unsigned char* advance(int size) {
        if (--m_numElementsToReadInThisBlock > 0) {
            const unsigned char* next = m_currentByteLocation + size;
            m_currentByteLocation = next;
            return next;
        }
        return static_cast<const unsigned char*>(advanceToNewBlock());
    }
};
class Writer {
protected:
    void* allocateAndAccessNewBlock();
public:
    void* m_stream;
    Block* m_currentBlock;
    int m_currentByteLocation;
    int m_numElementsInBlock;
    void* reserve(int size) {
        void* result;
        if (m_currentByteLocation + size <= 4064) result = m_currentBlock->m_data + m_currentByteLocation;
        else result = allocateAndAccessNewBlock();
        m_currentByteLocation += size;
        ++m_numElementsInBlock;
        return result;
    }
};
}

class hknpCsJacAndTempsRange : public hkBlockStreamBase::Range { unsigned char m_additionalRangeData[48]; };
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange {};
class hknpSolverSumVelocity {
public:
    float m_linearVelocity[3]; float m_angularVelocity[3];
    unsigned int m_originalMotionId; unsigned short m_motionPropertiesId; hkHalf m_angularSpeedLimit;
};
class hknpSolverVelocity {
public:
    hkVector4f m_velocity[2];
};
static_assert(sizeof(hknpSolverVelocity) == 32, "solver velocity size");
class hknpSimulationThreadContext;
struct ConstraintExport { ConstraintId m_constraintId; ImmediateId m_immediateId; };
class hknpModifier {
public:
    virtual ~hknpModifier();
    virtual void unknown1(); virtual void unknown2(); virtual void unknown3(); virtual void unknown4();
    virtual void unknown5(); virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual void onConstraintExport(const hknpSimulationThreadContext*, const ConstraintExport*, void*);
};
struct ModifierEntry { unsigned int m_functions; unsigned int m_reserved; hknpModifier* m_modifier; };
class hknpModifierManager {
public:
    unsigned char m_internalDispatchState[0x330];
    unsigned int m_enabledFunctions; int m_numModifiers; ModifierEntry m_modifiers[1];
};
class hkBlockStreamCommandWriter { public: void* m_prefix0; void* m_prefix8; hkBlockStreamBase::Writer m_writer; };
struct __declspec(align(16)) hknpInplaceTriangleShape { unsigned char m_opaqueShapeStorage[240]; };
struct __declspec(align(16)) OpaqueCommandBlockStream { unsigned char m_opaqueStreamStorage[256]; };
// hkPadSpu stores the corresponding pointer directly on PC.
class hknpSimulationThreadContext {
public:
    void* m_world; const void* m_qualities; unsigned int m_numQualities;
    const void* m_materials; unsigned int m_numMaterials; const void* m_motionProperties;
    hknpModifierManager* m_modifierManager; const void* m_shapeTagCodec; int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0, m_triangleShapePrototype1;
    void* m_triangleShapePrototypes[2]; void* m_deactivationData; void* m_solverStepInfo;
    void* m_deactivationStepInfo; void* m_cellIdxToGlobalSolverId; void* m_spaceSplitterData;
    bool m_useHeapMemoryForJacobians; void* m_tempAllocator; void* m_heapAllocator; void* m_jacobianAllocator;
    void* m_jacInjectors[3]; OpaqueCommandBlockStream m_commandBlockStream;
    hkBlockStreamCommandWriter* m_commandWriter; void* m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange; int m_currentGridEntryDebug;
};
static_assert(sizeof(hknpSimulationThreadContext)==992,"packet context size");
static_assert(sizeof(ConstraintExport)==8,"constraint export record");
static_assert(sizeof(hknpSolverSumVelocity)==32,"packet sum velocity size");
static_assert(offsetof(hknpSimulationThreadContext,m_modifierManager)==0x30,"modifier member");
static_assert(offsetof(hknpSimulationThreadContext,m_commandWriter)==0x3a0,"command member");

struct SolverResult {
    float m_impulseApplied; float m_internalSolverData;
    SolverResult() : m_impulseApplied(0), m_internalSolverData(0) {}
};
struct ConstraintHeader {
    unsigned char m_type, m_resultStride, m_flags, m_reserved3;
    unsigned int m_solverIdA, m_solverIdB;
    unsigned short m_reservedC; unsigned char m_flipped, m_sizeInQuads;
    void* m_runtime; ConstraintId m_constraintId; ImmediateId m_immediateId; unsigned short m_reserved1e;
};
struct SkipSchema { unsigned char m_type, m_reserved1, m_reserved2, m_reserved3, m_resultCount; };
struct AngularSchema { hkVector4f m_axisA, m_axisB, m_parameters; };
struct LinearSchema { hkVector4f m_axisLinear, m_axisA, m_axisB, m_parameters; };
struct ConstraintCommand {
    unsigned short m_size; unsigned char m_primaryType, m_secondaryType;
    unsigned short m_filter; unsigned short m_reserved6; unsigned int m_dispatchFlags, m_reservedC;
    ConstraintId m_constraintId; unsigned int m_schemaIndex; unsigned long long m_reserved18;
};
struct ExportAccumulators {
    const hknpSolverVelocity* m_velA; const hknpSolverVelocity* m_velB;
    const hknpSolverSumVelocity* m_sumA; const hknpSolverSumVelocity* m_sumB;
    hkVector4f m_linearVelA, m_angularVelA, m_invInertiaAndMassA;
    hkVector4f m_linearA, m_angularA;
    hkVector4f m_linearVelB, m_angularVelB, m_invInertiaAndMassB;
    hkVector4f m_linearB, m_angularB;
    bool m_initialized;
};
static_assert(offsetof(ExportAccumulators,m_angularA)==0x60,"angular A");
static_assert(offsetof(ExportAccumulators,m_angularB)==0xb0,"angular B");
static_assert(offsetof(ExportAccumulators,m_initialized)==0xc0,"cache flag");
// ExportAccumulators::use reads solver info and the integration factor.
void FUN_1417a8f50(ExportAccumulators*, const hknpSolverInfo*, const hkSimdFloat32*);

static inline void writeZero(unsigned char*& runtime, int stride, const float*& rhs)
{
    SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
    hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
    zero.store<1>(&result->m_internalSolverData);
    runtime += stride;
    rhs++;
}
static inline void writeThree(unsigned char*& runtime, int stride, const float*& rhs)
{
    hkVector4f impulses; impulses.load<3>(rhs);
    impulses.zeroComponent<3>();
    hkVector4f r01; r01.setPermutation<hkVectorPermutation::XWYW>(impulses);
    hkVector4f r2; r2.setPermutation<hkVectorPermutation::ZWWW>(impulses);
    r01.store<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float*>(runtime));
    r2.store<2, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float*>(runtime) + 4);
    runtime += 3 * stride;
    rhs += 3;
}
static __forceinline void fireConstraintExport(const hknpSimulationThreadContext* tl, unsigned char flags, ConstraintId constraintId, ImmediateId immediateId, void* runtime)
{
    hknpModifierManager* manager = tl->m_modifierManager;
    if (manager->m_enabledFunctions & flags)
    {
        ConstraintExport exported;
        exported.m_constraintId = constraintId;
        exported.m_immediateId = immediateId;
        int i = 0;
        do
        {
            const ModifierEntry& modifier = manager->m_modifiers[i];
            if (modifier.m_functions & flags)
            {
                modifier.m_modifier->onConstraintExport(tl, &exported, runtime);
            }
        } while (++i < manager->m_numModifiers);
    }
}
class hknpConstraintAtomSolver {
protected:
    static void exportImpl(const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpCsAtomJacRange&,
        const hkBlockStreamBase::Range&, const hknpSolverSumVelocity* __restrict, hknpSolverVelocity* __restrict,
        const hknpSolverSumVelocity* __restrict, hknpSolverVelocity* __restrict);
};
// src: PC_PDB_2019 0x1417a2080
void hknpConstraintAtomSolver::exportImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo& npInfo,
    const hknpCsAtomJacRange& jacobians, const hkBlockStreamBase::Range& tempsRange,
    const hknpSolverSumVelocity* __restrict solverSumVelAStream, hknpSolverVelocity* __restrict solverVelAStream,
    const hknpSolverSumVelocity* __restrict solverSumVelBStream, hknpSolverVelocity* __restrict solverVelBStream)
{
    hkBlockStreamBase::Reader schemaReader;
    hknpSolverVelocity* solverVel[2] = { solverVelAStream, solverVelBStream };
    const hknpSolverSumVelocity* solverSumVel[2] = { solverSumVelAStream, solverSumVelBStream };
    schemaReader.setToRange(&jacobians);
    hkBlockStreamBase::Reader tempsReader;
    tempsReader.setToRange(&tempsRange);
    hkSimdFloat32 lastIntegFactor = npInfo.m_invIntegrateVelocityFactor.getComponent<0>() * hkSimdFloat32::fromFloat(npInfo.m_invNumSteps);
    SolverResult stackRuntime[21];
    ExportAccumulators accums;
    const unsigned char* com = schemaReader.m_currentByteLocation;
    while (com)
    {
        const int tempsCount = *reinterpret_cast<const int*>(tempsReader.m_currentByteLocation);
        const float* __restrict rhs = reinterpret_cast<const float*>(tempsReader.advance(4));
        const ConstraintHeader* __restrict header = reinterpret_cast<const ConstraintHeader*>(com);
        const unsigned char* schemasEnd = com + 16 * header->m_sizeInQuads;
        const unsigned int idA = header->m_solverIdA;
        void* const constraintRuntime = header->m_runtime;
        const unsigned int idB = header->m_solverIdB;
        const hkUlong flipped = header->m_flipped;
        accums.m_velA = solverVel[flipped] + idA;
        accums.m_velB = solverVel[1 - flipped] + idB;
        accums.m_sumA = solverSumVel[flipped] + idA;
        accums.m_sumB = solverSumVel[1 - flipped] + idB;
        accums.m_initialized = false;
        const unsigned char* schemas;
        unsigned char* runtime;
        switch (reinterpret_cast<hkUlong>(constraintRuntime))
        {
        case 0:
            runtime = 0;
            schemas = schemasEnd;
            break;
        case 1:
            runtime = reinterpret_cast<unsigned char*>(stackRuntime);
            schemas = com + sizeof(ConstraintHeader);
            break;
        default:
            runtime = static_cast<unsigned char*>(constraintRuntime);
            schemas = com + sizeof(ConstraintHeader);
            break;
        }
        unsigned char* runtimeBase = runtime;
        const int stride = header->m_resultStride;
        const ImmediateId immediateId = header->m_immediateId;
        const unsigned char constraintAtomFlags = header->m_flags;
        const ConstraintId constraintId = header->m_constraintId;
        unsigned int schemaIndex = 0;
        while (schemas < schemasEnd)
        {
            switch (*schemas)
            {
            case 0:
                break;
            case 3:
                runtime += short(stride) * reinterpret_cast<const SkipSchema*>(schemas)->m_resultCount;
                schemas += 16;
                break;
            case 17:
                schemas += 128;
                writeThree(runtime, stride, rhs);
                break;
            case 19:
                schemas += 112;
                writeZero(runtime, stride, rhs);
                break;
            case 33:
                schemas += 112;
                writeThree(runtime, stride, rhs);
                break;
            case 36:
                schemas += 192;
                writeThree(runtime, stride, rhs);
                break;
            case 37:
                schemas += 192;
                writeThree(runtime, stride, rhs);
                break;
            case 12:
                schemas += 32;
                writeZero(runtime, stride, rhs);
                break;
            case 13:
            {
                const AngularSchema& s = *reinterpret_cast<const AngularSchema*>(schemas);
                schemas += 48;
                FUN_1417a8f50(&accums, &npInfo, &lastIntegFactor);
                const hkVector4f axisB = s.m_axisB;
                const hkVector4f angularB = accums.m_angularB;
                const hkVector4f& axisA = s.m_axisA;
                const hkSimdFloat32& deltaTime = npInfo.m_deltaTime;
                const hkSimdFloat32& stepTime = npInfo.m_subStepDeltaTime;
                hkVector4f v; v.setMul(axisA, accums.m_angularA); v.addMul(angularB, axisB);
                hkSimdFloat32 internal = axisB.getComponent<3>() * stepTime - v.horizontalAdd<3>() * deltaTime;
                SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
                hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
                internal.store<1>(&result->m_internalSolverData);
                runtime += stride;
                rhs++;
                break;
            }
            case 5:
                schemas += 48;
                writeZero(runtime, stride, rhs);
                break;
            case 6:
                schemas += 48;
                writeZero(runtime, stride, rhs);
                break;
            case 7:
                schemas += 64;
                writeZero(runtime, stride, rhs);
                break;
            case 8:
                schemas += 64;
                writeZero(runtime, stride, rhs);
                break;
            case 11:
                schemas += 64;
                writeZero(runtime, stride, rhs);
                break;
            case 15:
            {
                const AngularSchema& s = *reinterpret_cast<const AngularSchema*>(schemas);
                schemas += 64;
                FUN_1417a8f50(&accums, &npInfo, &lastIntegFactor);
                hkSimdFloat32 drive = hkSimdFloat32::fromFloat(float(npInfo.m_numSteps) * s.m_parameters(2) + s.m_axisB(3)) * npInfo.m_subStepDeltaTime;
                hkVector4f v; v.setMul(s.m_axisB, accums.m_angularB); v.addMul(accums.m_angularA, s.m_axisA);
                hkSimdFloat32 rhsFactor = hkSimdFloat32::fromFloat(rhs[1]);
                hkSimdFloat32 internal = (drive - v.horizontalAdd<3>() * npInfo.m_deltaTime) * rhsFactor;
                SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
                hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
                internal.store<1>(&result->m_internalSolverData);
                if (rhs[1] != 1.0f && (constraintAtomFlags & 0xc0))
                {
                    ConstraintCommand* command = static_cast<ConstraintCommand*>(tl->m_commandWriter->m_writer.reserve(32));
                    if (command)
                    {
                        command->m_size = 32; command->m_primaryType = 0; command->m_secondaryType = 2;
                        command->m_filter = 1; command->m_dispatchFlags = 0;
                        command->m_constraintId = constraintId; command->m_schemaIndex = schemaIndex;
                    }
                }
                runtime += 2 * stride;
                rhs += 2;
                break;
            }
            case 14:
            {
                const AngularSchema& s = *reinterpret_cast<const AngularSchema*>(schemas);
                schemas += 48;
                FUN_1417a8f50(&accums, &npInfo, &lastIntegFactor);
                const float lastAngle = s.m_axisB(3);
                hkSimdFloat32 drive = hkSimdFloat32::fromFloat(npInfo.m_dampDivTau) * npInfo.m_subStepDeltaTime * hkSimdFloat32::fromFloat(lastAngle);
                hkVector4f v; v.setMul(s.m_axisB, accums.m_angularB); v.addMul(s.m_axisA, accums.m_angularA);
                hkSimdFloat32 internal = (drive - v.horizontalAdd<3>() * npInfo.m_deltaTime) * hkSimdFloat32::fromFloat(rhs[1]);
                SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
                hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
                internal.store<1>(&result->m_internalSolverData);
                if (rhs[1] != 1.0f && (constraintAtomFlags & 0xc0))
                {
                    ConstraintCommand* command = static_cast<ConstraintCommand*>(tl->m_commandWriter->m_writer.reserve(32));
                    if (command)
                    {
                        command->m_size = 32; command->m_primaryType = 0; command->m_secondaryType = 2;
                        command->m_filter = 1; command->m_dispatchFlags = 0;
                        command->m_constraintId = constraintId; command->m_schemaIndex = schemaIndex;
                    }
                }
                runtime += 2 * stride;
                rhs += 2;
                break;
            }
            case 9:
            {
                const LinearSchema& s = *reinterpret_cast<const LinearSchema*>(schemas);
                schemas += 64;
                FUN_1417a8f50(&accums, &npInfo, &lastIntegFactor);
                hkSimdFloat32 drive = hkSimdFloat32::fromFloat(npInfo.m_dampDivTau) * npInfo.m_subStepDeltaTime * hkSimdFloat32::fromFloat(s.m_axisLinear(3));
                hkVector4f relative; relative.setSub(accums.m_linearA, accums.m_linearB);
                hkVector4f v; v.setMul(s.m_axisB, accums.m_angularB); v.addMul(s.m_axisA, accums.m_angularA); v.addMul(relative, s.m_axisLinear);
                hkSimdFloat32 internal = (drive - v.horizontalAdd<3>() * npInfo.m_deltaTime) * hkSimdFloat32::fromFloat(rhs[1]);
                SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
                hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
                internal.store<1>(&result->m_internalSolverData);
                if (rhs[1] != 1.0f && (constraintAtomFlags & 0xc0))
                {
                    ConstraintCommand* command = static_cast<ConstraintCommand*>(tl->m_commandWriter->m_writer.reserve(32));
                    if (command)
                    {
                        command->m_size = 32; command->m_primaryType = 0; command->m_secondaryType = 2;
                        command->m_filter = 1; command->m_dispatchFlags = 0;
                        command->m_constraintId = constraintId; command->m_schemaIndex = schemaIndex;
                    }
                }
                runtime += 2 * stride;
                rhs += 2;
                break;
            }
            case 10:
            {
                const LinearSchema& s = *reinterpret_cast<const LinearSchema*>(schemas);
                schemas += 80;
                FUN_1417a8f50(&accums, &npInfo, &lastIntegFactor);
                hkVector4f relative; relative.setSub(accums.m_linearA, accums.m_linearB);
                hkSimdFloat32 drive = hkSimdFloat32::fromFloat(float(npInfo.m_numSteps) * s.m_parameters(2) + s.m_axisLinear(3)) * npInfo.m_subStepDeltaTime;
                hkVector4f v; v.setMul(s.m_axisB, accums.m_angularB); v.addMul(s.m_axisA, accums.m_angularA); v.addMul(relative, s.m_axisLinear);
                hkSimdFloat32 rhsFactor = hkSimdFloat32::fromFloat(rhs[1]);
                hkSimdFloat32 internal = (drive - v.horizontalAdd<3>() * npInfo.m_deltaTime) * rhsFactor;
                SolverResult* result = reinterpret_cast<SolverResult*>(runtime);
                hkSimdFloat32 impulse; impulse.load<1>(rhs); impulse.store<1>(&result->m_impulseApplied);
                internal.store<1>(&result->m_internalSolverData);
                if (rhs[1] != 1.0f && (constraintAtomFlags & 0xc0))
                {
                    ConstraintCommand* command = static_cast<ConstraintCommand*>(tl->m_commandWriter->m_writer.reserve(32));
                    if (command)
                    {
                        command->m_size = 32; command->m_primaryType = 0; command->m_secondaryType = 2;
                        command->m_filter = 1; command->m_dispatchFlags = 0;
                        command->m_constraintId = constraintId; command->m_schemaIndex = schemaIndex;
                    }
                }
                runtime += 2 * stride;
                rhs += 2;
                break;
            }
            case 29:
                schemas += 32;
                break;
            default:
                schemas = schemasEnd;
                break;
            }
            schemaIndex++;
        }
        if (runtimeBase)
        {
            fireConstraintExport(tl, constraintAtomFlags, constraintId, immediateId, runtimeBase);
        }
        tempsReader.advance(tempsCount * 4);
        com = schemaReader.advance(int(schemasEnd - com));
    }
}
}   // namespace f4m_1417a2080
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

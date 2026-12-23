// src/f4staging/f4blk_141a70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7b000
namespace f4m_141a7b000 {
struct hk1dLinearVelocityMotorInfo {
    float targetVelocity;
    float tau;
    float minForce;
    float maxForce;
    float damping;
    float velocityTarget;
};

struct hkConstraintQueryIn {
    float pad00;
    float subStepDeltaTime;
    float subStepInvDeltaTime;
};

struct hkJacobian {
    union {
        float f00;
        uint8_t type;
    };
    uint8_t pad04[0x08];
    float rhs;
    uint8_t pad10[0x20];
    float minImpulse;
    float maxImpulse;
    float tau;
    float damping;
    float velocityTarget;
    uint8_t pad44[0x0c];
};

struct hkConstraintQueryOut {
    hkJacobian* jacobianSchemas;
};

// src: PC_PDB_2019 0x141a7b000
extern "C" void hk1dLinearVelocityMotorCommitJacobian(
    const hk1dLinearVelocityMotorInfo* info,
    const hkConstraintQueryIn* in,
    hkJacobian* jac,
    hkConstraintQueryOut* out)
{
    jac->rhs = in->subStepInvDeltaTime * info->targetVelocity;
    hkJacobian* schema = out->jacobianSchemas;
    schema->f00 += FLT_EPSILON;
    schema->type = 10;
    schema->minImpulse = info->minForce * in->subStepDeltaTime;
    schema->maxImpulse = info->maxForce * in->subStepDeltaTime;
    schema->tau = info->tau;
    schema->damping = info->damping;
    schema->velocityTarget = info->velocityTarget;
    out->jacobianSchemas = schema + 1;
}
}   // namespace f4m_141a7b000

// @f4 0x141a7b070
namespace f4m_141a7b070 {
// src: PC_PDB_2019 0x141a7b070  hkpConstraintQueryStepInfo const* hkPadSpu<hkpConstraintQueryStepInfo const*>::operator->(void) const
struct FUN_141a7b070
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141a7b070::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141a7b070

// @f4 0x141a7b080
namespace f4m_141a7b080 {
struct hkp1dMotorSolverInfo;

struct hkp1Lin2AngJacobian
{
    union
    {
        float m_invMass;
        uint8_t m_type;
    };
};

struct hkpJacobian1dLinearMotorSchema
{
    hkp1Lin2AngJacobian m_jac;

    hkp1dMotorSolverInfo& FUN_141a7b080();
};

hkp1dMotorSolverInfo& hkpJacobian1dLinearMotorSchema::FUN_141a7b080()
{
    float invMass = m_jac.m_invMass;
    hkp1dMotorSolverInfo* motorSolverInfo = (hkp1dMotorSolverInfo*)((uint8_t*)this + 0x30);
    m_jac.m_invMass = invMass + 1.1920929e-07f;
    m_jac.m_type = (uint8_t)0xa;
    return *motorSolverInfo;
}
}   // namespace f4m_141a7b080

// @f4 0x141a7b0a0
namespace f4m_141a7b0a0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141a7b0a0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141a7b0a0

// @f4 0x141a7b480
namespace f4m_141a7b480 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        timerAt(name, end, limit);
    }
    void timerAt(const char *name, char *cursor, char *cap)
    {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

struct BlockStream
{
    void *allocator;
    int count;
};
struct StreamWriter
{
    BlockStream *stream;
    char *block;
    int offset, count;
};
extern void *FUN_14175e7b0(StreamWriter *);
struct __declspec(align(16)) Range
{
    char *block;
    unsigned short offset, index;
    int count;
    Range *next;
    void begin(const StreamWriter &w)
    {
        unsigned short byteOffset = static_cast<unsigned short>(w.offset);
        unsigned short elementIndex = static_cast<unsigned short>(w.count);
        int total = -(w.stream->count + w.count);
        block = w.block;
        offset = byteOffset;
        index = elementIndex;
        count = total;
    }
};
extern void FUN_14175eab0(Range *, const StreamWriter *);
struct CommandWriter
{
    char state[16];
    StreamWriter writer;
};
class hknpSolverVelocity
{
    char data[32];
};
class hknpSolverSumVelocity
{
    char data[32];
};
class hknpMotion;
struct hknpDeactivationState;
class hknpMotionProperties;
struct hknpSpaceSplitterData;
struct hknpSolverStep
{
    char data[48];
};
struct hknpSolverInfo
{
    char config[0xb4];
    int steps;
};
struct hknpIdxRange
{
    int start, count;
};
class hknpSolverStepInfo
{
  public:
    char state[0x28];
    hknpSolverInfo *info;
    char solverState[0x10];
    hknpIdxRange *cells;
    void *cellState;
    hknpMotion *motions;
    void *motionState;
    hknpSolverVelocity *velocities;
    char otherVelocities[0x20];
    hknpSolverSumVelocity *sums;
    hknpDeactivationState *deactivation;
    hknpMotionProperties *properties;
};
struct World
{
    char config[0x498];
    bool deactivationEnabled;
};
struct BitField
{
    unsigned *bits;
    int capacity, flags, bitCount;
};
class hknpSimulationThreadContext
{
  public:
    World *world;
    char state[0x238];
    BitField *deactivation;
    char solverState[0x18];
    hknpSpaceSplitterData *splitter;
    char threadState[0x138];
    CommandWriter *commands;
    Range **ranges;
    mutable Range range;
};
extern void FUN_141764bd0(hknpSolverStep *, const hknpSolverInfo &, int, int);
extern void FUN_1419996e0(const hknpSimulationThreadContext &, const hknpSolverStep &, hknpSolverVelocity *__restrict,
                          hknpSolverSumVelocity *__restrict, int, const hknpSolverInfo &,
                          const hknpMotionProperties *__restrict);
extern void FUN_141999ae0(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, int, hknpMotion *,
                          hknpDeactivationState *, const hknpMotionProperties *__restrict, hknpSolverStepInfo *,
                          const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned *, int, int);

struct hknpSpaceSplitter
{
    static int getLinkIdxUnchecked(short a, short b)
    {
        short major = static_cast<short>(a >= b ? a : b);
        short minor = static_cast<short>(a >= b ? b : a);
        return (static_cast<short>(major + 1) * static_cast<short>(major) >> 1) + minor;
    }
};

// src: PC_PDB_2019 0x141a7b480
void hknpSubIntegrateProcess(const hknpSimulationThreadContext &tl, int iStep, int iMicroStep, int threadIdx,
                             unsigned char cellIdx, hknpSolverStepInfo *solverStepInfo)
{
    Monitor *monitorStream = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitorStream->timer("TtSubIntegrate");
    int linkIndex = hknpSpaceSplitter::getLinkIdxUnchecked(cellIdx, cellIdx);
    tl.range.begin(tl.commands->writer);
    hknpSolverStep solverStep;
    FUN_141764bd0(&solverStep, *solverStepInfo->info, iStep, iMicroStep);
    const hknpIdxRange &motionEntry = solverStepInfo->cells[cellIdx];
    int numSolverVel = (motionEntry.count + 3) & ~3;
    if (iStep < solverStepInfo->info->steps - 1)
    {
        monitorStream->timer("TtSubIntegrate");
        FUN_1419996e0(tl, solverStep, solverStepInfo->velocities + motionEntry.start,
                      solverStepInfo->sums + motionEntry.start, numSolverVel, *solverStepInfo->info,
                      solverStepInfo->properties);
    }
    else
    {
        monitorStream->timer("TtSubIntegrateLast");
        if (tl.world->deactivationEnabled)
            FUN_141999ae0(solverStep, solverStepInfo->velocities + motionEntry.start,
                          solverStepInfo->sums + motionEntry.start, numSolverVel, solverStepInfo->motions,
                          solverStepInfo->deactivation, solverStepInfo->properties, solverStepInfo, tl, tl.splitter,
                          tl.deactivation->bits, motionEntry.start, tl.deactivation->bitCount);
        else
            FUN_141999ae0(solverStep, solverStepInfo->velocities + motionEntry.start,
                          solverStepInfo->sums + motionEntry.start, numSolverVel, solverStepInfo->motions,
                          solverStepInfo->deactivation, solverStepInfo->properties, solverStepInfo, tl, tl.splitter, 0,
                          0, 0);
    }
    Range &range = tl.range;
    FUN_14175eab0(&range, &tl.commands->writer);
    StreamWriter &writer = tl.commands->writer;
    if (range.count)
    {
        Range *head = *tl.ranges + linkIndex;
        if (!head->count)
            *head = range;
        else
        {
            Range *entry = static_cast<Range *>(writer.offset + 32 <= 4064 ? writer.block + 32 + writer.offset
                                                                           : FUN_14175e7b0(&writer));
            *entry = range;
            if (!head->count)
                *head = *entry;
            else
            {
                entry->next = head->next;
                head->next = entry;
            }
            writer.offset += 32;
            ++writer.count;
        }
    }
    tl.range.begin(tl.commands->writer);
    char *cursor = monitorStream->end;
    char *cap = monitorStream->limit;
    monitorStream->timerAt(DAT_142c630d0, cursor, cap);
    monitorStream->timerAt(DAT_142c630d0, monitorStream->end, cap);
}
}   // namespace f4m_141a7b480

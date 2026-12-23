// src/f4staging/f4blk_1418f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1418f72c0
namespace f4m_1418f72c0 {
// Timer stream (Havok hkMonitorStream), per-thread slot DAT_145b02f18.
struct hkMonitorStreamCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    hkMonitorStreamCommand* m_end;
    char* m_capacityMarker;
    char* m_capacity;
};

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const unsigned char DAT_145b06c90[];
extern "C" unsigned __int64 __rdtsc(void);

struct hknpIslandIdDiscriminant {};
typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyManager
{
    char pad[0x78];
    unsigned char* m_bodyFlags;   // per-body class byte, indexed by body id
};

class hknpWorld
{
public:
    char pad[16];
    hknpBodyManager m_bodyManager;
};

struct hknpConstraint
{
    int m_bodyIdA;
    int m_bodyIdB;
    char rest[48];
};

struct hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandId;
        unsigned short m_sortKey;
        unsigned int m_constraintIndex;
    };
    struct SortReactivatedConstraintState {};
    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        int m_numActive;
        int m_numReactivated;
        void sortReactivated(hknpWorld* world, const hknpConstraint* constraints,
                             const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds);
    };
};

void FUN_1418f8b60(hknpConstraintAtomSolverSetup::ConstraintState* data, int count, int cmp);

static inline void beginTimer(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    hkMonitorStreamCommand* cmd = stream->m_end;
    if (cmd < (hkMonitorStreamCommand*)stream->m_capacity)
    {
        cmd->m_commandAndMonitor = name;
        cmd->m_time0 = (unsigned int)__rdtsc();
        stream->m_end = cmd + 1;
    }
}

static inline unsigned char sortKeyFor(size_t classB, size_t classA)
{
    return DAT_145b06c90[classB * 0x11 + classA];
}

// src: PC_PDB_2019 0x1418f72c0
void hknpConstraintAtomSolverSetup::ConstraintStates::sortReactivated(
    hknpWorld* world, const hknpConstraint* constraints,
    const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds)
{
    int i = m_numActive;
    int end = m_size;
    int numIds = activatedIslandIds.getSize();
    int j = 0;
    while (i < end && j < numIds)
    {
        unsigned short h = activatedIslandIds[j].m_value;
        while (i < end && (*this)[i].m_islandId < h)
        {
            i++;
        }
        while (i < end && (*this)[i].m_islandId == activatedIslandIds[j].m_value)
        {
            ConstraintState& s = (*this)[i];
            const hknpConstraint& c = constraints[s.m_constraintIndex];
            unsigned char* flags = world->m_bodyManager.m_bodyFlags;
                                    i++;
            s.m_sortKey = sortKeyFor((flags[c.m_bodyIdB] + 1) & 0xff, (flags[c.m_bodyIdA] + 1) & 0xff);
            s.m_islandId = 0xffff;
            m_numReactivated++;
        }
        if (i < end)
        {
            unsigned short cur = (*this)[i].m_islandId;
            while (j < numIds && cur > activatedIslandIds[j].m_value)
            {
                j++;
            }
        }
    }

    beginTimer("TtSort");
    FUN_1418f8b60(&(*this)[m_numActive], m_size - m_numActive, 0);
    beginTimer(DAT_142c630d0);
}
}   // namespace f4m_1418f72c0

// @f4 0x1418f74b0
namespace f4m_1418f74b0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142dd4610[];  // "TtSort"
extern unsigned DAT_145b02f18;

class hkBlockStreamAllocator;
class hknpModifierManager;
class hknpSimulation;

// The space splitter's link array holds the number of links at offset 0x20.
class hknpSpaceSplitter : public hkReferencedObject
{
public:
    int getNumLinks() const { return m_links.getSize(); }

private:
    enum SpaceSplitterType : int;
    struct Link;
    SpaceSplitterType m_type;
    int m_numCells;
    hkArray<Link> m_links;
};

// Only the world fields through m_spaceSplitter are needed here.
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<200, 8>::type m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
};

class hkpConstraintData;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

// The solver cost reads the atom and result counts near the end of a constraint.
struct hknpConstraint
{
    char pad0[0x22];
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned __int64 m_userData;
};
static_assert(sizeof(hknpConstraint) == 56, "constraint size");

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_flags;
        unsigned short m_linkIndex;
        unsigned int m_constraintId;
    };

    struct ConstraintStates : hkArray<ConstraintState>
    {
        int m_numActive;
        int m_numReactivated;
    };

    struct ConstraintGroup
    {
        int m_firstStateIndex;
        int m_lastStateIndex;
        int m_cost;
    };

    struct SortConstraintGroup
    {
        bool operator()(const ConstraintGroup& lhs, const ConstraintGroup& rhs) const;
    };

    struct ConstraintGroups : hkArray<ConstraintGroup, hkContainerHeapAllocator>
    {
        void init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                  const hknpConstraint* constraints);  // src: PC_PDB_2019 0x1418f74b0
    };
}

namespace hkAlgorithm
{
    template <typename T, typename COMPARE>
    void explicitStackQuickSort(T* elems, int numElems, COMPARE compare);
}

using namespace hknpConstraintAtomSolverSetup;

void ConstraintGroups::init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                            const hknpConstraint* constraints)
{
    clear();
    reserve(world->m_spaceSplitter->getNumLinks());

    int currLinkIdx = -1;
    int currLinkCost = 0;
    int currLinkFirstIndex = firstIndex;

    for (int i = firstIndex; i <= lastIndex; ++i)
    {
        if (states[i].m_linkIndex != currLinkIdx && currLinkIdx != -1)
        {
            int oldSize = m_size;
            m_size = oldSize + 1;
            ConstraintGroup* __restrict group = m_data + oldSize;
            group->m_firstStateIndex = currLinkFirstIndex;
            group->m_cost = currLinkCost;
            currLinkCost = 0;
            currLinkFirstIndex = i;
            group->m_lastStateIndex = i - 1;
        }
        currLinkIdx = states[i].m_linkIndex;
        const hknpConstraint& constraint = constraints[states[i].m_constraintId];
        int cost = (constraint.m_sizeOfSchemas + constraint.m_numSolverResults + constraint.m_numSolverElemTemps) / 16;
        currLinkCost += hkMath::max2(1, cost);
    }

    if (currLinkCost != 0)
    {
        ConstraintGroup& group = expandByUnchecked(1)[0];
        group.m_firstStateIndex = currLinkFirstIndex;
        group.m_lastStateIndex = lastIndex;
        group.m_cost = currLinkCost;
    }

    unsigned long slotID = DAT_145b02f18;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142dd4610;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }

    hkAlgorithm::explicitStackQuickSort<ConstraintGroup, SortConstraintGroup>(m_data, m_size, SortConstraintGroup());

    slotID = DAT_145b02f18;
    pValue = (unsigned __int64*)TlsGetValue(slotID);
    cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142c630d0;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }
}
}   // namespace f4m_1418f74b0

// @f4 0x1418f76b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418f76b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setupConstraintStepInfo@hknpConstraintAtomSolverSetup@@YAXAEBUhknpSolverInfo@@PEIAVhkpConstraintQueryStepInfo@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/ConstraintAtom/hknpConstraintAtomSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpSolverInfo;
class hkpConstraintQueryStepInfo;
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
class hkpConstraintQueryStepInfo
{
public:
	hkPadSpu<float> m_subStepDeltaTime;
	hkPadSpu<float> m_microStepDeltaTime;
	hkPadSpu<float> m_subStepInvDeltaTime;
	hkPadSpu<float> m_frameDeltaTime;
	hkPadSpu<float> m_frameInvDeltaTime;
	hkPadSpu<float> m_invNumSteps;
	hkPadSpu<float> m_invNumStepsTimesMicroSteps;
	hkPadSpu<float> m_maxConstraintViolationSqrd;
	hkPadSpu<float> m_rhsFactor;
	hkPadSpu<float> m_virtMassFactor;
	hkPadSpu<float> m_frictionRhsFactor;
	unsigned char pad_002c[0x4];
};
namespace hknpConstraintAtomSolverSetup {
	void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut);
}
namespace hknpConstraintAtomSolverSetup {
void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut)
{
	inOut->m_subStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal();
	inOut->m_microStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal() * solverInfo.m_invNumMicroSteps;
	inOut->m_subStepInvDeltaTime = solverInfo.m_subStepInvDeltaTime.getReal();
	inOut->m_frameDeltaTime = solverInfo.m_deltaTime.getReal();
	inOut->m_frameInvDeltaTime = solverInfo.m_invDeltaTime.getReal();
	inOut->m_invNumSteps = solverInfo.m_invNumSteps;
	inOut->m_invNumStepsTimesMicroSteps = solverInfo.m_invNumSteps * (float)solverInfo.m_numMicroSteps;
	inOut->m_maxConstraintViolationSqrd = 3.40282e+38f;
	inOut->m_rhsFactor = solverInfo.m_rhsFactor.getReal();
	inOut->m_virtMassFactor = solverInfo.m_damping.getReal();
	inOut->m_frictionRhsFactor = solverInfo.m_frictionRhsFactor.getReal();
}
}
}   // namespace f4m_1418f76b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

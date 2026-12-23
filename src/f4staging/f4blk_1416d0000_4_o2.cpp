// src/f4staging/f4blk_1416d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416d4980
namespace f4m_1416d4980 {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpManifold;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
class hknpModifierManager;

struct hknpStreamContactJacobian
{
	hkUint8 m_flags;
	char pad1[0x17];
	float m_clipMaxImpulse;
};

class hknpModifier
{
public:
	virtual ~hknpModifier();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tc, const hknpSolverInfo& solverInfo,
		const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache,
		const hknpManifold* manifold, hknpStreamContactJacobian* jacobian, int manifoldIndex);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 1 };

	struct ModifierEntry
	{
		hkUint32 m_enabledFunctions;
		hknpModifier* m_modifier;
	};

	struct ModifierEntries
	{
		hkUint32 m_allEnabledFlags;
		int m_numModifiers;
		ModifierEntry m_entries[16];
		char pad108[8];
	};

	__forceinline bool isFunctionRegistered(FunctionType f, hkUint32 flags) const
	{
		return (m_modifiersPerFunction[f].m_allEnabledFlags & flags) != 0;
	}

	ModifierEntries m_modifiersPerFunction[5];
};

class hknpSimulationThreadContext
{
public:
	char pad0[0x30];
	hknpModifierManager* m_modifierManager;
};

namespace StreamContactSolver
{
	void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
		const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
		hknpManifoldCollisionCache* cache, unsigned int bodyFlags);
}

// src: PC_PDB_2019 0x1416d4980
void StreamContactSolver::firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan, const hknpSolverInfo& si,
	const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB, hknpStreamContactJacobian* jh,
	hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
	if (modMan->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, bodyFlags))
	{
		const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
		int i = 0;
		do
		{
			const hknpModifierManager::ModifierEntry& entry = entries.m_entries[i];
			if (entry.m_enabledFunctions & bodyFlags)
			{
				entry.m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
			}
		} while (++i < entries.m_numModifiers);

		if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
		{
			jh->m_flags &= ~0x08;
		}
	}
}
}   // namespace f4m_1416d4980

// @f4 0x1416d4a70
namespace f4m_1416d4a70 {
class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    hknpBodyId() {}
    hknpBodyId(const hknpBodyId& other) : m_serialAndIndex(other.m_serialAndIndex) {}
    void operator=(const hknpBodyId& other) { m_serialAndIndex = other.m_serialAndIndex; }
};

struct hknpJacobianModifierHeader
{
    hkUint32 m_enabledFlags;
};

extern "C" const int DAT_142dc0c58[];

struct hknpStreamContactJacobian
{
    enum ModifierType
    {
        MOD_POST_SOLVE = 4,
        MOD_POST_SOLVE_CLIPPED = 8,
        MOD_IMPULSE_CLIPPED_EVENT = 16
    };

    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    char pad10[0x28];
    hknpManifoldCollisionCache* m_manifoldCache;

    __forceinline const hknpJacobianModifierHeader* getJacModHdr() const
    {
        const int offset = (m_numPoints + 2) * 32 + DAT_142dc0c58[m_frictionType];
        return reinterpret_cast<const hknpJacobianModifierHeader*>(reinterpret_cast<const char*>(this) + offset);
    }
};

class hknpModifier
{
public:
    struct ContactSolverCallbackInput
    {
        const hknpStreamContactJacobian* m_contactJacobian;
        const hknpStreamContactJacobian* m_contactJacobianInMainMemory;
        hknpManifoldCollisionCache* m_collisionCache;
        int m_manifoldIndex;
        hkUint32 m_wasImpulseClipped;
    };

    virtual ~hknpModifier();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void postContactSolve(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFraction);
    virtual void postContactSolveImpulseClipped(const hknpSimulationThreadContext& tc,
        const ContactSolverCallbackInput& input, const float& sumUnclipped, const float& sumClipped);
};

class hknpModifierManager
{
public:
    enum FunctionType { FUNCTION_POST_SOLVE = 2, FUNCTION_POST_SOLVE_CLIPPED = 3 };

    struct ModifierEntry
    {
        hkUint32 m_enabledFunctions;
        hknpModifier* m_modifier;
    };

    // Q14: Traverse the entries using the address of each modifier pointer.
    class UniqueIterator
    {
    public:
        __forceinline explicit UniqueIterator(const ModifierEntry& entry) : m_modifier(&entry.m_modifier) {}

        __forceinline hkUint32 getEnabledFlags() const
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            const ModifierEntry* entry = reinterpret_cast<const ModifierEntry*>(member - offsetof(ModifierEntry, m_modifier));
            return entry->m_enabledFunctions;
        }

        __forceinline hknpModifier* operator->() const { return *m_modifier; }

        __forceinline void advance()
        {
            const char* member = reinterpret_cast<const char*>(m_modifier);
            m_modifier = reinterpret_cast<hknpModifier* const*>(member + sizeof(ModifierEntry));
        }

    private:
        hknpModifier* const* m_modifier;
    };

    struct ModifierEntries
    {
        hkUint32 m_allEnabledFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    __forceinline bool isFunctionRegistered(FunctionType function, hkUint32 flags) const
    {
        return (getModifierEntries(function).m_allEnabledFlags & flags) != 0;
    }

    __forceinline const ModifierEntries& getModifierEntries(FunctionType function) const
    {
        return function == FUNCTION_POST_SOLVE ? m_postSolveModifiers : m_postSolveClippedModifiers;
    }

    char pad0[0x220];
    ModifierEntries m_postSolveModifiers;
    ModifierEntries m_postSolveClippedModifiers;
};

struct hkCommand
{
    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
};

struct hknpContactImpulseClippedEvent : hkCommand
{
    __forceinline void initialize(hknpBodyId bodyA, hknpBodyId bodyB,
        const hknpModifier::ContactSolverCallbackInput& input)
    {
        m_jacobian = input.m_contactJacobian;
        m_bodyIds[0] = bodyA;
        // Q14: Read the manifold index between the body ID assignments.
        const hkUint8 manifoldIndex = hkUint8(input.m_manifoldIndex);
        m_bodyIds[1] = bodyB;
        m_filterBits = 0;
        m_primaryType = 2;
        m_secondaryType = 3;
        m_manifoldIndex = manifoldIndex;
        m_sizePaddedTo16 = sizeof(*this);
        m_contactSolverType = 0;
    }

    hknpBodyId m_bodyIds[2];
    const hknpStreamContactJacobian* m_jacobian;
    hkUint8 m_manifoldIndex;
    hkUint8 m_contactSolverType;
};

class hkBlockStreamCommandWriter
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void exec(const hkCommand& command, int size);
};

class hknpSimulationThreadContext
{
public:
    char pad0[0x30];
    hknpModifierManager* m_modifierManager;
    char pad38[0x368];
    hkBlockStreamCommandWriter* m_commandWriter;

    __forceinline void execCommand(const hkCommand& command, int size) const
    {
        m_commandWriter->exec(command, size);
    }
};

namespace StreamContactSolver
{
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        hkUint32 wasClipped;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    void firePostSolveModifiers(const hknpSimulationThreadContext& tc, const hknpStreamContactJacobian* jh,
        const hknpStreamContactJacobian* jhInMainMemory, const ImpulseClipper& clipper, const SolveStateHdr* state);
}

// src: PC_PDB_2019 0x1416d4a70
void StreamContactSolver::firePostSolveModifiers(const hknpSimulationThreadContext& tc,
    const hknpStreamContactJacobian* jh, const hknpStreamContactJacobian* jhInMainMemory,
    const ImpulseClipper& clipper, const SolveStateHdr* state)
{
    const hkUint8 modTypes = jh->m_modTypes;
    if (modTypes < hknpStreamContactJacobian::MOD_POST_SOLVE)
        return;

    const hknpJacobianModifierHeader* jmh = jh->getJacModHdr();
    hknpModifier::ContactSolverCallbackInput callbackInput;
    callbackInput.m_contactJacobian = jh;
    callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
    callbackInput.m_collisionCache = jh->m_manifoldCache;
    callbackInput.m_manifoldIndex = 0;
    callbackInput.m_wasImpulseClipped = clipper.wasClipped;

    if ((modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE_CLIPPED) && callbackInput.m_wasImpulseClipped)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE_CLIPPED;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolveImpulseClipped(tc, callbackInput, clipper.sumUnclipped, clipper.sumClipped);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }

    if ((jh->m_modTypes & hknpStreamContactJacobian::MOD_IMPULSE_CLIPPED_EVENT)
        && jh->m_manifoldType == 2 && clipper.wasClipped)
    {
        hknpContactImpulseClippedEvent event;
        event.initialize(jh->m_bodyA, jh->m_bodyB, callbackInput);
        tc.execCommand(event, sizeof(event));
    }

    if (jh->m_modTypes & hknpStreamContactJacobian::MOD_POST_SOLVE)
    {
        const hknpModifierManager& manager = *tc.m_modifierManager;
        const hknpModifierManager::FunctionType function = hknpModifierManager::FUNCTION_POST_SOLVE;
        if (manager.isFunctionRegistered(function, jmh->m_enabledFlags))
        {
            hkVector4f contactImpulses;
            contactImpulses.setZero();
            const float* normalImpulses = &state->firstNormalImpulse;
            switch (jh->m_numPoints)
            {
            case 0: break;
            case 1: contactImpulses.load<1>(normalImpulses); break;
            case 2: contactImpulses.load<2>(normalImpulses); break;
            case 3: contactImpulses.load<3>(normalImpulses); break;
            default: contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(normalImpulses); break;
            }

            const hknpModifierManager::ModifierEntries& entries = manager.getModifierEntries(function);
            int modifierIndex = 0;
            hknpModifierManager::UniqueIterator uniqueIterator(entries.m_entries[0]);
            do
            {
                const hkUint32 enabledFlags = uniqueIterator.getEnabledFlags();
                if (enabledFlags & jmh->m_enabledFlags)
                {
                    uniqueIterator->postContactSolve(tc, callbackInput, contactImpulses, state->frictionFraction);
                }
                uniqueIterator.advance();
            } while (++modifierIndex < entries.m_numModifiers);
        }
    }
}
}   // namespace f4m_1416d4a70

// @f4 0x1416d4f70
namespace f4m_1416d4f70 {
class hknpCsContactJacGrid;
class hknpCsContactJacWriter;
class hknpSimulationThreadContext;
struct hknpStreamContactJacobian;
namespace StreamContactSolver { void getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx); }

extern uint8_t DAT_145b06c90;

// src: PC_PDB_2019 0x1416d4f70
void StreamContactSolver::getJacCrossGridTarget(hknpSimulationThreadContext * tc, hknpStreamContactJacobian const * jh, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid, hknpCsContactJacWriter *& writer, hknpCsContactJacGrid *& grid, int & linkIdx)
{
    uint8_t * a1 = (uint8_t *)tc;
    uint8_t * a2 = (uint8_t *)jh;
    uint8_t * a3 = (uint8_t *)fixedWriter;
    uint8_t * a4 = (uint8_t *)fixedGrid;
    uint8_t * a5 = (uint8_t *)movingWriter;
    uint8_t * a6 = (uint8_t *)movingGrid;
    uint8_t ** a7 = (uint8_t **)&writer;
    uint8_t ** a8 = (uint8_t **)&grid;
    int * a9 = (int *)&linkIdx;
    uint32_t v1;
    uint32_t v2;
    int64_t v3;
    int64_t v4;

    v3 = *(int64_t *)(*(int64_t *)a1 + 0xe0);
    v4 = *(int64_t *)(*(int64_t *)a1 + 0x20);
    v1 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 8) * 0x90) * 0x80 + 0x3e + v3);
    v2 = *(uint8_t *)((int64_t)*(int *)(v4 + 0x68 + (int64_t)*(int *)(a2 + 0xc) * 0x90) * 0x80 + 0x3e + v3);
    *a7 = a3;
    *a8 = a4;
    if (v1 != 0xff) {
        if (v2 == 0xff) {
            *a9 = (uint32_t)v1;
            return;
        }
        *a7 = a5;
        *a8 = a6;
        v2 = (&DAT_145b06c90)[(uint64_t)(v2 + 1 & 0xff) * 0x11 + (uint64_t)(v1 + 1 & 0xff)];
    }
    *a9 = (uint32_t)v2;
    return;
}
}   // namespace f4m_1416d4f70

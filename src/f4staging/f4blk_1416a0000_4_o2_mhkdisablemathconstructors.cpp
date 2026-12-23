// src/f4staging/f4blk_1416a0000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a4d30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a4d30 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addModifier@hknpModifierManager@@QEAAXUhknpCollisionFlags@@PEAVhknpModifier@@W4Priority@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/World/ModifierManager/hknpModifierManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpCdBody;
struct hknpCollisionCache;
class hknpCollisionDetector;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpConstraintSolver;
struct hknpCsContactJacInjector;
class hknpCsJacRange;
class hknpCsUint8Writer;
struct hknpIdxRange;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverVelocity;
class hknpWeldingModifier;
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpModifierManager
{
public:
	struct ModifierEntries;
	struct ModifierEntry;
	enum Priority {};
	struct ModifierEntry
	{
		hknpCollisionFlags m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		int m_allEnablingFlags;
		unsigned int m_numModifiers;
		hknpModifierManager::ModifierEntry m_entries[8];
	};
	void addModifier(hknpCollisionFlags enablingFlags, hknpModifier * __restrict modifier, hknpModifierManager::Priority priority);
	hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];
	hknpWeldingModifier* m_neighborWeldingModifier;
	hknpWeldingModifier* m_motionWeldingModifier;
	hknpWeldingModifier* m_triangleWeldingModifier;
	hknpConstraintSolver* m_constraintSolvers[8];
	hknpCollisionDetector* m_collisionDetectors[8];
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hknpCollisionFlags m_globalBodyFlags;
	unsigned char m_globalBodyFlagCounts[32];
};
class hknpModifier
{
public:
	virtual ~hknpModifier();
	virtual unsigned int getEnabledFunctions();
};
// src: PC_PDB_2019 0x1416a4d30
void hknpModifierManager::addModifier(hknpCollisionFlags enablingFlags, hknpModifier* __restrict modifier, hknpModifierManager::Priority priority)
{
    ModifierEntries* e = m_modifiersPerFunction;
    uint32_t fns = modifier->getEnabledFunctions();
    if (fns) do {
        if (1u == (fns & 1u))
        {
            int idx = e->m_numModifiers;
            if (8 == idx)
                __debugbreak();
            (&e->m_numModifiers)[0] = 1 + idx;
            if (priority == 0)
            {
                for (; 0 < idx; idx--)
                    e->m_entries[idx] = e->m_entries[idx - 1];
            }
            (&e->m_allEnablingFlags)[0] |= enablingFlags.get();
            e->m_entries[idx].m_enablingFlags = enablingFlags;
            e->m_entries[idx].m_modifier = modifier;
        }
        e++;
        fns >>= 1;
    } while (fns);
}
}   // namespace f4m_1416a4d30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

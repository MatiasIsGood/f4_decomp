// src/f4staging/f4blk_141de0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141de1540
namespace f4m_141de1540 {
class hkFinishLoadedObjectFlag
{
public:
	hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;
};

class hkbComputeRotationToTargetModifier
{
public:
	hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag flag);
	char pad[0xd0];
};

// src: PC_PDB_2019 0x141de1540
void* getVtablehkbComputeRotationToTargetModifier()
{
	union { void* ptr; char buf[sizeof(hkbComputeRotationToTargetModifier)]; } u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbComputeRotationToTargetModifier(f);
	return u.ptr;
}
}   // namespace f4m_141de1540

// @f4 0x141de1d80
namespace f4m_141de1d80 {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkbEvaluateExpressionModifier {
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141de1d80
void finishLoadedObjecthkbEvaluateExpressionModifier(hkbEvaluateExpressionModifier* object, int flags)
{
    if (object)
        new (object) hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag(flags));
}
}   // namespace f4m_141de1d80

// @f4 0x141de1de0
namespace f4m_141de1de0 {
// src: PC_PDB_2019 0x141de1de0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkbExpressionData(void* p, bool finishing)
{
    if (p)
        new (p) hkStringPtr(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141de1de0

// src/f4staging/f4blk_141c30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141c35460
namespace f4m_141c35460 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiObject;
void FUN_141b94ee0(NiObject* object) throw();

// The base of the engine's scene objects.  src: Gamebryo naming
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) NiObject {
public:
    NiObject() throw() { FUN_141b94ee0(this); }
    virtual ~NiObject() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    uint64_t unk08;
};

// The control points of a B-spline, plain and compact.  src: RTTI; member roles from Gamebryo naming
class NiBSplineData : public NiObject {
public:
    NiBSplineData() throw()
        : controlPoints(0), compactControlPoints(0), controlPointCount(0), compactControlPointCount(0)
    {
    }
    virtual ~NiBSplineData() throw();

    static NiBSplineData* FUN_141c35460();

    float* controlPoints;
    int16_t* compactControlPoints;
    uint32_t controlPointCount;
    uint32_t compactControlPointCount;
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// Creates the data, with the thread's allocation context switched to 0x74 while it is allocated.
NiBSplineData* NiBSplineData::FUN_141c35460()
{
    AllocationContextScope scope(0x74);
    return new NiBSplineData;
}
}   // namespace f4m_141c35460

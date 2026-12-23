// src/f4staging/f4blk_141210000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1412100f0
namespace f4m_1412100f0 {
// Stand-in for the CombatSharedPathT<CombatCoveredPath> base (src: RTTI); its destructor is FUN_140862cd0.
class CombatPathBase_FUN_140862cd0
{
public:
    virtual ~CombatPathBase_FUN_140862cd0();

    char pad08[0xc];
    uint32_t state;             // 0x14
};

class RefObject_1412100f0
{
public:
    virtual ~RefObject_1412100f0();
    volatile long refCount;     // 0x08
};

class CombatCoveredPath;
template <class T> class CombatSharedPathT;
class CombatPathRequestStraightPath;
class CombatPathDestinationLocation;

void FUN_1411d9840(void* path);

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_FUN_140862cd0
{
public:
    virtual ~CombatPathT();

    char pad18[0xd0 - 0x18];
    RefObject_1412100f0* shared;    // 0xd0
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT()
{
    if (state - 1 <= 3)
        FUN_1411d9840(this);
    RefObject_1412100f0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>;
}   // namespace f4m_1412100f0

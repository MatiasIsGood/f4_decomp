// src/f4staging/f4blk_1424f0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424f0c70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424f0c70 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f0c70 (function name, parameter name)
// src: PDB 1.10.155 (class, member, enumerator and parameter names, the members' constructors, layouts)

class BSFixedString;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, the update types, the constructor); a private stand-in until include/ has it
struct MovementPathManagerUpdateData
{
    enum UPDATE_TYPE
    {
        SMALL_DELTA_UPDATE = 0,
        LARGE_DELTA_UPDATE = 1
    };

    MovementPathManagerUpdateData(float afTimeDelta, UPDATE_TYPE aeUpdateType)
        : fTimeDelta(afTimeDelta), eUpdateType(aeUpdateType)
    {
    }

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

// src: PDB 1.10.155 (member, the constructor); a private stand-in until include/ has it
struct MovementPlannerUpdateDataLargeDelta
{
    MovementPlannerUpdateDataLargeDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}

    float fTimeDelta;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementHandlerUpdateDataLargeDelta
{
    MovementHandlerUpdateDataLargeDelta(float afTimeDelta)
        : fTimeDelta(afTimeDelta), fMaxAcceleration(0.0f), fMaxDeceleration(0.0f), fMaxRotationSpeed(0.0f)
    {
    }

    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    float fMaxRotationSpeed;
};

// src: PDB 1.10.155 (member, the default constructor); a private stand-in until include/ has it
struct MovementHandlerOutputDataLargeDelta
{
    MovementHandlerOutputDataLargeDelta() {}

    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventsA;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementUpdateDataLargeDelta
{
    MovementUpdateDataLargeDelta(float afTimeDelta);

    MovementPathManagerUpdateData PathManagerUpdateData;
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;
    MovementHandlerOutputDataLargeDelta HandlerOutputData;
};

// The update data of one large-delta step: the path manager, planner and handler all get the step's time, the path
// manager a large-delta update, the handler no limits yet, and the handler's output starts with no events.
MovementUpdateDataLargeDelta::MovementUpdateDataLargeDelta(float afTimeDelta)
    : PathManagerUpdateData(afTimeDelta, MovementPathManagerUpdateData::LARGE_DELTA_UPDATE),
      PlannerUpdateData(afTimeDelta),
      HandlerUpdateData(afTimeDelta)
{
}
}   // namespace f4m_1424f0c70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

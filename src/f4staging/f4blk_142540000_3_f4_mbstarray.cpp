// src/f4staging/f4blk_142540000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142543b70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142543b70 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142543b70 (function name)
// src: PDB 1.10.155 (class, base, member and enumerator names, the members' constructors, layouts)

class BSPathingRequest;
class IMovementControllerRegisterInterface;
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, the default constructor)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (the size, 0x40; its members are not used here)
struct AvoidActorInfo
{
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (members, the default constructor as the game's own copy 0x140f266a0 does it)
class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// src: PDB 1.10.155 (the default constructor, the virtual destructor; the size, 0x18); a private stand-in until
// include/ has it
class MovementAgent
{
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance();
};

// src: PDB 1.10.155 (bases, members, states, the default constructor and the virtual destructor); a private stand-in
// until include/ has it
class MovementAgentActorAvoider : public MovementAgent,
                                  public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    enum STATE
    {
        FULL_AVOIDANCE = 0,
        ADD_AVOID_NODES_ONLY = 1
    };

    MovementAgentActorAvoider();
    virtual ~MovementAgentActorAvoider();

private:
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;
};

// An avoider with no id, no controller to register with, no request, no actors to avoid, the lowest priority and full
// avoidance.
MovementAgentActorAvoider::MovementAgentActorAvoider()
    : MyID(0), pRegisterInterface(0), eState(FULL_AVOIDANCE)
{
}
}   // namespace f4m_142543b70
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140f30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140f3bd50
namespace f4m_140f3bd50 {
class BSReadWriteLock {
public:
    BSReadWriteLock();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

    void* unk08;
    void* unk10;
};

class IMovementPlannerAgent {
public:
    virtual ~IMovementPlannerAgent();
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {
public:
    MovementPlannerAgent();
};

class IMovementQueryState {
public:
    virtual ~IMovementQueryState();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

class IMovementControllerRegisterInterface;

extern NiPoint3 DAT_145c08da0;
extern NiPoint3 DAT_1438487e0;

struct __declspec(align(16)) MovementVector {
    MovementVector() : eType(0)
    {
        Vector.x = DAT_145c08da0.x;
        Vector.y = DAT_145c08da0.y;
        Vector.z = DAT_145c08da0.z;
    }

    NiPoint3 Vector;
    float unk0C;
    uint32_t eType;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

struct BSPathingFaceTarget {
    BSPathingFaceTarget() : eType(0)
    {
        // Q14: the reference stands in for NiPoint3's copy constructor, which the shared header does not declare yet.
        NiPoint3& point = Point;
        point.x = DAT_1438487e0.x;
        point.y = DAT_1438487e0.y;
        point.z = DAT_1438487e0.z;
        fAngle = 0.0f;
        unk14 = FLT_MAX;
        unk18 = FLT_MAX;
    }

    uint32_t eType;
    NiPoint3 Point;
    float fAngle;
    float unk14;
    float unk18;
    uint32_t unk1C;
};

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState {
public:
    MovementPlannerAgentDirectControl();
    virtual ~MovementPlannerAgentDirectControl();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    MovementVector TargetVector;
    BSPathingFaceTarget Target;
};

// src: PC_PDB_2019 0x140f3bd50
MovementPlannerAgentDirectControl::MovementPlannerAgentDirectControl()
    : pRegisterInterface(0)
{
}
}   // namespace f4m_140f3bd50

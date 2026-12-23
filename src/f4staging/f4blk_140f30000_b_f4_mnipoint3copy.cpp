// src/f4staging/f4blk_140f30000_b_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140f3bfe0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140f3bfe0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f3bfe0
// MovementPlannerAgentDirectControl::UpdateSmallDelta
// (Game/AI/Movement/MovementPlannerAgentDirectControl.cpp)
//
// Under the read lock, hands the planner the directly controlled movement vector
// at full weight, and a half-weight target angle: the angle towards the face
// target, or the fixed default when the face target can be ignored.

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    const NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }

    float fPad;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

struct IMovementState;
struct IMovementControllerRegisterInterface;

struct BSPathingFaceTarget
{
    void ComputeTargetAngle(const IMovementState& arState, NiPoint3& arAngle) const;
};

// A direction and the speed to move along it.
struct MovementVector
{
    MovementVector() {}
    MovementVector(const NiPoint3A& arDirection, float afSpeed) : kDirection(arDirection), fSpeed(afSpeed) {}

    NiPoint3A kDirection;   // 0x00
    float     fSpeed;       // 0x10
};

// A value and how strongly it applies.
template <class T>
struct WeightedModifier
{
    WeightedModifier(const T& arValue, float afWeight) : fWeight(afWeight), Value(arValue) {}

    float fWeight;   // 0x00
    T     Value;
};

struct MovementPlannerUpdateDataSmallDelta
{
    float fTimeDelta;   // 0x0
};

class MovementPlannerAgentReturnDataSmallDelta
{
public:
    void SetTranslation(const MovementVector& arVector) { Translation = WeightedModifier<MovementVector>(arVector, 1.0f); }
    void SetAngle(NiPoint3 aAngle) { Angle.fWeight = 0.5f; Angle.Value = aAngle; }

    WeightedModifier<MovementVector> Translation;   // 0x00
    WeightedModifier<NiPoint3>       Angle;         // 0x30
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    void*           pUnknown08;   // 0x08
    IMovementState* pState;       // 0x10
};

struct IMovementPlannerAgent
{
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arData, MovementPlannerAgentReturnDataSmallDelta& aRetData) = 0;
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent
{
};

struct IMovementQueryState
{
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual bool CanIgnoreFaceTarget() const = 0;
};

extern NiPoint3 DAT_145c08da0;
extern NiPoint3 DAT_1438487e0;

class MovementPlannerAgentDirectControl : public MovementPlannerAgent, public IMovementQueryState
{
public:
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta& arData, MovementPlannerAgentReturnDataSmallDelta& aRetData);
    virtual void Unk00();
    virtual void Unk01();
    virtual bool CanIgnoreFaceTarget() const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x28
    BSReadWriteLock                       Lock;                 // 0x30
    MovementVector                        TargetVector;         // 0x40
    BSPathingFaceTarget                   Target;               // 0x60
};

void MovementPlannerAgentDirectControl::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& aRetData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(Lock);
    aRetData.SetTranslation(TargetVector);
    if (!CanIgnoreFaceTarget())
    {
        NiPoint3 targetAngle = DAT_145c08da0;
        Target.ComputeTargetAngle(*pState, targetAngle);
        aRetData.SetAngle(targetAngle);
    }
    else
    {
        aRetData.SetAngle(DAT_1438487e0);
    }
}
}   // namespace f4m_140f3bfe0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

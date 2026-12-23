// src/f4staging/f4blk_140f30000_c_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140f3c230
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140f3c230 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// A point with all three components at the largest float: "no point".
extern const NiPoint3 DAT_1438487e0;

// const float fSmallAngleS, a constant of this file. The game fills it in at start-up from the float in
// front of it, so it is defined here the same way.
extern const float DAT_145ad3b10;
static const float DAT_145ad3b14 = DAT_145ad3b10;

// What a pathing agent should face: nothing, an angle or a point, with two tolerances.
struct BSPathingFaceTarget
{
    enum
    {
        FACE_ANGLE = 1
    };

    // Faces a fixed angle with the default tolerances.
    void SetAngle(NiPoint3 aPoint, float afAngle)
    {
        eType = FACE_ANGLE;
        fAngle = afAngle;
        kPoint = aPoint;
        fTolerance14 = DAT_145ad3b14;
        fTolerance18 = DAT_145ad3b14;
    }

    int      eType;          // 0x00
    NiPoint3 kPoint;         // 0x04
    float    fAngle;         // 0x10
    float    fTolerance14;   // 0x14
    float    fTolerance18;   // 0x18
};

struct IMovementControllerRegisterInterface;

struct MovementVector
{
    unsigned char pad_00[0x20];
};

class MovementPlannerAgentDirectControl
{
public:
    void SetTargetAngle(const NiPoint3& arTargetAngle);

    unsigned char                         pad_00[0x28];         // MovementPlannerAgent, IMovementQueryState
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x28
    BSReadWriteLock                       Lock;                 // 0x30
    unsigned char                         pad_38[0x8];
    MovementVector                        TargetVector;         // 0x40
    BSPathingFaceTarget                   Target;               // 0x60
};

// src: PC_PDB_2019 0x140f3c230
// Under the write lock, makes the face target the heading (z) of the given angles.
void MovementPlannerAgentDirectControl::SetTargetAngle(const NiPoint3& arTargetAngle)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
    Target.SetAngle(DAT_1438487e0, arTargetAngle.z);
}
}   // namespace f4m_140f3c230
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

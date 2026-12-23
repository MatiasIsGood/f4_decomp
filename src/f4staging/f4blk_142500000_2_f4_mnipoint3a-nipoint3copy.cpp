// src/f4staging/f4blk_142500000_2_f4_mnipoint3a-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"

// @f4 0x142502960
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_142502960 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSReadWriteLock (bscore/bsreadwritelock.h; LockForRead 0x141b10930, UnlockRead 0x141b10bf0)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject = 0) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { RefManager<T>::Acquire(pObject); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.get()) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    // the kept copies (e.g. 0x14000d7d0) load the new pointer, then the old one, compare new with old and store the
    // new pointer without a reload after the Acquire
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        if (pNew != pObject) {
            T* pOld = pObject;
            RefManager<T>::Acquire(pNew);
            pObject = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: RTTI (IMovementParameters: vftable, then the reference count at 08)
class IMovementParameters
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    virtual ~IMovementParameters();

    long uiRefCount;                                // 08
};

class MovementParameters : public IMovementParameters
{
public:
    virtual ~MovementParameters();
};

// src: PC_PDB_2019 IMovementState (bspathfinding/imovementstate.h; slots 4 and 24 are used here)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(void* apLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;          // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual bool DoGetMovementEnabled() const;                        // slot 24 (+0xc0); src: reasoned name
};

// src: PC_PDB_2019 BSPathingFaceTarget
struct BSPathingFaceTarget
{
    bool HasFaceTarget() const;                                                        // 0x1425346c0
    void ComputeTargetAngle(const IMovementState& arState, NiPoint3& arAngle) const;   // 0x1425346d0

    int eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;
};

// src: PC_PDB_2019 MovementPlannerUpdateDataSmallDelta
struct MovementPlannerUpdateDataSmallDelta
{
    float fTimeDelta;
};

// src: PC_PDB_2019 WeightedModifier<T> (a weight and a value)
template <class T>
struct WeightedModifier
{
    template <class U>
    WeightedModifier(float afWeight, const U& arValue) : fWeight(afWeight), Value(arValue) {}

    float fWeight;
    T Value;
};

// src: reasoned layout (MovementVector: 0x20 bytes, 16-aligned, so its WeightedModifier is 0x30 bytes)
class __declspec(align(16)) MovementVector
{
public:
    NiPoint3A Direction;    // 00
    float fSpeed;           // 10
};

class IMovementControllerRegisterInterface;

// src: PC_PDB_2019 MovementPlannerAgentReturnDataSmallDelta (the fields used here)
class MovementPlannerAgentReturnDataSmallDelta
{
public:
    WeightedModifier<MovementVector> Translation;                                      // 00
    WeightedModifier<NiPoint3> Angle;                                                  // 30
    WeightedModifier<BSTSmartPointer<IMovementParameters> > spParameters;               // 40
};

// src: PC_PDB_2019 MovementAgent (vftable, reference count, the movement state at 0x10)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiRefCount;            // 08
    IMovementState* pMovementState;     // 10
};

// src: PC_PDB_2019 IMovementPlannerAgent (UpdateSmallDelta is slot 2)
struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
    virtual void unresolved_vfunc_1();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData) = 0;
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent
{
};

struct IMovementSetState
{
    virtual ~IMovementSetState();
};

// src: PC_PDB_2019 IMovementQueryState (slot 2 is CanIgnoreFaceTarget, from MovementAgentActorState's table)
struct IMovementQueryState
{
    virtual ~IMovementQueryState();
    virtual void unresolved_vfunc_1();
    virtual bool CanIgnoreFaceTarget() const = 0;
};

// src: PC_PDB_2019 MovementAgentActorState (bases MovementPlannerAgent +0x0, IMovementSetState +0x20,
// IMovementQueryState +0x28)
class MovementAgentActorState : public MovementPlannerAgent, public IMovementSetState, public IMovementQueryState
{
public:
    enum STATE
    {
        STATE_MATCHING_FACE_TARGET = 0,
        STATE_FACE_TARGET_MATCHED = 1,
        STATE_FACE_TARGET_INACTIVE = 2
    };

    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData);
    virtual bool CanIgnoreFaceTarget() const;   // 0x142502ca0

private:
    void ComputeOutputAngle(const NiPoint3A& arTargetAngle_WS, NiPoint3A& arOutputAngle_WS);   // 0x142502fa0

public:
    BSPathingFaceTarget CurrentFaceTarget;                       // 30
    unsigned int MyID;                                           // 4c
    IMovementControllerRegisterInterface* pRegisterInterface;    // 50
    STATE eState;                                                // 58
    BSTSmartPointer<MovementParameters> spParameters;            // 60
    BSReadWriteLock Lock;                                        // 68
    int ePriority;                                               // 70
};

// src: PC_PDB_2019 0x142502960
void MovementAgentActorState::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta&, MovementPlannerAgentReturnDataSmallDelta& arRetData)
{
    BSAutoReadLock kLock(&Lock);
    if (!pMovementState->DoGetMovementEnabled())
    {
        NiPoint3 lastFrameOrientation_WS = NiPoint3::ZERO;
        pMovementState->DoGetEulerAngles(lastFrameOrientation_WS);
        arRetData.Angle = WeightedModifier<NiPoint3>(1.0f, lastFrameOrientation_WS);
    }
    else if (eState != STATE_FACE_TARGET_INACTIVE)
    {
        if (CurrentFaceTarget.HasFaceTarget())
        {
            NiPoint3A targetAngle;
            CurrentFaceTarget.ComputeTargetAngle(*pMovementState, targetAngle);
            NiPoint3A outputAngle = NiPoint3::ZERO;
            ComputeOutputAngle(targetAngle, outputAngle);
            float fWeight = 1.0f;
            if (CanIgnoreFaceTarget())
                fWeight = 0.1f;
            // Q14: the parameters are read through a reference bound before the angle is written; the game loads the
            // pointer ahead of the angle stores (a direct member read is scheduled after them)
            const BSTSmartPointer<MovementParameters>& rspParameters = spParameters;
            arRetData.Angle = WeightedModifier<NiPoint3>(fWeight, outputAngle);
            arRetData.spParameters = WeightedModifier<BSTSmartPointer<IMovementParameters> >(0.1f, rspParameters);
        }
    }
}
}   // namespace f4m_142502960
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

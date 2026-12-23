// src/f4staging/f4blk_142540000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142540450
namespace f4m_142540450 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t unk00;
    uint32_t unk04;
};

// src: modding community
template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// Reference-counted object with a virtual destructor; the count sits after the vtable.
class UnkRefCounted28 {
public:
    virtual ~UnkRefCounted28();

    uint32_t refCount;
};

// Reference-counted container kept on the engine heap; the count is its first field.
class Container14249c4f0 {
public:
    ~Container14249c4f0();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

    uint32_t refCount;
};

// Counted reference; the object is deleted when its count drops to zero.
template <class T>
class UnkSmartPointer {
public:
    UnkSmartPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs) {
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0)
                    delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct ArrayPair_141cf7b10 {
    void Clear();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class Unk142540450 {
public:
    void FUN_142540450();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    UnkSmartPointer<UnkRefCounted28> unk28;
    UnkSmartPointer<Container14249c4f0> unk30;
    uint64_t unk38;
    uint64_t unk40;
    ArrayPair_141cf7b10 unk48;
    BSReadWriteLock lock;
};

// Under the write lock, releases both held objects and empties the containers.
void Unk142540450::FUN_142540450()
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> guard(lock);
    unk28 = 0;
    unk30 = 0;
    unk20 = 0;
    unk48.Clear();
    unk38 = 0;
    unk24 = 0;
}
}   // namespace f4m_142540450

// @f4 0x142540a00
namespace f4m_142540a00 {
struct BSReadWriteLock_142540a00
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class Owner_142540a00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float GetScale();   // 0x38
};

struct BSAutoWriteLock_142540a00
{
    explicit BSAutoWriteLock_142540a00(BSReadWriteLock_142540a00* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_142540a00() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_142540a00* lock;
};

struct Path_142540a00
{
    char pad00[0xa0];
    uint32_t count;             // 0xa0
};

bool FUN_14249e9d0(Path_142540a00* path, float a, float b, float* out, void* extra) throw();

struct Segment_142540a00
{
    float FUN_141cf7ea0() throw();
    void FUN_141cf7c40(float v, void* extra) throw();
    char pad[8];
};

struct Agent_142540a00
{
    char pad00[0x10];
    uint32_t state;                     // 0x10
    float base;                         // 0x14
    char pad18[0x20 - 0x18];
    Path_142540a00* path;               // 0x20
    char pad28[0x30 - 0x28];
    uint32_t numPoints;                 // 0x30
    char pad34[0x38 - 0x34];
    Segment_142540a00 segment;          // 0x38
    char pad40[0x78 - 0x40];
    BSReadWriteLock_142540a00 lock;     // 0x78

    bool FUN_142540a00(float step, void* extra);
};

bool Agent_142540a00::FUN_142540a00(float step, void* extra)
{
    BSAutoWriteLock_142540a00 guard(&lock);
    bool result = false;
    if (state == 1 && path && path->count > 0)
    {
        Owner_142540a00* owner = *(Owner_142540a00**)((char*)this - 0x30);
        float desired = owner->GetScale() * step + base;
        float limit = segment.FUN_141cf7ea0();
        if (!(desired >= limit))
        {
            segment.FUN_141cf7c40(desired, extra);
        }
        else
        {
            float out = 0.0f;
            FUN_14249e9d0(path, (float)(numPoints - 1), desired - limit, &out, extra);
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_142540a00

// @f4 0x142540b00
namespace f4m_142540b00 {
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class IMovementControllerRegisterInterface;
class NiPoint3;

class IMovementState {
public:
    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }

    virtual ~IMovementState();
    virtual uint32_t DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation& location) const = 0;
    virtual void DoGetLocation(NiPoint3& location) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& angles) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    uint32_t refCount;
    const IMovementState* movementState;
};

class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); };
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementHandlerAgent { public: virtual ~IMovementHandlerAgent(); };
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight(); };

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const = 0;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool HasPath() const { return nodes.size > 0; }
    void ComputeApproxLocationForDistance(float start, float distance, float& parameter, NiPoint3& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;

private:
    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};

class BSBezierCurve {
public:
    float QApproximateLength() const;
    void GetPositionAtDistance(float distance, NiPoint3& position) const;
    void GetTangentAtDistance(float distance, NiPoint3& tangent) const;

private:
    BSTArray<NiPoint3> controlPoints;
    BSTArray<float> arcLengths;
};

class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const;

private:
    enum State { kFollowingPath = 1 };
    State state;
    float curveDistance;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> path;
    float approximateSolutionDistance;
    float solutionDistanceTraveled;
    uint32_t currentPathNodeIndex;
    uint32_t lastPathNodeIndex;
    BSBezierCurve curve;
    uint32_t id;
    IMovementControllerRegisterInterface* registerInterface;
    mutable BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x142540b00
bool MovementAgentPathFollowerFlight::CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                                                NiPoint3& direction) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(lock);
    bool found = false;
    if (state == kFollowingPath && path && path->HasPath()) {
        const float distance = movementState->GetCurrentSpeed() * seconds + curveDistance;
        const float length = curve.QApproximateLength();
        if (!(distance >= length)) {
            curve.GetPositionAtDistance(distance, location);
            curve.GetTangentAtDistance(distance, direction);
            found = true;
        } else {
            float parameter = 0.0f;
            path->ComputeApproxLocationForDistance(static_cast<float>(currentPathNodeIndex - 1), distance - length,
                                                   parameter, location);
            found = path->FindTangentOnPath(parameter, direction);
        }
    }
    return found;
}
}   // namespace f4m_142540b00

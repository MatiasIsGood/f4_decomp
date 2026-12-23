// src/f4staging/f4blk_142500000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x142506460
namespace f4m_142506460 {
struct BSReadWriteLock_142506460
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_142506460
{
    explicit BSAutoWriteLock_142506460(BSReadWriteLock_142506460* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_142506460() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_142506460* lock;
};

struct Point3_142506460
{
    float x, y, z;
};

struct PathCurve_142506460
{
    char unk00[0xA0];
    uint32_t pointCount;        // 0xa0
};

extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;

bool FUN_14249df60(PathCurve_142506460* curve, float t, float length, bool flags, float* distance, Point3_142506460* point, float scale) throw();

class MovementAgentPathFollowerStandard_142506460
{
public:
    virtual void v0();
    bool FUN_142506460(float length, Point3_142506460* outPoint);

    char pad08[0x168 - 0x8];
    float currentT;                         // 0x168
    char pad16c[0x178 - 0x16c];
    BSReadWriteLock_142506460 lock;         // 0x178
    uint32_t state;                         // 0x180
    char pad184[0x190 - 0x184];
    PathCurve_142506460* volatile curve;             // 0x190
};

bool MovementAgentPathFollowerStandard_142506460::FUN_142506460(float length, Point3_142506460* outPoint)
{
    BSAutoWriteLock_142506460 guard(&lock);
    bool result = false;
    uint32_t s = state;
    if (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8
        || s == 13 || s == 15 || s == 16 || s == 17)
    {
        PathCurve_142506460* c = curve;
        if (c && c->pointCount != 0)
        {
            float distance = DAT_142c4b1f0;
            result = FUN_14249df60(curve, currentT, length, true, &distance, outPoint, DAT_142c48d60);
        }
    }
    return result;
}
}   // namespace f4m_142506460

// @f4 0x142506780
namespace f4m_142506780 {
extern "C" {
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);
float FUN_14250a360(const void*, float);
}

struct BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lock;
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct PathingData {
    uint8_t m00[0xa0];
    uint32_t sizeA0;
};

struct MovementAgentPathFollowerStandard {
    uint8_t m00[0x190];
    float dist190;
    uint8_t m194[12];
    BSReadWriteLock lock1a0;
    uint32_t state1a8;
    uint8_t m1ac[12];
    PathingData* path1b8;
};

struct PathFollowerSub {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    PathingData* path190;
    const MovementAgentPathFollowerStandard* Base() const {
        return (const MovementAgentPathFollowerStandard*)((const char*)this - 0x28);
    }
};

// src: PC_PDB_2019 0x142506780
bool fn_142506780(const PathFollowerSub* self, float* afDist) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    const MovementAgentPathFollowerStandard* base = self->Base();
    uint32_t s = base->state1a8;
    bool res;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && base->path1b8 && base->path1b8->sizeA0 && self->path190) {
        res = true;
        *afDist = FUN_14250a360(base, self->dist168);
    } else {
        res = false;
    }
    return res;
}
}   // namespace f4m_142506780

// @f4 0x142506830
namespace f4m_142506830 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool FUN_14250ae30(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: reasoned layout from this function: the path's settings (a 2-bit mode at +0x83)
struct StandardPathSettings {
    uint8_t unk00[0x83];
    uint8_t mode;  // 83 (low two bits)
};

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardPathNodes {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardTimeView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;              // 178
    void* unk180;
    StandardPathSettings* settings;    // 188
    StandardPathNodes* path;           // 190
    uint8_t unk198[0x1b8 - 0x198];
    float time;                        // 1B8
};

// src: RTTI (slot 18 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Under the follower's read lock runs FUN_14250ae30 at the follower's time, or at the last node for a path in
// mode 1.
bool FUN_142506830(PathFollowerStandardTimeView* part, void* result)
{
    BSAutoReadLock locker(&part->lock);
    float time = part->time;
    if (part->settings && (part->settings->mode & 3) == 1) {
        time = static_cast<float>(part->path->nodeCount - 1);
    }
    return FUN_14250ae30(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28), time, result);
}
}   // namespace f4m_142506830

// @f4 0x1425068d0
namespace f4m_1425068d0 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

class BSPathingRequest
{
public:
    char pad00[0x83];
    uint8_t ucFlags;                // 0x83
};

class BSPathingSolution
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const throw();

    char pad00[0xa0];
    uint32_t uiNumNodes;            // 0xa0
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    char pad08[0x10];
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const;

private:
    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const throw();

public:
    char pad030[0x1a0 - 0x30];
    mutable BSReadWriteLock Lock;                       // 0x1a0
    uint32_t eState;                                    // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;        // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;          // 0x1b8
    char pad1c0[0x1e0 - 0x1c0];
    float fPointOnRadiusParameter;                      // 0x1e0
};

// src: PC_PDB_2019 0x1425068d0
bool MovementAgentPathFollowerStandard::GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const
{
    BSAutoReadLock lock(&Lock);
    float fParameter = fPointOnRadiusParameter;
    if (spRequest && (spRequest->ucFlags & 3) == 1)
        fParameter = (float)(spPath->uiNumNodes - 1);
    if (spPath
        && GetDistanceToParameterImpl(fParameter, arfRetDistance)
        && spPath->ComputeLocationFromParameter(fParameter, arRetStoppingPoint))
        return true;
    return false;
}
}   // namespace f4m_1425068d0

// @f4 0x1425069b0
namespace f4m_1425069b0 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool FUN_14250ae30(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardBaseView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;  // 178 (MovementAgentPathFollowerStandard + 1A0)
};

// src: RTTI (slot 17 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Runs FUN_14250ae30 on the full follower under the follower's read lock.
bool FUN_1425069b0(PathFollowerStandardBaseView* base, float time, void* result)
{
    BSAutoReadLock locker(&base->lock);
    return FUN_14250ae30(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(base) - 0x28), time, result);
}
}   // namespace f4m_1425069b0

// @f4 0x142506a20
namespace f4m_142506a20 {
class MovementMessage;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint64_t unk00[6];
    BSPathingLocation& operator=(const BSPathingLocation& rhs);
};

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

class BSPathingSolution
{
public:
    uint64_t unk00[18];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodesA;

    const BSPathingNode* GetNode(uint32_t index) const
    {
        return index < NodesA.size ? &NodesA[index] : 0;
    }
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    uint64_t unk08;
    uint64_t unk10;
};

class IMovementPlannerAgent
{
public:
    virtual ~IMovementPlannerAgent();
};

class IMovementPathManagerAgent
{
public:
    virtual ~IMovementPathManagerAgent();
};

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_STATE
    {
        kState0 = 0
    };

    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const;

    uint64_t unk30[47];
    PATH_FOLLOWER_STATE eState;
    uint32_t unk1AC;
    void* spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    uint64_t unk1C0[5];
    uint32_t unk1E8;
    uint32_t uiNextNodeWithAction;

    bool IsInPathState() const
    {
        uint32_t s = static_cast<uint32_t>(eState);
        return s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17;
    }
    bool HasPath() const
    {
        return IsInPathState() && spPath.pPtr && spPath.pPtr->NodesA.size != 0;
    }
};

// src: PC_PDB_2019 0x142506a20
bool MovementAgentPathFollowerStandard::GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const
{
    if (HasPath() && uiNextNodeWithAction < spPath.pPtr->NodesA.size)
    {
        const BSPathingNode& node = spPath.pPtr->NodesA[uiNextNodeWithAction];
        bool bFound = node.GetActionAtNode(aspOutAction);
        if (bFound)
        {
            arfOutParameter = static_cast<float>(uiNextNodeWithAction);
            arOutLocation = node.Location;
        }
        return bFound;
    }
    return false;
}
}   // namespace f4m_142506a20

// @f4 0x142506c60
namespace f4m_142506c60 {
// The agent that owns the path follower; slot 3 writes its current position.
struct MovementAgent {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void GetPosition(__m128* position);
};

struct MovementPath {
    char unknown00[0xa0];
    int32_t pointCount;  // A0
};

struct MovementParameters {
    char unknown00[0xc0];
    float speed;  // C0
};

// A 16-byte aligned point (x, y, z, w).
struct PathPoint {
    float x, y, z, w;
};

// The offset between two points, as a 16-byte vector.
struct PathOffset {
    __m128 v;
};

inline PathOffset operator-(const PathPoint& a, const __m128& b)
{
    PathOffset result = { _mm_sub_ps(_mm_load_ps(&a.x), b) };
    return result;
}

// States 1-4, 6-8, 13 and 15-17 follow a path.
inline bool IsFollowingState(uint32_t state)
{
    return state == 1 || state == 2 || state == 3 || state == 4 || state == 6 || state == 7 || state == 8 ||
           state == 13 || state == 15 || state == 16 || state == 17;
}

// Follow the path from `start` towards `target`.
bool FUN_142568aa0(MovementPath* path, const PathOffset* offset, float speed, float radius, const PathPoint* target, void* result);

// The path-following interface of MovementAgentPathFollowerStandard (it sits 0x18 bytes into the object).
struct MovementAgentPathFollowerStandard {
    void* vftable;                   // 000
    char unknown008[0x150];
    PathPoint target;                // 158
    float radius;                    // 168
    char unknown16c[0x14];
    uint32_t state;                  // 180
    MovementParameters* parameters;  // 188
    MovementPath* path;              // 190

    bool FUN_142506c60(void* result);
};

// src: RTTI - MovementAgentPathFollowerStandard, virtual function slot 26.
bool MovementAgentPathFollowerStandard::FUN_142506c60(void* result)
{
    if (!IsFollowingState(state))
    {
        return false;
    }
    if (path == NULL || path->pointCount == 0)
    {
        return false;
    }
    MovementAgent* agent = *reinterpret_cast<MovementAgent**>(reinterpret_cast<char*>(this) - 0x18);
    __m128 position;
    agent->GetPosition(&position);
    float speed = parameters->speed;
    PathOffset offset = target - position;
    return FUN_142568aa0(path, &offset, speed, radius, &target, result);
}
}   // namespace f4m_142506c60

// @f4 0x142506d10
namespace f4m_142506d10 {
struct PathPoints
{
    uint8_t unk00[0xa0];
    uint32_t count;  // A0
};

struct PathFollower
{
    uint8_t unk00[0x168];
    float progress;  // 168
    uint8_t unk16C[0x190 - 0x16c];
    PathPoints* path;  // 190

    int32_t FUN_142506d10() const;
};

// Returns how many points of the path are left after the current one, or -1 without a path.
int32_t PathFollower::FUN_142506d10() const
{
    int32_t result = -1;
    if (path)
    {
        uint32_t current = static_cast<uint32_t>(progress);
        result = path->count - current - 1;
    }
    return result;
}
}   // namespace f4m_142506d10

// @f4 0x142506e80
namespace f4m_142506e80 {
extern char DAT_146594890;

class BSPathingFaceTarget
{
public:
    bool HasFaceTarget() const;
};

struct FaceTargetHolder_142506e80
{
    virtual ~FaceTargetHolder_142506e80();
    virtual BSPathingFaceTarget* Get();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void v08();
    virtual void v10();
    virtual FaceTargetHolder_142506e80* GetData(const void* key);
};

struct MovementController_142506e80;
bool FUN_1424cbac0(MovementController_142506e80* p);

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* unk08;
    MovementController_142506e80* pController;
};

class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };

class IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT { kNone, kOne, kTwo, kThree, kFour };
    virtual ~IMovementQueryPathFollowing();
    virtual void v08() const;
    virtual void v10() const;
    virtual void v18() const;
    virtual bool IsFollowing() const = 0;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing
{
public:
    virtual bool IsFollowing() const;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    char pad30[0x198 - 0x30];
    IMovementControllerRegisterInterface* pRegisterInterface;
    char pad1a0[8];
    int eState;
};

// src: PC_PDB_2019 0x142506e80
IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT MovementAgentPathFollowerStandard::IsPathFollowerTurningInPlace() const
{
    if (IsFollowing())
    {
        switch (eState)
        {
        case 3:
            return kOne;
        case 7:
            return kThree;
        case 16:
        case 17:
            return kTwo;
        }
    }
    else if (pRegisterInterface)
    {
        FaceTargetHolder_142506e80* h = pRegisterInterface->GetData(&DAT_146594890);
        if (h && h->Get()->HasFaceTarget() && !FUN_1424cbac0(pController))
            return kFour;
    }
    return kNone;
}
}   // namespace f4m_142506e80

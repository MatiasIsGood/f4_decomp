// src/f4staging/f4blk_142500000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSReadWriteLock.h"

// @f4 0x1425051c0
namespace f4m_1425051c0 {
class MovementAgentPathFollowerStandard;

void FUN_1425051c0(MovementAgentPathFollowerStandard*)
{
}
}   // namespace f4m_1425051c0

// @f4 0x1425056d0
namespace f4m_1425056d0 {
extern float DAT_1438a6090;

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

union Vec4_1425056d0
{
    __m128 packed;
    float lanes[4];
};

struct PathShape_1425056d0
{
    virtual void unk00_1425056d0();
    virtual void unk01_1425056d0();
    virtual void unk02_1425056d0();
    virtual void getPosition_1425056d0(Vec4_1425056d0* out);
    virtual void unk04_1425056d0();
    virtual void unk05_1425056d0();
    virtual void unk06_1425056d0();
    virtual void unk07_1425056d0();
    virtual void unk08_1425056d0();
    virtual void unk09_1425056d0();
    virtual void unk0a_1425056d0();
    virtual void unk0b_1425056d0();
    virtual void unk0c_1425056d0();
    virtual void unk0d_1425056d0();
    virtual void unk0e_1425056d0();
    virtual void unk0f_1425056d0();
    virtual void unk10_1425056d0();
    virtual void unk11_1425056d0();
    virtual void unk12_1425056d0();
    virtual void unk13_1425056d0();
    virtual void unk14_1425056d0();
    virtual int getShape_1425056d0();
};

struct ShapeHolder_1425056d0
{
    PathShape_1425056d0* shape;
};

struct PathRequest_1425056d0
{
    char pad[0xc0];
    float radius;
};

struct MovementPathManagerUpdateData
{
    float fTimeDelta;
    int eUpdateType;
};

struct MovementPathManagerAgentReturnData
{
    int eResult;
    char pad[56];
    float fFailureRadius;
};

struct Agent_1425056d0
{
    char pad0[0x160];
    Vec4_1425056d0 lastPointOnPath;
    char pad170[0x10];
    char lock[8];
    int state;
    char pad18c[4];
    void* pathRequest;
};

class MovementAgentPathFollowerStandard
{
public:
    virtual void PathManagerUpdate(MovementPathManagerUpdateData const& formal,
                                   MovementPathManagerAgentReturnData& arReturnData); // src: PC_PDB_2019 0x1425056d0
};

static float dot3_1425056d0(__m128 value)
{
    value = _mm_mul_ps(value, value);
    __m128 pair = _mm_shuffle_ps(value, value, 0x99);
    value = _mm_add_ss(value, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    value = _mm_add_ss(value, pair);
    return _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0));
}

void MovementAgentPathFollowerStandard::PathManagerUpdate(
    MovementPathManagerUpdateData const& formal,
    MovementPathManagerAgentReturnData& arReturnData)
{
    Agent_1425056d0* self = (Agent_1425056d0*)this;
    char* lock = self->lock;
    FUN_141b10930(lock);

    arReturnData.eResult = 0;

    if (self->state == 4 || self->state == 13)
    {
        ShapeHolder_1425056d0* holder =
            (ShapeHolder_1425056d0*)((char*)self - 0x10);
        int shape = holder->shape->getShape_1425056d0();

        PathRequest_1425056d0* request =
            (PathRequest_1425056d0*)self->pathRequest;
        float limit = DAT_1438a6090 * request->radius;
        float limitSquared = limit * limit;

        Vec4_1425056d0 delta;
        holder->shape->getPosition_1425056d0(&delta);
        delta.packed = _mm_sub_ps(delta.packed, self->lastPointOnPath.packed);

        float distanceSquared = 0.0f;
        switch (shape)
        {
        case 0:
        case 6:
            distanceSquared = delta.lanes[1] * delta.lanes[1] +
                              delta.lanes[0] * delta.lanes[0];
            break;
        case 1:
            distanceSquared = 0.0f;
            break;
        case 2:
            distanceSquared = 0.0f;
            break;
        case 3:
        case 4:
        case 5:
            distanceSquared = dot3_1425056d0(delta.packed);
            break;
        }

        if (distanceSquared > limitSquared)
            arReturnData.eResult = 3;
    }

    if (lock)
        FUN_141b10bf0(lock);
}
}   // namespace f4m_1425056d0

// @f4 0x142505820
namespace f4m_142505820 {
bool FUN_14250a1c0(char* follower, void* point);

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable, a secondary base at +0x20); the function's name is
// not known. When the full follower does not accept the point (FUN_14250a1c0), clears the point's low two flag bits
// (+0x3B) and sets its distance (+0x40) to the largest float.
void FUN_142505820(char* base, char** point)
{
    if (*point && !FUN_14250a1c0(base - 0x20, *point)) {
        char* target = *point;
        target[0x3B] &= ~3;
        *reinterpret_cast<float*>(target + 0x40) = 3.402823466e+38f;
    }
}
}   // namespace f4m_142505820

// @f4 0x1425059c0
namespace f4m_1425059c0 {
// FUN_1425059c0 -- virtual slot 1 thunk of MovementAgentPathFollowerStandard.
// The incoming object pointer sits 0x48 past the subobject that owns the vtable;
// adjust it back and tail-call that vtable's slot 1.
// src: RTTI (class key and virtual slot from the owner metadata).
struct MovementAgentPathFollowerStandard_Base {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
};

void FUN_1425059c0(void* self) {
    MovementAgentPathFollowerStandard_Base* base =
        (MovementAgentPathFollowerStandard_Base*)((unsigned char*)self - 0x48);
    base->slot1();
}
}   // namespace f4m_1425059c0

// @f4 0x1425059e0
namespace f4m_1425059e0 {
class MovementAgentPathFollowerStandard;

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Copies the six
// 32-bit values at +0x108 (two points) into the output.
void FUN_1425059e0(MovementAgentPathFollowerStandard* object, void* unused, uint32_t* out)
{
    const uint32_t* values = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x108);
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    out[4] = values[4];
    out[5] = values[5];
}
}   // namespace f4m_1425059e0

// @f4 0x142505a30
namespace f4m_142505a30 {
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

// src: reasoned layout. The path being followed: node count (+0x80) and the current node (+0x8C).
struct FollowedPath {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t nodeCount;     // 80
    uint32_t unk84;
    uint32_t unk88;
    uint32_t currentNode;   // 8C
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
class MovementAgentPathFollowerStandard {
public:
    virtual ~MovementAgentPathFollowerStandard();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    BSReadWriteLock lock;   // 178
    uint32_t state;         // 180
    uint32_t unk184;
    void* request;          // 188
    FollowedPath* path;     // 190
};

// src: RTTI (slot 1 of MovementAgentPathFollowerStandard's vtable) and a reasoned name. Whether following is over:
// idle or done, or following a request whose path is on its last node.
bool IsFinished(MovementAgentPathFollowerStandard* follower)
{
    BSAutoReadLock locker(&follower->lock);
    uint32_t state = follower->state;
    bool finished = state == 0 || state == 12 ||
                    (state == 10 && follower->request && follower->path &&
                     follower->path->currentNode == follower->path->nodeCount - 1);
    return finished;
}
}   // namespace f4m_142505a30

// @f4 0x142505ab0
namespace f4m_142505ab0 {
class MovementAgentPathFollowerStandard;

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

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the read
// lock at +0x178, answers whether the state at +0x180 is 9.
bool FUN_142505ab0(MovementAgentPathFollowerStandard* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x178));
    return *reinterpret_cast<uint32_t*>(bytes + 0x180) == 9;
}
}   // namespace f4m_142505ab0

// @f4 0x142505b00
namespace f4m_142505b00 {
float FUN_142505b00(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x168);
}
}   // namespace f4m_142505b00

// @f4 0x142505b10
namespace f4m_142505b10 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct MovementAgentPathFollowerStandard {
    uint8_t headerBytes[0x178];
    BSReadWriteLock Lock;
    uint32_t eState;
};

// src: PC_PDB_2019 0x142505b10
bool fn_142505b10(const MovementAgentPathFollowerStandard* self) {
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->Lock));
    uint32_t s = self->eState;
    bool res = (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 ||
                s == 10 || s == 11 || s == 13 || s == 15 || s == 16 || s == 17);
    return res;
}
}   // namespace f4m_142505b10

// @f4 0x142505b70
namespace f4m_142505b70 {
// The engine's read/write lock.  src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    char m_pad000[8];
};

// A path-following movement agent.  src: PC_PDB_2019 (MovementAgentPathFollowerStandard)
class MovementAgentPathFollowerStandard
{
public:
    virtual bool IsMoving() const;

    char m_pad008[0x170];
    mutable BSReadWriteLock Lock;    // 0x178
    uint32_t eState;         // 0x180
};

// A scoped read lock.  src: reasoned
class BSLockRead
{
public:
    explicit BSLockRead(BSReadWriteLock* apLock) : m_pLock(apLock)
    {
        m_pLock->LockForRead();
    }

    ~BSLockRead()
    {
        if (m_pLock != NULL)
            m_pLock->UnlockRead();
    }

private:
    BSReadWriteLock* m_pLock;
};

// src: PC_PDB_2019 0x142505b70
bool MovementAgentPathFollowerStandard::IsMoving() const
{
    BSLockRead kLock(const_cast<BSReadWriteLock*>(&Lock));

    bool bMoving;
    switch (eState)
    {
    case 4:
    case 13:
    case 15:
        bMoving = true;
        break;
    default:
        bMoving = false;
        break;
    }
    return bMoving;
}
}   // namespace f4m_142505b70

// @f4 0x142505bd0
namespace f4m_142505bd0 {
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

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class StandardPathObject {
public:
    virtual ~StandardPathObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct StandardPathPointer {
    StandardPathObject* object;

    StandardPathPointer& operator=(const StandardPathPointer& other) throw()
    {
        StandardPathObject* next = other.object;
        StandardPathObject* old = object;
        if (next != old) {
            if (next) {
                _InterlockedIncrement(&next->refCount);
            }
            object = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
struct PathFollowerStandardGetView {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;   // 178
    void* unk180;
    void* path;             // 188 (a BSTSmartPointer)
};

// src: RTTI (slot 6 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the
// follower's read lock, copies its path into the output and reports whether there is one.
bool FUN_142505bd0(PathFollowerStandardGetView* follower, StandardPathPointer& path)
{
    BSAutoReadLock locker(&follower->lock);
    StandardPathPointer& current = reinterpret_cast<StandardPathPointer&>(follower->path);
    path = current;
    return current.object != 0;
}
}   // namespace f4m_142505bd0

// @f4 0x142505f20
namespace f4m_142505f20 {
class BSPathingSolution;

struct MovementController
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual float GetSpeed();
};

struct MovementAgentContext
{
    MovementController* pController;    // +0x00
};

class MovementAgentPathFollowerStandard
{
public:
    unsigned char m_unk000[0x160];      // +0x000 (the vfptr is the first eight bytes)
    float fLastParameter;               // +0x168
    unsigned char m_unk16C[0x0C];       // +0x16C
    BSReadWriteLock Lock;               // +0x178
    unsigned int eState;                // +0x180
    unsigned char m_unk184[0x0C];       // +0x184
    const BSPathingSolution* spPath;    // +0x190

    virtual bool CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const;
};

void FUN_141b10930(BSReadWriteLock* apLock);
void FUN_141b10bf0(BSReadWriteLock* apLock);
void FUN_14249e9d0(const BSPathingSolution* apPath, float afParameter, float afDistance, float& arResult, NiPoint3& arPoint);

// src: PC_PDB_2019 0x142505f20
bool MovementAgentPathFollowerStandard::CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const
{
    struct LockRef
    {
        BSReadWriteLock* pLock;
    };

    LockRef lock = { const_cast<BSReadWriteLock*>(&Lock) };
    MovementAgentContext* context = (MovementAgentContext*)((char*)this - 0x18);

    FUN_141b10930(lock.pLock);

    bool result = false;
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 ||
        eState == 8 || eState == 13 || eState == 15 || eState == 16 || eState == 17)
    {
        if (spPath != NULL && *(const unsigned int*)((const char*)spPath + 0xA0) != 0)
        {
            float fDistance = context->pController->GetSpeed() * afTime;
            float fignore = 0.0f;
            FUN_14249e9d0(spPath, fLastParameter, fDistance, fignore, arRetPoint);
            result = true;
        }
    }

    if (lock.pLock != NULL)
        FUN_141b10bf0(lock.pLock);

    return result;
}
}   // namespace f4m_142505f20

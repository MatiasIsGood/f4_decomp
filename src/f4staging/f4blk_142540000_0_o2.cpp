// src/f4staging/f4blk_142540000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142540050
namespace f4m_142540050 {
unsigned char FUN_142540050()
{
    return 12;
}
}   // namespace f4m_142540050

// @f4 0x142540060
namespace f4m_142540060 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142540060() { return 12; }
}   // namespace f4m_142540060

// @f4 0x142540070
namespace f4m_142540070 {
// The record that holds this part at 0x28 (virtual 0x08).
class FUN_142540070_Outer
{
public:
    virtual void Unk00();
    virtual void Run();
};

struct FUN_142540070_Inner
{
    void FUN_142540070();
};

void FUN_142540070_Inner::FUN_142540070()
{
    reinterpret_cast<FUN_142540070_Outer*>(reinterpret_cast<char*>(this) - 0x28)->Run();
}
}   // namespace f4m_142540070

// @f4 0x142540090
namespace f4m_142540090 {
// The record that holds this part at 0x30 (virtual 0x08).
class FUN_142540090_Outer
{
public:
    virtual void Unk00();
    virtual void Run();
};

struct FUN_142540090_Inner
{
    void FUN_142540090();
};

void FUN_142540090_Inner::FUN_142540090()
{
    reinterpret_cast<FUN_142540090_Outer*>(reinterpret_cast<char*>(this) - 0x30)->Run();
}
}   // namespace f4m_142540090

// @f4 0x1425400b0
namespace f4m_1425400b0 {
extern const float DAT_142c48d60;  // a float constant passed twice

struct Self_1425400b0 {
    virtual void Unused0();
    virtual void Update(void* context, float first, float second);
};

// src: RTTI (slot 2 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Calls the object's
// second virtual function with the context it is given and the constant DAT_142c48d60 for both float arguments.
void FUN_1425400b0(Self_1425400b0* object, void* context)
{
    object->Update(context, DAT_142c48d60, DAT_142c48d60);
}
}   // namespace f4m_1425400b0

// @f4 0x1425400d0
namespace f4m_1425400d0 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);

struct ScopedLock_1425400d0
{
    ScopedLock_1425400d0(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedLock_1425400d0()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Source_1425400d0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Owner_1425400d0
{
    char pad00[0xa0];
    void* unkA0;
    uint32_t unkA8;
    uint32_t unkAC;
    uint32_t unkB0;
    uint32_t unkB4;
    uint32_t unkB8;
    uint32_t unkBC;
    uint32_t unkC0;
};

void FUN_1425400d0(Owner_1425400d0* self, const Source_1425400d0* source)
{
    ScopedLock_1425400d0 lock((void*)&self->unkA0);

    self->unkA8 = source->unk00;
    self->unkB8 = source->unk10;
    self->unkAC = source->unk04;
    self->unkB0 = source->unk08;
    self->unkB4 = source->unk0c;
    self->unkBC = source->unk14;
    self->unkC0 = source->unk18;
}
}   // namespace f4m_1425400d0

// @f4 0x142540160
namespace f4m_142540160 {
class MovementAgentPathFollowerFlight;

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

// src: RTTI (slot 1 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Takes and drops
// the read lock at +0x98 and returns the interface at +0xA0.
char* FUN_142540160(MovementAgentPathFollowerFlight* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    {
        BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x98));
    }
    return bytes + 0xA0;
}
}   // namespace f4m_142540160

// @f4 0x1425401b0
namespace f4m_1425401b0 {
class MovementAgentPathFollowerFlight;

bool FUN_1425401b0(const MovementAgentPathFollowerFlight*)
{
    return false;
}
}   // namespace f4m_1425401b0

// @f4 0x1425401c0
namespace f4m_1425401c0 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1425401c0
{
    explicit BSAutoWriteLock_1425401c0(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_1425401c0() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Flight_1425401c0;
void FUN_142541490(Flight_1425401c0* self, void* a, void* b) throw();

// Secondary base of MovementAgentPathFollowerFlight at +0x28.
struct Handler_1425401c0
{
    char pad00[0x90];
    BSReadWriteLock lock;           // 0x90

    void FUN_1425401c0(void* a, void* b);
};

void Handler_1425401c0::FUN_1425401c0(void* a, void* b)
{
    BSAutoWriteLock_1425401c0 guard(&lock);
    FUN_142541490((Flight_1425401c0*)((char*)this - 0x28), a, b);
}
}   // namespace f4m_1425401c0

// @f4 0x142540230
namespace f4m_142540230 {
void FUN_1425419e0(void*, void*);

struct Object {
    uint8_t pad0[0x28];
    uint32_t type;
};

void FUN_142540230(Object* obj, void* arg)
{
    switch (obj->type) {
    case 1:
        FUN_1425419e0((uint8_t*)obj - 0x28, arg);
        break;
    }
}
}   // namespace f4m_142540230

// @f4 0x142540440
namespace f4m_142540440 {
// MovementAgentPathFollowerFlight virtual slot 3 (src: RTTI): clears the output value.
void FUN_142540440(void*, void*, uint32_t* result)
{
    *result = 0;
}
}   // namespace f4m_142540440

// @f4 0x142540530
namespace f4m_142540530 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

void FUN_142540530(Object* object)
{
    object[-7].unknown008();
}
}   // namespace f4m_142540530

// @f4 0x1425407e0
namespace f4m_1425407e0 {
class MovementAgentPathFollowerFlight;

void FUN_1425407e0(MovementAgentPathFollowerFlight*)
{
}
}   // namespace f4m_1425407e0

// @f4 0x1425407f0
namespace f4m_1425407f0 {
class MovementAgentPathFollowerFlight;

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

// src: RTTI (slot 1 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Under the read
// lock at +0x78, answers whether the state at +0x10 is 0 or 3.
bool FUN_1425407f0(MovementAgentPathFollowerFlight* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x78));
    uint32_t state = *reinterpret_cast<uint32_t*>(bytes + 0x10);
    return state == 0 || state == 3;
}
}   // namespace f4m_1425407f0

// @f4 0x142540840
namespace f4m_142540840 {
class MovementAgentPathFollowerFlight;

bool FUN_142540840(const MovementAgentPathFollowerFlight*)
{
    return false;
}
}   // namespace f4m_142540840

// @f4 0x142540850
namespace f4m_142540850 {
// Always returns zero.
float FUN_142540850()
{
    return 0.0f;
}
}   // namespace f4m_142540850

// @f4 0x142540860
namespace f4m_142540860 {
class MovementAgentPathFollowerFlight;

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

// src: RTTI (slot 4 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Under the read lock at +0x78,
// answers whether the state at +0x10 is 1.
bool FUN_142540860(MovementAgentPathFollowerFlight* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x78));
    return *reinterpret_cast<uint32_t*>(bytes + 0x10) == 1;
}
}   // namespace f4m_142540860

// @f4 0x1425408b0
namespace f4m_1425408b0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1425408b0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1425408b0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1425408b0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1425408b0 {
    explicit ReadLockGuard1425408b0(ReadWriteLock1425408b0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1425408b0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1425408b0* lock;
};

// Stand-in for MovementAgentPathFollowerFlight.
struct PathFollowerFlight1425408b0 {
    char pad00[0x10];
    uint32_t state;               // 10
    char pad14[0x64];
    ReadWriteLock1425408b0 lock;  // 78

    bool FUN_1425408b0();
};

// src: RTTI - MovementAgentPathFollowerFlight, virtual function slot 5: whether the state is 1-3, read under the lock.
bool PathFollowerFlight1425408b0::FUN_1425408b0()
{
    ReadLockGuard1425408b0 guard(&lock);
    return state >= 1 && state <= 3;
}
}   // namespace f4m_1425408b0

// @f4 0x142540900
namespace f4m_142540900 {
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

// src: RTTI (.?AVMovementAgentPathFollowerFlight@@); fields from this function
struct PathFollowerFlightView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* path;             // 18 (a BSTSmartPointer)
    uint8_t unk20[0x58];
    BSReadWriteLock lock;   // 78
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class FlightPathObject {
public:
    virtual ~FlightPathObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct FlightPathPointer {
    FlightPathObject* object;

    FlightPathPointer& operator=(const FlightPathPointer& other) throw()
    {
        FlightPathObject* next = other.object;
        FlightPathObject* old = object;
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

// src: RTTI (slot 6 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Under the
// follower's read lock, copies its path into the output and reports whether there is one.
bool FUN_142540900(PathFollowerFlightView* follower, FlightPathPointer& path)
{
    BSAutoReadLock locker(&follower->lock);
    FlightPathPointer& current = reinterpret_cast<FlightPathPointer&>(follower->path);
    path = current;
    return current.object != 0;
}
}   // namespace f4m_142540900

// @f4 0x142540990
namespace f4m_142540990 {
class BSReadWriteLock
{
public:
    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct PathPointer
{
    void* object;

    PathPointer& FUN_14000d7d0(const PathPointer& other);
};

class MovementAgentPathFollowerFlight
{
public:
    virtual ~MovementAgentPathFollowerFlight();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PathPointer path;
    uint64_t unk28[10];
    BSReadWriteLock pathLock;

    bool FUN_142540990(PathPointer& out);
};

// Copies the current path out under the read lock; true when one is set.
bool MovementAgentPathFollowerFlight::FUN_142540990(PathPointer& out)
{
    ReadLockScope scope = { &pathLock };
    scope.lock->FUN_141b10930();
    out.FUN_14000d7d0(path);
    bool result = path.object != 0;
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
    return result;
}
}   // namespace f4m_142540990

// @f4 0x1425409f0
namespace f4m_1425409f0 {
class MovementAgentPathFollowerFlight;

bool FUN_1425409f0(const MovementAgentPathFollowerFlight*)
{
    return false;
}
}   // namespace f4m_1425409f0

// @f4 0x142540c30
namespace f4m_142540c30 {
class MovementAgentPathFollowerFlight;

// src: RTTI (slot 9 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. In state 1 (+0x10)
// reports the distance left (+0x28 minus +0x2C and +0x14, at least 0) in *left; answers whether it is in state 1.
bool FUN_142540c30(MovementAgentPathFollowerFlight* object, float* left)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    bool active = *reinterpret_cast<const uint32_t*>(bytes + 0x10) == 1;
    *left = 0.0f;
    if (active) {
        const float* fields = reinterpret_cast<const float*>(bytes);
        float value = fields[0x28 / 4] - (fields[0x2C / 4] + fields[0x14 / 4]);
        *left = value;
        if (!(value >= 0.0f)) {
            *left = 0.0f;
        }
    }
    return active;
}
}   // namespace f4m_142540c30

// @f4 0x142540e80
namespace f4m_142540e80 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value,
// 12 and 13 two kinds of handle)
class FlightSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void WriteHandle(const void* handle);
    virtual void WriteFormHandle(const void* handle);
};

// src: RTTI (.?AVMovementAgentPathFollowerFlight@@); fields from this function
struct MovementAgentPathFollowerFlightSaveView {
    uint8_t unk00[0x50];
    uint32_t unk50;         // 50
    float unk54;            // 54
    uint8_t unk58[8];       // 58 (a handle)
    uint8_t unk60[8];       // 60 (a handle)
    float unk68;            // 68
    float unk6C;            // 6C
    uint32_t unk70;         // 70
    uint32_t unk74;         // 74
    uint8_t unk78[0x48];    // 78
    uint8_t unkC0[8];       // C0
};

void FUN_142541f40(FlightSaveStream* stream, void* value);   // saves the member at +0x78
void FUN_1425345b0(void* value, FlightSaveStream* stream);   // saves the member at +0xC0

// src: RTTI (slot 11 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Saves the
// agent's values, its two handles and the members at +0x78 and +0xC0.
void FUN_142540e80(MovementAgentPathFollowerFlightSaveView* agent, FlightSaveStream* stream)
{
    stream->WriteUInt32(agent->unk50);
    stream->WriteFloat(agent->unk68);
    stream->WriteFloat(agent->unk6C);
    stream->WriteHandle(agent->unk58);
    stream->WriteFormHandle(agent->unk60);
    stream->WriteFloat(agent->unk54);
    stream->WriteUInt32(agent->unk70);
    stream->WriteUInt32(agent->unk74);
    FUN_142541f40(stream, agent->unk78);
    FUN_1425345b0(agent->unkC0, stream);
}
}   // namespace f4m_142540e80

// @f4 0x142540f30
namespace f4m_142540f30 {
// src: reasoned layout from this function: the load stream's virtual readers (slot 1 a float, 4 a 32-bit value,
// 13 and 14 two kinds of handle)
class FlightLoadStream {
public:
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ReadHandle(void* handle);
    virtual void ReadFormHandle(void* handle);
};

// src: RTTI (.?AVMovementAgentPathFollowerFlight@@); fields from this function
struct MovementAgentPathFollowerFlightLoadView {
    uint8_t unk00[0x50];
    uint32_t unk50;         // 50
    float unk54;            // 54
    uint8_t unk58[8];       // 58 (a handle)
    uint8_t unk60[8];       // 60 (a handle)
    float unk68;            // 68
    float unk6C;            // 6C
    uint32_t unk70;         // 70
    uint32_t unk74;         // 74
    uint8_t unk78[0x48];    // 78
    uint8_t unkC0[8];       // C0
};

void FUN_142541ff0(FlightLoadStream* stream, void* value);   // loads the member at +0x78
void FUN_142534630(void* value, FlightLoadStream* stream);   // loads the member at +0xC0

// src: RTTI (slot 12 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Loads what slot
// 11 saves.
void FUN_142540f30(MovementAgentPathFollowerFlightLoadView* agent, FlightLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk50 = value;
    }
    stream->ReadFloat(&agent->unk68);
    stream->ReadFloat(&agent->unk6C);
    stream->ReadHandle(agent->unk58);
    stream->ReadFormHandle(agent->unk60);
    stream->ReadFloat(&agent->unk54);
    stream->ReadUInt32(&agent->unk70);
    stream->ReadUInt32(&agent->unk74);
    FUN_142541ff0(stream, agent->unk78);
    FUN_142534630(agent->unkC0, stream);
}
}   // namespace f4m_142540f30

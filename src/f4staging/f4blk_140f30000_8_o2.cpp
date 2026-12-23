// src/f4staging/f4blk_140f30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f38090
namespace f4m_140f38090 {
class MovementHandlerAgentDirectControl;

// src: RTTI (slot 3 of MovementHandlerAgentDirectControl's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f38090(MovementHandlerAgentDirectControl* object)
{
}
}   // namespace f4m_140f38090

// @f4 0x140f380a0
namespace f4m_140f380a0 {
struct BSReadWriteLock
{
    uint32_t threadID;
    uint32_t lockValue;

    void FUN_141b10930();
    void FUN_141b10bf0();
};

// Holds a read lock for its lifetime.
struct BSAutoReadLock
{
    BSReadWriteLock* lock;

    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
};

struct LockedData
{
    uint64_t unk00;
};

struct LockedOwner
{
    uint8_t unk00[0x20];
    LockedData data;
    uint8_t unk28[0x28];
    BSReadWriteLock lock;

    LockedData* FUN_140f380a0();
};

LockedData* LockedOwner::FUN_140f380a0()
{
    BSAutoReadLock locker(&lock);
    return &data;
}
}   // namespace f4m_140f380a0

// @f4 0x140f380e0
namespace f4m_140f380e0 {
struct SpinLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

void FUN_141b10930(SpinLock* lock);
void FUN_141b10bf0(SpinLock* lock);

struct LockedScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_141b10930(target);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct State
{
    uint8_t inheritedState[0x2c];
    float value;
    uint8_t synchronizedState[0x20];
    SpinLock lock;
};

float FUN_140f380e0(State* state)
{
    LockedScope scope;
    scope.Enter(&state->lock);
    float value = state->value;
    scope.Leave();
    return value;
}
}   // namespace f4m_140f380e0

// @f4 0x140f38130
namespace f4m_140f38130 {
struct BSReadWriteLock_140f38130
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_140f38130
{
    ReadLocker_140f38130(BSReadWriteLock_140f38130* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_140f38130()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
    BSReadWriteLock_140f38130* lock;
};

// Reasoned: an object whose data at 0x30 is guarded by the lock at 0x50.
struct FUN_140f38130_Owner
{
    void* FUN_140f38130();

    uint8_t                   unk00[0x30];
    uint8_t                   data[0x20]; // 0x30
    BSReadWriteLock_140f38130 lock;       // 0x50
};

// Waits for any writer by taking the read lock once, then returns the data.
void* FUN_140f38130_Owner::FUN_140f38130()
{
    {
        ReadLocker_140f38130 locker(&lock);
    }
    return data;
}
}   // namespace f4m_140f38130

// @f4 0x140f38170
namespace f4m_140f38170 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);

struct ScopedLock_140f38170
{
    ScopedLock_140f38170(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedLock_140f38170()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct SourceData_140f38170
{
    uint32_t x;
    uint32_t y;
    uint32_t z;

    SourceData_140f38170& operator=(const SourceData_140f38170& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct TargetObject_140f38170
{
    char pad00[0x20];
    SourceData_140f38170 current;
    char pad2c[0x10];
    uint32_t flags;
    char pad40[0x10];
    void* unk50;
    SourceData_140f38170 saved;
};

void FUN_140f38170(TargetObject_140f38170* self, const SourceData_140f38170* source)
{
    ScopedLock_140f38170 lock((void*)&self->unk50);

    self->current = *source;
    self->saved = *source;
    self->flags = 0;
}
}   // namespace f4m_140f38170

// @f4 0x140f381e0
namespace f4m_140f381e0 {
struct BSReadWriteLock {
  void UnlockWrite();
};
extern void FUN_141b109b0(BSReadWriteLock *lock);

class ScopedWriteLock {
public:
  explicit ScopedWriteLock(BSReadWriteLock *lock) : lock_(lock) {
    FUN_141b109b0(lock_);
  }
  ~ScopedWriteLock() {
    if (lock_)
      lock_->UnlockWrite();
  }

private:
  BSReadWriteLock *lock_;
};

// src: reasoned update of two scalar values protected by a write lock.
void SetLockedScalarPair(void *object, float value) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x50));
  *reinterpret_cast<uint32_t *>(data + 0x40) = 0;
  *reinterpret_cast<float *>(data + 0x2C) = value;
  *reinterpret_cast<float *>(data + 0x64) = value;
}
}   // namespace f4m_140f381e0

// @f4 0x140f38240
namespace f4m_140f38240 {
// Read/write lock used by the object at +0x50.  src: RTTI (BSReadWriteLock)
struct BSReadWriteLock {
    void UnlockWrite();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void FUN_141b109b0(BSReadWriteLock* lock);   // acquire write lock

struct WriteGuard {
    BSReadWriteLock* lock;
    WriteGuard(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~WriteGuard() { if (lock) lock->UnlockWrite(); }
};

// Source triple copied by the setter.
struct SourceTriple {
    int x;
    int y;
    int z;
};

// Stand-in for the object that owns the lock and the copied position fields.
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int posX;
    int posY;
    int posZ;
    int unk3c;
    int unk40;
    int state;
    uint64_t unk48;
    BSReadWriteLock lock;
    int cachedX;
    int cachedY;
    int cachedZ;
};

// FUN_140f38240
void FUN_140f38240(Target* self, const SourceTriple* src) {
    WriteGuard guard(&self->lock);
    self->posX = src->x; self->posY = src->y; self->posZ = src->z;
    self->cachedX = src->x; self->cachedY = src->y; self->cachedZ = src->z;
    int& s = self->state;
    s = 0;
}
}   // namespace f4m_140f38240

// @f4 0x140f385d0
namespace f4m_140f385d0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_140f385d0
{
    float x;
    float y;
    float z;
};

struct StateData_140f385d0
{
    Vec3_140f385d0 direction;
    uint32_t flags;
    Vec3_140f385d0 rotation;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct Agent_140f385d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    StateData_140f385d0 state;
    uint64_t pRegisterInterface;
    uint64_t lock;
    Vec3_140f385d0 targetDirection;
    float targetSpeedMult;
    Vec3_140f385d0 targetRotationSpeed;
};

// src: PC_PDB_2019 0x140f385d0
void FUN_140f385d0(Agent_140f385d0* agent)
{
    agent->state.direction.x = DAT_145c08da0;
    agent->state.direction.y = DAT_145c08da4;
    agent->state.direction.z = DAT_145c08da8;
    (&agent->state.flags)[0] = 0;
    agent->state.rotation.x = DAT_145c08da0;
    agent->state.rotation.y = DAT_145c08da4;
    agent->state.rotation.z = DAT_145c08da8;
    agent->targetDirection.x = DAT_145c08da0;
    agent->targetDirection.y = DAT_145c08da4;
    agent->targetDirection.z = DAT_145c08da8;
    (&agent->targetSpeedMult)[0] = 0;
    agent->targetRotationSpeed.x = DAT_145c08da0;
    agent->targetRotationSpeed.y = DAT_145c08da4;
    (&agent->targetRotationSpeed.z)[0] = DAT_145c08da8;
    agent->state.unk3c = 0;
    agent->state.unk40 = 0;
    agent->state.unk44 = 0;
}
}   // namespace f4m_140f385d0

// @f4 0x140f38680
namespace f4m_140f38680 {
extern "C" void FUN_140f38680(float* a, float* b, float* c, float d)
{
    float cval = *c;
    if (cval > d) {
        float bval = *b;
        float aval = *a;
        float t = (bval - aval) * d;
        t = t / cval;
        t = t + aval;
        *a = t;
        *c = *c - d;
        return;
    }
    if (cval > 0.0f) {
        *a = *b;
        *c = 0.0f;
    }
}
}   // namespace f4m_140f38680

// @f4 0x140f386d0
namespace f4m_140f386d0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3& operator+=(const NiPoint3& arPoint)
    {
        x += arPoint.x;
        y += arPoint.y;
        z += arPoint.z;
        return *this;
    }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }

    float x, y, z;
};


void FUN_140f386d0(NiPoint3& arCurrent, const NiPoint3& arTarget, float& arTimeLeft, float afDelta)
{
    if (arTimeLeft > afDelta) {
        arCurrent += (arTarget - arCurrent) * afDelta * (1.0f / arTimeLeft);
        arTimeLeft -= afDelta;
    } else if (arTimeLeft > 0.0f) {
        arCurrent = arTarget;
        arTimeLeft = 0.0f;
    }
}
}   // namespace f4m_140f386d0

// @f4 0x140f387b0
namespace f4m_140f387b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f387b0

// @f4 0x140f38800
namespace f4m_140f38800 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f38800

// @f4 0x140f38850
namespace f4m_140f38850 {
// Vtables stored into the object during construction.
extern void* DAT_142d47bd8;
extern void* DAT_142d47c18;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_140f38850(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d47bd8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d47c18;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140f38850

// @f4 0x140f38980
namespace f4m_140f38980 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38980

// @f4 0x140f389d0
namespace f4m_140f389d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f389d0

// @f4 0x140f38a20
namespace f4m_140f38a20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentDirectControl@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl> : public AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38a20

// @f4 0x140f38a70
namespace f4m_140f38a70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f38a70

// @f4 0x140f38ac0
namespace f4m_140f38ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x28];
    void* m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d47b18[];
extern unsigned char DAT_142d47b90[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1424e84c0(Object*, int);

Object* FUN_140f38ac0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d47b18;
    apArg1->m18 = DAT_142d47b90;
    if (apArg1->m48 != 0)
    {
        apArg1->m48 = 0;
    }
    FUN_1424e84c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140f38ac0

// @f4 0x140f38b80
namespace f4m_140f38b80 {
class MemoryManager;
class MovementHandlerAgentDirectControl;
class MovementAgent;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementHandlerAgentDirectControl* FUN_140f37bd0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementHandlerAgentDirectControl* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementHandlerAgentDirectControl* BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x78;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140f37bd0(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f38b80

// @f4 0x140f38bd0
namespace f4m_140f38bd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f38bd0

// @f4 0x140f38bf0
namespace f4m_140f38bf0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f38bf0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f38bf0

// @f4 0x140f38c10
namespace f4m_140f38c10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f38c10(void **item);
};

bool HolderStub::FUN_140f38c10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f38c10

// @f4 0x140f38c50
namespace f4m_140f38c50 {
struct Pair140f38c50 { int value; };

Pair140f38c50* FUN_140f38c50(Pair140f38c50* self, Pair140f38c50* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f38c50

// @f4 0x140f38c60
namespace f4m_140f38c60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f38c60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f38c60

// @f4 0x140f38cb0
namespace f4m_140f38cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f38cb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f38cb0

// @f4 0x140f38d00
namespace f4m_140f38d00 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	volatile unsigned int u20;
};
extern void* DAT_142d47d68[];
void FUN_1424e8480(Object* apThis);
extern void* DAT_142d47de0[];

Object* FUN_140f38d00(Object* apThis)
{
	FUN_1424e8480(apThis);
	apThis->pVtable = DAT_142d47d68;
	apThis->pVtable18 = DAT_142d47de0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140f38d00

// @f4 0x140f38d60
namespace f4m_140f38d60 {
// Returns the address of a process-lifetime object whose one-time setup runs on the first call.
// The setup stores the label "Player Controls Actions Trigger" and registers the teardown at exit.

extern uint32_t DAT_145ad3a38;
extern uint64_t DAT_145ad3a30;
extern uint64_t DAT_142be5240;

void FUN_141b41d40(void* self, const char* text);
void FUN_142936bcc(void* teardown);

void* FUN_140f38d60() {
    if ((DAT_145ad3a38 & 1) == 0) {
        DAT_145ad3a38 |= 1;
        FUN_141b41d40(&DAT_145ad3a30, "Player Controls Actions Trigger");
        FUN_142936bcc(&DAT_142be5240);
    }
    return &DAT_145ad3a30;
}
}   // namespace f4m_140f38d60

// @f4 0x140f38dc0
namespace f4m_140f38dc0 {
extern int DAT_145ad3a38;
extern unsigned char DAT_145ad3a30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5240();

void* FUN_140f38dc0()
{
    if ((DAT_145ad3a38 & 1) == 0)
    {
        DAT_145ad3a38 = DAT_145ad3a38 | 1;
        FUN_141b41d40(DAT_145ad3a30, "Player Controls Actions Trigger");
        FUN_142936bcc(FUN_142be5240);
    }
    return DAT_145ad3a30;
}
}   // namespace f4m_140f38dc0

// @f4 0x140f38e20
namespace f4m_140f38e20 {
uint8_t FUN_140f38e20()
{
    return 0x85;
}
}   // namespace f4m_140f38e20

// @f4 0x140f38e30
namespace f4m_140f38e30 {
uint8_t FUN_140f38e30()
{
    return 0x85;
}
}   // namespace f4m_140f38e30

// @f4 0x140f38e40
namespace f4m_140f38e40 {
class FormHandle {
public:
    FormHandle(const FormHandle& other) : value(other.value) {}
    FormHandle& operator=(const FormHandle& other) { value = other.value; return *this; }

    uint32_t value;
};

class LinkedForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;

    FormHandle FUN_140d89690();
};

class IdSource {
public:
    virtual void Unk00();
    virtual uint32_t GetId();
};

struct HandleWatcher {
    uint64_t unk00;
    uint64_t unk08;
    IdSource* source;
    uint64_t unk18;
    FormHandle handle;
};

LinkedForm* FUN_140152c90(uint32_t id);
class HandleRegistry;
extern HandleRegistry* DAT_1459da218;
void FUN_140f43cb0(HandleRegistry* registry, FormHandle* handle);

// Looks up the source's form; for type 0x41 stores its handle and registers it.
void FUN_140f38e40(HandleWatcher* watcher) {
    LinkedForm* form = FUN_140152c90(watcher->source->GetId());
    if (form && form->formType == 0x41) {
        watcher->handle = form->FUN_140d89690();
        if (DAT_1459da218) {
            FUN_140f43cb0(DAT_1459da218, &watcher->handle);
        }
    }
}
}   // namespace f4m_140f38e40

// @f4 0x140f38ea0
namespace f4m_140f38ea0 {
// MovementHandlerAgentPlayerControlsActionTrigger, virtual function slot 9.  src: RTTI (class and vtable).
// The private field at offset 0x20 mirrors a global action-trigger id; the manager is notified of a change.
struct MovementHandlerAgentPlayerControlsActionTrigger {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int triggerId;  // 0x20
};

extern int DAT_1438cce04;
extern void* DAT_1459da218;

void FUN_140f43d60(void* manager, int* triggerId);

void FUN_140f38ea0(MovementHandlerAgentPlayerControlsActionTrigger* self)
{
    int* triggerId = &self->triggerId;
    if (*triggerId != DAT_1438cce04) {
        if (DAT_1459da218)
            FUN_140f43d60(DAT_1459da218, triggerId);
        *triggerId = DAT_1438cce04;
    }
}
}   // namespace f4m_140f38ea0

// @f4 0x140f38ee0
namespace f4m_140f38ee0 {
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 2 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f38ee0(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}
}   // namespace f4m_140f38ee0

// @f4 0x140f38ef0
namespace f4m_140f38ef0 {
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f38ef0(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}
}   // namespace f4m_140f38ef0

// @f4 0x140f38f00
namespace f4m_140f38f00 {
struct Pair140f38f00 { int value; };

Pair140f38f00* FUN_140f38f00(Pair140f38f00* self, Pair140f38f00* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f38f00

// @f4 0x140f38f10
namespace f4m_140f38f10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f38f10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f38f10

// @f4 0x140f38f90
namespace f4m_140f38f90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f38f90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f38f90

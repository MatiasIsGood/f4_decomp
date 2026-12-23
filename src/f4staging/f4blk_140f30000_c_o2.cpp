// src/f4staging/f4blk_140f30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f3c0e0
namespace f4m_140f3c0e0 {
class MovementPlannerAgentDirectControl;

// src: RTTI (slot 3 of MovementPlannerAgentDirectControl's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3c0e0(MovementPlannerAgentDirectControl* object)
{
}
}   // namespace f4m_140f3c0e0

// @f4 0x140f3c0f0
namespace f4m_140f3c0f0 {
// Takes the read lock.  src: reasoned name
extern "C" void FUN_141b10930(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x30.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x30];
    BSSpinLock lock30;   // +0x30
    uint8_t    pad038[0x08];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* FUN_140f3c0f0(Object* self)
{
    LockGuard guard(self->lock30);
    return &self->field40;
}
}   // namespace f4m_140f3c0f0

// @f4 0x140f3c130
namespace f4m_140f3c130 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ScopedLock_140f3c130
{
    ScopedLock_140f3c130(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock_140f3c130()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;
};

struct Owner_140f3c130
{
    char pad00[0x30];
    void* lock30;
    char pad38[0x50 - 0x38];
    float value50;
};

float FUN_140f3c130(Owner_140f3c130* self)
{
    ScopedLock_140f3c130 lock((void*)&self->lock30);

    return self->value50;
}
}   // namespace f4m_140f3c130

// @f4 0x140f3c180
namespace f4m_140f3c180 {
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

// src: reasoned point update protected by the embedded write lock.
void SetLockedPoint(void *object, const NiPoint3 &point) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x30));
  *reinterpret_cast<NiPoint3 *>(data + 0x40) = point;
}
}   // namespace f4m_140f3c180

// @f4 0x140f3c1e0
namespace f4m_140f3c1e0 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);

struct ScopedWriteLock_140f3c1e0
{
    ScopedWriteLock_140f3c1e0(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedWriteLock_140f3c1e0()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Owner140f3c1e0_140f3c1e0
{
    char pad00[0x30];
    void* unk30;
    char pad38[0x18];
    float unk50;
};

void FUN_140f3c1e0(Owner140f3c1e0_140f3c1e0* self, float value)
{
    ScopedWriteLock_140f3c1e0 lock((void*)&self->unk30);

    self->unk50 = value;
}
}   // namespace f4m_140f3c1e0

// @f4 0x140f3c2c0
namespace f4m_140f3c2c0 {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO
extern NiPoint3 DAT_1438487e0;

class BSPathingFaceTarget
{
public:
    int iType;              // 0x00
    NiPoint3 Direction;     // 0x04
    int iTarget;            // 0x10
    float fMinAngle;        // 0x14
    float fMaxAngle;        // 0x18
    int pad1c;
};
class MovementVector
{
public:
    NiPoint3 Vector;        // 0x00
    int pad0c;
    int iType;              // 0x10
    char pad14[0xc];
};

class MovementPlannerAgentDirectControl
{
public:
    void ClearTargetMovement();

    char MovementPlannerAgent_and_IMovementQueryState[0x28];
    void* pRegisterInterface;           // 0x28
    BSReadWriteLock Lock;               // 0x30
    char pad38[8];
    MovementVector TargetVector;        // 0x40
    BSPathingFaceTarget Target;         // 0x60
};

// src: PC_PDB_2019 0x140f3c2c0
void MovementPlannerAgentDirectControl::ClearTargetMovement()
{
    BSAutoWriteLock lock(&Lock);
    NiPoint3 kDir = DAT_1438487e0;
    Target.iType = 0;
    Target.iTarget = 0;
    Target.Direction = kDir;
    Target.fMinAngle = 3.402823466e+38f;
    Target.fMaxAngle = 3.402823466e+38f;
    TargetVector.Vector = DAT_145c08da0;
    TargetVector.iType = 0;
}
}   // namespace f4m_140f3c2c0

// @f4 0x140f3c360
namespace f4m_140f3c360 {
// Takes the read lock.  src: reasoned name
extern "C" void FUN_141b10930(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x10.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x10];
    BSSpinLock lock10;   // +0x10
    uint8_t    pad018[0x28];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* FUN_140f3c360(Object* self)
{
    LockGuard guard(self->lock10);
    return &self->field40;
}
}   // namespace f4m_140f3c360

// @f4 0x140f3c4c0
namespace f4m_140f3c4c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentDirectControl;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent > {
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
class AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3c4c0

// @f4 0x140f3c510
namespace f4m_140f3c510 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentDirectControl;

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
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f3c510

// @f4 0x140f3c560
namespace f4m_140f3c560 {
// Vtables stored into the object during construction.
extern void* DAT_142d486b8;
extern void* DAT_142d486f8;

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
CreatorObject* FUN_140f3c560(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d486b8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d486f8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140f3c560

// @f4 0x140f3c740
namespace f4m_140f3c740 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3c740

// @f4 0x140f3c790
namespace f4m_140f3c790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3c790

// @f4 0x140f3c7e0
namespace f4m_140f3c7e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementPlannerAgentDirectControl@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl> : public AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3c7e0

// @f4 0x140f3c830
namespace f4m_140f3c830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPlannerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3c830

// @f4 0x140f3c880
namespace f4m_140f3c880 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryState
{
public:
	virtual ~IMovementQueryState() { FUN_1424ef0d0(this); }

	void* FUN_140f3c880(unsigned int flags);
};

void* IMovementQueryState::FUN_140f3c880(unsigned int flags)
{
	this->IMovementQueryState::~IMovementQueryState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3c880

// @f4 0x140f3c8e0
namespace f4m_140f3c8e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentDirectControl;

void FUN_140f3be10(MovementPlannerAgentDirectControl* object);  // MovementPlannerAgentDirectControl's destructor

// src: RTTI (slot 0 of MovementPlannerAgentDirectControl's vtable, .?AVMovementPlannerAgentDirectControl@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentDirectControl* object, unsigned int flags)
{
    FUN_140f3be10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3c8e0

// @f4 0x140f3c940
namespace f4m_140f3c940 {
class MemoryManager;
class MovementPlannerAgentDirectControl;
class MovementAgent;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementPlannerAgentDirectControl* FUN_140f3bd50(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementPlannerAgentDirectControl* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementPlannerAgentDirectControl* BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140f3bd50(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f3c940

// @f4 0x140f3c990
namespace f4m_140f3c990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentDirectControl;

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

// src: RTTI (slot 2 of BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3c990

// @f4 0x140f3c9b0
namespace f4m_140f3c9b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	float f10;
};



void FUN_140f3c9b0(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->f10 = afArg2;
}
}   // namespace f4m_140f3c9b0

// @f4 0x140f3c9d0
namespace f4m_140f3c9d0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f3c9d0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f3c9d0

// @f4 0x140f3c9f0
namespace f4m_140f3c9f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f3c9f0(void **item);
};

bool HolderStub::FUN_140f3c9f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f3c9f0

// @f4 0x140f3ca30
namespace f4m_140f3ca30 {
// FUN_140f3ca30: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ca30 { int value; };
Self140f3ca30* FUN_140f3ca30(Self140f3ca30* self, Self140f3ca30* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ca30

// @f4 0x140f3ca40
namespace f4m_140f3ca40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3ca40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ca40

// @f4 0x140f3ca90
namespace f4m_140f3ca90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f3ca90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f3ca90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f3ca90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140f3ca90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f3ca90(void* context, Entry140f3ca90** item)
{
    EntryManager140f3ca90* manager = DAT_1458cd0a0;
    Entry140f3ca90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f3ca90

// @f4 0x140f3cc70
namespace f4m_140f3cc70 {
extern "C" void FUN_14000da30(void* self, int flag);
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_1424ef0d0(void* self);
extern "C" void FUN_14253cd10(void* self);
extern "C" uint8_t DAT_145ad3b60[];
extern "C" uint8_t DAT_142d488c8[];
extern "C" uint8_t DAT_142d48940[];
extern "C" uint8_t DAT_142d48968[];
extern "C" uint8_t DAT_142d48888[];

struct Cls_140f3cc70 {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    uint8_t unk28[0x70];
    void* unk98;
    void* unka0;
    void* unka8;
};

struct RefCounted_140f3cc70 {
    volatile long refCount;
};

extern "C" void FUN_140f3cc70(Cls_140f3cc70* self)
{
    self->vtbl00 = DAT_142d488c8;
    self->vtbl18 = DAT_142d48940;
    self->vtbl20 = DAT_142d48968;

    void* p = self->unka8;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p, DAT_145ad3b60);
        self->unka8 = nullptr;
    }

    void* pa0 = self->unka0;
    if (pa0 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(pa0);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14000da30(pa0, 1);
        }
    }

    void* p98 = self->unk98;
    if (p98 != nullptr) {
        RefCounted_140f3cc70* rc = reinterpret_cast<RefCounted_140f3cc70*>(p98);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14000da30(p98, 1);
        }
    }

    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 0x58);
    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 0x28);

    self->vtbl20 = DAT_142d48888;
    FUN_1424ef0d0(reinterpret_cast<uint8_t*>(self) + 0x20);

    FUN_14253cd10(self);
}
}   // namespace f4m_140f3cc70

// @f4 0x140f3cd40
namespace f4m_140f3cd40 {
class MovementPlannerArbiter;

extern const void* DAT_145ad3b60;  // an interface id

struct Registry_14253b350 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPlannerArbiter's vtable); the function's name is not known. Keeps the registry it is given at +0xa8 and
// asks it (its second virtual function) for the interface DAT_145ad3b60, stored at +0x20.
void FUN_140f3cd40(MovementPlannerArbiter* object, Registry_14253b350* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14253b350**>(bytes + 0xa8) = registry;
    registry->Find(&DAT_145ad3b60, bytes + 0x20);
}
}   // namespace f4m_140f3cd40

// @f4 0x140f3cd70
namespace f4m_140f3cd70 {
class MovementPlannerArbiter;

extern const void* DAT_145ad3b60;

struct Registry_14253b380 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPlannerArbiter's vtable); the function's name is not known. Withdraws the interface DAT_145ad3b60 from the
// registry kept at +0xa8 (its fifth virtual function) and forgets the registry.
void FUN_140f3cd70(MovementPlannerArbiter* object)
{
    Registry_14253b380*& registry = *reinterpret_cast<Registry_14253b380**>(reinterpret_cast<char*>(object) + 0xa8);
    if (registry) {
        registry->Remove(&DAT_145ad3b60);
        registry = 0;
    }
}
}   // namespace f4m_140f3cd70

// @f4 0x140f3cdb0
namespace f4m_140f3cdb0 {
// FUN_140f3cdb0: MovementPlannerAgentWarp, virtual function slot 7. Resolves the controlled
// object by form ID; when it exists, caches it as an actor (null if it is not one) and records
// whether that actor fails the movement check.

class Actor;

class TESForm
{
public:
    unsigned char pad00[0x1a];
    uint8_t formType;
};

TESForm* FUN_140152c90(uint32_t a_formID);
bool FUN_140d72760(Actor* a_actor);

class MovementAgent
{
public:
    virtual void Unk_00();
    virtual uint32_t GetFormID();
};

class MovementPlannerAgentWarp
{
public:
    virtual void Unk_00();

    void FUN_140f3cdb0();

    void* unk08;
    MovementAgent* agent;
    unsigned char pad18[0x78];
    Actor* actor;
    unsigned char pad98[0x29];
    bool cannotMove;
};

void MovementPlannerAgentWarp::FUN_140f3cdb0()
{
    TESForm* form = FUN_140152c90(agent->GetFormID());
    if (form) {
        Actor* found = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        actor = found;
        cannotMove = !FUN_140d72760(found);
    }
}
}   // namespace f4m_140f3cdb0

// @f4 0x140f3ce00
namespace f4m_140f3ce00 {
void FUN_140f3ce00(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x90) = 0;
}
}   // namespace f4m_140f3ce00

// @f4 0x140f3ce20
namespace f4m_140f3ce20 {
extern int DAT_145ad3b98;
extern unsigned char DAT_145ad3b90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5710();

void* FUN_140f3ce20()
{
    if ((DAT_145ad3b98 & 1) == 0)
    {
        DAT_145ad3b98 = DAT_145ad3b98 | 1;
        FUN_141b41d40(DAT_145ad3b90, "FailSafe Warp");
        FUN_142936bcc(FUN_142be5710);
    }
    return DAT_145ad3b90;
}
}   // namespace f4m_140f3ce20

// @f4 0x140f3ce80
namespace f4m_140f3ce80 {
extern int DAT_145ad3b98;
extern unsigned char DAT_145ad3b90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be5710();

void* FUN_140f3ce80()
{
    if ((DAT_145ad3b98 & 1) == 0)
    {
        DAT_145ad3b98 = DAT_145ad3b98 | 1;
        FUN_141b41d40(DAT_145ad3b90, "FailSafe Warp");
        FUN_142936bcc(FUN_142be5710);
    }
    return DAT_145ad3b90;
}
}   // namespace f4m_140f3ce80

// @f4 0x140f3cee0
namespace f4m_140f3cee0 {
unsigned char FUN_140f3cee0()
{
    return 0x8b;
}
}   // namespace f4m_140f3cee0

// @f4 0x140f3cef0
namespace f4m_140f3cef0 {
// FUN_140f3cef0: returns the constant 139 in an 8-bit result.
unsigned char FUN_140f3cef0()
{
	return 139;
}
}   // namespace f4m_140f3cef0

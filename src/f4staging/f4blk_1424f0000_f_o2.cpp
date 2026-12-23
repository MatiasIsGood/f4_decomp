// src/f4staging/f4blk_1424f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1424ff000
namespace f4m_1424ff000 {
class BSReadWriteLock;
class MemoryManager;
void FUN_1424ff000(uint8_t *self);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class MemoryManager {
    friend void FUN_1424ff000(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_14302fe88;
extern uint8_t DAT_14302fec8;
extern uint8_t DAT_14302ff48;
extern uint8_t DAT_14302ffe8;
extern uint8_t DAT_143030028;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_146594830;
extern uint8_t DAT_146594838;
uint8_t * FUN_14000da30(uint8_t *, uint32_t);

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);
void FUN_14249c4f0(uint8_t *);
uint8_t FUN_1424ef0d0(uint8_t *);
void FUN_14253a2f0(uint8_t *);

void FUN_1424ff000(uint8_t *self)
{
    struct { uint8_t *v; } w_this_00;
    int *v1;
    int64_t *v2;
    uint8_t *this_01;
    uint8_t *this_02;
    uint64_t *v3;

    w_this_00.v = (uint8_t *)(self + 0x68);
    *(uint8_t ***)self = (uint8_t **)(&DAT_14302ff48);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&DAT_14302ffe8);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_143030028);
    ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
    v2 = *(int64_t **)(self + 0x40);
    if (v2 != (int64_t *)0x0) {
        (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x20))(v2,&DAT_146594830);
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x40) + 0x20))(*(int64_t **)(self + 0x40),&DAT_146594838);
        *(uint64_t *)(self + 0x40) = 0;
    }
    if (w_this_00.v != (uint8_t *)0x0) {
        ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
    }
    this_01 = *(uint8_t **)(self + 0x60);
    if (this_01 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_01) == 0) {
            FUN_14000da30(this_01,1);
        }
    }
    this_02 = *(uint8_t **)(self + 0x58);
    if (this_02 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_02) == 0) {
            FUN_14249c4f0(this_02);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_02), false);
        }
    }
    v3 = *(uint64_t **)(self + 0x50);
    if (v3 != (uint64_t *)0x0) {
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v3)(v3,1);
        }
    }
    if (*(int64_t *)(self + 0x28) != 0) {
        FUN_141b111f0((uint8_t *)(self + 0x28));
        *(uint32_t *)(self + 0x38) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x38));
    FUN_141b11250((uint8_t *)(self + 0x28));
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_14302fec8);
    FUN_1424ef0d0(self + 0x20);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&DAT_14302fe88);
    FUN_1424ef0d0(self + 0x18);
    FUN_14253a2f0((uint8_t *)self);
    return;
}
}   // namespace f4m_1424ff000

// @f4 0x1424ff180
namespace f4m_1424ff180 {
extern char DAT_146594840;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1424ff180() const;
};

const void* BGSProcedureRangeExecState::FUN_1424ff180() const
{
    return &DAT_146594840;
}
}   // namespace f4m_1424ff180

// @f4 0x1424ff190
namespace f4m_1424ff190 {
extern int DAT_146594858;
extern unsigned char DAT_146594850[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02790();

void* FUN_1424ff190()
{
    if ((DAT_146594858 & 1) == 0)
    {
        DAT_146594858 = DAT_146594858 | 1;
        FUN_141b41d40(DAT_146594850, "Path Manager Arbiter");
        FUN_142936bcc(FUN_142c02790);
    }
    return DAT_146594850;
}
}   // namespace f4m_1424ff190

// @f4 0x1424ff1f0
namespace f4m_1424ff1f0 {
extern int DAT_146594858;
extern unsigned char DAT_146594850[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02790();

void* FUN_1424ff1f0()
{
    if ((DAT_146594858 & 1) == 0)
    {
        DAT_146594858 = DAT_146594858 | 1;
        FUN_141b41d40(DAT_146594850, "Path Manager Arbiter");
        FUN_142936bcc(FUN_142c02790);
    }
    return DAT_146594850;
}
}   // namespace f4m_1424ff1f0

// @f4 0x1424ff250
namespace f4m_1424ff250 {
class MovementPathManagerArbiter;

bool FUN_1424ff250(const MovementPathManagerArbiter*)
{
    return true;
}
}   // namespace f4m_1424ff250

// @f4 0x1424ff260
namespace f4m_1424ff260 {
// Always true (a trivial override).
bool FUN_1424ff260()
{
    return true;
}
}   // namespace f4m_1424ff260

// @f4 0x1424ff270
namespace f4m_1424ff270 {
class MovementPathManagerArbiter;

struct Source_1424ff270 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x70.
void FUN_1424ff270(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x70) = (*reinterpret_cast<Source_1424ff270**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424ff270

// @f4 0x1424ff2a0
namespace f4m_1424ff2a0 {
extern "C" void* DAT_146594830;
extern "C" void* DAT_146594838;

struct VTable_1424ff2a0 {
    void* unk00;
    void (*func08)(void* self, void* key, void* out);
};

struct Object_1424ff2a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void FUN_1424ff2a0(Object_1424ff2a0* self, void* obj)
{
    self->unk40 = obj;
    VTable_1424ff2a0* vtable = *reinterpret_cast<VTable_1424ff2a0**>(obj);
    vtable->func08(obj, &DAT_146594830, &self->unk18);
    VTable_1424ff2a0* vtable2 = *reinterpret_cast<VTable_1424ff2a0**>(obj);
    vtable2->func08(obj, &DAT_146594838, &self->unk20);
}
}   // namespace f4m_1424ff2a0

// @f4 0x1424ff2f0
namespace f4m_1424ff2f0 {
uint64_t FUN_141b109b0(uint64_t);
uint64_t FUN_141b10c00(uint64_t);
class DispatchInterface1424ff2f0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424ff2f0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_146594830[];
extern unsigned char DAT_146594838[];

uint64_t FUN_1424ff2f0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_141b109b0(arg1 + 0x68);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value2 == 0) {
        if (arg1 + 0x68 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = FUN_141b10c00(arg1 + 0x68);
        return callResult2;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1424ff2f0_2c*>(value2)->Invoke(reinterpret_cast<uintptr_t>(DAT_146594830));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1424ff2f0_3d*>(value5)->Invoke(reinterpret_cast<uintptr_t>(DAT_146594838));
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = 0;
    if (arg1 + 0x68 == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = FUN_141b10c00(arg1 + 0x68);
    return callResult4;
}
}   // namespace f4m_1424ff2f0

// @f4 0x1424ff360
namespace f4m_1424ff360 {
void FUN_142500330();

void FUN_1424ff360(void)
{
    FUN_142500330();
    return;
}
}   // namespace f4m_1424ff360

// @f4 0x1424ff370
namespace f4m_1424ff370 {
void FUN_142500330();

void FUN_1424ff370(void)
{
    FUN_142500330();
    return;
}
}   // namespace f4m_1424ff370

// @f4 0x1424ff380
namespace f4m_1424ff380 {
// 0x1424ff380

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lock;
    BSAutoWriteLock(BSReadWriteLock& l) : lock(&l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

struct Listener {
    virtual void v00();
    virtual void v08();
    virtual void OnState2(void* a, void* b);
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void OnStateOther();
};

struct Factory {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual Listener* Create(void* arg);
};

struct FactoryHolder {
    Factory* factory;
};

template <class T>
class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + idx;
            if (slot) {
                *slot = item;
            }
        }
    }
};

struct Manager {
    virtual void v00();
    virtual void* GetArg();
    char pad08[0x20];
    ListenerArray<Listener*> listeners;
    char pad40[0x08];
    int32_t state;
    uint32_t pad4C;
    uint64_t field50;
    uint64_t field58;
    uint64_t pad60;
    BSReadWriteLock lock;
};

extern "C" bool FUN_1424ff380(Manager* self, const FactoryHolder* holder) {
    BSAutoWriteLock guard(self->lock);
    Factory* factory = holder->factory;
    bool ok = false;
    if (factory) {
        Listener* item = factory->Create(self->GetArg());
        ok = (item != nullptr);
        if (ok) {
            self->listeners.Add(item);
            switch (self->state) {
            case 0:
            case 1:
            case 3:
                item->OnStateOther();
                break;
            case 2:
                item->OnState2(&self->field50, &self->field58);
                break;
            }
        }
    }
    return ok;
}
}   // namespace f4m_1424ff380

// @f4 0x1424ff490
namespace f4m_1424ff490 {
struct BSReadWriteLock {
    volatile int32_t writerThread;
    volatile int32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);  // lock for write
void FUN_141b10c00(BSReadWriteLock* lock);  // unlock for write

struct BSWriteLocker {
    BSWriteLocker(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSWriteLocker()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
    BSReadWriteLock* lock;
};

struct MovementPathAgentEntry;

struct MovementPathAgent {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual MovementPathAgentEntry* GetEntry(void* arbiterType);
};

struct MovementPathAgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    MovementPathAgentEntry*& operator[](uint32_t index) { return static_cast<MovementPathAgentEntry**>(data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - 1;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(MovementPathAgentEntry*));
        size -= count;
    }
};

class MovementPathManagerArbiter {
public:
    virtual void Unk00();
    virtual void* GetType();
    bool RemoveAgent(MovementPathAgent* const& agent) throw();

    char unk08[0x20];
    MovementPathAgentArray agents;
    char unk40[0x28];
    BSReadWriteLock lock;
};

// src: reasoned name (MovementPathManagerArbiter virtual slot 16; removes the agent's entry from the list)
bool MovementPathManagerArbiter::RemoveAgent(MovementPathAgent* const& agent) throw()
{
    BSWriteLocker locker(&lock);
    bool removed = false;
    MovementPathAgent* current = agent;
    if (current) {
        MovementPathAgentEntry* entry = current->GetEntry(GetType());
        removed = entry != 0;
        if (removed) {
            uint32_t index = static_cast<uint32_t>(-1);
            for (uint32_t i = 0; i < agents.size && index == static_cast<uint32_t>(-1); ++i) {
                if (agents[i] == entry)
                    index = i;
            }
            agents.RemoveFast(index, 1);
        }
    }
    return removed;
}
}   // namespace f4m_1424ff490

// @f4 0x1424ff580
namespace f4m_1424ff580 {
extern "C" void FUN_141b109b0(void* self);
extern "C" void FUN_141b10c00(void* self);

struct Cls_1424ff580 {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x8];
    uint32_t field38;
    uint8_t unk3c[0x2c];
    uint8_t lock68[0x10];
};

extern "C" void FUN_1424ff580(Cls_1424ff580* self)
{
    uint8_t* lock = self->lock68;
    FUN_141b109b0(lock);
    if (self->ptr28 != nullptr) {
        self->field38 = 0;
    }
    if (lock != nullptr) {
        FUN_141b10c00(lock);
    }
}
}   // namespace f4m_1424ff580

// @f4 0x1424ff7d0
namespace f4m_1424ff7d0 {
// Pathing request: only the request's restriction word is read here.
class BSPathingRequest {
public:
    unsigned char reserved[0xd8];
    uint32_t restrictionFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

// Agents are notified through virtual slot 4 of their interface.
class IMovementPathManagerAgent {
public:
    virtual void OnActivated() = 0;
    virtual void OnDeactivated() = 0;
    virtual void OnRequestChanged() = 0;
    virtual void OnPathUpdated() = 0;
    virtual void ApplyRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest) = 0;
};

class MovementPathManagerArbiter {
public:
    virtual void SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);

private:
    unsigned char basePadding[8];
    IMovementPathManagerAgent** pAgents;
    unsigned char arrayPadding[8];
    uint32_t agentCount;
};

// src: PC_PDB_2019 0x1424ff7d0
void MovementPathManagerArbiter::SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
{
    BSPathingRequest* pRequest = arspRequest.pPtr;
    bool restricted = ((pRequest->restrictionFlags >> 9) & 1u) != 0;
    if (restricted)
        return;

    for (uint32_t i = 0; i < agentCount; ++i) {
        IMovementPathManagerAgent* pAgent = pAgents[i];
        pAgent->ApplyRequestRestrictions(arspRequest);
    }
}
}   // namespace f4m_1424ff7d0

// @f4 0x1424ffb30
namespace f4m_1424ffb30 {
// Reasoned: the record that holds this part at 0x18.
struct FUN_1424ffb30_Outer
{
    void FUN_142500ce0(bool flag);
    uint8_t unk00[0x18];
};

struct FUN_1424ffb30_Inner
{
    void FUN_1424ffb30();
};

// Forwards to the record with the flag set.
void FUN_1424ffb30_Inner::FUN_1424ffb30()
{
    reinterpret_cast<FUN_1424ffb30_Outer*>(reinterpret_cast<char*>(this) - 0x18)->FUN_142500ce0(true);
}
}   // namespace f4m_1424ffb30

// @f4 0x1424ffcc0
namespace f4m_1424ffcc0 {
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

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class ArbiterRequestObject {
public:
    virtual ~ArbiterRequestObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct ArbiterRequestPointer {
    ArbiterRequestObject* object;

    ArbiterRequestPointer& operator=(const ArbiterRequestPointer& other) throw()
    {
        ArbiterRequestObject* next = other.object;
        ArbiterRequestObject* old = object;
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

// src: RTTI (slot 1 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the arbiter's read
// lock, copies the current request into the output and reports whether there is one.
bool FUN_1424ffcc0(MovementPathManagerArbiter* arbiter, ArbiterRequestPointer& request)
{
    BSAutoReadLock locker(&arbiter->lock);
    ArbiterRequestPointer& current = reinterpret_cast<ArbiterRequestPointer&>(arbiter->currentRequest);
    request = current;
    return current.object != 0;
}
}   // namespace f4m_1424ffcc0

// @f4 0x1424ffdb0
namespace f4m_1424ffdb0 {
class MovementPath;

struct BSReadWriteLock
{
    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct MovementPathPointer
{
    MovementPath* path;
};

struct MovementPathManagerArbiter
{
    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint32_t pathState;         // 28
    uint32_t unk2C;             // 2C
    MovementPath* currentPath;  // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    BSReadWriteLock lock;       // 48

    uint32_t FUN_1424ffdb0(const MovementPathPointer& path);
};

// Maps the state of the current path to a result when the given path is the current one: states 0-2 give 0, state 3
// gives 1; anything else, or another path, gives 2.
uint32_t MovementPathManagerArbiter::FUN_1424ffdb0(const MovementPathPointer& path)
{
    ReadLockScope scope = {&lock};
    scope.lock->FUN_141b10930();
    uint32_t result = 2;
    if (currentPath == path.path)
    {
        switch (pathState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 0;
            break;
        case 2:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        }
    }
    if (scope.lock)
        scope.lock->FUN_141b10bf0();
    return result;
}
}   // namespace f4m_1424ffdb0

// @f4 0x1424ffe30
namespace f4m_1424ffe30 {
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

// src: reasoned layout. A path request handle (the request pointer first).
struct PathRequestHandle {
    void* request;
};

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: RTTI (slot 4 of MovementPathManagerArbiter's vtable) and a reasoned name. For the request the arbiter is
// working on: 1 when its path is done, 0 while it is being built; 2 for any other request.
uint32_t GetPathStatus(MovementPathManagerArbiter* arbiter, const PathRequestHandle& handle)
{
    BSAutoReadLock locker(&arbiter->lock);
    uint32_t status = 2;
    if (arbiter->currentRequest == handle.request) {
        switch (arbiter->pathState) {
        case 0:
            status = 1;
            break;
        case 1:
        case 2:
        case 3:
            status = 0;
            break;
        }
    }
    return status;
}
}   // namespace f4m_1424ffe30

// @f4 0x1424ffeb0
namespace f4m_1424ffeb0 {
class BSPathingRequest;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT {
        REQUEST_QUERY_RESULT_NONE = 0,
        REQUEST_QUERY_RESULT_PROCESSING = 1,
        REQUEST_QUERY_RESULT_COMPLETED = 2
    };
};

class MovementPathManagerArbiter {
public:
    enum PATH_MANAGER_STATE {
        STATE_NONE = 0,
        STATE_QUEUED = 1,
        STATE_PROCESSING = 2,
        STATE_COMPLETED = 3
    };

    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestProcessing(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    PATH_MANAGER_STATE eState;
    uint32_t unk2C;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk38;
    uint64_t unk40;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1424ffeb0
IMovementQueryPathingState::REQUEST_QUERY_RESULT MovementPathManagerArbiter::IsRequestProcessing(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    IMovementQueryPathingState::REQUEST_QUERY_RESULT eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
    if (spRequest.pPtr == aspRequest.pPtr) {
        switch (eState) {
        case STATE_NONE:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        case STATE_QUEUED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_PROCESSING:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_COMPLETED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1424ffeb0

// @f4 0x1424fff30
namespace f4m_1424fff30 {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope1424fff30 {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct Object1424fff30 {
    uint8_t unk00[0x28];
    uint32_t state;
    uint8_t unk2C[0x4];
    void* key;
    uint8_t unk38[0x10];
    BSSpinLock lock;
};

// Whether the object holds this key in state 1, checked under its lock.
uint32_t FUN_1424fff30(Object1424fff30* object, void* const* key)
{
    ReadLockScope1424fff30 scope;
    scope.Enter(object->lock);
    uint32_t result = 0;
    if (object->key == *key && object->state == 1)
        result = 1;
    scope.Leave();
    return result;
}
}   // namespace f4m_1424fff30

// @f4 0x1424fffa0
namespace f4m_1424fffa0 {
struct Record_1424fffa0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int FUN_1424fffa0(const Record_1424fffa0* record)
{
    return record->unk28;
}
}   // namespace f4m_1424fffa0

// @f4 0x1424fffb0
namespace f4m_1424fffb0 {
class MovementPathManagerArbiter;

// src: RTTI (slot 8 of MovementPathManagerArbiter's vtable); the function's name is not known. Returns the 32-bit value
// at +0x28 when the key it is given matches the pointer at +0x30, otherwise -1.
int FUN_1424fffb0(MovementPathManagerArbiter* object, void** key)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x30) == *key) {
        return *reinterpret_cast<int*>(bytes + 0x28);
    }
    return -1;
}
}   // namespace f4m_1424fffb0

// @f4 0x1424fffd0
namespace f4m_1424fffd0 {
class MovementPathManagerArbiter;

struct Stream_1424fffd0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Writes the 32-bit value
// at +0x48 and the members at +0x50 and +0x58 to the stream.
void FUN_1424fffd0(MovementPathManagerArbiter* object, Stream_1424fffd0* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x48));
    stream->WriteFirst(bytes + 0x50);
    stream->WriteSecond(bytes + 0x58);
}
}   // namespace f4m_1424fffd0

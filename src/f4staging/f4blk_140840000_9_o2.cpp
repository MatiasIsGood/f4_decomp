// src/f4staging/f4blk_140840000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <algorithm>
#include <type_traits>

// @f4 0x140849160
namespace f4m_140849160 {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155

void FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char FUN_140853510(Actor* attacker);  // ShouldStopForContactEvent
void FUN_140870280();                 // Fail
void FUN_1411d9300(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* DAT_146a8c8f0;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
void FUN_140849160(CombatBehaviorSideswipe* self, const void* /*event*/)
{
    ContactEvent* contact = DAT_146a8c8f0->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && FUN_140853510(current) != 0)
    {
        FUN_1411d9300(self->spPath);
        if (DAT_146a8c8f0->stateFlag != 1)
            FUN_140870280();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_140849160

// @f4 0x140849260
namespace f4m_140849260 {
struct ByteWriter_140849260
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void FUN_140d0a110(ByteWriter_140849260* writer, uint32_t newCapacity);
void FUN_14108bbf0(ByteWriter_140849260* writer, void* ptr);

struct Record_140849260
{
    uint32_t pad00;
    uint32_t pad04;
    void* ref08;
    void* ref10;
    void* ref18;
    void* ref20;
    void* ref28;
    uint32_t value30;

    void FUN_140849260(ByteWriter_140849260* writer);
};

void Record_140849260::FUN_140849260(ByteWriter_140849260* writer)
{
    FUN_14108bbf0(writer, ref08);
    FUN_14108bbf0(writer, ref10);
    FUN_14108bbf0(writer, ref18);
    FUN_14108bbf0(writer, ref20);
    FUN_14108bbf0(writer, ref28);
    uint32_t value = value30;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)(writer->data + writer->size) = value;
    writer->size = newSize;
}
}   // namespace f4m_140849260

// @f4 0x1408492f0
namespace f4m_1408492f0 {
// Refcounted combat object; the first two vtable slots are its destructor and DeleteThis. // src: PDB 1.10.155
struct CombatObject
{
    virtual ~CombatObject() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +0x08
};

// CombatBehaviorSideswipe // src: PDB 1.10.155
struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatObject* spPath;                      // +0x08
    CombatObject* spAimController;             // +0x10
    CombatObject* spTargetLocationSearch;      // +0x18
    CombatObject* spTargetLocationSearchResult;// +0x20
    CombatObject* spSearchData;                // +0x28
    unsigned int uiConsecutiveSideswipePathFailures; // +0x30
};

CombatObject* FUN_14108b190(void* loadGameBuffer);
void FUN_140d06e20(void* loadGameBuffer, void* data, unsigned int length, unsigned int count);

// CombatBehaviorSideswipe::LoadGame // src: PDB 1.10.155
void FUN_1408492f0(CombatBehaviorSideswipe* thisObj, void* loadGameBuffer)
{
    CombatObject* loaded = FUN_14108b190(loadGameBuffer);
    CombatObject* previous = thisObj->spPath;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        thisObj->spPath = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = FUN_14108b190(loadGameBuffer);
    previous = thisObj->spAimController;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        thisObj->spAimController = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = FUN_14108b190(loadGameBuffer);
    previous = thisObj->spTargetLocationSearch;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        thisObj->spTargetLocationSearch = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = FUN_14108b190(loadGameBuffer);
    previous = thisObj->spTargetLocationSearchResult;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        thisObj->spTargetLocationSearchResult = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    loaded = FUN_14108b190(loadGameBuffer);
    previous = thisObj->spSearchData;
    if (previous != loaded)
    {
        if (loaded != nullptr)
            _InterlockedIncrement(&loaded->m_uiRefCount);
        thisObj->spSearchData = loaded;
        if (previous != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement(&previous->m_uiRefCount);
            if (newRefCount == 0)
                previous->DeleteThis();
        }
    }

    FUN_140d06e20(loadGameBuffer, &thisObj->uiConsecutiveSideswipePathFailures, 4, 4);
}
}   // namespace f4m_1408492f0

// @f4 0x140849440
namespace f4m_140849440 {
// The small sub-object that the owner hands to the engine.  src: reasoned name
struct SubObject {
    uint8_t bytes[3];  // +0x00
};

// The object this initialiser fills in.  src: reasoned name
struct Owner {
    uint8_t flag;         // +0x00
    SubObject sub;        // +0x01
    uint32_t firstFive;   // +0x04
    uint32_t secondFive;  // +0x08
    void* pointer10;      // +0x10
    void* pointer18;      // +0x18
    void* pointer20;      // +0x20
    uint8_t lastFlag;     // +0x28
};

extern "C" void FUN_14085d780(void* subObject);

// Initialises the owner and its sub-object.  src: reasoned name
Owner* InitOwner(Owner* self)
{
    FUN_14085d780(&self->sub);

    self->firstFive = 5;
    self->secondFive = 5;

    // The three references and the trailing flag are cleared as one block.
    memset(&self->pointer10, 0, sizeof(self->pointer10) * 3 + sizeof(self->lastFlag));

    return self;
}
}   // namespace f4m_140849440

// @f4 0x140849480
namespace f4m_140849480 {
// src: reasoned name. A record: a part built at +1, two words, three cleared pointers and a flag.
struct BuiltRecord {
    uint8_t unk00;        // 00
    char part[3];         // 01
    uint32_t first;       // 04
    uint32_t second;      // 08
    char unk0C[4];
    void* pointers[3];    // 10
    bool flag;            // 28
};

void FUN_14085d780(void* part);  // builds the part

// src: reasoned name (a constructor, written out). Builds the part, stores both words and the flag and clears the
// pointers; returns the record.
BuiltRecord* FUN_140849480(BuiltRecord* record, uint32_t first, uint32_t second, bool flag)
{
    FUN_14085d780(record->part);
    record->first = first;
    record->second = second;
    record->pointers[0] = 0;
    record->pointers[1] = 0;
    record->pointers[2] = 0;
    record->flag = flag;
    return record;
}
}   // namespace f4m_140849480

// @f4 0x140849780
namespace f4m_140849780 {
// src: modding community reference-counted object layout
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

// src: modding community packed handle reference count
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    template <class T, class S>
    unsigned int DecRefCountThen(T*& reloaded, S& source)
    {
        const unsigned int count = static_cast<unsigned int>(_InterlockedDecrement(&refCount));
        if ((count & 0x3ff) == 0) {
            DeleteThis();
            reloaded = source.GetAcquiredPointer();
        } else {
            reloaded = source.GetAcquiredPointer();
        }
        return count;
    }
};

// src: modding community reference hierarchy
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR {
public:
    bool IsMovementAnimationDriven() const;
};

// src: modding community intrusive pointer layout
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool HasValue() const { return value != 0; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool HasValue() const { return handle.HasValue(); }

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

__declspec(noalias) bool FUN_140023870(const BSPointerHandle<Actor>& handle, NiPointer<Actor>& result);

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* ptr, const BSPointerHandle<T>& handle) : ptr(ptr), handle(handle) {}

    T* ptr;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x1410332f0
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr() {}
    CombatHandlePtr(const CombatHandlePtrProxy<T>& source)
    {
        T* resolved = source.ptr;
        if (source.handle.HasValue()) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(source.handle, smartPtr);
            resolved = smartPtr.get();
        }
        ptr = resolved;
    }
    T* Resolve(const CombatHandlePtrProxy<T>& source, T*& acquired)
    {
        acquired = 0;
        if (source.handle.HasValue()) {
            FUN_140023870(source.handle, smartPtr);
            acquired = smartPtr.get();
            ptr = acquired;
        } else {
            ptr = source.ptr;
        }
        return ptr;
    }

    T* GetAcquiredPointer() const { return smartPtr.get(); }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    NiPointer<T> smartPtr;
    T* ptr;
};

// src: reasoned names for the controller's actor handles and borrowed references
class CombatController {
    std::aligned_storage<0x68, 8>::type controllerData;
    BSPointerHandle<Actor> attackerHandle;
    BSPointerHandle<Actor> targetHandle;
    std::aligned_storage<0x108, 8>::type combatState;
    Actor* attackerOverride;
    Actor* targetOverride;

public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        BSPointerHandle<Actor> handle = attackerHandle;
        Actor* attacker = attackerOverride;
        return CombatHandlePtrProxy<Actor>(attacker, attacker ? DAT_1438cce04 : handle);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        BSPointerHandle<Actor> handle = targetHandle;
        Actor* target = targetOverride;
        return CombatHandlePtrProxy<Actor>(target, target ? DAT_1438cce04 : handle);
    }
};

// src: reasoned names for the controller used by the active behavior thread
class CombatBehaviorController {
    std::aligned_storage<0x68, 8>::type controllerData;

public:
    CombatController* combatController;
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread {
    std::aligned_storage<0x158, 8>::type threadState;

public:
    CombatBehaviorController* behaviorController;

    void SetFailed(bool failed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x140848320
class CombatBehaviorContextChargingMovement {
public:
    bool CheckMoveTarget() const;
};

class CombatBehaviorAction {};

template <class Context, class Action>
class CombatBehaviorContextChild : public Action {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {};

class CombatNonSupportContactEvent;

template <class Action, class Event>
class CombatBehaviorEventSink {};

// src: PC_PDB_2019 0x1411d8f80
class CombatPath {
public:
    enum SPEED { kDefaultSpeed };
    enum STATE {
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual bool GetPathDestination(class BSPathingLocation& destination) const;
    virtual bool GetPathDistance(float& distance) const;
    virtual bool CalculatePathLocation(float distance, class NiPoint3& location) const;
    virtual void Update();

    STATE GetState() const { return state; }
    void DecRefCount();

private:
    long refCount;
    unsigned int pathFlags;
    unsigned int requestID;
    STATE state;
};

class CombatAimController;
class CombatDisableActionController;

// src: PC_PDB_2019 0x140849780
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent> {
public:
    void Update();
    void Initialize();

private:
    CombatPath::SPEED eSpeed;
    CombatPath::SPEED eGoalSpeed;
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatDisableActionController> spDisableActionController;
    bool bRelentMode;
};

// src: PC_PDB_2019 0x14123c6e0
class CombatAIFormulas {
public:
    static float CalcRelentDistance(Actor* attacker, Actor* target);
};

float FUN_14123c610(Actor* attacker, Actor* target);

// src: PC_PDB_2019 0x1410b6a90
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* attacker, const TESObjectREFR* target);
};

// src: PC_PDB_2019 0x140849780
void CombatBehaviorWithdraw::Update()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->behaviorController->combatController->GetAttacker());
    Actor* const attacker = spattacker;
    Actor* attackerRef = spattacker.GetAcquiredPointer();
    if (!spPath.get()) {
        if ((reinterpret_cast<uintptr_t>(attacker) & 1) != 0) {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        } else {
            if (!attacker->IsMovementAnimationDriven())
                Initialize();
        }
    }

    if (spPath.get()) {
        spPath->Update();
        if (spPath->GetState() == CombatPath::kFailed) {
            CombatBehaviorThread* thread = DAT_146a8c8f0;
            thread->SetFailed(true);
            thread->Ascend();
        } else {
            const CombatPath* __restrict pPath = spPath.get();
            if (static_cast<unsigned int>(pPath->GetState()) - CombatPath::kFirstActiveState <=
                    CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
                GetContext()->CheckMoveTarget()) {
            CombatHandlePtr<Actor> sptarget;
            Actor* targetRef;
            Actor* const target = sptarget.Resolve(
                DAT_146a8c8f0->behaviorController->combatController->GetTarget(), targetRef);
            float distance = FUN_14123c610(attacker, target);
            if (bRelentMode) {
                const float relentDistance = CombatAIFormulas::CalcRelentDistance(attacker, target);
                if (!(distance > relentDistance))
                    distance = relentDistance;
            }

            if (CombatUtilities::CalculateDistanceSquared(attacker, target) >= distance * distance)
                DAT_146a8c8f0->Ascend();
            if (targetRef)
                targetRef->DecRefCountThen(attackerRef, spattacker);
            } else {
                DAT_146a8c8f0->Ascend();
            }
        }
    }
    if (attackerRef) {
        if ((reinterpret_cast<uintptr_t>(attackerRef) & 1) != 0)
            attackerRef->DecRefCount();
        else
            attackerRef->DecRefCount();
    }
}
}   // namespace f4m_140849780

// @f4 0x140849ee0
namespace f4m_140849ee0 {
struct ByteWriter_140849ee0
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

void FUN_140d09eb0(ByteWriter_140849ee0* writer, const void* src, uint32_t elemSize, uint32_t count, int flags);
void FUN_140d0a110(ByteWriter_140849ee0* writer, uint32_t newCapacity);
void FUN_14108bbf0(ByteWriter_140849ee0* writer, void* ptr);

struct Record_140849ee0
{
    uint32_t pad00;
    uint32_t field04;
    uint32_t field08;
    uint32_t pad0c;
    void* ref10;
    void* ref18;
    void* ref20;
    uint8_t flag28;

    void FUN_140849ee0(ByteWriter_140849ee0* writer);
};

void Record_140849ee0::FUN_140849ee0(ByteWriter_140849ee0* writer)
{
    FUN_14108bbf0(writer, ref10);
    FUN_14108bbf0(writer, ref18);
    FUN_14108bbf0(writer, ref20);
    FUN_140d09eb0(writer, &field04, 4, 4, 0);
    FUN_140d09eb0(writer, &field08, 4, 4, 0);
    uint8_t value = flag28;
    uint32_t newSize = writer->size + 1;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    writer->data[writer->size] = value;
    writer->size = newSize;
}
}   // namespace f4m_140849ee0

// @f4 0x140849f90
namespace f4m_140849f90 {
class RefObject {
public:
    virtual void Unknown();
    virtual void Destroy();
    void DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }

    long refCount;
};

struct RefPointer {
    RefObject* object;
    RefPointer& operator=(RefObject* value)
    {
        RefObject* previous = object;
        if (previous != value) {
            if (value) {
                _InterlockedIncrement(&value->refCount);
            }
            object = value;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectHolder {
    uint32_t field00;
    uint32_t firstValue;
    uint32_t secondValue;
    RefPointer first;
    RefPointer second;
    RefPointer third;
    uint8_t lastValue;
    void FUN_140849f90(void* source);
};

RefObject* FUN_14108b190(void* source);
void FUN_140d06e20(void* source, void* value, uint32_t size, uint32_t alignment);

void ObjectHolder::FUN_140849f90(void* source)
{
    first = FUN_14108b190(source);
    second = FUN_14108b190(source);
    third = FUN_14108b190(source);
    FUN_140d06e20(source, &firstValue, 4, 4);
    FUN_140d06e20(source, &secondValue, 4, 4);
    FUN_140d06e20(source, &lastValue, 1, 1);
}
}   // namespace f4m_140849f90

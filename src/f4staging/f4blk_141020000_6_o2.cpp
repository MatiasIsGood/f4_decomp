// src/f4staging/f4blk_141020000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141026010
namespace f4m_141026010 {
class Actor;
class TESForm;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<Actor> ActorHandle;

class CombatActor {
public:
    ActorHandle actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};

class DetectionLevels {
    int16_t levels[2];
};

class BGSWorldLocation {
    NiPoint3 position;
    TESForm* space;
};
class AITimeStamp { float time; };

class CombatTarget : public CombatActor {
    DetectionLevels detectionLevels;
    float stealthPoints;
    BGSWorldLocation lastKnownLocation;
    BGSWorldLocation lastDetectedLocation;
    BGSWorldLocation lastSeenLocation;
    BGSWorldLocation lastVisibleLocation;
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectedEventLocation;
    AITimeStamp lastVisibleTime;
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectedEventTime;
    AITimeStamp lastSuspectedTime;
    AITimeStamp lastLostTime;
    ActorHandle detectingActor;
    uint16_t attackerCount;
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

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }

    const T* GetAt(uint32_t index) const
    {
        return index < size ? &(*this)[index] : 0;
    }
};

class CombatMember;
class CombatGroup {
public:
    bool IsTarget(ActorHandle actor) const;

private:
    uint32_t groupID;
    uint32_t groupIndex;
    BSTArray<CombatTarget> targets;
    BSTArray<CombatMember> members;
    char remainingDataBeforeLock[0x120 - 0x38];
    mutable BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x141026010
bool CombatGroup::IsTarget(ActorHandle actor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
    const uint32_t count = targets.size;
    const ActorHandle actorHandle(actor);
    uint32_t index = -1;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (targets[i].actorHandle == actorHandle)
            index = i;
    }
    return targets.GetAt(index) != 0;
}
}   // namespace f4m_141026010

// @f4 0x1410264d0
namespace f4m_1410264d0 {
extern "C" void FUN_141034730(void* rcx, void* rdx);

void FUN_1410264d0(void* rcx, void* rdx) {
    FUN_141034730((uint8_t*)rdx + 8, (uint8_t*)rcx + 8);
}
}   // namespace f4m_1410264d0

// @f4 0x1410264f0
namespace f4m_1410264f0 {
extern "C" void FUN_1400265b0(void* self, uint32_t count);

struct Cls_1410264f0 {
    uint8_t unk00[0x8];
    uint8_t* data;
    uint8_t unk10[0x8];
    uint32_t count;
};

struct Cls_1410264f0_arg {
    uint32_t* out;
};

extern "C" void FUN_1410264f0(Cls_1410264f0* self, Cls_1410264f0_arg* arg)
{
    FUN_1400265b0(arg, self->count);
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            uint8_t* data = self->data;
            uint32_t* out = arg->out;
            uint32_t value = *reinterpret_cast<uint32_t*>(data + static_cast<uint64_t>(i) * 0xD0);
            out[i] = value;
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_1410264f0

// @f4 0x1410266b0
namespace f4m_1410266b0 {
struct CombatMember;
struct Actor;

extern "C" {
bool FUN_140023740(void* handle, void* smartPointerObject);
char FUN_141026550(void* group, Actor* actor);
CombatMember* FUN_141030430(void* group, Actor* actor);
void FUN_141024980(CombatMember* destination, const CombatMember* source);
}

// Handle-reference sub-object of an Actor: the game's BSHandleRefObject sits at
// offset 0x20 of Actor, with its vtable first and the intrusive count after it.
struct HandleRefObject
{
    void** vtable;
    volatile long refCount;
};

struct Actor
{
    void** vtable;
    char pad[0x18];
    HandleRefObject handleRef;
};

// src: PDB 1.10.155 - CombatHandlePtr<Actor> wraps a smart pointer to the actor.
struct CombatHandlePtr
{
    Actor* m_pObject;
    __int64 reserved;
};

struct CombatMember
{
    int hActorBits; // src: PDB 1.10.155
};

struct CombatGroup
{
    bool CopyMember(const CombatMember& arCombatMember); // src: PC_PDB_2019 0x1410266b0
};

bool CombatGroup::CopyMember(const CombatMember& arCombatMember)
{
    bool copied = false;
    int handleBits = arCombatMember.hActorBits;
    CombatHandlePtr spmember; // src: PDB 1.10.155
    spmember.m_pObject = nullptr;
    FUN_140023740(&handleBits, &spmember);
    Actor* actor = spmember.m_pObject;
    if (actor != nullptr)
    {
        if (FUN_141026550(this, actor) != 0)
        {
            ((void (*)(Actor*, void*))actor->vtable[0x798 / 8])(actor, this);
            CombatMember* member = FUN_141030430(this, actor);
            if (member != nullptr)
                FUN_141024980(member, &arCombatMember);
            copied = true;
        }
        HandleRefObject* handleRef = &actor->handleRef;
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&handleRef->refCount);
        if ((newRefCount & 0x3FF) == 0)
            ((void (*)(HandleRefObject*))handleRef->vtable[1])(handleRef);
    }
    return copied;
}
}   // namespace f4m_1410266b0

// @f4 0x141026770
namespace f4m_141026770 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

class Actor
{
public:
    char pad0[0x28];
    uint32_t m_uiRefCount;     // 0x28
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ap) throw();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class CombatMember
{
public:
    ActorHandle hActor;
    char pad[0x14];
};

extern ActorHandle DAT_1438cce04;

class CombatGroup
{
public:
    void RemoveMember(Actor* apActor);

    char pad0[0x20];
    CombatMember* memberData;       // 0x20
    uint32_t memberCap;
    uint32_t pad1;
    uint32_t memberSize;            // 0x30
private:
    void RemoveMember(unsigned int idx);
};

// src: PC_PDB_2019 0x141026770
void CombatGroup::RemoveMember(Actor* apActor)
{
    ActorHandle hactor;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
    {
        hactor = DAT_1438cce04;
    }
    else
    {
        ActorHandle tmp = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
        hactor = tmp;
    }
    for (unsigned int i = 0; i < memberSize; ++i)
    {
        if (memberData[i].hActor.iBits == hactor.iBits)
        {
            RemoveMember(i);
            return;
        }
    }
}
}   // namespace f4m_141026770

// @f4 0x141026840
namespace f4m_141026840 {
class Actor;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<Actor> ActorHandle;

class CombatActor {
public:
    ActorHandle actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};

class CombatCluster;
template <class T> class NiPointer { T* object; };

class CombatMember : public CombatActor {
    NiPointer<CombatCluster> cluster;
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

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }

    const T* GetAt(uint32_t index) const
    {
        return index < size ? &(*this)[index] : 0;
    }
};

class CombatTarget;
class CombatGroup {
public:
    bool IsMember(ActorHandle actor) const;

private:
    uint32_t groupID;
    uint32_t groupIndex;
    BSTArray<CombatTarget> targets;
    BSTArray<CombatMember> members;
    char remainingDataBeforeLock[0x120 - 0x38];
    mutable BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x141026840
bool CombatGroup::IsMember(ActorHandle actor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
    const uint32_t count = members.size;
    const ActorHandle actorHandle(actor);
    uint32_t index = -1;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (members[i].actorHandle == actorHandle)
            index = i;
    }
    return members.GetAt(index) != 0;
}
}   // namespace f4m_141026840

// @f4 0x141026a00
namespace f4m_141026a00 {
// One 0x18-byte source entry; the value copied out sits at +0.
// src: reasoned name
struct NumericEntry {
    uint32_t m_value;      // +0x00
    uint8_t m_pad04[0x14];
};

// The object owning the entry array.  src: reasoned name
struct NumericSource {
    uint8_t m_pad00[0x20];
    NumericEntry* m_entries;  // +0x20
    uint8_t m_pad28[8];
    uint32_t m_count;         // +0x30
};

// The destination array; the data pointer sits at +0.  src: reasoned name
struct NumericArray {
    uint32_t* m_data;  // +0x00
};

// Resizes the destination array to the requested element count.
// src: reasoned name
extern "C" void FUN_1400265b0(NumericArray* array, uint32_t count);

// Copies the value of every entry into the destination array.
// src: reasoned name
void CopyValues(NumericSource* self, NumericArray* dest)
{
    FUN_1400265b0(dest, self->m_count);

    for (uint32_t i = 0; i < self->m_count; ++i)
        dest->m_data[i] = self->m_entries[i].m_value;
}
}   // namespace f4m_141026a00

// @f4 0x141026bf0
namespace f4m_141026bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    Object4* m20; // +0x20
    char pad28[0x8];
    int m30; // +0x30
};

struct Object2
{
    bool pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    int8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object5
{
    Object6* m0; // +0x0
};

struct Object6
{
    virtual void vf0() throw();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* __restrict m8; // +0x8
};


extern void* __restrict DAT_1459d9dc8;
void* FUN_140023740(void*, void*);
void* FUN_1410855c0(void*, Object*, void*);

void FUN_141026bf0(Object* apArg1)
{
    StackObj20 tmp;
    unsigned int tmp2;
    if (0 != apArg1->m30)
    {
        uint32_t value;
        value = apArg1->m30;
        unsigned __int64 cur = (unsigned int)value;
        __int64 cur2 = 0;
        void* value11;
        do
        {
            (&tmp.m0)[0] = 0;
            void* __restrict value4;
            value4 = apArg1->m20;
            auto t1 = (uint8_t*)value4;
            tmp2 = (*(uint32_t*)(cur2 + t1));
            FUN_140023740(&tmp2, &tmp);
            value11 = tmp.m0;
            tmp.m8 = tmp.m0;
            if (0 != tmp.m0)
            {
                Object2* __restrict value6 = (Object2*)tmp.m0;
                Object3* sub;
                FUN_1410855c0(DAT_1459d9dc8, apArg1, ((tmp.m0)));
                sub = (Object3*)&value6->m20;
                if ((((_InterlockedExchangeAdd((long*)&sub->m8, -1)) - 0x1) & 0x3ff) == 0)
                {
                    sub->vf1();
                    value11 = value6;
                }
            }
            cur2 = cur2 + 0x18;
            cur = cur - 1;
        } while (0 != (cur));
    }
    Object5* value19 = (Object5*)apArg1->m20;
    if (apArg1->m20)
    {
        Object5* value18 = (Object5*)apArg1->m20;
        if (apArg1->m30)
        {
            Object5* cur3;
            cur3 = (Object5*)(&apArg1->m20->m10);
            unsigned __int64 cur4 = (uint32_t)((&apArg1->m30)[0]);
            do
            {
                if ((&cur3->m0)[0] != 0)
                {
                    Object6* value16 = cur3->m0;
                    long count0 = _InterlockedDecrement((long*)&cur3->m0->m8);
                    if (count0 == 0)
                    {
                        value16->vf1();
                    }
                }
                cur3 = (Object5*)(((uint8_t*)cur3) + 0x18u);
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value18 = cur3;
        }
        apArg1->m30 = 0;
        value19 = value18;
    }
}
}   // namespace f4m_141026bf0

// @f4 0x141026ce0
namespace f4m_141026ce0 {
struct Self141026ce0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x30 is zero
bool FUN_141026ce0(Self141026ce0* self)
{
    return !self->value;
}
}   // namespace f4m_141026ce0

// @f4 0x141026cf0
namespace f4m_141026cf0 {
int FUN_141036850(void *object, void *value, int mode);

bool FUN_141026cf0(void *object) {
  void *value;
  return FUN_141036850(object, &value, 0) == 0;
}
}   // namespace f4m_141026cf0

// @f4 0x141026d20
namespace f4m_141026d20 {
extern "C" void* FUN_140d89690(void* self, void* out);
extern "C" void* FUN_14102b6d0(void* self, void* arg);

extern "C" void FUN_141026d20(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    void* out;
    void* result = FUN_140d89690(arg, &out);
    void* obj = FUN_14102b6d0(self, result);
    if (obj != nullptr) {
        ++*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(obj) + 0xc8);
    }
}
}   // namespace f4m_141026d20

// @f4 0x141026d70
namespace f4m_141026d70 {
extern "C" void* FUN_140d89690(void* self, void* out);
extern "C" void* FUN_14102b6d0(void* self, void* arg);

extern "C" void FUN_141026d70(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    void* out;
    void* p = FUN_140d89690(arg, &out);
    void* result = FUN_14102b6d0(self, p);
    if (result != nullptr) {
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(result) + 0xC8) += 0xFFFF;
    }
}
}   // namespace f4m_141026d70

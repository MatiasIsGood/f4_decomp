// src/f4staging/f4blk_141020000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1410260c0
namespace f4m_1410260c0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    bool CanAttackActor(Actor* apTarget);
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> hMember;

private:
    uint8_t memberData[0x14];
};

class CombatTarget;

class CombatGroup {
public:
    bool CanAddTarget(Actor* apActor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x1410260c0
bool CombatGroup::CanAddTarget(Actor* apActor) const
{
    const uint32_t count = MemberArray.size;
    for (uint32_t index = 0; index < count; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].hMember);
        Actor* member = spmember.get();
        if (member && !member->CanAttackActor(apActor))
            return false;
    }
    return true;
}
}   // namespace f4m_1410260c0

// @f4 0x141026550
namespace f4m_141026550 {
extern "C" unsigned DAT_1438cce04;           // hNull.iBits // src: PDB 1.10.155
extern "C" unsigned __int64 DAT_1459d9dc8;    // CombatManager instance // src: PDB 1.10.155

struct Actor;                                 // src: PDB 1.10.155

// BSReadWriteLock  // src: PDB 1.10.155
struct BSReadWriteLock
{
    uint32_t writerThread;
    volatile uint32_t lock;
};

extern "C" void FUN_141b10930(BSReadWriteLock* lock);  // LockForRead
extern "C" void FUN_141b109b0(BSReadWriteLock* lock);  // LockForWrite
extern "C" void FUN_141b10bf0(BSReadWriteLock* lock);  // UnlockRead
extern "C" void FUN_141b10c00(BSReadWriteLock* lock);  // UnlockWrite

// BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>  // src: PDB 1.10.155
struct BSAutoReadLock
{
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        FUN_141b10930(pLock);
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }
};

// BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>  // src: PDB 1.10.155
struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        FUN_141b109b0(pLock);
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }
};

// AITimer  // src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
struct BSPointerHandle
{
    uint32_t bits;
};

// CombatCluster  // src: PDB 1.10.155
struct CombatCluster
{
    virtual void UnusedVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;  // +8
};

struct CombatMemberFlags
{
    uint32_t Flags;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    BSPointerHandle hActor;    // +0
    float fWeightedDPS;        // +4
    float fCombatStrength;     // +8
    CombatMemberFlags Flags;   // +0xc
    CombatCluster* spCluster;  // +0x10
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// CombatGroup  // src: PDB 1.10.155
struct CombatGroup
{
    unsigned int uiGroupID;                    // 0
    unsigned int uiGroupNum;                   // 4
    char pad08[0x18];                          // 8
    CombatMemberArray MemberArray;             // 0x20
    char pad20[0x20];                          // 0x38
    AITimer CombatStrengthTimer;               // 0x58
    char pad60[0xc0];                          // 0x60
    BSReadWriteLock Lock;                      // 0x120

    bool AddMember(Actor* apActor);
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    char pad00[0x28];
    uint32_t m_uiRefCount;                     // 0x28
};

extern "C" void FUN_1400229c0(BSPointerHandle* out, Actor* actor);  // CreateHandle
extern "C" bool FUN_141025f90(CombatGroup* group, Actor* actor);    // IsTarget
extern "C" bool FUN_1410268e0(CombatGroup* group, Actor* actor);    // CanAddMember
extern "C" void FUN_1410302a0(CombatGroup* group, Actor* actor);    // AddDetectionListenerForMember
extern "C" CombatMember* FUN_141030520(CombatGroup* group, Actor* actor);  // GetCombatMemberForActor
extern "C" void FUN_14103a390(CombatMemberArray* array, CombatMember& value);  // BSTArray::Add
extern "C" void FUN_1410855a0(unsigned __int64 manager, CombatGroup* group, Actor* actor);  // NotifyCombatGroupAddedMember

bool CombatGroup::AddMember(Actor* apActor)  // src: PC_PDB_2019 0x141026550
{
    if (apActor == nullptr)
        return false;

    bool bMemberExists;
    {
        BSAutoReadLock readLock(this->Lock);
        bMemberExists = FUN_141030520(this, apActor) != nullptr;
    }
    if (bMemberExists)
        return true;

    if (!FUN_1410268e0(this, apActor))
        return false;
    if (FUN_141025f90(this, apActor))
        return false;

    BSAutoWriteLock writeLock(this->Lock);

    bool bNoHandle = (apActor->m_uiRefCount & 0x3FF) == 0;

    CombatMember amValue;
    amValue.Flags.Flags = 0;
    amValue.fWeightedDPS = -1.0f;
    amValue.fCombatStrength = -1.0f;

    BSPointerHandle actorHandle;
    uint32_t handleBits;
    if (bNoHandle)
    {
        handleBits = DAT_1438cce04;
        actorHandle.bits = handleBits;
    }
    else
    {
        FUN_1400229c0(&actorHandle, apActor);
        handleBits = actorHandle.bits;
    }
    amValue.hActor.bits = handleBits;
    amValue.spCluster = nullptr;

    FUN_14103a390(&this->MemberArray, amValue);

    if (amValue.spCluster != nullptr &&
        _InterlockedDecrement(&amValue.spCluster->m_uiRefCount) == 0)
    {
        amValue.spCluster->DeleteThis();
    }

    FUN_1410855a0(DAT_1459d9dc8, this, apActor);
    FUN_1410302a0(this, apActor);
    this->CombatStrengthTimer.fTargetTime = -1.0f;
    return true;
}
}   // namespace f4m_141026550

// @f4 0x1410267e0
namespace f4m_1410267e0 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void* FUN_141030520(void* self, void* key);

struct ReadGuard_1410267e0 {
    void* lock;
    explicit ReadGuard_1410267e0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_1410267e0() { if (lock) FUN_141b10bf0(lock); }
};

struct LockedMap_1410267e0 {
    uint8_t unk00[0x120];
    uint8_t lock[8];
};

bool FUN_1410267e0(LockedMap_1410267e0* self, void* key)
{
    ReadGuard_1410267e0 guard(self->lock);
    return FUN_141030520(self, key) != 0;
}
}   // namespace f4m_1410267e0

// @f4 0x1410268e0
namespace f4m_1410268e0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor : public TESObjectREFR {
public:
    bool CanAttackActor(Actor* target);
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatTarget {
public:
    BSPointerHandle<Actor> handle;
    uint8_t targetData[0xcc];
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class CombatGroup {
public:
    bool CanAddMember(Actor* apActor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    uint8_t groupData[0x100];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1410268e0
bool CombatGroup::CanAddMember(Actor* apActor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> readLock(Lock);
    const uint32_t targetCount = TargetArray.size;
    for (uint32_t index = 0; index < targetCount; ++index) {
        CombatHandlePtr<Actor> sptarget(TargetArray[index].handle);
        if (sptarget.get() && !apActor->CanAttackActor(sptarget.get()))
            return false;
    }
    return true;
}
}   // namespace f4m_1410268e0

// src/f4staging/f4blk_140eb0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140eb18d0
namespace f4m_140eb18d0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arHandle) const { return kHandle.uiBits == arHandle.kHandle.uiBits; }

    Handle kHandle;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

// src: PC_PDB_2019 (BSAutoReadAndWriteLockPolicy: the read side)
template <class T>
struct BSAutoReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class Actor;

// src: PC_PDB_2019 (ExtraDataList: its lock at 0x20)
class ExtraDataList
{
public:
    char cData00[0x20];
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
};

BSExtraData* GetFollowerExtraData(const ExtraDataList* apList);

// src: PC_PDB_2019 (ExtraFollower: its followers at 0x18, 8 bytes each with the handle first)
class ExtraFollower : public BSExtraData
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor> hFollower;
        float fFollowDistance;
    };

    char cData00[0x18];
    BSTArray<FollowerInfo> FollowersA;   // 0x18
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (PlayerCharacter: its extra data at 0x100)
class PlayerCharacter
{
public:
    bool IsPlayerFollower(Actor* apActor);

    char cData000[0x100];
    ExtraDataList* pExtraList;   // 0x100
};

extern PlayerCharacter* DAT_145aa4388;   // the player

// Whether the actor is among the player's followers.
// src: PC_PDB_2019 0x140eb18d0
bool PlayerCharacter::IsPlayerFollower(Actor* apActor)
{
    bool bFollower = false;
    if (apActor)
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kLock(DAT_145aa4388->pExtraList->kExtraRWLock);
        const ExtraDataList* pExtraList = DAT_145aa4388->pExtraList;
        ExtraFollower* pExtraFollower = static_cast<ExtraFollower*>(GetFollowerExtraData(pExtraList));
        if (pExtraFollower)
        {
            const BSPointerHandle<Actor> hActor = apActor->GetActorHandle();
            for (unsigned int i = 0; !bFollower && i < pExtraFollower->FollowersA.size; ++i)
                bFollower = pExtraFollower->FollowersA[i].hFollower == hActor;
        }
    }
    return bFollower;
}
}   // namespace f4m_140eb18d0

// @f4 0x140eb1a20
namespace f4m_140eb1a20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

extern void FUN_141b10d00(BSTArrayBase* self) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern bool FUN_141b10d50(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern unsigned int FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator* self) throw();

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return Iterator(last);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {
        this->allocator = 0;
        this->data = 0;
        this->capacity = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray() {
        if (this->data) {
            FUN_141b114b0(this);
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
    void Reserve(uint32_t count) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, sizeof(T));
    }
    void push_back(const T& item) {
        uint32_t capacity = this->capacity;
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = FUN_141b10d80(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DeleteThisNoThrow() throw() { DeleteThis(); }
    void Release() {
        unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThisNoThrow();
    }
};

template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old)
                old->Release();
        }
    }
    ~NiPointer() {
        if (ptr)
            ptr->Release();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;



class BSReadWriteLock {
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};
class BSAutoReadLock {
    BSReadWriteLock* lock;

public:
    BSAutoReadLock(BSReadWriteLock* p) : lock(p) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    char extraState[8];
};
class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo {
        ActorHandle hActor;
        float fIntendedFollowDistance;
    };
    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray;
};
class ExtraDataList {
public:
    char extraData[0x20];
    BSReadWriteLock lock;
};
BSExtraData* GetFollowerExtraData(const ExtraDataList* apList) throw();

class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList* extraList;
};
class AIProcess {
public:
    bool CheckforNewPackage(Actor* apActor, bool abFlag) throw();
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x300 - 0x108];
    AIProcess* currentProcess;
};
class PlayerCharacter : public Actor {
public:
    void HaveFollowersRecheckPackages();
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.value;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = DAT_1438cd030[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->refCount) >> 11) != index) {
                aHandle.value = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

// src: PC_PDB_2019 0x140eb1a20
void PlayerCharacter::HaveFollowersRecheckPackages() {
    BSScrapArray<ActorHandle> followerArrayA;
    followerArrayA.Reserve(2);
    {
        BSAutoReadLock guard(&extraList->lock);
        ExtraFollower* followers = static_cast<ExtraFollower*>(GetFollowerExtraData(extraList));
        if (followers) {
            for (auto& info : followers->ActorFollowerArray)
                followerArrayA.push_back(info.hActor);
        }
    }
    for (auto& handle : followerArrayA) {
        NiPointer<Actor> spfollower;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spfollower);
        if (spfollower.ptr && spfollower.ptr->currentProcess)
            spfollower.ptr->currentProcess->CheckforNewPackage(spfollower.ptr, true);
    }
}
}   // namespace f4m_140eb1a20

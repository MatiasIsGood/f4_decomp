// src/f4staging/f4blk_140e00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x140e0f050
namespace f4m_140e0f050 {
// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
            RefManager::Release(pOld);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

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

    Handle kHandle;
};

class Actor;

// src: PC_PDB_2019 (RefrInteraction: reference counted at 0x08)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const;

    long iRefCount;   // 0x08
};

class TESObjectREFR;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char cData08[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor: its process at 0x300)
class Actor : public TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    bool IsOnMount() const;
    bool Mount(Actor* apMount, bool abQuick);
    virtual bool PutActorOnMountQuick();

    char cData30[0x300 - 0x30];
    AIProcess* pCurrentProcess;   // 0x300
};

// Seats the actor on the mount it is riding at once (after a load, for example).
// src: PC_PDB_2019 0x140e0f050
bool Actor::PutActorOnMountQuick()
{
    NiPointer<Actor> spMount;
    if (IsOnMount())
    {
        BSTSmartPointer<RefrInteraction> spInteraction;
        if (GetInteraction(spInteraction) && spInteraction->GetTargetAsActor(spMount))
        {
            AIProcess* pProcess = pCurrentProcess;
            pProcess->SetFurniture(*this, spMount->GetHandle());
        }
    }
    bool bMounted = false;
    if (spMount)
        bMounted = Mount(spMount, true);
    return bMounted;
}
}   // namespace f4m_140e0f050

// @f4 0x140e0f130
namespace f4m_140e0f130 {
extern uint32_t DAT_1438cce04;      // BSUntypedPointerHandle null handle value

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
    uint32_t iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
};

class Actor;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    void* pHead;
    void* pTail;
    void* pPresence;
};

class ExtraDataList
{
public:
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseExtraList_.HasExtra(aucType);
    }

    volatile long uiRefCount;               // 0x00
    BaseExtraList BaseExtraList_;           // 0x08
    mutable BSReadWriteLock ExtraRWLock;    // 0x20
};

class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    virtual void Unk01();
    virtual BSPointerHandle<Actor> Unk02() const;   // slot 2: the interaction's actor handle (name unknown)

    volatile long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) const;

    char pad000[0x100];
    BSTSmartPointer<ExtraDataList> spExtraList;     // 0x100
    char pad108[0x110 - 0x108];
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;

    bool TestFlag1() const { return (uiFlags >> 1) & 1; }   // uiFlags bit 1 (name unknown)

    char pad110[0x43c - 0x110];
    uint32_t uiFlags;           // 0x43c
};

// src: PC_PDB_2019 0x140e0f130
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor::GetMountHandle() const
{
    BSPointerHandle<Actor> hMount;
    BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
    if (!TestFlag1() && spExtraList->HasType(0xa9) && GetInteraction(spinteraction))
        hMount = spinteraction->Unk02();
    return hMount;
}
}   // namespace f4m_140e0f130

// @f4 0x140e0f200
namespace f4m_140e0f200 {
class NiRefObject {
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct HandleSource : NiRefObject {
    uint32_t handle;
};

template <class T>
struct NiPointer {
    T* object;

    NiPointer() : object(0) {}
    ~NiPointer() { Release(); }
    void Release()
    {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->Destroy(1);
        }
    }
};

class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

extern ObjectRefHandle DAT_1438cce04;

struct BSReadWriteLock {
    void FUN_141b10930();
    void FUN_141b10bf0();
};

struct ExtraDataList {
    bool FUN_140080710(uint8_t type);
};

struct ExtraData {
    void* unk00;
    ExtraDataList list;
    void* unk10;
    void* unk18;
    BSReadWriteLock lock;
};

struct ReadLockScope {
    BSReadWriteLock* lock;

    ReadLockScope(BSReadWriteLock* l) : lock(l) { lock->FUN_141b10930(); }
    ~ReadLockScope()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }
};

struct Reference {
    bool FUN_1403f74a0(NiPointer<HandleSource>& out);
    bool IsLinked() const { return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x43c) >> 1) & 1; }
    ExtraData* GetExtra() const { return *reinterpret_cast<ExtraData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100); }

    ObjectRefHandle FUN_140e0f200();
};

// Returns the handle held by the reference's linked source, or the invalid handle.
ObjectRefHandle Reference::FUN_140e0f200()
{
    ObjectRefHandle result(DAT_1438cce04);
    NiPointer<HandleSource> source;
    if (IsLinked()) {
        bool hasLink;
        {
            ExtraData* extra = GetExtra();
            ReadLockScope scope(&extra->lock);
            hasLink = extra->list.FUN_140080710(0xa9);
        }
        if (hasLink && FUN_1403f74a0(source)) {
            result.handle = source.object->handle;
        }
    }
    return result;
}
}   // namespace f4m_140e0f200

// @f4 0x140e0f2c0
namespace f4m_140e0f2c0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BSExtraData;

class BaseExtraList {
public:
    bool HasExtra(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    void* pFlags;
};

class ExtraDataList {
public:
    bool HasType(unsigned char aeType) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    uint32_t uiRefCount;
    BaseExtraList ExtraData;               // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer() {
        T* pOld = pObject;
        if (pOld) {
            RefCountPolicy::Release(pOld);
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    // __forceinline: the game has this assignment inline in GetMount; VC2012's inliner leaves it out of line there
    // with plain inline.
    __forceinline NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class RefrInteraction;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& arspInteraction) const;

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    BSTSmartPointer<ExtraDataList> extraList;    // +0x100
    void* pUnknown108;
};

class Actor;

class RefrInteraction {
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const;

    long iRefCount;
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// The extra data type TESObjectREFR::GetInteraction looks up.
enum EXTRA_DATA_TYPE {
    EXTRA_INTERACTION = 0xA9
};

class Actor : public TESObjectREFR {
public:
    bool GetMount(NiPointer<Actor>& arspMount) const;

    bool IsAMount() const { return (uiFlags & 2) != 0; }

    UnknownBlock100 Unknown110[3];
    void* pUnknown410;
    void* pUnknown418;
    void* pUnknown420;
    void* pUnknown428;
    uint32_t AddingToOrRemovingFromScene;    // +0x430
    BSReadWriteLock PerkArrayLock;           // +0x434
    uint32_t uiFlags;                        // +0x43c
    uint32_t uiMoreFlags;                    // +0x440
};

// src: PC_PDB_2019 0x140e0f2c0
bool Actor::GetMount(NiPointer<Actor>& arspMount) const
{
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (!IsAMount() && extraList->HasType(EXTRA_INTERACTION)) {
        if (GetInteraction(spinteraction) && spinteraction->GetTargetAsActor(arspMount) && !arspMount->IsAMount()) {
            arspMount = nullptr;
        }
    }
    return arspMount != nullptr;
}
}   // namespace f4m_140e0f2c0

// @f4 0x140e0f3d0
namespace f4m_140e0f3d0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;
};

class ExtraDataList {
public:
    uint8_t _pad0[0x8];
    BaseExtraList baseExtraList;
    uint8_t _pad1[0x17];
    BSReadWriteLock lock;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_pObject(nullptr) {}
    ~BSTSmartPointer() {
        RefCount::Release(m_pObject);
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    volatile long uiRefCount;

    bool GetActor(NiPointer<Actor>& outActor) const;
};

class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& outInteraction) const;

    uint8_t _pad[0x100];
    ExtraDataList* extraList;
};

class Actor : public TESObjectREFR {
public:
    bool GetRider(NiPointer<Actor>& arspRider) const;

    uint8_t _padActor[0x43C - 0x108];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140e0f3d0
bool Actor::GetRider(NiPointer<Actor>& arspRider) const {
    BSTSmartPointer<RefrInteraction> spinteraction;
    if (((uint8_t)(uiFlags >> 1) & 1) != 0) {
        ExtraDataList* list = extraList;
        bool hasExtra;
        {
            BSAutoReadLock readLock(list->lock);
            hasExtra = list->baseExtraList.HasExtra(0xA9);
        }
        if (hasExtra && GetInteraction(spinteraction) && spinteraction->GetActor(arspRider)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e0f3d0

// @f4 0x140e0f4a0
namespace f4m_140e0f4a0 {
class Actor;
class RefrInteraction;
class TESObjectREFR;

enum SIT_SLEEP_STATE { kWantToSit = 1 };
enum MEM_CONTEXT { kInteractionMemory = 0x65 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    MEM_CONTEXT previous;
};

class BSIntrusiveRefCounted {
protected:
    long DecRefCount() const { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

private:
    mutable volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }

private:
    T* pointer;
};

class RefrInteraction : public BSIntrusiveRefCounted {
public:
    virtual ~RefrInteraction();
    static bool BeginInteraction(Actor*, BSTSmartPointer<RefrInteraction>&, bool instant);

private:
    friend struct BSTSmartPointerIntrusiveRefCount;
};

class TESWorldSpace {
public:
    void AddToSky(TESObjectREFR*);
};

class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>&) const;
    TESWorldSpace* GetWorldspace();
};

// The shared name identifies the actor's mount/dismount flag setter.
class Actor140d87810 : public TESObjectREFR {
public:
    void SetFlag8(bool);
};

class AIProcess {
public:
    void SetSitSleepState(Actor*, SIT_SLEEP_STATE);
};

class Actor : public Actor140d87810 {
public:
    bool Mount(Actor* mount, bool instant);

    bool SeatAvailableOnMount(const Actor*) const;
    void CreateAndAssignInteraction(Actor&, BSTSmartPointer<RefrInteraction>&);

private:
    bool HasFlyingState() const { return (stateFlags & (7u << 14)) != 0; }

    char beforeActorState[0x130];
    uint32_t stateFlags;
    char beforeProcess[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140e0f4a0
bool Actor::Mount(Actor* mount, bool instant)
{
    bool success = false;
    bool seatUnavailable = false;
    if (mount) {
        BSTSmartPointer<RefrInteraction> interaction;
        if (!instant && !SeatAvailableOnMount(mount)) {
            success = true;
            seatUnavailable = true;
        } else {
            AutoMemContext context(kInteractionMemory);
            if (pCurrentProcess)
                pCurrentProcess->SetSitSleepState(this, kWantToSit);
            if (!instant)
                CreateAndAssignInteraction(*mount, interaction);
            else
                GetInteraction(interaction);
            success = RefrInteraction::BeginInteraction(this, interaction, instant);
            if (instant && mount->HasFlyingState()) {
                TESWorldSpace* world = GetWorldspace();
                if (world)
                    world->AddToSky(this);
            }
        }
    }
    if (!success || seatUnavailable) {
        SetFlag8(false);
        mount->SetFlag8(false);
    }
    return success;
}
}   // namespace f4m_140e0f4a0

// @f4 0x140e0f600
namespace f4m_140e0f600 {
// The thread's memory context (a thread-local; bound in the shared symbol map).
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  src: PC_PDB_2019 (class name)
class MemoryContext {
public:
    MemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    unsigned int uiPrevious;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    bool operator==(const BSUntypedPointerHandle& rhs) const { return uiHandle == rhs.uiHandle; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (class name)
class RefrInteraction;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0) {
            delete pOld;
        }
    }

    T* pObject;
};

enum INTERACTION_EXIT {
    INTERACTION_EXIT_NORMAL = 0
};

// src: PC_PDB_2019 (class name and EndInteraction)
class RefrInteraction {
public:
    virtual ~RefrInteraction();

    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction, INTERACTION_EXIT aeExitType);

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0) {
            delete this;
        }
    }

    volatile long iRefCount;   // +0x08
};

class Actor;

// src: PC_PDB_2019 (class name and SetCameraTarget)
class PlayerCamera {
public:
    void SetCameraTarget(Actor* apTarget);

    char Unknown00[0x64];
    BSPointerHandle<Actor> hCameraTarget;   // +0x64.  Reasoned name.
};

extern PlayerCamera* DAT_1458ceb28;   // PlayerCamera::pinstanceS
extern Actor* DAT_1459d6fd0;          // the player

// src: PC_PDB_2019 (class name and GetInteraction)
class TESObjectREFR {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& arspInteraction) const;
};

// src: PC_PDB_2019 (class name and the bound members)
class Actor : public TESObjectREFR {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor> GetMountHandle() const;
    bool Dismount(INTERACTION_EXIT aeExitType);
};

// src: PC_PDB_2019 0x140e0f600
bool Actor::Dismount(INTERACTION_EXIT aeExitType)
{
    MemoryContext kContext(0x65);
    bool bDismounted = false;
    if (IsOnMount()) {
        if (this == DAT_1459d6fd0 && GetMountHandle() == DAT_1458ceb28->hCameraTarget) {
            DAT_1458ceb28->SetCameraTarget(this);
        }
        BSTSmartPointer<RefrInteraction> spinteraction;
        if (GetInteraction(spinteraction)) {
            bDismounted = RefrInteraction::EndInteraction(spinteraction, aeExitType);
        }
    }
    return bDismounted;
}
}   // namespace f4m_140e0f600

// @f4 0x140e0f810
namespace f4m_140e0f810 {
// Game/Actor.cpp

class RefrInteraction;

// the game's intrusive smart pointer (stand-in: reference counting, assignment from a raw pointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pkObject(0) {}
    ~NiPointer() { if (m_pkObject) m_pkObject->DecRefCount(); }

    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pkObject;
        if (pkOld != pkObject)
        {
            if (pkObject)
                pkObject->IncRefCount();
            m_pkObject = pkObject;
            if (pkOld)
                pkOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pkObject; }

    T* m_pkObject;   // 0x00
};

// an interaction between two references (stand-in: reference count and the tested virtual)
class RefrInteraction
{
public:
    virtual ~RefrInteraction() {}
    virtual void QSlot1() = 0;
    virtual void QSlot2() = 0;
    virtual int QInteractionKind() const = 0;
    virtual void QSlot4() = 0;
    virtual void QSlot5() = 0;

    bool GetTargetAsActor(NiPointer<Actor>& arActor) const;

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() { if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0) delete this; }

    unsigned int m_uiRefCount;   // 0x08
};

// BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> (stand-in)
class BSTSmartPointerRefrInteraction
{
public:
    BSTSmartPointerRefrInteraction() : pPtr(0) {}
    ~BSTSmartPointerRefrInteraction() { RefrInteraction* pObject = pPtr; if (pObject) pObject->DecRefCount(); }

    RefrInteraction* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    RefrInteraction* pPtr;   // 0x00
};

// src: PC_PDB_2019 0x1403f74a0
namespace FUN_1403f74a0
{
    // TESObjectREFR::GetInteraction
    bool QGetInteraction(const TESObjectREFR* apThis, BSTSmartPointerRefrInteraction& arInteraction);
}

// src: PC_PDB_2019 0x140e0f810
// Actor::GetControllingActor
bool FUN_140e0f810(Actor* apThis, NiPointer<Actor>& arspActor)
{
    BSTSmartPointerRefrInteraction spInteraction;
    if (!FUN_1403f74a0::QGetInteraction(apThis, spInteraction))
        arspActor = apThis;
    else if (!spInteraction || spInteraction->QInteractionKind() == 1)
        arspActor = apThis;
    else
        spInteraction->GetTargetAsActor(arspActor);
    return arspActor != 0;
}
}   // namespace f4m_140e0f810

// @f4 0x140e0faa0
namespace f4m_140e0faa0 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

class Actor;

class AITargetContext
{
public:
    AITargetContext(Actor* apActor) : pActor(apActor), pData(0) {}

    Actor* pActor;
    void* pData;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;
};

class TESPackage
{
public:
    // The package type (offset 0x24) and target (offset 0x40) are not in the shared headers yet.
    unsigned char QPackageType() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x24); }
    PackageTarget* QTarget() const { return *reinterpret_cast<PackageTarget* const*>(reinterpret_cast<const char*>(this) + 0x40); }
};

class AIProcess
{
public:
    TESPackage* FUN_140e72bb0() const; // AIProcess::GetRunOncePackage
};

class Actor : public TESObjectREFR
{
public:
    void HandleFailedInteractionPackage();
    void SetMountDismount(bool abSet);

    // pCurrentProcess (offset 0x300) and uiFlags (offset 0x43c) are not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    bool QFlag1() const { return ((*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x43c) >> 1) & 1) != 0; }
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// When an interaction package (mount or dismount, types 0x29 and 0x2a) fails, both the actor and its target stop the
// mount or dismount.
// src: PC_PDB_2019 0x140e0faa0
void Actor::HandleFailedInteractionPackage()
{
    if (QCurrentProcess())
    {
        TESPackage* pPackage = QCurrentProcess()->FUN_140e72bb0();
        if (pPackage && (pPackage->QPackageType() == 0x29 || pPackage->QPackageType() == 0x2a))
        {
            PackageTarget* pTarget = pPackage->QTarget();
            AITargetContext context(this);
            const BSPointerHandle<TESObjectREFR> hTarget = pTarget ? BSPointerHandle<TESObjectREFR>(pTarget->GetRef(context))
                                                                   : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
            NiPointer<TESObjectREFR> sptarget = GetReference(hTarget);
            if (sptarget)
            {
                Actor* pTargetActor = AsActor(sptarget);
                if (pTargetActor && pTargetActor->QFlag1())
                {
                    SetMountDismount(false);
                    pTargetActor->SetMountDismount(false);
                }
            }
        }
    }
}
}   // namespace f4m_140e0faa0

// @f4 0x140e0fbb0
namespace f4m_140e0fbb0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual ~TESForm();
    char formData[0x50 - 8];
};

class TESObjectREFR : public TESForm, public IKeywordFormBase
{
};

class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    void reset() throw()
    {
        T* pOld = pObject;
        if (pOld) {
            pObject = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    BSTSmartPointer& operator=(T* apNew) throw()
    {
        T* pOld = pObject;
        if (apNew != pOld) {
            if (apNew)
                _InterlockedIncrement(&apNew->uiRefCount);
            pObject = apNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pObject;
};

class RefrInteraction
{
public:
    virtual ~RefrInteraction() throw();
    static void Assign(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction) throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
    static void operator delete(void* ptr) throw();

    volatile long uiRefCount;
    char interactionData[0x20 - 0x0c];
};

class PassengerInteraction : public RefrInteraction
{
public:
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount) throw();
    static BGSKeyword* GetFirstUnoccupiedSeatKeyword(const TESObjectREFR& arMount) throw();

    BGSKeyword* pSeatKeyword;
};

class Actor;
extern PassengerInteraction* FUN_1409c55b0(void* apMemory, Actor* apRider, Actor* apMount) throw();

class MountInteraction : public RefrInteraction
{
public:
    MountInteraction(Actor& arRider, TESObjectREFR& arMount) throw();

    char mountData[0x38 - 0x20];
};

namespace InteractionUtils
{
    const BGSKeyword* GetPassengerSeatKeyword() throw();
}

class Actor : public TESObjectREFR
{
public:
    void CreateAndAssignInteraction(Actor& arMount, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteractionOut);
};

// src: PC_PDB_2019 0x140e0fbb0
void Actor::CreateAndAssignInteraction(Actor& arMount, BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteractionOut)
{
    ScopedMemoryContext scope(0x65);
    arspInteractionOut.reset();
    const BGSKeyword* pPassengerKeyword = InteractionUtils::GetPassengerSeatKeyword();
    if (arMount.HasKeyword(pPassengerKeyword, 0)) {
        void* pMemory = MemoryManagerAllocate(sizeof(PassengerInteraction));
        PassengerInteraction* pPassenger = pMemory ? FUN_1409c55b0(pMemory, this, &arMount) : 0;
        BGSKeyword* pSeat = PassengerInteraction::DetermineSeatKeyword(*this, arMount);
        if (!pSeat)
            pSeat = PassengerInteraction::GetFirstUnoccupiedSeatKeyword(arMount);
        pPassenger->pSeatKeyword = pSeat;
        arspInteractionOut = pPassenger;
    } else {
        arspInteractionOut = new MountInteraction(*this, arMount);
    }
    RefrInteraction::Assign(arspInteractionOut);
}
}   // namespace f4m_140e0fbb0

// @f4 0x140e0fe20
namespace f4m_140e0fe20 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class RefrInteraction;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetInteraction)
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& aspInteraction) const;
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    bool IsPassengerOnMount() const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// The count of an intrusively counted object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// An object queued for syncing.  src: PC_PDB_2019 SyncQueueObj (vtable, BSIntrusiveRefCounted at 8)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj();
    virtual int QueuedSync() = 0;
};

// An interaction between an actor and a reference.  src: PC_PDB_2019 RefrInteraction
class RefrInteraction : public SyncQueueObj {
public:
    // How an actor interacts with a reference.  src: PC_PDB_2019 RefrInteraction::INTERACT_METHOD;
    // 1 is what PassengerInteraction::QInteractMethod returns (the other names are not known).
    enum INTERACT_METHOD {
        INTERACT_METHOD_PASSENGER = 1
    };

    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual INTERACT_METHOD QInteractMethod() const = 0;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};

// Releases an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0) {
            delete apObject;
        }
    }
};

// A counted pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
            delete pOld;
        }
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// True when this actor rides as the passenger of its interaction.
// src: PC_PDB_2019 0x140e0fe20
bool Actor::IsPassengerOnMount() const
{
    bool bResult = false;
    BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spinteraction;
    if (GetInteraction(spinteraction)) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(spinteraction->hActor);
        bResult = spactor == this && spinteraction->QInteractMethod() == RefrInteraction::INTERACT_METHOD_PASSENGER;
    }
    return bResult;
}
}   // namespace f4m_140e0fe20

// src/f4staging/f4blk_140e90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140e941d0
namespace f4m_140e941d0 {
class Actor;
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

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & kRefCountMask) == 0)
            DeleteThis();
    }

private:
    enum { kRefCountMask = 0x3ff };
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
    uint8_t referenceData[0xe0];
};

class MagicTarget {
protected:
    virtual ~MagicTarget();

private:
    uint8_t magicTargetData[0x10];
};

enum SIT_SLEEP_STATE {
    kSitting = 3,
    kSleeping = 7
};

class ActorState {
protected:
    virtual ~ActorState();

private:
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

public:
    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
};

extern "C" int FUN_140db8920(const Actor* actor);

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    int GetProcessLevel() const { return FUN_140db8920(this); }

protected:
    SIT_SLEEP_STATE DoGetSitSleepState() const override;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    void Release()
    {
        if (object)
            object->DecRefCount();
    }

    void ReleaseKnownReference()
    {
        object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class SyncQueueObj {
public:
    enum SYNC_STATUS { kSyncFailed = 2 };

    virtual ~SyncQueueObj();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    unsigned long DecRefCount() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

protected:
    virtual SYNC_STATUS QueuedSync() = 0;

private:
    unsigned long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (pointer && pointer->DecRefCount() == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : object(pointer) { RefCount::Acquire(object); }
    ~BSTSmartPointer() { RefCount::Release(object); }

private:
    T* object;
};

enum INTERACTION_EXIT { kExitInstant = 2 };

class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& target) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& interaction, INTERACTION_EXIT reason);

protected:
    BSPointerHandle<Actor> GetActorHandle() const { return actorHandle; }

private:
    BSPointerHandle<Actor> actorHandle;
    BSPointerHandle<TESObjectREFR> targetHandle;
    bool synced;
};

class MountInteraction : public RefrInteraction {
protected:
    SYNC_STATUS QueuedSync() override;

private:
    __declspec(noalias) SYNC_STATUS SyncWithMount(const NiPointer<Actor>& spactor, const NiPointer<Actor>& spmount);
};

// src: PC_PDB_2019 0x140e941d0
SyncQueueObj::SYNC_STATUS MountInteraction::QueuedSync()
{
    SYNC_STATUS result = kSyncFailed;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);
    NiPointer<Actor> spmount;

    if (Actor* actor = spactor.get()) {
        if (actor->GetProcessLevel() <= 1 && GetTargetAsActor(spmount)) {
            if (actor->GetSitSleepState() == kSitting || actor->GetSitSleepState() == kSleeping) {
                result = SyncWithMount(spactor, spmount);
            } else {
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), kExitInstant);
            }
        }
        spmount.Release();
        // Drop the reference acquired by the successful handle lookup.
        spactor.ReleaseKnownReference();
    }

    return result;
}
}   // namespace f4m_140e941d0

// @f4 0x140e94310
namespace f4m_140e94310 {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (TESObjectREFR, CFilter); member names marked "guess" are reasoned.

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class NiAVObject;
class TESFile;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct TESFileContainer { TESFile** pFiles; };

// Unused virtual slots are placeholders that keep the vtable offsets.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual8(); virtual void UnknownVirtual10(); virtual void UnknownVirtual18();
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30();
    virtual void UnknownVirtual38(); virtual void UnknownVirtual40(); virtual void UnknownVirtual48();
    virtual void UnknownVirtual50(); virtual void UnknownVirtual58(); virtual void UnknownVirtual60();
    virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90();
    virtual void UnknownVirtual98(); virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8(); virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0(); virtual void UnknownVirtualE8(); virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0(); virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0(); virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200(); virtual void UnknownVirtual208(); virtual void UnknownVirtual210();
    virtual void UnknownVirtual218(); virtual void UnknownVirtual220(); virtual void UnknownVirtual228();
    virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    char cNotifying;                                     // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +08
};

class RefrInteraction;

class ExtraDataList
{
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290();
    virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350();
    virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410();
    virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450();
    // MSVC places the later-declared overload first, so Get3D(bool) lands at 0x458.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // parameter name is a guess

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

enum ENUM_FORM_ID
{
    FORM_TYPE_ACHR = 0x41   // enumerator name is a guess
};

class CFilter
{
public:
    CFilter(const CFilter& aRhs) : uiFilter(aRhs.uiFilter) {}

    unsigned int uiFilter;
};

class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

enum COL_LAYER
{
    COL_LAYER_33 = 0x21   // enumerator name unknown
};

namespace bhkUtilFunctions
{
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    // Const form (0x14000ac90 for TESObjectREFR): leaves the handle as it is on failure.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class RefrInteraction : public SyncQueueObj
{
public:
    // Defined in this unit (out-of-line copy 0x140f1c960); its body is visible to the caller.
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        arspActor = NiPointer<Actor>(sptarget
            ? (sptarget->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0)
            : 0);
        return arspActor != 0;
    }

    BSPointerHandle<Actor> hActor;           // +10, name is a guess
    BSPointerHandle<TESObjectREFR> hTarget;  // +14, name is a guess
};

class MountInteraction : public RefrInteraction
{
protected:
    virtual void FinishLoadGameImpl();
};

// src: PC_PDB_2019 0x140e94310
void MountInteraction::FinishLoadGameImpl()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return;

    unsigned int uiGroup = 0;
    NiPointer<Actor> spmount;
    if (GetTargetAsActor(spmount))
    {
        uiGroup = spmount->GetCollisionFilter().uiFilter >> 16;
        spmount->spExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>(this));
    }

    NiAVObject* p3D = spactor->Get3D(false);
    if (p3D && uiGroup)
        bhkUtilFunctions::SetLayerAndGroup(p3D, COL_LAYER_33, uiGroup);
}
}   // namespace f4m_140e94310

// @f4 0x140e94430
namespace f4m_140e94430 {
// src: PC_PDB_2019 0x140e94430

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    void* pData;
};

class NiAVObject;
class NiTransform;
class ExtraDataList;
class BSAnimationGraphManager;
class RefrInteraction;

enum COL_LAYER { COL_LAYER_33 = 33 };

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement((long*)&p->uiRefCount); }
    template <class T> static void Release(T* p) { if (_InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(p) { if (p) RefManager::Acquire(p); }
    ~BSTSmartPointer() { T* p = pPtr; if (p) RefManager::Release(p); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class CFilter {
public:
    CFilter() : usLayer(0), usGroup(0) {}
    unsigned short usLayer;
    unsigned short usGroup;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    void* operator new(size_t s) { return AllocateDefaultAlignedBytes(s); }
    void operator delete(void*);
    __forceinline BSAnimationGraphChannel(const BSFixedString& aName) : sName(aName) {}
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool) = 0;
    virtual void ResetImpl() = 0;

    BSFixedString sName;
};

class ActorCopyGraphVariableChannel;
class Actor;

template <class Ref> struct RefHolder { RefHolder(Ref* p) : pRef(p) {} Ref* pRef; };
template <class Ref, class T, class Policy>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    __forceinline BSTAnimationGraphDataChannel(Ref* apRef, const BSFixedString& aName) : BSAnimationGraphChannel(aName), pRef(apRef) { Value = 0; }
    virtual void PollChannelUpdateImpl(bool);
    virtual void ResetImpl();
    T Value;
    Ref* pRef;
};

extern BSFixedString DAT_1458d5000;
extern BSFixedString DAT_1458d5078;
extern BSFixedString DAT_1458d5210;
extern NiTransform DAT_145c08db0;

template <class T, class Allocator>
class BSTArray {
public:
    template <class U> unsigned int Add(U aItem);
    void* data;
    unsigned int capacity;
    unsigned int size;
    unsigned int pad;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager, const BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, class BSTArrayHeapAllocator>& arChannels);
    unsigned int uiRefCount;
};

class ExtraDataList {
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const { return GetAnimationGraphManagerImpl(arspManager); }
};

class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual void V08b();
    virtual NiAVObject* Get3D() const;
    char pad08[0x40];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder {
public:
    char pad50[0xb0];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
};

namespace bhkUtilFunctions {
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abTestSkin);
};

namespace TESObjectREFRSync {
    bool Add(TESObjectREFR* apRef, TESObjectREFR* apTarget, NiAVObject* apNode, const NiTransform& arOffset, bool abSync);
}

class SyncQueueObj {
public:
    enum SYNC_STATUS { SYNC_DONE = 0, SYNC_NOT_READY = 1, SYNC_FAILED = 2 };
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    unsigned int uiRefCount;
    char pad0c[0xc];
    bool bSynced;
};

class MountInteraction : public RefrInteraction {
    SyncQueueObj::SYNC_STATUS SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);
    SyncQueueObj::SYNC_STATUS CopyGraphs(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> CopyOnMountChannelA;
};

SyncQueueObj::SYNC_STATUS MountInteraction::SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    SyncQueueObj::SYNC_STATUS eStatus = SyncQueueObj::SYNC_FAILED;
    if (arspActor && arspMount) {
        NiAVObject* pMount3D = arspMount->Get3D();
        NiAVObject* pActor3D = arspActor->Get3D();
        if (!pMount3D || !pActor3D) {
            eStatus = SyncQueueObj::SYNC_NOT_READY;
        } else {
            unsigned int uiGroup = arspMount->GetCollisionFilter().usGroup;
            arspMount->pExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>(this));
            if (uiGroup)
                bhkUtilFunctions::SetLayerAndGroup(pActor3D, COL_LAYER_33, uiGroup);
            NiAVObject* pSaddle = BSUtilities::GetObjectByName(pMount3D, DAT_1458d5000, true, true);
            if (pSaddle && TESObjectREFRSync::Add(arspActor, arspMount, pSaddle, DAT_145c08db0, false))
                eStatus = CopyGraphs(arspActor, arspMount);
        }
    }
    return eStatus;
}

__forceinline SyncQueueObj::SYNC_STATUS MountInteraction::CopyGraphs(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    BSTSmartPointer<BSAnimationGraphManager> spmountGraphManager;
    BSTSmartPointer<BSAnimationGraphManager> spmyGraphManager;
    if (arspMount->GetAnimationGraphManager(spmountGraphManager) && arspActor->GetAnimationGraphManager(spmyGraphManager)) {
        BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator>& rChannels = CopyOnMountChannelA;
        rChannels.Add(new BSTAnimationGraphDataChannel<Actor, int, ActorCopyGraphVariableChannel>(arspMount, DAT_1458d5078));
        rChannels.Add(new BSTAnimationGraphDataChannel<Actor, float, ActorCopyGraphVariableChannel>(arspMount, DAT_1458d5210));
        spmountGraphManager->AddDependentManager(spmyGraphManager, rChannels);
    }
    bSynced = true;
    return SyncQueueObj::SYNC_DONE;
}
}   // namespace f4m_140e94430

// @f4 0x140e949a0
namespace f4m_140e949a0 {
// Only the members this function needs. Base lists and offsets are from the PC_PDB_2019 layouts
// (TESObjectREFR, Actor, NiAVObject, MountInteraction); member names marked "guess" are reasoned.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    void SetLocationOnReference(const NiPoint3& akPos);

    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
    void* pLoadedData;            // +F0 (LOADED_REF_DATA*)
    void* pInventoryList;         // +F8 (BGSInventoryList*)
    void* spExtraList;            // +100 (BSTSmartPointer<ExtraDataList>)
    unsigned short usRefScale;    // +108
    unsigned char eModelState;    // +10A
    bool bPredestroyed;           // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class bhkCharacterController;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bhkCharacterController* GetCharController() const;
    void SetMountDismount(bool abMountDismount);
    void ForceUpdateCachedMovementType();
};

class NiMatrix3
{
public:
    float entry[3][4];   // three rows, each padded to 16 bytes
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // +00
    NiPoint3 m_Translate;   // +30
    float m_fScale;         // +3C
};

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();

    void* pName;                // +08 guess (NiObjectNET)
    void* pControllers;         // +10 guess (NiObjectNET)
    void* pExtra;               // +18 guess (NiObjectNET)
    uint64_t uiUnknown20;       // meaning unknown (NiObjectNET)
    NiNode* m_pkParent;         // +28
    NiTransform m_kLocal;       // +30
    NiTransform m_kWorld;       // +70
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_19 = 19   // name unknown
    };
}

namespace ActorUtils
{
    NiAVObject* GetBodyPart3D(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& areLimb, bool abArg3, bool abArg4);
}

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TaskQueueInterface
{
public:
    void QueueActorMoveCharController(Actor* __restrict apActor, bool abArg);
};

class PlayerCamera
{
public:
    void StopMountMode();
};

extern NiPoint3 DAT_145c08da0;              // guess: NiPoint3::ZERO
extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton
extern Actor* DAT_1459d6fd0;                // guess: the player character
extern PlayerCamera* DAT_1458ceb28;         // PlayerCamera::pinstanceS

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +08
};

class RefrInteraction : public SyncQueueObj
{
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static void ClearAllInteractions(TESObjectREFR& arRef);

    BSPointerHandle<Actor> hActor;   // +10, guess
};

class MountInteraction : public RefrInteraction
{
private:
    void EndMountState();
};

// src: PC_PDB_2019 0x140e949a0
void MountInteraction::EndMountState()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return;

    if (spactor->GetCharController())
    {
        BGSBodyPartDefs::LIMB_ENUM eLimb = BGSBodyPartDefs::LIMB_19;
        NiAVObject* p3D = ActorUtils::GetBodyPart3D(*spactor, eLimb, false, false);
        const NiPoint3& kPartPos = p3D ? p3D->m_kWorld.m_Translate : DAT_145c08da0;
        NiPoint3 pos(spactor->data.Location);
        pos.x = kPartPos.x;
        pos.y = kPartPos.y;
        spactor->SetLocationOnReference(pos);
        DAT_145ac64f0->QueueActorMoveCharController(spactor, false);
    }

    NiPointer<Actor> spmount;
    if (GetTargetAsActor(spmount))
    {
        spactor->SetMountDismount(false);
        spmount->SetMountDismount(false);
    }
    RefrInteraction::ClearAllInteractions(*spactor);
    spactor->ForceUpdateCachedMovementType();
    if (spactor == DAT_1459d6fd0)
        DAT_1458ceb28->StopMountMode();
    spactor->uiFlags02 &= ~0x10;
}
}   // namespace f4m_140e949a0

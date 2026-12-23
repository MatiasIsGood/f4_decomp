// src/f4staging/f4blk_140f10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140f1d0d0
namespace f4m_140f1d0d0 {
// src: PC_PDB_2019 0x140f1d0d0

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile long iWriterThread;  // 0x00
    volatile long iLockCount;     // 0x04
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    void* pHead;     // 0x00
    void* pTail;     // 0x08
    void* pFlags;    // 0x10
};

class ExtraDataList
{
public:
    void* pVtable;             // 0x00
    BaseExtraList BaseList;    // 0x08
    BSReadWriteLock ExtraRWLock;  // 0x20
};

class RefrInteraction
{
public:
    // Slot 0 is the deleting destructor; the flag 1 frees the memory.
    virtual void DeleteThis(unsigned int auiFlags);
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void OnBeginInteractionFinalize();  // +0x70

    static void BeginInteractionFinalize(class TESObjectREFR& arRef);

    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    volatile long uiRefCount;  // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRefCount();
    }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class TESObjectREFR
{
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arInteraction) const;

    char Padding[0x100];
    ExtraDataList* pExtraList;  // 0x100
};

void RefrInteraction::BeginInteractionFinalize(TESObjectREFR& arRef)
{
    ExtraDataList* pExtra = arRef.pExtraList;
    bool bHasInteraction;
    {
        BSAutoReadLock lock(&pExtra->ExtraRWLock);
        bHasInteraction = pExtra->BaseList.HasExtra(0xa9);
    }
    if (bHasInteraction)
    {
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> spInteraction;
        if (arRef.GetInteraction(spInteraction))
            spInteraction->OnBeginInteractionFinalize();
    }
}
}   // namespace f4m_140f1d0d0

// @f4 0x140f1d170
namespace f4m_140f1d170 {
struct BSReadLock;
void FUN_141b10930(BSReadLock* lock);
void FUN_141b10bf0(BSReadLock* lock);

struct ReadGuard {
    __forceinline explicit ReadGuard(BSReadLock* lock) : lock(lock) {
        FUN_141b10930(lock);
    }
    __forceinline ~ReadGuard() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadLock* lock;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void Update();

    volatile long refCount;
};

struct NiPointer {
    __forceinline NiPointer() : object(0) {}
    __forceinline ~NiPointer() {
        NiRefObject* current = object;
        if (current && !_InterlockedDecrement(&current->refCount)) {
            current->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct KeywordList {
    bool FUN_140080710(uint8_t keyword);
};

struct ActorRecord {
    uint8_t unk00[8];
    KeywordList keywords;
    uint8_t unk09[0x17];
    BSReadLock* lockAnchor;
};

struct KeywordActor {
    bool FUN_1403f74a0(NiPointer* out);
    void FUN_140f1d170();

    uint8_t unk00[0x100];
    ActorRecord* record;
};

// Updates the linked object when the record has keyword 0xa9.
void KeywordActor::FUN_140f1d170() {
    ActorRecord* current = record;
    bool hasKeyword;
    {
        ReadGuard guard(reinterpret_cast<BSReadLock*>(reinterpret_cast<uint8_t*>(current) + 0x20));
        hasKeyword = current->keywords.FUN_140080710(0xa9);
    }
    if (hasKeyword) {
        NiPointer linked;
        if (FUN_1403f74a0(&linked)) {
            linked.object->Update();
        }
    }
}
}   // namespace f4m_140f1d170

// @f4 0x140f1d730
namespace f4m_140f1d730 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();
    // vtable slots 0x008-0x458 are not used here
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    // src: PC_PDB_2019 (TESObjectREFR::Get3D, vtable slot 0x460)
    virtual class NiAVObject* Get3D() const;

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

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

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140f1d730Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown140f1d730SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140f1d730Array<void*> actorValueSinks;
    Unknown140f1d730Array<void*> actorValuePendingRegisters;
    Unknown140f1d730Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown140f1d730SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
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
// src: PC_PDB_2019 0x14000ac90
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

class Actor;

// Something queued to be synced with the game thread.  src: PC_PDB_2019 SyncQueueObj (BSIntrusiveRefCounted at 8)
class SyncQueueObj {
public:
    virtual ~SyncQueueObj();

    uint32_t uiRefCount;
};

// An actor's interaction with a reference.  src: PC_PDB_2019 RefrInteraction
class RefrInteraction : public SyncQueueObj {
protected:
    bool GetTargetHas3D() const;

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};

// Whether the target reference exists and has its 3D loaded.
// src: PC_PDB_2019 0x140f1d730
bool RefrInteraction::GetTargetHas3D() const
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTargetRefr, sptarget);
    return sptarget && sptarget->Get3D();
}
}   // namespace f4m_140f1d730

// @f4 0x140f1d7b0
namespace f4m_140f1d7b0 {
class HandleManager;
class ExtraDataList;
class RefrInteraction;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the reference policy of BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; none of its virtual functions is used here)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    // src: PC_PDB_2019 (TESObjectREFR: the extra data list, a BSTSmartPointer<ExtraDataList>, at 100)
    BSTSmartPointer<ExtraDataList> spExtraList;    // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }
    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;     // 00

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks an actor up by handle; a pointer that is not null carries one added reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x1400995b0
    void SetInteraction(const BSTSmartPointer<RefrInteraction>& aspInteraction);
};

// src: PC_PDB_2019 (SyncQueueObj, the base of RefrInteraction at 0)
class SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 0: the scalar deleting destructor; 1 frees the memory)
    virtual void DeleteThis(unsigned int auiFlags);   // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06();

    // src: reasoned name (drops one reference and deletes the object with the last one)
    // Q14: the deleting destructor is called through its slot; delete this adds a null test the game does not have.
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (RefrInteraction; 0x20 bytes)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 7: hands back the interaction this one is assigned to)
    virtual void AssignInteractionImpl(BSTSmartPointer<RefrInteraction>& arspInteraction);   // 07
    virtual void Unk08(); virtual void Unk09();
    // src: reasoned name (virtual slot 0a: ends the synchronised part of the interaction)
    virtual void DesyncImpl(bool abEventSent, bool abClear);   // 0a

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;                  // 10
    BSPointerHandle<TESObjectREFR> hTargetRefr;     // 14
    bool bSynced;                                   // 18

private:
    void ClearHelper(bool abEventSent);
};

// The handle that refers to nothing.
extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// src: PC_PDB_2019 0x140f1d7b0
void RefrInteraction::ClearHelper(bool abEventSent)
{
    // End the synchronised part first.
    DesyncImpl(abEventSent, true);

    // The actor no longer takes part in an interaction.
    // Q14: the looked-up pointer is copied into a holder that keeps it as a member and owns the release; a holder
    // with a destructor handed straight to the lookup keeps the actor in another register.
    // Q14: the handle is read through a getter that returns a copy; passing the member itself by reference
    // compiles to a smaller function without the copy on the stack.
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(GetActorHandle()));
    if (spactor)
        spactor->spExtraList->SetInteraction(BSTSmartPointer<RefrInteraction>());

    // Drop the interaction this one is assigned to.
    {
        BSTSmartPointer<RefrInteraction> spInteraction;
        AssignInteractionImpl(spInteraction);
    }

    // Forget the actor and the target.
    hActor.m_handle = DAT_1438cce04;
    hTargetRefr.m_handle = DAT_1438cce04;
}
}   // namespace f4m_140f1d7b0

// @f4 0x140f1dc80
namespace f4m_140f1dc80 {
class HandleManager;
class TESWorldSpace;
struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<T,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    // src: reasoned name (adds one reference)
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (the handle index the object was registered under, kept above the count)
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; none of its virtual functions is used here)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (TESObjectCELL, a TESForm)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (form flag 0x2000 of a cell: the cell that holds the actors of a worldspace that fly
    // far from the loaded area)
    bool IsSkyCell() const { return (formFlags >> 13) & 1; }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldSpace() const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    // src: modding-community layout (the fly state sits in bits 14 to 16 of the first flag word)
    uint32_t GetFlyState() const { return (uiFlags08 >> 14) & 7; }

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: reasoned name (the player character as a reference)
extern TESObjectREFR* DAT_1459d6fd0;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (SyncQueueObj, the base of RefrInteraction at 0)
class SyncQueueObj
{
public:
    // src: reasoned name (virtual slot 0: the scalar deleting destructor)
    virtual void DeleteThis(unsigned int auiFlags);   // 00

    // src: reasoned name (adds one reference)
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    // src: reasoned name (drops one reference and deletes the object with the last one)
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;            // 08
};

// src: PC_PDB_2019 (RefrInteraction; 0x20 bytes)
class RefrInteraction : public SyncQueueObj
{
    friend struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5;

public:
    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }
    // src: reasoned name (the handle of the reference the actor interacts with)
    BSPointerHandle<TESObjectREFR> GetTargetHandle() const { return hTargetRefr; }

    BSPointerHandle<Actor> hActor;                  // 10
    BSPointerHandle<TESObjectREFR> hTargetRefr;     // 14
    bool bSynced;                                   // 18

private:
    // src: PC_PDB_2019 0x140f1d7b0
    void ClearHelper(bool abEventSent);
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (TaskQueueInterface; its members are not used here)
class TaskQueueInterface
{
public:
    // src: PC_PDB_2019 0x140d5fdd0
    void QueueRemoveFromSkyCell(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: reasoned name (the task queue the game hands its deferred jobs to)
extern TaskQueueInterface* DAT_145ac64f0;
// src: PC_PDB_2019 (NiPointer<T>)
// Owns one reference: it is dropped when the pointer goes out of scope.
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

    // Takes a reference on the new object before the old one is let go.
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
// src: modding-community layout (the handle bits at 0, the object at 8)
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;              // 00
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (the Actor instance) and 0x14000ac90 (the TESObjectREFR instance)
    // Looks the object up by handle; the handle is left alone. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/RefrInteraction.cpp: one reference captured by value)
struct lambda_e333792d86dc21fcea4eec1ed8ab9cd5
{
    TESObjectREFR* apRef;

    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> aspInteraction) const;
};

// src: PC_PDB_2019 0x140f1dc80
BSContainer::ForEachResult lambda_e333792d86dc21fcea4eec1ed8ab9cd5::operator()(
    BSTSmartPointer<RefrInteraction> aspInteraction) const
{
    // The actor's reference lives until the end of the function.
    NiPointer<Actor> spactor;
    if (aspInteraction)
    {
        // Look up the actor and the target of the interaction.
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aspInteraction->GetActorHandle(), spactor);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aspInteraction->GetTargetHandle(),
            sptarget);

        // The other party: the target, or else the captured reference when it is not the actor itself.
        Actor* pOtherActor = 0;
        TESObjectREFR* pOther = sptarget;
        if (spactor && !sptarget && apRef->formID != spactor->formID)
            pOther = apRef;
        if (pOther)
        {
            if (pOther->formType == 0x41)
                pOtherActor = static_cast<Actor*>(pOther);
        }
        // An actor other than the player that leaves an interaction with a flying actor while it is in the sky
        // cell of its worldspace is taken out of the sky cell.
        if (spactor && spactor != DAT_1459d6fd0 && pOtherActor && pOtherActor->GetFlyState() != 0 &&
            spactor->GetWorldSpace() && spactor->parentCell && spactor->parentCell->IsSkyCell())
            DAT_145ac64f0->QueueRemoveFromSkyCell(aspInteraction->GetActorHandle());

        // End the interaction.
        aspInteraction->ClearHelper(false);
    }
    // Go on with the next interaction.
    return BSContainer::kContinue;
}
}   // namespace f4m_140f1dc80

// src/f4staging/f4blk_1403f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x1403fd5a0
namespace f4m_1403fd5a0 {
class BSReadWriteLock;
class TESForm;
class BGSInventoryItem;
struct TBO_InstanceData {
    char pad00[0x60];
    TESForm* ammo;
};
class BGSInventoryList;
class BaseFormComponent;
class TESBoundObject;
class TESForm;
class TESObjectREFR;

extern void FUN_141b10930(BSReadWriteLock* self);
extern void FUN_141b10bf0(BSReadWriteLock* self);
extern BaseFormComponent* FUN_140154b60(TESForm* self, unsigned int auiComponentType);
extern BGSInventoryItem& FUN_1401a5f80();
extern unsigned int FUN_1401abc40(BGSInventoryList const* self, TESBoundObject const* apObject);
extern TBO_InstanceData* FUN_1401a61f0(BGSInventoryItem const* self, unsigned int auiStackID);
extern void FUN_141b11be0(void* self);
extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern int FUN_14041cb90(void* self, void* functor);
extern void FUN_14041ecb0(BaseFormComponent* self, void* functor);

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

struct SmallArrayFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSReadWriteLock {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct SmallAllocator16 {
    SmallAllocator16() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() { return local ? static_cast<void*>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() { FUN_141b10d00(this); }
    ~SmallUIntArray() {
        if (GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void Push(const unsigned& item) {
        SmallArrayFunctor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = static_cast<SmallAllocator16*>(this);
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            unsigned* slot = static_cast<unsigned*>(GetData()) + index;
            if (slot)
                *slot = item;
        }
    }
};

class BGSInventoryList {
public:
    char pad00[0x58];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemsBase;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

class TESForm {
public:
    char pad00[0x14];
    unsigned formID;
    char pad18[2];
    unsigned char formType;
};

class TESBoundObject : public TESForm {
public:
    char pad1c[0x1f8 - 0x1c];
    TESForm* ammo;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* object, int count) : object(object), count(count), reason(0), unk30(0), unk38(0), unk40(0) {}
    SmallUIntArray stackData;
    TESBoundObject* object;
    int count;
    unsigned reason;
    void* unk30;
    void* unk38;
    void* unk40;
};

struct FindLeveledItemObjectFunctor {
    FindLeveledItemObjectFunctor(unsigned formID) : formID(formID), pObject(0), unk10(0), stackID(0xffffffffu), count(0) {}
    unsigned formID;
    TESBoundObject* pObject;
    void* unk10;
    unsigned stackID;
    int count;
};

struct ContainerCallback {
    BGSInventoryItem* item;
    FindLeveledItemObjectFunctor* functor;
};

class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void RemoveItem(unsigned* apDropped, RemoveItemData& arData);

    void RemoveAllFromLeveledItem(TESForm* apLeveledItem);

    char pad08[0xe0 - 8];
    TESBoundObject* objectReference;
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x1403fd5a0
void TESObjectREFR::RemoveAllFromLeveledItem(TESForm* apLeveledItem)
{
    if (!apLeveledItem)
        return;
    FindLeveledItemObjectFunctor findLevItem(apLeveledItem->formID);
    do {
        BGSInventoryList* list = pInventoryList;
        if (list) {
            BSAutoReadLock lock(&list->lock);
            FUN_14041cb90(&list->items, &findLevItem);
        } else if (objectReference) {
            BaseFormComponent* container = FUN_140154b60(objectReference, 0x544e4343);
            if (container) {
                ContainerCallback callback;
                callback.item = &FUN_1401a5f80();
                callback.functor = &findLevItem;
                FUN_14041ecb0(container, &callback);
            }
        }
        if (findLevItem.pObject) {
            if (findLevItem.pObject->formType == 0x2b) {
                TBO_InstanceData* instance = 0;
                if (pInventoryList) {
                    unsigned index = FUN_1401abc40(pInventoryList, findLevItem.pObject);
                    BGSInventoryItem* item = 0;
                    if (index < pInventoryList->itemsBase.size)
                        item = reinterpret_cast<BGSInventoryItem*>(static_cast<char*>(pInventoryList->items.data) + (unsigned long long)index * 16);
                    if (item)
                        instance = FUN_1401a61f0(item, 0);
                }
                RemoveAllFromLeveledItem(instance ? instance->ammo : findLevItem.pObject->ammo);
            }
            unsigned stackID = findLevItem.stackID;
            RemoveItemData removeData(findLevItem.pObject, findLevItem.count);
            if (stackID != 0xffffffffu)
                removeData.stackData.Push(stackID);
            unsigned dropped;
            RemoveItem(&dropped, removeData);
        }
    } while (findLevItem.pObject);
}
}   // namespace f4m_1403fd5a0

// @f4 0x1403fda00
namespace f4m_1403fda00 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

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

class ExtraDataList;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown1403fda00SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown1403fda00SinkArray sinks;
    Unknown1403fda00SinkArray pendingRegisters;
    Unknown1403fda00SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

template <int I, int J>
class BSUntypedPointerHandle;
template <class T, class Handle>
class BSPointerHandle;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void InitScripts();
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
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

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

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
    // src: f4decomp_symbols.json (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle)
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000aac0
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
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


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};
// The handle that points at nothing.  src: f4decomp_symbols.json
extern "C" const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// The handle of an object; the null handle for an object no reference holds.
// src: PC_PDB_2019 0x14000aac0
template <class T, class Manager>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* apObject)
{
    if (apObject && (apObject->uiRefCount & 0x3ff) == 0) {
        return DAT_1438cce04;
    }
    return CreateHandle(apObject);
}

// src: PC_PDB_2019 0x140411410
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESObjectREFR::GetHandle()
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown1403fda00ContextScope {
    explicit Unknown1403fda00ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1403fda00ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: f4decomp_symbols.json (TESObjectREFR_Events::SendInitScript)
namespace TESObjectREFR_Events {
void SendInitScript(const NiPointer<TESObjectREFR>& arspRef);
}

// Sends the reference's script init event unless the reference is deleted.
// src: PC_PDB_2019 0x1403fda00
void TESObjectREFR::InitScripts()
{
    if (!IsDeleted()) {
        Unknown1403fda00ContextScope scope(0x14);
        TESObjectREFR_Events::SendInitScript(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(GetHandle()));
    }
}
}   // namespace f4m_1403fda00

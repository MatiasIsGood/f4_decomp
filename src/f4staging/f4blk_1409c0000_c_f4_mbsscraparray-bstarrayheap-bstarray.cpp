// src/f4staging/f4blk_1409c0000_c_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1409ccfd0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409ccfd0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


typedef volatile long VLong;

extern "C" {
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ScopedMemoryContext {
    uint32_t prev;
    explicit ScopedMemoryContext(uint32_t ctx) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = ctx;
    }
    ~ScopedMemoryContext() {
        DAT_146a8c9c0 = prev;
    }
};

static inline void SpinLockAcquire(BSSpinLock& lock) {
    uint32_t tid = GetCurrentThreadId();
    if (lock.owningThread == tid) {
        _InterlockedIncrement(reinterpret_cast<VLong*>(&lock.lockCount));
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<VLong*>(&lock.lockCount), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = tid;
        _mm_mfence();
    }
}

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_0 = 0
};

enum RESET_3D_FLAGS {
    RESET_3D_FLAGS_0 = 0
};

enum INPUT_DEVICE_LIGHT_STATE {
    INPUT_DEVICE_LIGHT_STATE_0 = 0
};

namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        LIMB_ENUM_HEAD = 1
    };
}

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    explicit BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    explicit BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock) {
        pLock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }
};

class BSFixedString {
public:
    BSFixedString() : pData(0) {}
    BSFixedString(const char* apStr);
    ~BSFixedString();

    void* pData;
};

template <int V0, int V1>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiValue(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiValue(rhs.uiValue) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const {
        return uiValue == rhs.uiValue;
    }
    uint32_t uiValue;
};

template <class T0, class T1 = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public T1 {
public:
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<class Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr) {
            RefCount<T>::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p) {
            RefCount<T>::Release(p);
        }
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    NiPointer(T* apObj, int) : pObject(apObj) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

class HandleManager;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Looks a handle up; clears the pointer when the handle is stale. The game compiles this template member out of
    // line in every file that uses it, and its caller depends on the body being visible: the compiler can then see what
    // the call does with arOut. The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut)
    {
        const unsigned int uiBits = arHandle.uiValue;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arOut = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arOut.pObject)->m_uiRefCount >> 11) != uiIndex)
                arOut = 0;
        }
        else
        {
            arOut = 0;
        }
        return arOut.pObject != 0;
    }
};

// A reference pointer filled from a handle: empty when the handle is stale.
class TESObjectREFRSmartPtr : public NiPointer<TESObjectREFR>
{
public:
    TESObjectREFRSmartPtr(const ObjectRefHandle& arHandle)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
};

static inline NiPointer<TESObjectREFR> GetRefFromHandle(const ObjectRefHandle& arHandle) {
    NiPointer<TESObjectREFR> tmp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, tmp);
    TESObjectREFR* p = tmp.pObject;
    tmp.pObject = 0;
    return NiPointer<TESObjectREFR>(p, 0);
}

class BSExtraData;

class ExtraAnimGraphPreload {
public:
    bool IsFinishedLoading();

    uint8_t pad00[0x156];
    bool bFlag156;
};

class BaseExtraList {
public:
    bool RemoveExtra(uint8_t aeType);
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    void DecRefCount() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    volatile long uiRefCount;
    uint32_t pad0c;
};

class TESBoundObject;
class TESForm;
class TESObjectREFR;
class TESRace;
class IKeywordFormBase;

class ExtraDataList {
public:
    ~ExtraDataList();
    bool GetPowerArmorHandle(ObjectRefHandle& arHandle) const;
    void CreatePowerArmorExtraData();
    void SetPowerArmorState(char acState);
    bool SetPowerArmorHandle(const ObjectRefHandle& arHandle);
    void SetPowerArmorRace(TESRace* apRace);
    bool GetOwnedNoCrime() const;
    TBO_InstanceData* GetInstanceData() const;
    void CreateFurnitureEntryData(const IKeywordFormBase& arKeywords, IO_TASK_PRIORITY aePriority);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abFlag);
    bool RemoveExtra(uint8_t aeType);
    void SetMultiBoundRef(TESObjectREFR* apRef);
    BSExtraData* GetByType(uint8_t aeType) {
        BSAutoReadLock lock(extraRWLock);
        return baseExtraList.GetExtraData(aeType);
    }
    void RemoveByType(uint8_t aeType) {
        BSAutoWriteLock lock(extraRWLock);
        baseExtraList.RemoveExtra(aeType);
    }

    volatile long uiRefCount;
    uint32_t pad04;
    BaseExtraList baseExtraList;
    BSReadWriteLock extraRWLock;
};

template <>
struct BSTSmartPointerIntrusiveRefCount<ExtraDataList> {
    static void Acquire(ExtraDataList* p) {
        _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(ExtraDataList* p) {
        if (_InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~ExtraDataList();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
};

template <>
struct BSTSmartPointerIntrusiveRefCount<TBO_InstanceData> {
    static void Acquire(TBO_InstanceData* p) {
        _InterlockedIncrement(&p->uiRefCount);
    }
    static void Release(TBO_InstanceData* p) {
        p->DecRefCount();
    }
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {}

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor {
    public:
        virtual bool Compare(const void* apStack) = 0;
    };
    class FindEquippedStackFunctor : public StackDataCompareFunctor {
    public:
        virtual bool Compare(const void* apStack);
    };
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bWriteToAll(true), bModified(false) {}
        virtual bool Write(void* apStack) = 0;
        bool bWriteToAll;
        bool bModified;
    };
    class SetFlagFunctor : public StackDataWriteFunctor {
    public:
        SetFlagFunctor(uint32_t auiFlag, bool abValue) : uiFlag(auiFlag), bValue(abValue) {}
        virtual bool Write(void* apStack);
        uint32_t uiFlag;
        bool bValue;
    };

    ~BGSInventoryItem();
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStack;
};

bool HasIndexedStackActivity(const void* apItem, uint32_t auiIndex);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        Clear();
    }
    void Clear() {
        T* pBuf = static_cast<T*>(this->QBuffer());
        if (pBuf) {
            uint32_t count = this->size;
            for (uint32_t i = 0; i < count; ++i) {
                pBuf[i].~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    struct iterator {
        T* p;
        iterator(T* ap) : p(ap) {}
        bool operator!=(const iterator& rhs) const { return p != rhs.p; }
        iterator& operator++() { ++p; return *this; }
        T& operator*() const { return *p; }
        T* ptr() const { return p; }
    };
    iterator begin() {
        return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }
    iterator end() {
        return iterator(this->size == 0 ? 0 : (static_cast<T*>(this->QBuffer()) + this->size));
    }
    bool InitialReserve(uint32_t auiCount) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::InitialReserve(functor, auiCount, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSInventoryList {
public:
    uint64_t unk00[11];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data; // 0x58
    uint64_t unk70;
    BSReadWriteLock rwLock; // 0x78
};

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual bool AddChange(int aiChangeFlags); // +0x68

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1b[5];
};

class TESBoundObject : public TESForm {
};

class TESObjectARMO : public TESBoundObject {
};

class TESObjectCONT;

class TESFurnitureBasePad {
public:
    virtual ~TESFurnitureBasePad();
    uint8_t pad08[0xd0];
};

class TESFurniture : public TESFurnitureBasePad, public IKeywordFormBase {
public:
    TESObjectCONT* GetContainer() const;
};

class TESNPC {
public:
    uint8_t pad00[0x2a8];
    TESFurniture* pPowerArmorFurn;
};

class BGSBodyPart {
public:
    void* QPartObject() const { return unk100; }

    uint8_t pad00[0x100];
    void* unk100;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace : public TESForm {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class TESObjectCELL {
public:
    TESForm* GetOwner() const;
};

struct INSTANCE_FILTER;
class TESContainer;
class Actor;

class TESObjectREFRPad30 {
public:
    virtual ~TESObjectREFRPad30();
    uint64_t unk38[3];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRPad30, public IKeywordFormBase, public ActorValueOwner {
public:
    ObjectRefHandle GetHandle();
    void FindAndWriteStackDataForInventoryItem(
        TESBoundObject* apObject,
        BGSInventoryItem::StackDataCompareFunctor& arCompare,
        BGSInventoryItem::StackDataWriteFunctor& arWrite,
        bool (*apMatchFunc)(TESBoundObject*, TESBoundObject*),
        bool abFlag);
    TESForm* GetOwner() const;
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abIgnoreCrime) const;
    void InitLeveledItems();
    bool MakeInventoryChanges();
    void AddInventoryItem(
        TESBoundObject* apObject,
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
        uint32_t auiCount,
        TESObjectREFR* apOldOwner,
        const INSTANCE_FILTER* apFilter,
        const TESObjectREFR* apSource);
    void ReenableInputForPlayer();

    uint64_t unk60[11];
    TESObjectCELL* pParentCell;   // 0xb8
    uint64_t unkC0[4];
    TESBoundObject* pObjectReference; // 0xe0
    uint64_t unkE8;
    void* pLoadedData;            // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    uint64_t unk108;
};

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS aeFlags);
    void Update3dModel(Actor* apActor, bool abFlag);
    ObjectRefHandle FUN_140e75370() const; // GetOccupiedFurniture
};

class CombatController {
public:
    void UpdateCurrentCombatStyle();
};

class NiAVObject;

class Actor : public TESObjectREFR {
public:
    // Pad virtual table slots from +0x70 (slot 14) up to +0x390 (slot 114) and +0x460 (slot 140)
    virtual void vfunc14(); virtual void vfunc15(); virtual void vfunc16(); virtual void vfunc17();
    virtual void vfunc18(); virtual void vfunc19(); virtual void vfunc20(); virtual void vfunc21();
    virtual void vfunc22(); virtual void vfunc23(); virtual void vfunc24(); virtual void vfunc25();
    virtual void vfunc26(); virtual void vfunc27(); virtual void vfunc28(); virtual void vfunc29();
    virtual void vfunc30(); virtual void vfunc31(); virtual void vfunc32(); virtual void vfunc33();
    virtual void vfunc34(); virtual void vfunc35(); virtual void vfunc36(); virtual void vfunc37();
    virtual void vfunc38(); virtual void vfunc39(); virtual void vfunc40(); virtual void vfunc41();
    virtual void vfunc42(); virtual void vfunc43(); virtual void vfunc44(); virtual void vfunc45();
    virtual void vfunc46(); virtual void vfunc47(); virtual void vfunc48(); virtual void vfunc49();
    virtual void vfunc50(); virtual void vfunc51(); virtual void vfunc52(); virtual void vfunc53();
    virtual void vfunc54(); virtual void vfunc55(); virtual void vfunc56(); virtual void vfunc57();
    virtual void vfunc58(); virtual void vfunc59(); virtual void vfunc60(); virtual void vfunc61();
    virtual void vfunc62(); virtual void vfunc63(); virtual void vfunc64(); virtual void vfunc65();
    virtual void vfunc66(); virtual void vfunc67(); virtual void vfunc68(); virtual void vfunc69();
    virtual void vfunc70(); virtual void vfunc71(); virtual void vfunc72(); virtual void vfunc73();
    virtual void vfunc74(); virtual void vfunc75(); virtual void vfunc76(); virtual void vfunc77();
    virtual void vfunc78(); virtual void vfunc79(); virtual void vfunc80(); virtual void vfunc81();
    virtual void vfunc82(); virtual void vfunc83(); virtual void vfunc84(); virtual void vfunc85();
    virtual void vfunc86(); virtual void vfunc87(); virtual void vfunc88(); virtual void vfunc89();
    virtual void vfunc90(); virtual void vfunc91(); virtual void vfunc92(); virtual void vfunc93();
    virtual void vfunc94(); virtual void vfunc95(); virtual void vfunc96(); virtual void vfunc97();
    virtual void vfunc98(); virtual void vfunc99(); virtual void vfunc100(); virtual void vfunc101();
    virtual void vfunc102(); virtual void vfunc103(); virtual void vfunc104(); virtual void vfunc105();
    virtual void vfunc106(); virtual void vfunc107(); virtual void vfunc108(); virtual void vfunc109();
    virtual void vfunc110(); virtual void vfunc111(); virtual void vfunc112(); virtual void vfunc113();
    virtual void vfunc_390(TESObjectARMO* apArmor, bool abFlag); // slot 114 (+0x390)
    virtual void vfunc115(); virtual void vfunc116(); virtual void vfunc117(); virtual void vfunc118();
    virtual void vfunc119(); virtual void vfunc120(); virtual void vfunc121(); virtual void vfunc122();
    virtual void vfunc123(); virtual void vfunc124(); virtual void vfunc125(); virtual void vfunc126();
    virtual void vfunc127(); virtual void vfunc128(); virtual void vfunc129(); virtual void vfunc130();
    virtual void vfunc131(); virtual void vfunc132(); virtual void vfunc133(); virtual void vfunc134();
    virtual void vfunc135(); virtual void vfunc136(); virtual void vfunc137(); virtual void vfunc138();
    virtual void vfunc139();
    virtual NiAVObject* Get3D_460(); // slot 140 (+0x460)

    TESNPC* GetNPC() const;
    void StealAlarm(TESObjectREFR* apRef, BGSObjectInstance* apInst, int aiCount, int aiValue, TESForm* apOwner, bool abFlag);
    ActorHandle GetActorHandle();
    void StopInteractingQuick(bool ab1, bool ab2, bool ab3);

    uint8_t pad110[0x300 - 0x110];
    AIProcess* pCurrentProcess;     // 0x300
    uint64_t unk308[4];
    CombatController* pCombatController; // 0x328
    uint8_t pad330[0x418 - 0x330];
    TESRace* pRace;                 // 0x418
};

class PlayerCharacter : public Actor {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool ab1, bool ab2);
        ~ScopedInventoryChangeMessageContext();

        bool bPrev1;
        bool bPrev2;
    };

    void RemoveLastUsedPowerArmor();
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    ObjectRefHandle GetLastUsedPowerArmor() const { return hLastUsedPowerArmor; }

    uint8_t pad420[0xd90 - 0x420];
    ObjectRefHandle hLastUsedPowerArmor; // 0xd90
};

class BGSEquipSlot;

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arInst, uint32_t auiStackID, uint32_t auiNumber, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};

struct NiPoint4 {
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        w = rhs.w;
        return *this;
    }
};

struct NiMatrix3 {
    NiPoint4 entry[3];
};

// The transform's translation: three floats that are assigned member by member.
struct NiTransformPoint {
    float x, y, z;
    NiTransformPoint& operator=(const NiTransformPoint& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct NiTransform {
    NiTransform() : fScale(1.0f) {}
    NiMatrix3 rotate;
    NiTransformPoint translate;
    float fScale;
};

class NiAVObject {
public:
    uint8_t pad00[0x30];
    NiTransform m_local; // 0x30 .. 0x70
};

class PlayerCamera {
public:
    NiAVObject* GetCameraNode() const;
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool ab1, bool ab2);
};

class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* DAT_1458d0888;

class BGSDynamicPersistenceManager {
public:
    static BGSDynamicPersistenceManager* GetSingleton() { return DAT_1458d0888; }
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

class TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;

class TaskQueueInterface {
public:
    static TaskQueueInterface* GetSingleton() { return DAT_145ac64f0; }
    void QueueDisableReference(TESObjectREFR* apRef);
    void QueueStopInteractingQuick(ActorHandle ahActor, bool ab1, bool ab2);
};

class BSInputDeviceManager {
public:
    void SetInputDeviceLightState(INPUT_DEVICE_LIGHT_STATE aeState, bool abOn);
};

namespace SendHUDMessage {
    void SetPowerArmorMode(bool abInPowerArmor);
}

namespace PowerArmor {
    TESObjectARMO* GetPowerArmorArmorObject(Actor& arActor, bool abFlag);
    TESRace* GetPowerArmorRace();
    void InitializeBatteryValue(Actor& arWearer, TESObjectREFR* apArmorFurniture);
    void SwitchToPowerArmor(Actor& arWearer, TESObjectREFR* apArmorFurniture, bool abFromFurnitureEnter);
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// The engine's array iterator.
template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

struct FindPowerArmorUnwearablesConditionFunctor {
    void* pPartObj;
    Actor* pWearer;
    BSScrapArray<void*> aItems;
    bool bFlag;

    FindPowerArmorUnwearablesConditionFunctor(void* apPart, Actor* apWearer)
        : pPartObj(apPart), pWearer(apWearer), bFlag(true) {}
};

// External functions not bound to plain C++ names or in anonymous namespaces
extern void FUN_1409d48b0(Actor& arWearer, bool abUndo); // RedoUndoLimbCrippledEffects
extern bool FUN_1409d04c0(TESBoundObject* apA, TESBoundObject* apB);
extern BSContainer::ForEachResult FUN_1409dc5a0(FindPowerArmorUnwearablesConditionFunctor* apThis, const BGSInventoryItem& arItem);
// The closure of the walk over the collected items (the original is a lambda).
struct UnequipUnwearablesLambda
{
    explicit UnequipUnwearablesLambda(FindPowerArmorUnwearablesConditionFunctor& aFunc) : collectUnwearablesFunc(aFunc) {}

    FindPowerArmorUnwearablesConditionFunctor& collectUnwearablesFunc;
};

extern void FUN_1409d7fd0(BSScrapArray<void*>* apArray, const UnequipUnwearablesLambda& arLambda);
extern int32_t FUN_140db8920(Actor* apActor); // Actor::GetProcessLevel
extern BSContainer::ForEachResult FUN_1409d54e0(void* apLambda, const BGSInventoryItem& arItem);
extern TESContainer* FUN_1404011f0(TESObjectREFR* apRef); // TESObjectREFR::HasContainer
extern void FUN_1409d99c0(TESContainer* apContainer, void* apLambda);
extern BSContainer::ForEachResult FUN_1409d5610(void* apLambda, const BGSInventoryItem& arItem);
extern void FUN_1409d5320(TESBoundObject& arBattery, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& aspExtra);
extern void FUN_1409d9b10(TESObjectCONT* apContainer, void* apLambda);
extern void FUN_140436010(void* apSink);
extern void FUN_140437cc0(void* apSink);
extern void FUN_140437dc0(void* apSink);
extern void FUN_1427b02f0(bool abEnable); // BSPrecomputedVisibility::EnableCameraZShift

// External globals
extern uint32_t DAT_1438cce04;
extern ActorValueInfo* DAT_145a5f5d0[6];
extern ActorEquipManager* DAT_1459d75c8;
extern Actor* DAT_1459d6fd0;
extern PlayerCamera* DAT_1458ceb28;
extern PlayerCharacter* DAT_145aa4388;
extern uint64_t DAT_1437589f0;
extern uint64_t DAT_1437589f8;
extern uint64_t DAT_143758a00;
extern BSSpinLock DAT_143758a08;
extern uint32_t DAT_143758a10;
extern BSInputDeviceManager* DAT_145a5f668;
extern bool DAT_146732e05;

// src: PC_PDB_2019 0x1409ccfd0
inline void* GetBodyPartObject(BGSBodyPart* apPart)
{
    if (apPart)
        return apPart->unk100;
    return 0;
}

void PowerArmor::SwitchToPowerArmor(Actor& arWearer, TESObjectREFR* apArmorFurniture, bool abFromFurnitureEnter)
{
    ScopedMemoryContext memContext(0x65);
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    TESFurniture* pFurnitureBase = (!apArmorFurniture && arWearer.GetNPC()) ? arWearer.GetNPC()->pPowerArmorFurn : 0;

    if (!abFromFurnitureEnter) {
        ObjectRefHandle hinactiveArmorHandle;
        arWearer.spExtraList->GetPowerArmorHandle(hinactiveArmorHandle);
        if (hinactiveArmorHandle.uiValue == DAT_1438cce04) {
            arWearer.spExtraList->CreatePowerArmorExtraData();
        }
        arWearer.spExtraList->SetPowerArmorState(1);
    }

    FUN_1409d48b0(arWearer, false);
    for (uint32_t i = 0; i < 6; ++i) {
        arWearer.SetActorValue(*DAT_145a5f5d0[i], 0.0f);
    }
    arWearer.AddChange(0x80000000);

    if (apArmorFurniture) {
        arWearer.spExtraList->SetPowerArmorHandle(apArmorFurniture->GetHandle());
    }

    TESObjectARMO* pArmorObj = PowerArmor::GetPowerArmorArmorObject(arWearer, false);
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewArmorExtra;
    {
        BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
        BGSInventoryItem::SetFlagFunctor setShouldEquip(4, true);
        arWearer.FindAndWriteStackDataForInventoryItem(pArmorObj, findEquippedStack, setShouldEquip, &FUN_1409d04c0, true);
    }

    BGSBodyPart* pHeadPart = arWearer.pRace->GetBodyPartData() ? arWearer.pRace->GetBodyPartData()->GetBodyPart(BGSBodyPartDefs::LIMB_ENUM_HEAD) : 0;
    void* pPartObj = pHeadPart ? pHeadPart->QPartObject() : 0;

    if (pPartObj) {
        FindPowerArmorUnwearablesConditionFunctor collectUnwearablesFunc(pPartObj, &arWearer);
        BGSInventoryList* pInvList = arWearer.pInventoryList;
        if (pInvList) {
            BSAutoReadLock lock(pInvList->rwLock);
            BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator it = pInvList->data.begin();
            BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator end = pInvList->data.end();
            for (; it != end; ++it) {
                if (HasIndexedStackActivity(it.ptr(), 0)) {
                    if (FUN_1409dc5a0(&collectUnwearablesFunc, *it) != BSContainer::kContinue) {
                        break;
                    }
                }
            }
        }
        FUN_1409d7fd0(&collectUnwearablesFunc.aItems, UnequipUnwearablesLambda(collectUnwearablesFunc));
    }

    TESRace* pPARace = PowerArmor::GetPowerArmorRace();
    arWearer.spExtraList->SetPowerArmorRace(pPARace);
    int32_t iProcessLevel = FUN_140db8920(&arWearer);

    if (apArmorFurniture) {
        TESForm* pOwner = apArmorFurniture->GetOwner();
        if (!pOwner) {
            TESObjectCELL* pCell = apArmorFurniture->pParentCell;
            if (pCell) {
                pOwner = pCell->GetOwner();
            }
        }
        if (pOwner && !apArmorFurniture->IsAnOwner(&arWearer, true, false) && !apArmorFurniture->spExtraList->GetOwnedNoCrime()) {
            BGSObjectInstance objInstance(apArmorFurniture->pObjectReference, apArmorFurniture->spExtraList->GetInstanceData());
            arWearer.StealAlarm(apArmorFurniture, &objInstance, 1, 0, pOwner, false);
        }

        if (!apArmorFurniture->pInventoryList) {
            apArmorFurniture->InitLeveledItems();
        }
        if (apArmorFurniture->MakeInventoryChanges()) {
            BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> aItemsToMove;
            aItemsToMove.InitialReserve(6);
            TESBoundObject* pFusionCore = 0;

            struct CollectLambda {
                TESObjectREFR** ppFurn;
                BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* pItems;
                TESBoundObject** ppCore;
            } collectLambda = { &apArmorFurniture, &aItemsToMove, &pFusionCore };

            BGSInventoryList* pFurnInv = apArmorFurniture->pInventoryList;
            if (pFurnInv) {
                BSAutoReadLock lock(pFurnInv->rwLock);
                BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator it = pFurnInv->data.begin();
                BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator end = pFurnInv->data.end();
                for (; it != end; ++it) {
                    if (FUN_1409d54e0(&collectLambda, *it) != BSContainer::kContinue) {
                        break;
                    }
                }
            } else {
                TESContainer* pCont = FUN_1404011f0(apArmorFurniture);
                if (pCont) {
                    struct ContWrapper {
                        BGSInventoryItem* pScratch;
                        CollectLambda* pInner;
                    } wrapper = { &BGSInventoryItem::GetScratchItem(), &collectLambda };
                    FUN_1409d99c0(pCont, &wrapper);
                }
            }

            struct MoveLambda {
                Actor* pWearer;
                TESObjectREFR** ppFurn;
            } moveLambda = { &arWearer, &apArmorFurniture };

            for (BSTArrayIterator<BGSInventoryItem> it(aItemsToMove.begin().ptr()), itEnd(aItemsToMove.end().ptr()); it != itEnd; ++it) {
                if (FUN_1409d5610(&moveLambda, *it) != BSContainer::kContinue) {
                    break;
                }
            }

            if (pFusionCore) {
                FUN_1409d5320(*pFusionCore, spnewArmorExtra);
            }
        }

        if (iProcessLevel <= 1) {
            arWearer.spExtraList->CreateFurnitureEntryData(*apArmorFurniture, IO_TASK_PRIORITY_0);
        }
    } else if (pFurnitureBase) {
        TESObjectCONT* pCont = pFurnitureBase->GetContainer();
        if (pCont) {
            uint32_t uibatteryCount = 0;
            struct BaseContLambda {
                Actor* pWearer;
                uint32_t* pBatteryCount;
                TESObjectREFR** ppFurn;
                BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>* pExtra;
            } baseLambda = { &arWearer, &uibatteryCount, &apArmorFurniture, &spnewArmorExtra };
            FUN_1409d9b10(pCont, &baseLambda);
        }
        if (iProcessLevel <= 1) {
            arWearer.spExtraList->CreateFurnitureEntryData(*pFurnitureBase, IO_TASK_PRIORITY_0);
        }
    }

    if (spnewArmorExtra) {
        spnewArmorExtra->RemoveByType(0xba);
        spnewArmorExtra->CreateInstanceData(pArmorObj, false);
    }

    arWearer.AddInventoryItem(pArmorObj, spnewArmorExtra, 1, 0, 0, 0);

    {
        BGSObjectInstance objInst(pArmorObj, 0);
        DAT_1459d75c8->EquipObject(&arWearer, objInst, 0, 1, 0, false, true, false, false, false);
    }

    arWearer.vfunc_390(pArmorObj, true);

    if (apArmorFurniture) {
        NiTransform cameraTransform;
        NiTransform cameraTargetTransform;
        if (&arWearer == DAT_1459d6fd0) {
            NiAVObject* pCamNode = DAT_1458ceb28->GetCameraNode();
            if (pCamNode) {
                cameraTransform = pCamNode->m_local;
                static BSFixedString camTarget("CamTarget");
                NiAVObject* pTarget = BSUtilities::GetObjectByName(DAT_145aa4388->Get3D_460(), camTarget, true, true);
                if (pTarget) {
                    cameraTargetTransform = pTarget->m_local;
                }
            }
        }

        if (arWearer.pCurrentProcess && iProcessLevel <= 1) {
            ExtraAnimGraphPreload* pPreload = reinterpret_cast<ExtraAnimGraphPreload*>(arWearer.spExtraList->GetByType(0xce));
            if (pPreload) {
                if (pPreload->IsFinishedLoading()) {
                    pPreload->bFlag156 = true;
                } else {
                    arWearer.spExtraList->RemoveExtra(0xce);
                }
            }
            arWearer.pCurrentProcess->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(0x520));
            arWearer.pCurrentProcess->Update3dModel(&arWearer, true);
        }

        apArmorFurniture->spExtraList->SetMultiBoundRef(0);
        BGSDynamicPersistenceManager::GetSingleton()->PromoteReference(apArmorFurniture, PowerArmor::GetPowerArmorRace());
        TaskQueueInterface::GetSingleton()->QueueDisableReference(apArmorFurniture);

        if (abFromFurnitureEnter) {
            TESObjectREFRSmartPtr spref(arWearer.pCurrentProcess->FUN_140e75370());
            if (spref) {
                spref->ReenableInputForPlayer();
            }

            if (DAT_145aa4388->GetLastUsedPowerArmor() == apArmorFurniture->GetHandle()) {
                DAT_145aa4388->RemoveLastUsedPowerArmor();
            }

            arWearer.spExtraList->SetPowerArmorState(2);

            if (&arWearer == DAT_1459d6fd0) {
                NiAVObject* pCamNode = DAT_1458ceb28->GetCameraNode();
                if (pCamNode) {
                    pCamNode->m_local = cameraTransform;
                    static BSFixedString camTarget("CamTarget");
                    NiAVObject* pTarget = BSUtilities::GetObjectByName(DAT_145aa4388->Get3D_460(), camTarget, true, true);
                    if (pTarget) {
                        pTarget->m_local = cameraTargetTransform;
                    }
                }
                TaskQueueInterface::GetSingleton()->QueueStopInteractingQuick(arWearer.GetActorHandle(), true, false);
            } else {
                arWearer.StopInteractingQuick(true, false, true);
            }
        }
    }

    SpinLockAcquire(DAT_143758a08);
    if (DAT_143758a10 == 0) {
        FUN_140436010(&DAT_1437589f0);
        FUN_140437cc0(&DAT_1437589f8);
        FUN_140437dc0(&DAT_143758a00);
    }
    ++DAT_143758a10;
    DAT_143758a08.Unlock();

    if (&arWearer == DAT_1459d6fd0) {
        DAT_145a5f668->SetInputDeviceLightState(static_cast<INPUT_DEVICE_LIGHT_STATE>(1), true);
        DAT_146732e05 = true;
        if (DAT_145aa4388->IsPipboyLightOn()) {
            DAT_145aa4388->TogglePipboyLight();
        }
    } else if (arWearer.pCombatController) {
        arWearer.pCombatController->UpdateCurrentCombatStyle();
    }

    PowerArmor::InitializeBatteryValue(arWearer, apArmorFurniture);
    arWearer.spExtraList->SetPowerArmorState(2);

    if (&arWearer == DAT_1459d6fd0) {
        SendHUDMessage::SetPowerArmorMode(true);
        FUN_1427b02f0(true);
    }
}
}   // namespace f4m_1409ccfd0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

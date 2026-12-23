// src/f4staging/f4blk_1409c0000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1409cb8b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409cb8b0 {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSEquipSlot;
class BGSInventoryList;
class BSExtraData;
class TBO_InstanceData;
class TESBoundObject;
class TESContainer;
class TESForm;
class TESObjectARMO;
class TESObjectREFR;
struct INSTANCE_FILTER;

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_NONE = 0
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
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

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pPtr = apObject;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BaseExtraList
{
public:
    bool RemoveExtra(unsigned char aeType);

    BSExtraData* pHead;      // 0x00
    BSExtraData** ppTail;    // 0x08
    unsigned char* pFlags;   // 0x10
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    void SetUniqueID(unsigned short ausID, unsigned int auiOwner);

    // src: reasoned name (removes one kind of extra data under the list's write lock)
    void RemoveExtra(unsigned char aeType)
    {
        BSAutoWriteLock lock(&extraRWLock);
        extraData.RemoveExtra(aeType);
    }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    volatile long uiRefCount;      // 0x00
    BaseExtraList extraData;       // 0x08
    BSReadWriteLock extraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;   // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// The inline part of a small array's allocator: capacity, a flag for the local buffer, and the buffer or heap pointer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiCapacity(0), bLocal(1) {}
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;        // 0x00, top bit
    union
    {
        void* pHeap;                // 0x08
        unsigned int uiLocal[4];
    };
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(uiLocal) : pHeap; }
    bool HasBuffer() const { return bLocal || pHeap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    ~BSTArray()
    {
        if (this->HasBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem)
    {
        Functor functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            ::new (&static_cast<T*>(this->QBuffer())[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// A reference handle: returned through memory, so it has its own copy.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& arOther) : uiHandle(arOther.uiHandle) {}

    unsigned int uiHandle;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SHOULD_EQUIP = 0x4
        };
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack);
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

        bool bShouldSplitStacks;              // 0x08
        bool bTransferEquippedToSplitStack;   // 0x09
    };

    class SetFlagFunctor : public StackDataWriteFunctor
    {
    public:
        SetFlagFunctor(Stack::Flag aeFlag, bool abSetting) : eFlag(aeFlag), bSetting(abSetting) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);

        Stack::Flag eFlag;   // 0x10
        bool bSetting;       // 0x14
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

// src: PC_PDB_2019 (BSTArray iterator)
struct InventoryItemIterator
{
    InventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    InventoryItemIterator(const InventoryItemIterator& arOther) : pItem(arOther.pItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    InventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::RemoveItemData, 0x48 bytes)
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber) :
            pObject(apObject), iNumber(aiNumber), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0)
        {
        }

        BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> > StackIDsA;   // 0x00
        TESBoundObject* pObject;                                            // 0x20
        int iNumber;                                                        // 0x28
        int eReason;                                                        // 0x2c
        TESObjectREFR* pOtherContainer;                                     // 0x30
        const void* pDropLoc;                                               // 0x38
        const void* pRotate;                                                // 0x40
    };

    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)

    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apOther);
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
                                               BGSInventoryItem::StackDataWriteFunctor& arWrite,
                                               bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue);
    TESContainer* FUN_1404011f0();   // the base object's container, if it has one

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            InventoryItemIterator kIter(pList->uiSize == 0 ? 0 : pList->pData);
            InventoryItemIterator kEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; kIter != kEnd; ++kIter)
            {
                if (arFunctor(*kIter) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0();
            if (pContainer)
            {
                FUN_1409d95c0(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    unsigned char unk008[0xf0];
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
};

class Actor : public TESObjectREFR
{
public:
    bool HasObjects(TESBoundObject* apObject, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags,
                    PACKAGE_OBJECT_TYPE& aeOut) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
                     const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow,
                     bool abLocked);
};

extern ActorEquipManager* DAT_1459d75c8;   // the equip manager singleton

// The inventory walk's closure: the wearer.
struct ReEquipArmorItemFunctor
{
    ReEquipArmorItemFunctor(Actor& aWearer) : arWearer(aWearer) {}
    BSContainer::ForEachResult FUN_1409d34a0(const BGSInventoryItem& arItem) const;   // the original lambda's body
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_1409d34a0(arItem); }

    Actor& arWearer;
};

void FUN_1409d95c0(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<ReEquipArmorItemFunctor>& arFunctor);
bool FUN_1409d04c0(TESBoundObject* apObject, TESBoundObject* apOther);   // compares two objects' form types

namespace PowerArmor
{
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abSecond);
const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& arRefr, TESBoundObject& arObject);
void ReEquipArmor(Actor& arWearer);
}

class TESBoundObject
{
};

class TESObjectARMO : public TESBoundObject
{
};

// src: PC_PDB_2019 0x1409cb8b0
void PowerArmor::ReEquipArmor(Actor& arWearer)
{
    TESObjectARMO* pArmor = GetPowerArmorArmorObject(arWearer, false);
    PACKAGE_OBJECT_TYPE eout;
    if (arWearer.HasObjects(pArmor, POTYPE_NONE, 1, 0, eout))
    {
        BSTSmartPointer<ExtraDataList> spExtra;
        spExtra = const_cast<ExtraDataList*>(GetInventoryObjectFirstStackExtra(arWearer, *pArmor));
        TESObjectREFR::RemoveItemData data(pArmor, 1);
        data.StackIDsA.Add(0);
        arWearer.RemoveItem(data);
        pArmor = GetPowerArmorArmorObject(arWearer, true);
        spExtra->SetUniqueID(0, 0);
        arWearer.AddInventoryItem(pArmor, spExtra, 1, 0, 0, 0);
        BGSInventoryItem::FindEquippedStackFunctor findEquippedStack;
        BGSInventoryItem::SetFlagFunctor setShouldEquip(BGSInventoryItem::Stack::INV_SHOULD_EQUIP, true);
        arWearer.FindAndWriteStackDataForInventoryItem(pArmor, findEquippedStack, setShouldEquip, FUN_1409d04c0, true);
        {
            BGSObjectInstance instance(reinterpret_cast<TESForm*>(pArmor), 0);
            DAT_1459d75c8->EquipObject(&arWearer, instance, 0, 1, 0, false, false, true, false, false);
        }
        arWearer.SetEquipStateLocked(pArmor, true);
        arWearer.ForEachInventoryItem(ReEquipArmorItemFunctor(arWearer));
    }
    else
    {
        arWearer.spExtraList->RemoveExtra(0xbb);
    }
}
}   // namespace f4m_1409cb8b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

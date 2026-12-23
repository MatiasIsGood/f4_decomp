// src/f4staging/f4blk_140dd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dde860
namespace f4m_140dde860 {
// src: PC_PDB_2019 0x140dde860 (function name, parameter and locals)
// src: PDB 1.10.155 (class and members of the stand-in types)

class TESForm;
class TESBoundObject;
class Actor;
class BGSEquipSlot;
class TBO_InstanceData;
class ExtraDataList;
class BGSEquipType;
class ActorEquipManager;
class BGSObjectInstance;

// The singleton's instance pointer, read at its use through its placeholder because the shared map gives it no name:
// the zero-initialised function-local static pinstanceS of the ActorEquipManager singleton base's QInstancePtr
// (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern ActorEquipManager* DAT_1459d75c8;

// src: PDB 1.10.155 (IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140dde860; src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the size, 0x20)
class TESForm
{
public:
    unsigned char unknown000[0x20];
};

// src: PDB 1.10.155 (the base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, GetInstanceData)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    TBO_InstanceData* GetInstanceData() const;

    unsigned char unknown004[0x24];
};

// src: PDB 1.10.155 (base, the size, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (members, the constructor)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (the static GetEquipSlot)
class BGSEquipType
{
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arObject, unsigned int auiSlotIndex);
};

// src: PDB 1.10.155 (UnequipObject)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

// src: PDB 1.10.155 (member)
class UnequipObjectFunctor
{
public:
    Actor* pActor;
};

// src: PDB 1.10.155 (member, QSlot)
class BGSInventoryEquipSlots
{
public:
    BGSInventoryEquipSlots(unsigned int auiSlots) : uiSlots(auiSlots) {}
    bool QSlot(unsigned int auiIndex) const { return (uiSlots & (1u << auiIndex)) != 0; }

    unsigned int uiSlots;
};

// src: PDB 1.10.155 (members, the nested classes, WriteData)
class BGSInventoryItem
{
public:
    class Stack;

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        void WriteData(TESBoundObject& arBaseObj, Stack& arStack);
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack) = 0;

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ClearEquipFlagsFunctor : public StackDataWriteFunctor
    {
    public:
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack);
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();
        BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(usFlags & 7); }

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    template <class TPostProcessFunc>
    void Unequip(TPostProcessFunc& arPostProcessFunc);

    void MergeStacks();

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

template <>
void BGSInventoryItem::Unequip<UnequipObjectFunctor>(UnequipObjectFunctor& arPostProcessFunc)
{
    Stack* pStack = spStackData.GetPtr();
    while (pStack)
    {
        if (pStack->usFlags & 7)
        {
            TESForm* pFormObject = pObject; // Q14: the bound form passed to the instance constructor, kept for the bytes (the PDB lists no such local); 333 B with it, 330 B passing the bound object directly
            BGSObjectInstance object(pFormObject, pStack->spExtra->GetInstanceData());
            BGSInventoryEquipSlots equipSlots = pStack->GetEquipSlots(); // Q14: the equip-slot flags tested per slot, kept for the bytes (the PDB lists no such local); 333 B with it, 326 B testing a returned temporary each iteration
            for (unsigned int i = 0; i < 3; ++i)
            {
                if (equipSlots.QSlot(i))
                {
                    const BGSEquipSlot* pSlot = BGSEquipType::GetEquipSlot(object, i);
                    DAT_1459d75c8->UnequipObject(arPostProcessFunc.pActor, object, 1, pSlot, 0xffffffff, false, false, true, false, 0);
                }
            }
            ClearEquipFlagsFunctor clearFlags;
            clearFlags.WriteData(*pObject, *pStack);
        }
        pStack = pStack->spNextStack.GetPtr();
    }
    MergeStacks();
}
}   // namespace f4m_140dde860

// @f4 0x140dde9b0
namespace f4m_140dde9b0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class UnequipObjectFunctor;

class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FUN_140dde9b0(UnequipObjectFunctor& arFunc);

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140dde9b0 (BGSInventoryList::UnequipAll<UnequipObjectFunctor>; a member template, so placeholder name)
void BGSInventoryList::FUN_140dde9b0(UnequipObjectFunctor& arFunc)
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunc);
}
}   // namespace f4m_140dde9b0

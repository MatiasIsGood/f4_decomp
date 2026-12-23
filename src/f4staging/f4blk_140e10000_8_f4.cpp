// src/f4staging/f4blk_140e10000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e187c0
namespace f4m_140e187c0 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    char Unknown00[0x1a];
    unsigned char cFormType;   // +0x1a
};

// An equipped item: the object, its instance data, the slot and the equip index.  src: PC_PDB_2019 (struct name).
// Reasoned layout.
struct EquippedItem {
    TESForm* pObject;
    void* pInstanceData;
    const void* pEquipSlot;
    unsigned int uiEquipIndex;   // +0x18
    void* pData;
};

// src: PC_PDB_2019 (class name)
class Actor {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
    virtual void VirtualFunction67();
    virtual void VirtualFunction68();
    virtual void VirtualFunction69();
    virtual void VirtualFunction6A();
    virtual void VirtualFunction6B();
    virtual void VirtualFunction6C();
    virtual void VirtualFunction6D();
    virtual void VirtualFunction6E();
    virtual void VirtualFunction6F();
    virtual void VirtualFunction70();
    virtual void VirtualFunction71();
    virtual void VirtualFunction72();
    virtual void VirtualFunction73();
    virtual void VirtualFunction74();
    virtual void VirtualFunction75();
    virtual void VirtualFunction76();
    virtual void VirtualFunction77();
    virtual void VirtualFunction78();
    virtual void VirtualFunction79();
    virtual void VirtualFunction7A();
    virtual void VirtualFunction7B();
    virtual void VirtualFunction7C();
    virtual void VirtualFunction7D();
    virtual void VirtualFunction7E();
    virtual void VirtualFunction7F();
    virtual void VirtualFunction80();
    virtual void VirtualFunction81();
    virtual void VirtualFunction82();
    virtual void VirtualFunction83();
    virtual void VirtualFunction84();
    virtual void VirtualFunction85();
    virtual void VirtualFunction86();
    virtual void VirtualFunction87();
    virtual void VirtualFunction88();
    virtual void VirtualFunction89();
    virtual void VirtualFunction8A();
    virtual void VirtualFunction8B();
    virtual void VirtualFunction8C();
    virtual void VirtualFunction8D();
    virtual void VirtualFunction8E();
    virtual void VirtualFunction8F();
    virtual void VirtualFunction90();
    virtual void VirtualFunction91();
    virtual void VirtualFunction92();
    virtual void VirtualFunction93();
    virtual void VirtualFunction94();
    virtual void VirtualFunction95();
    virtual void VirtualFunction96();
    virtual void VirtualFunction97();
    virtual void VirtualFunction98();
    virtual void VirtualFunction99();
    virtual void VirtualFunction9A();
    virtual void VirtualFunction9B();
    virtual void VirtualFunction9C();
    virtual void VirtualFunction9D();
    virtual void VirtualFunction9E();
    virtual void VirtualFunction9F();
    virtual void VirtualFunctionA0();
    virtual void VirtualFunctionA1();
    virtual void VirtualFunctionA2();
    virtual void VirtualFunctionA3();
    virtual void VirtualFunctionA4();
    virtual void VirtualFunctionA5();
    virtual void VirtualFunctionA6();
    virtual void VirtualFunctionA7();
    virtual void VirtualFunctionA8();
    virtual void VirtualFunctionA9();
    virtual void VirtualFunctionAA();
    virtual void VirtualFunctionAB();
    virtual void VirtualFunctionAC();
    virtual void VirtualFunctionAD();
    virtual void VirtualFunctionAE();
    virtual void VirtualFunctionAF();
    virtual void VirtualFunctionB0();
    virtual void VirtualFunctionB1();
    virtual void VirtualFunctionB2();
    virtual void VirtualFunctionB3();
    virtual void VirtualFunctionB4();
    virtual void VirtualFunctionB5();
    virtual void VirtualFunctionB6();
    virtual void VirtualFunctionB7();
    virtual void VirtualFunctionB8();
    virtual void VirtualFunctionB9();
    virtual void VirtualFunctionBA();
    virtual void VirtualFunctionBB();
    virtual void VirtualFunctionBC();
    virtual void VirtualFunctionBD();
    virtual void VirtualFunctionBE();
    virtual void VirtualFunctionBF();
    virtual void VirtualFunctionC0();
    virtual void VirtualFunctionC1();
    virtual void VirtualFunctionC2();
    virtual void VirtualFunctionC3();
    virtual void VirtualFunctionC4();
    virtual void VirtualFunctionC5();
    virtual void VirtualFunctionC6();
    virtual void VirtualFunctionC7();
    virtual void VirtualFunctionC8();
    virtual void VirtualFunctionC9();
    virtual void VirtualFunctionCA();
    virtual void VirtualFunctionCB();
    virtual void VirtualFunctionCC();
    virtual void VirtualFunctionCD();
    virtual void VirtualFunctionCE();
    virtual void VirtualFunctionCF();
    virtual void VirtualFunctionD0();
    virtual void VirtualFunctionD1();
    virtual void VirtualFunctionD2();
    virtual void VirtualFunctionD3();
    virtual void VirtualFunctionD4();
    virtual void VirtualFunctionD5();
    virtual void VirtualFunctionD6();
    virtual void VirtualFunctionD7();
    virtual void VirtualFunctionD8();
    virtual void VirtualFunctionD9();
    virtual void VirtualFunctionDA();
    virtual void VirtualFunctionDB();
    virtual void VirtualFunctionDC();
    virtual void VirtualFunctionDD();
    virtual void VirtualFunctionDE();
    virtual void VirtualFunctionDF();
    virtual void VirtualFunctionE0();
    virtual void VirtualFunctionE1();
    virtual void VirtualFunctionE2();
    virtual void VirtualFunctionE3();
    virtual void VirtualFunctionE4();
    virtual void VirtualFunctionE5();
    virtual void VirtualFunctionE6();
    virtual void VirtualFunctionE7();
    virtual void VirtualFunctionE8();
    virtual void VirtualFunctionE9();
    virtual void VirtualFunctionEA();
    virtual void VirtualFunctionEB();
    virtual void VirtualFunctionEC();
    virtual void VirtualFunctionED();
    virtual void VirtualFunctionEE();
    virtual void HandleEquippedItem(const EquippedItem& arItem, unsigned int auiEquipIndex);
};

class AIProcess;

// AIProcess::GetEquippedItemArray: its lock, then the array (bound in the shared symbol map)
BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);
const BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00(const AIProcess* apProcess);

// The lambda handed to ForEachEquippedItem: it captures the actor by reference.
struct EquippedItemVisitor {
    Actor*& rpActor;

    void operator()(const EquippedItem& arItem) const { rpActor->HandleEquippedItem(arItem, arItem.uiEquipIndex); }
};

// src: PC_PDB_2019 (class name)
class AIProcess {
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140e187c0
template <class F>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const
{
    BSAutoLock<BSSpinLock> kLocker(FUN_140e7ace0(this));
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pItems = FUN_140e7ad00(this);
    if (pItems) {
        for (auto current = pItems->begin(), last = pItems->end(); current != last; ++current) {
            const EquippedItem& rItem = *current;
            if (rItem.pObject->cFormType == aeFormType) {
                arFunctor(rItem);
            }
        }
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult AIProcess::ForEachEquippedItem(unsigned char, const EquippedItemVisitor&) const;
}   // namespace f4m_140e187c0

// @f4 0x140e18a00
namespace f4m_140e18a00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ENUM_FORM_ID
{
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class ExtraDataList;
class TBO_InstanceData;
class TESForm;

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    template <class F>
    void ForEachEquippedItem(F& arFunctor) const;

    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

namespace
{
    // The enchantment lambda in Actor_Magic.cpp; it captures nothing.
    struct UnloadEnchantmentFunctor
    {
    };

    struct UnloadWornItemEnchantsVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            UnloadEnchantmentFunctor kUnload;
            TBO_InstanceData* pInstanceData = arItem.pStackData->spExtra->GetInstanceData();
            FUN_140e18530(arItem.pObject, arItem.pStackData->spExtra.get(), pInstanceData, kUnload);
            return BSContainer::Continue;
        }

        static void FUN_140e18530(TESBoundObject* apObject, ExtraDataList* apExtra, TBO_InstanceData* apInstanceData,
                                  const UnloadEnchantmentFunctor& arFunctor);   // TESEnchantableForm::ForEachEnchantingOnForm<lambda>
    };
}

// Visits each equipped item under the inventory's read lock until the functor stops.
// src: PC_PDB_2019 0x140e18a00
template <class F>
void TESObjectREFR::ForEachEquippedItem(F& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            const BGSInventoryItem* pItem = &*it;
            if (HasIndexedStackActivity(pItem, 0) && arFunctor(*pItem) != BSContainer::Continue)
                break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<UnloadWornItemEnchantsVisitor>(UnloadWornItemEnchantsVisitor& arFunctor) const;
}   // namespace f4m_140e18a00

// @f4 0x140e18ad0
namespace f4m_140e18ad0 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140e17f80(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140e18280(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140e18ad0(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140e17f80(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140e18280(manager, &pair);
        }
    }
}
}   // namespace f4m_140e18ad0

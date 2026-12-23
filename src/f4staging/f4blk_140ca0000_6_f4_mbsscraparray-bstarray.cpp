// src/f4staging/f4blk_140ca0000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140ca6590
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ca6590 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class ActorValueInfo;
class BGSEquipSlot;
class ActorEquipManager;
class TESForm;

class ActorEquipManager;

// Instance data of an object instance, reference counted.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
};

// Counted reference to instance data: releases it when the count drops to zero.
struct InstanceDataPtr
{
    TBO_InstanceData* object;

    ~InstanceDataPtr() throw()
    {
        TBO_InstanceData* instance = object;
        if (instance && _InterlockedDecrement(reinterpret_cast<long*>(&instance->refCount)) == 0)
            delete instance;
    }
};

// A base object together with its instance data.
class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;
};

// Counted pointer to an engine reference-counted object.
template <class T>
struct NiPointer
{
    T* object;

    NiPointer(T* object = nullptr) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }
};

// One equipped item: the object instance, its equip slot, its index and its data.
struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    NiPointer<NiRefObject> data;
};

// Iterator over a BSTArray's elements.
template <class T>
struct BSTArrayConstIterator
{
    const T* current;

    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *current; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T>
{
    explicit BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}

    T& operator*() const { return const_cast<T&>(BSTArrayConstIterator<T>::operator*()); }
    BSTArrayIterator& operator++()
    {
        BSTArrayConstIterator<T>::operator++();
        return *this;
    }
};

// A BSTArray whose buffer lives on the scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    __forceinline BSTArrayIterator<T> begin()
    {
        T* first = static_cast<T*>(data);
        if (size == 0)
            first = nullptr;
        return BSTArrayIterator<T>(first);
    }

    __forceinline BSTArrayIterator<T> end()
    {
        if (size == 0)
            return BSTArrayIterator<T>(nullptr);
        return BSTArrayIterator<T>(static_cast<T*>(data) + size);
    }

    ~BSScrapArray() throw() {}

    static __forceinline void DestructItems(T* items, uint32_t first, uint32_t count)
    {
        if (count)
        {
            // Q14: Walk the slot records by their instance-data member during destruction.
            const size_t instanceOffset = offsetof(T, item) + offsetof(BGSObjectInstance, instanceData);
            unsigned char* cursor = reinterpret_cast<unsigned char*>(&items[first].item.instanceData);
            size_t remaining = count;
            do
            {
                T* item = reinterpret_cast<T*>(cursor - instanceOffset);
                item->data.~NiPointer();
                reinterpret_cast<InstanceDataPtr*>(cursor)->~InstanceDataPtr();
                cursor += sizeof(T);
            } while (--remaining);
        }
    }
};

extern ActorEquipManager* DAT_1459d75c8;

extern "C" {

BSSpinLock* FUN_140e7ace0(AIProcess*);
void* FUN_140e7ad00(AIProcess*);
void FUN_140ca7fb0(void*, BSScrapArray<EquippedItem>*);
bool FUN_140ca9f90(const BGSEquipSlot*, const ActorValueInfo&);
void FUN_140e1c390(ActorEquipManager*, Actor&, const BGSEquipSlot*, bool, bool);
}

class ActorUtils
{
public:
    static void UnequipItems(Actor& arActor, const ActorValueInfo& arCondition);
};

// src: PC_PDB_2019 0x140ca6590
void ActorUtils::UnequipItems(Actor& arActor, const ActorValueInfo& arCondition)
{
    if (arActor.pCurrentProcess)
    {
        BSScrapArray<EquippedItem> equippedItemArray;
        AIProcess* currentProcess = arActor.pCurrentProcess;
        BSSpinLock* lock = FUN_140e7ace0(currentProcess);
        if (lock)
            lock->Lock();
        void* items = FUN_140e7ad00(currentProcess);
        if (items)
            FUN_140ca7fb0(items, &equippedItemArray);
        if (lock)
            lock->Unlock();

        EquippedItem* buffer = static_cast<EquippedItem*>(equippedItemArray.data);
        uint32_t count = equippedItemArray.size;
        EquippedItem* first = buffer;
        if (count == 0)
            first = nullptr;
        BSTArrayIterator<EquippedItem> item(first);
        const EquippedItem* last = count == 0 ? nullptr : buffer + count;
        if (item.current != last)
        {
            do
            {
                if (FUN_140ca9f90((*item).equipSlot, arCondition))
                {
                    FUN_140e1c390(DAT_1459d75c8, arActor, (*item).equipSlot, true, false);
                    count = equippedItemArray.size;
                    buffer = static_cast<EquippedItem*>(equippedItemArray.data);
                    break;
                }
            } while ((++item).current != last);
        }
        if (buffer)
        {
            BSScrapArray<EquippedItem>::DestructItems(buffer, 0, count);
            equippedItemArray.Deallocate();
            equippedItemArray.size = 0;
        }
    }
}
}   // namespace f4m_140ca6590
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

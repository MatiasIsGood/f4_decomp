// src/f4staging/f4blk_140fd0000_b_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140fdb5a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140fdb5a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

template <class T, class Unused>
class BSPointerHandle
{
public:
    unsigned int iBits;
};
template <int A, int B>
class BSUntypedPointerHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectCELL
{
public:
    void RemoveReference(TESObjectREFR* apRef);   // 0x1403b6420
};

// src: PC_PDB_2019 (TESObjectREFR; only what is used here)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();    // 0x140411410
    bool FUN_1403f4da0();           // TESObjectREFR::GetPersistFlagValue (no map name)

    char cPad000[0x14];
    unsigned int iFormID;           // 0x14
    char cPad018[0xb8 - 0x18];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class TESDataHandler
{
public:
    bool IsFormIDCreated(unsigned int auiFormID);   // 0x14011b060
};
extern TESDataHandler* DAT_1458cf080;   // the TESDataHandler singleton

class TaskQueueInterface
{
public:
    void QueueSet3DNull(TESObjectREFR* apRef);   // 0x140d5b420
};
extern TaskQueueInterface* DAT_145ac64f0;   // the TaskQueueInterface singleton

namespace DeferredDeleter
{
void Add(const ObjectRefHandle& arHandle);   // 0x140d241c0
}

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

struct RunAnimationsParams;
class ProjectileManager;

void FUN_140fd9aa0(Projectile* apProjectile, RunAnimationsParams& arParams);   // `anonymous namespace'::DoUpdate (no spellable name)

// The closure of the projectile update lambda (<lambda_d5e3f59cd69cc32662d089f97067228f>): captures this and the
// animation parameters by reference.
struct lambda_d5e3f59cd69cc32662d089f97067228f
{
    ProjectileManager* pThis;
    RunAnimationsParams& rParams;

    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        if (!pProjectile) {
            abShouldDelete = true;
        } else if (!pProjectile->pParentCell
                   || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                       && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)))) {
            if (DAT_1458cf080->IsFormIDCreated(pProjectile->iFormID) && !pProjectile->FUN_1403f4da0()) {
                TESObjectCELL* pCell = pProjectile->pParentCell;
                if (pCell)
                    pCell->RemoveReference(pProjectile);
                DAT_145ac64f0->QueueSet3DNull(pProjectile);
                DeferredDeleter::Add(pProjectile->GetHandle());
            }
            abShouldDelete = true;
        } else {
            FUN_140fd9aa0(pProjectile, rParams);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fdb5a0
template void BSTArray<ProjectilePtr, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_d5e3f59cd69cc32662d089f97067228f>(
    const lambda_d5e3f59cd69cc32662d089f97067228f& aFunctor, bool abRemoveFast);
}   // namespace f4m_140fdb5a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

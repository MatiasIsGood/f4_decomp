// src/f4staging/f4blk_140ae0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include <string.h>

// @f4 0x140aed280
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aed280 {
#define BSTARRAY_SPECIAL_MEMBERS

extern void FUN_141b10930(BSReadWriteLock* self);
extern void FUN_141b10bf0(BSReadWriteLock* self);

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock() { if (lock) FUN_141b10bf0(lock); }
    BSReadWriteLock* lock;
};

// no special members: the game keeps the looked-up pointer in a register with no copy or null store
template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    __forceinline T* begin() const {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    __forceinline T* end() const {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    void Clear(bool abFreeMemory);
};

struct BGSInventoryItem { char data[0x10]; };
struct ItemIter { BGSInventoryItem* ptr; };

struct BGSInventoryList {
    char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    char pad70[0x8];
    BSReadWriteLock rwLock;
};

class FormBase { public: virtual void FormVf00(); char pad08[0x18]; };
class TESObjectREFR : public FormBase, public BSHandleRefObject {
public:
    char pad30[0xf8 - 0x30];
    BGSInventoryList* pInventoryList;
};

namespace InventoryUserUIUtils {
class ItemChangeComparator {
public:
    ItemChangeComparator();
    BSTArray<unsigned __int64, BSTArrayHeapAllocator> items;
    char pad18[0x98 - 0x18];
    bool bFlag;
};
}

class InventoryUserUIInterfaceEntry;

class InventoryUserUIInterface {
public:
    char pad00[0x58];
    uint32_t hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    void UpdateInventory_Full();
};

extern bool FUN_14000ab60(uint32_t *handle, NiPointer<TESObjectREFR> *out);

// Q14: the owning wrapper around a by-value NiPointer is chosen for its register allocation (a struct-typed value)
struct OwnedRef {
    NiPointer<TESObjectREFR> ref;
    __forceinline ~OwnedRef() { if (ref.ptr) ref.ptr->DecRefCount(); }
};
static __forceinline NiPointer<TESObjectREFR> LookupRef(uint32_t &handle)
{
    NiPointer<TESObjectREFR> found = { 0 };
    FUN_14000ab60(&handle, &found);
    return found;
}

struct UpdateFullFunctor {
    bool *pbChanged;
    InventoryUserUIInterface *pInterface;
    InventoryUserUIUtils::ItemChangeComparator *pSorter;
};
extern int FUN_140af3ca0(const UpdateFullFunctor *self, const BGSInventoryItem *apItem);

// src: PC_PDB_2019 0x140aed280
void InventoryUserUIInterface::UpdateInventory_Full()
{
    InventoryUserUIUtils::ItemChangeComparator sorter;
    sorter.bFlag = false;
    bool bChanged;   // Q14: cleared with memset (the game stores it from a zeroed register)
    memset(&bChanged, 0, sizeof(bChanged));
    StackedEntriesA.Clear(true);
    {
        OwnedRef spRef = { LookupRef(hInventoryRef) };
        if (spRef.ref.ptr) {
            BGSInventoryList *list = spRef.ref.ptr->pInventoryList;
            if (list) {
                UpdateFullFunctor functor = { &bChanged, this, &sorter };
                BSAutoReadLock lock(&list->rwLock);
                ItemIter it = { list->data.begin() };
                BGSInventoryItem *end = list->data.end();
                for (; it.ptr != end; ++it.ptr) {
                    if (FUN_140af3ca0(&functor, it.ptr) != 1)
                        break;
                }
            }
        }
    }
    bEntriesInvalid = false;
}
}   // namespace f4m_140aed280
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

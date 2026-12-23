// src/f4staging/f4blk_141340000_c_f4_mbsintrusiverefcounted-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x14134c8e0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14134c8e0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual int Seek(size_t, unsigned) const;
    virtual int Read(size_t, void *) const;
    template <class T> int ReadValue(T &result) const {
        // The stream reads counts and stage IDs into eight-byte-aligned storage.
        typedef __declspec(align(8)) T StorageValue;
        StorageValue item;
        int status = Read(sizeof(T), &item);
        if (!status)
            result = item;
        return status;
    }
};

// Each item destroys the table kernel before the suspended array.
extern void FUN_1401249a0(void *kernel);

namespace GameScript {
namespace {
class WaitingOnQuestStageItemScripts;
}
} // namespace GameScript
// The load call passes the new item as its first argument.
extern bool FUN_14134bd90(GameScript::WaitingOnQuestStageItemScripts *self, const BSStorage &akStorage);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

extern char DAT_1436d5504;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    __forceinline BSTSmartPointer &operator=(T *p) {
        if (p != pPtr) {
            T *old = pPtr;
            if (p)
                _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
            pPtr = p;
            if (old && !old->DecRef())
                delete old;
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr)
            _InterlockedIncrement(reinterpret_cast<long *>(&rhs.pPtr->uiRefCount));
    }

private:
    BSTSmartPointer &operator=(const BSTSmartPointer &);
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
    BSTScatterTableEntry(BSTScatterTableEntry *link, const K &aKey, const V &aValue)
        : key(aKey), value(aValue), next(link) {}
};
template <class E> struct BSTScatterTableHeapAllocator {
    void *allocator;
    E *table;
};
template <class K, class V, class S, class H, class A, unsigned Alignment> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
    typedef A Allocator;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {
        void operator()(Value &) {}
    };
    unsigned policy, capacity, freeCount, freeIndex;
    Entry *sentinel;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typename Traits::Allocator allocator;
    __forceinline void SetAtAndGrow(const Key &key, const Value &value);
};

namespace GameScript {
struct SuspendedScript;
}
template <>
class BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                                     public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray();
};
namespace GameScript {
namespace {
struct StageMap {
    void *policy;
    unsigned hashPolicy, capacity, freeCount, freeIndex;
    void *sentinel;
    void *allocator;
    void *table;
    unsigned flags;
};
struct ScriptReferences : BSIntrusiveRefCounted {
    ScriptReferences() { uiRefCount = 0; }
};
class WaitingOnQuestStageItemScripts : public ScriptReferences {
public:
    BSTArray<SuspendedScript, BSTArrayHeapAllocator> suspended;
    StageMap stages;
    WaitingOnQuestStageItemScripts() {
        stages.capacity = 0;
        stages.freeCount = 0;
        stages.freeIndex = 0;
        stages.sentinel = &DAT_1436d5504;
        stages.table = 0;
        stages.flags = 0;
    }
    ~WaitingOnQuestStageItemScripts() { FUN_1401249a0(&stages.hashPolicy); }
    // The null allocation path skips item construction.
    static void *operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<WaitingOnQuestStageItemScripts, BSTSmartPointerIntrusiveRefCount> ItemPointer;
} // namespace
namespace QuestMgrInternal {
class WaitingOnQuestStageScripts : public BSIntrusiveRefCounted {
public:
    unsigned uiQuestFormID;
    typedef BSTScatterTableEntry<unsigned, ItemPointer, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<unsigned, ItemPointer, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<unsigned>,
                                  BSTScatterTableHeapAllocator<Entry>, 8>
        Traits;
    struct StageTable {
        void *mapPolicy;
        BSTScatterTableBase<Traits> entries;
    } kStages;
    bool Load(const BSStorage &akStorage);
};
} // namespace QuestMgrInternal
} // namespace GameScript
typedef GameScript::QuestMgrInternal::WaitingOnQuestStageScripts StageScripts;
static_assert(sizeof(StageScripts) == 56, "Quest stage table layout");
static_assert(sizeof(GameScript::WaitingOnQuestStageItemScripts) == 88, "Stage item allocation");
typedef BSTScatterTableKernel<StageScripts::Traits> StageKernel;
typedef StageScripts::Entry StageEntry;
// Both insertion attempts and rehash receive the kernel address inside kStages.
extern void FUN_141352920(BSTScatterTableBase<StageScripts::Traits> *self);
extern StageEntry *FUN_141352180(StageKernel *, StageEntry *);
// Assignment receives the destination pointer first and the source by reference.
// @f4-second-body 0x141350120
const GameScript::ItemPointer &FUN_141350120(GameScript::ItemPointer *self,
                                             const GameScript::ItemPointer &aRhs) {
    return *self = aRhs.pPtr;
}
// SetAt receives the kernel address first, followed by the table and insertion arguments.
// @f4-second-body 0x14134e6e0
bool FUN_14134e6e0(StageKernel *self, StageEntry *apTable, unsigned auiHashValue, const unsigned &aKey,
                   const GameScript::ItemPointer &aValue,
                   StageKernel::NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        StageEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) StageEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            StageEntry *iter = target;
            do {
                if (iter->key == aKey) {
                    arPreviousValueHandler(iter->value);
                    FUN_141350120(&iter->value, aValue);
                    inserted = true;
                    break;
                }
                iter = iter->next;
            } while (iter != self->sentinel);
            if (!inserted) {
                StageEntry *fresh = FUN_141352180(self, apTable);
                if (fresh) {
                    unsigned hash;
                    BSCRC32::GenerateCRC(hash, target->key, 0);
                    StageEntry *home = &apTable[hash & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) StageEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) StageEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
template <class Traits>
__forceinline void BSTScatterTableBase<Traits>::SetAtAndGrow(const Key &key, const Value &value) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    const unsigned hv = hash;
    typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
    while (!FUN_14134e6e0(this, allocator.table, hv, key, value, kNoOp))
        FUN_141352920(this);
}

namespace GameScript {
namespace QuestMgrInternal {
// src: PC_PDB_2019 0x14134c8e0
bool WaitingOnQuestStageScripts::Load(const BSStorage &akStorage) {
    unsigned count = 0;
    bool success = akStorage.ReadValue(count) == 0;
    ItemPointer pitem;
    unsigned uistageID = 0;
    for (unsigned i = 0; i < count && success; ++i) {
        success = akStorage.ReadValue(uistageID) == 0;
        if (success) {
            pitem = new WaitingOnQuestStageItemScripts;
            success = FUN_14134bd90(pitem.pPtr, akStorage);
            if (success) {
                kStages.entries.SetAtAndGrow(uistageID, pitem);
            }
        }
    }
    return success;
}
} // namespace QuestMgrInternal
} // namespace GameScript
}   // namespace f4m_14134c8e0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

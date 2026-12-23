// src/f4staging/f4blk_1426e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1426e7250
namespace f4m_1426e7250 {
// The memory context of this thread.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct Unknown1426e7250ContextScope {
    Unknown1426e7250ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1426e7250ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The engine's pooled string handle.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    const char* data;
};

namespace BSScript {

// A script bound to an object; its reference count sits at 0x00.
class BoundScript {
public:
    enum DiffType {
        kDiffNone,
        kDiffAdded,
        kDiffChanged,
        kDiffRemoved
    };

    uint32_t uiRefCount;
};

// Holds a reference to a BoundScript.
class Unknown1426e7250ScriptPtr {
public:
    Unknown1426e7250ScriptPtr(const Unknown1426e7250ScriptPtr& other) : pointer(other.pointer)
    {
        if (other.pointer) {
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pointer->uiRefCount));
        }
    }

    BoundScript* pointer;
};

// A script and the script it was merged with.  src: PC_PDB_2019 BSScript::MergedBoundScript, f4decomp_symbols.json
class MergedBoundScript {
public:
    BoundScript::DiffType GetDiffType() const;

    Unknown1426e7250ScriptPtr pkChildScript;
    Unknown1426e7250ScriptPtr pkParentScript;
};

}

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1426e7250ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1426e7250Functor {
    const void* const* vtable;
    Unknown1426e7250ScrapAllocator* allocator;
};

// A BSScrapArray<BSScript::MergedBoundScript>.
struct Unknown1426e7250Array {
    void Add(const BSScript::MergedBoundScript& script)
    {
        Unknown1426e7250Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSScript::MergedBoundScript));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSScript::MergedBoundScript*>(allocator.data) + index) BSScript::MergedBoundScript(script);
        }
    }

    Unknown1426e7250ScrapAllocator allocator;
    BSTArrayBase base;
};

// What the table walk collects into: the list, and whether removed scripts are kept.
struct Unknown1426e7250Collector {
    Unknown1426e7250Array* array;
    bool keepRemoved;
};

// One slot of the table.
struct Unknown1426e7250Entry {
    BSFixedString key;
    BSScript::MergedBoundScript value;
    Unknown1426e7250Entry* next;

};

// A position in the table; it skips the empty slots.
struct Unknown1426e7250Iterator {
    Unknown1426e7250Iterator(Unknown1426e7250Entry* entries, uint32_t capacity) : entry(nullptr), last(nullptr)
    {
        if (entries) {
            entry = entries;
            last = entries + capacity;
            SkipEmpty();
        }
    }
    explicit Unknown1426e7250Iterator(Unknown1426e7250Entry* entry) : entry(entry), last(entry) {}
    void SkipEmpty()
    {
        while (!AtUsedSlot()) {
            ++entry;
        }
    }
    bool AtUsedSlot() const
    {
        return entry >= last || entry->next;
    }
    Unknown1426e7250Entry& operator*() const { return *entry; }
    Unknown1426e7250Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(const Unknown1426e7250Iterator& other) const { return entry != other.entry; }

    Unknown1426e7250Entry* entry;
    Unknown1426e7250Entry* last;
};

// A BSTScatterTable<BSFixedString, BSScript::MergedBoundScript> on the scrap allocator.
class Unknown1426e7250 {
public:
    Unknown1426e7250Iterator begin()
    {
        return Unknown1426e7250Iterator(entries, capacity);
    }
    Unknown1426e7250Iterator end()
    {
        Unknown1426e7250Entry* last;
        if (!entries) {
            last = nullptr;
        } else {
            last = entries + capacity;
        }
        return Unknown1426e7250Iterator(last);
    }

    void FUN_1426e7250(Unknown1426e7250Collector& aFunctor);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown1426e7250Entry* sentinel;
    void* unk18;
    Unknown1426e7250Entry* entries;
};

// Adds every script of the table to the collector's list, leaving out removed ones unless it keeps them.
// src: PC_PDB_2019 0x1426e7250
void Unknown1426e7250::FUN_1426e7250(Unknown1426e7250Collector& aFunctor)
{
    Unknown1426e7250Iterator it = begin();
    Unknown1426e7250Iterator itEnd = end();
    for (; it != itEnd; ++it) {
        Unknown1426e7250ContextScope context(0x16);
        if ((*it).value.GetDiffType() != BSScript::BoundScript::kDiffRemoved || aFunctor.keepRemoved) {
            aFunctor.array->Add((*it).value);
        }
    }
}
}   // namespace f4m_1426e7250

// @f4 0x1426e73b0
namespace f4m_1426e73b0 {
// Thread-local memory context slot (.tls + 0x9c0).
// src: PC_PDB_2019 0x146a8c9c0
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
}

class BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 0x141b138a0
    void* Allocate(uint32_t size) const;
};

template <class T, uint32_t PageSize = 32>
class BSTObjectArena : public BSTObjectArenaScrapAlloc {
public:
    struct Page {
        T items[PageSize];
        Page* next;
    };

    uint64_t pad00;
    uint64_t pad08;
    Page** tailNext;
    Page* curPage;
    Page* freePages;
    T* curPos;
    Page* headPage;
    uint32_t count;

    inline void AddPage() {
        Page* p = freePages;
        if (p) {
            freePages = p->next;
        } else {
            p = static_cast<Page*>(Allocate(sizeof(Page)));
        }
        if (p) {
            p->next = 0;
            *tailNext = p;
            tailNext = &p->next;
        }
        curPos = p->items;
        curPage = p;
        if (!headPage) {
            headPage = p;
        }
    }

    inline T* AllocSlot() {
        if (curPage) {
            if (curPos == &curPage->items[PageSize]) {
                AddPage();
            }
        } else {
            AddPage();
        }
        T* slot = curPos;
        ++count;
        curPos = slot + 1;
        return slot;
    }

    inline void Push(T val) {
        new (AllocSlot()) T(val);
    }
};

struct AutoMemoryContext {
    uint32_t prev;

    inline AutoMemoryContext(uint32_t ctx) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }

    inline ~AutoMemoryContext() {
        DAT_146a8c9c0 = prev;
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {
    class BoundScript;

    namespace ObjBindPolicyInternal {
        class CopyHandlesFunctor {
        public:
            BSTObjectArena<uint64_t, 32>* arena;

            inline void operator()(uint64_t handle) {
                AutoMemoryContext ctx(0x16);
                arena->Push(handle);
            }
        };
    }
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T>
class BSTSmallSharedArray {
public:
    uint64_t data[2];
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::entry_type entry_type;

    struct const_iterator {
        entry_type* cur;
        entry_type* end;

        inline const_iterator(entry_type* e, uint32_t cap) : cur(0), end(0) {
            if (e) {
                cur = e;
                end = e + cap;
                bool go = true;
                while (go) {
                    if (cur >= end || cur->next) {
                        go = false;
                    } else {
                        ++cur;
                    }
                }
            }
        }

        inline void Advance() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    };

    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    entry_type* entries;

protected:
    // Iterates occupied scatter table entries and copies each handle into the functor's object arena.
    // src: PC_PDB_2019 0x1426e73b0
    template <class Functor>
    void ForEachImpl(Functor& functor) const {
        const_iterator it(entries, capacity);
        entry_type* endPtr = entries ? entries + capacity : 0;
        while (it.cur != endPtr) {
            functor(it.cur->key);
            it.Advance();
        }
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        uint64_t,
        BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                uint64_t,
                BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >,
                BSTScatterTableDefaultKVStorage
            >
        >,
        8
    >
> BoundScriptTable;

template void BoundScriptTable::ForEachImpl<BSScript::ObjBindPolicyInternal::CopyHandlesFunctor>(
    BSScript::ObjBindPolicyInternal::CopyHandlesFunctor& functor) const;
}   // namespace f4m_1426e73b0

// @f4 0x1426e7a30
namespace f4m_1426e7a30 {
class MemoryManager;
namespace BSScript {
class BoundScript;
}
void FUN_1426e7a30(uint8_t *self,uint8_t *a1,bool a2);
namespace BSScript {
class BoundScript {
public:
    void ClearProperties();
};
}
class MemoryManager {
    friend void FUN_1426e7a30(uint8_t *self,uint8_t *a1,bool a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b41e60(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_1426e7a30(uint8_t *self,uint8_t *a1,bool a2)
{
    int v1;
    int64_t v3;
    uint8_t *this_00;
    uint8_t *v4;
    int64_t *v6;
    unsigned int v8;

    v6 = *(int64_t **)(self + 0x20);
    if (v6 != (int64_t *)0x0) {
        v8 = *(int *)(self + 4);
        {
            while (v8 != 0) {
                v8 = v8 + -1;
                if (v6[3] != 0) {
                    v3 = *v6;
                    if (v3 != *(int64_t *)(a1 + 8)) {
                        MemoryContextScope ctx0(0x16);
                        (*(void (**)(int64_t *, int64_t))(**(int64_t **)a1 + 0x28))(*(int64_t **)a1,v3);
                    }
                    int64_t *pv = v6 + 1;
                    v6[3] = 0;
                    if (*(int *)pv == 1) {
                        this_00 = *(uint8_t **)(pv + 1);
                        if (this_00 != (uint8_t *)0x0) {
                        v1 = _InterlockedDecrement((long *)&*(int *)this_00);
                        if (v1 == 0) {
                            ((BSScript::BoundScript *)(this_00))->ClearProperties();
                            FUN_141b41e60((uint8_t *)(this_00 + 8));
                            if (DAT_1438cce00 != 2) {
                                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                            }
                            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
                        }
                        }
                    }
                }
                v6 = v6 + 4;
            }
        }
        if (a2) {
            v4 = *(uint8_t **)(self + 0x20);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v4), false);
            *(uint32_t *)(self + 4) = 0;
            *(uint64_t *)(self + 0x20) = 0;
        }
    }
    else {
        *(uint32_t *)(self + 4) = 0;
    }
    *(uint32_t *)(self + 8) = *(uint32_t *)(self + 4);
    *(uint32_t *)(self + 0xc) = *(uint32_t *)(self + 4);
    return;
}
}   // namespace f4m_1426e7a30

// @f4 0x1426e7db0
namespace f4m_1426e7db0 {
struct FixedStr_1426e7db0 { const void* pData; };
struct MergedScript_1426e7db0 { void* a; void* b; };
extern "C" void FUN_1412dcc10(void** dst, void* const* src);
struct ScatterEntry_1426e7db0;
struct ScatterTable_1426e7db0;

extern "C" {
void FUN_1426ea270(ScatterEntry_1426e7db0* dst, ScatterEntry_1426e7db0* next, const FixedStr_1426e7db0* key, const MergedScript_1426e7db0* value);
}
extern ScatterEntry_1426e7db0* FUN_1426ea6a0(ScatterTable_1426e7db0* table, ScatterEntry_1426e7db0* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_1426e7db0 {
    FixedStr_1426e7db0 key;
    MergedScript_1426e7db0 value;
    ScatterEntry_1426e7db0* next;

    __forceinline ScatterEntry_1426e7db0(ScatterEntry_1426e7db0* nextEntry, const FixedStr_1426e7db0& newKey, const MergedScript_1426e7db0& newValue) {
        FUN_1426ea270(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable_1426e7db0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e7db0* sentinel;

    bool SetAt(ScatterEntry_1426e7db0* entries, uint32_t hash, const FixedStr_1426e7db0* key, const MergedScript_1426e7db0* value);
};

// src: PC_PDB_2019 0x1426e7db0
bool ScatterTable_1426e7db0::SetAt(ScatterEntry_1426e7db0* entries, uint32_t hash, const FixedStr_1426e7db0* key, const MergedScript_1426e7db0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426e7db0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426e7db0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426e7db0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1412dcc10(&cur->value.a, &value->a); FUN_1412dcc10(&cur->value.b, &value->b);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426e7db0* freeEntry = FUN_1426ea6a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1426e7db0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1426ea270(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426e7db0), entry, sizeof(ScatterEntry_1426e7db0));
                        home->next = freeEntry;
                        FUN_1426ea270(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e7db0

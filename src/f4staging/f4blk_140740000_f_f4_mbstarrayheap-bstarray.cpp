// src/f4staging/f4blk_140740000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"

// @f4 0x14074fa90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14074fa90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    unsigned writer, state;
};
template<class T> struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSNavmeshInfo;
class NavMeshInfo {
public:
    ~NavMeshInfo();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> InfoArray;
extern void FUN_140751580(InfoArray&, bool);
extern void FUN_140754090(unsigned const&, NavMeshInfo* const&);
extern void FUN_1407540a0(uint64_t const&, InfoArray* const&);

template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    struct Entry { K key; V value; Entry* next; };
    uint64_t allocatorState;
    unsigned reserved, capacity, freeCount, freeOffset;
    const Entry* sentinel;
    uint64_t allocator;
    Entry* entries;

    Entry* End() const { return entries ? entries + capacity : 0; }

    struct Iterator {
        Entry* current;
        Entry* end;
        explicit Iterator(const BSTHashMap& table) : current(0), end(0) {
            if (table.entries) {
                current = table.entries;
                end = table.End();
                SkipEmpty();
            }
        }
        bool AtEmpty() const { return current < end && !current->next; }
        void SkipEmpty() { while (AtEmpty()) ++current; }
        void Next(V& value) {
            if (current) value = current->value;
            do {
                ++current;
            } while (AtEmpty());
        }
    };
    void Clear(void (*visit)(const K&, const V&)) {
        Entry* entry = entries;
        if (entry) {
            for (unsigned remaining = capacity; remaining; ++entry) {
                --remaining;
                if (entry->next) {
                    visit(entry->key, entry->value);
                    entry->next = 0;
                }
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeOffset = capacity;
    }
};

class NavMeshInfoMap : public TESForm {
public:
    char navmeshMapBases[88];
    bool bUpdateAll;
    InfoArray StaleNavmeshInfos;
    typedef BSTHashMap<unsigned, NavMeshInfo*, BSTDefaultScatterTable> InfoTable;
    InfoTable InfoMap;
    typedef BSTHashMap<uint64_t, InfoArray*, BSTDefaultScatterTable> ArrayTable;
    ArrayTable CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;
    void Clear();
};

// src: PC_PDB_2019 0x14074fa90
void NavMeshInfoMap::Clear() {
    MemoryContext context(0x49);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(MapLock);
        FUN_140751580(StaleNavmeshInfos, true);
        NavMeshInfo* pinfo;
        for (InfoTable::Iterator it(InfoMap); it.current != InfoMap.End();) {
            it.Next(pinfo);
            delete pinfo;
        }
        InfoMap.Clear(FUN_140754090);
        InfoArray* parray;
        for (ArrayTable::Iterator it(CKNavMeshInfoMap); it.current != CKNavMeshInfoMap.End();) {
            it.Next(parray);
            delete parray;
        }
        CKNavMeshInfoMap.Clear(FUN_1407540a0);
        SetAltered(true);
    }
}
}   // namespace f4m_14074fa90
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

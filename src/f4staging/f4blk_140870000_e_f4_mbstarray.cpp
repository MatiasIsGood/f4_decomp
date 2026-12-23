// src/f4staging/f4blk_140870000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14087ecd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14087ecd0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14087ecd0

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiStart);
}

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

class CombatPtr {
public:
    const void* pPointer;
    unsigned int uiOffset;
};

class CombatDelegateBase {
public:
    void* pad00[3];
};

template <class T, class K>
struct ArrayEqualFunctor {
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->QBuffer()) {
            Allocator::Deallocate();
            this->size = 0;
        }
    }
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * COUNT> > {
public:
};


__forceinline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
}

template <class T, class F, class A, class K>
unsigned int RemoveAllEqual(BSTArray<T, A>& arArray, const K& arKey, const F& arFunctor);

typedef BSTSmallArray<CombatDelegateBase, 2> CombatDelegateArray;

struct CombatEventEntry {
    unsigned int uiKey;
    CombatDelegateArray* pValue;
    CombatEventEntry* pNext;
};

struct CombatEventMap {
    static __forceinline unsigned int Hash(unsigned int auiKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }
    struct iterator {
        iterator(CombatEventEntry* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        bool operator==(const iterator& arOther) const { return pEntry == arOther.pEntry; }
        CombatEventEntry* operator->() const { return pEntry; }
        CombatEventEntry* pEntry;
    };
    iterator end() const { return iterator(0); }
    __forceinline iterator Find(unsigned int auiKey) const {
        CombatEventEntry* presult = 0;
        unsigned int uiHash = Hash(auiKey);
        if (pEntries) {
            CombatEventEntry* pentry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->uiKey == auiKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        return iterator(presult);
    }
    bool GetAt(unsigned int auiKey, CombatDelegateArray*& arValue) const {
        iterator it = Find(auiKey);
        if (it != end()) {
            arValue = it->pValue;
            return true;
        }
        return false;
    }
    __forceinline unsigned int Remove(unsigned int auiKey) {
        unsigned int uiHash = Hash(auiKey);
        if (!pEntries) return 0;
        CombatEventEntry* pentry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pentry->pNext) return 0;
        CombatEventEntry* pprev = 0;
        do {
            if (pentry->uiKey == auiKey) {
                CombatEventEntry* pnext = pentry->pNext;
                if (pnext == pSentinel) {
                    if (pprev) pprev->pNext = pSentinel;
                    pentry->pNext = 0;
                } else {
                    pentry->pNext = 0;
                    memcpy_s(pentry, sizeof(CombatEventEntry), pnext, sizeof(CombatEventEntry));
                    pnext->pNext = 0;
                }
                ++uiFree;
                return 1;
            }
            pprev = pentry;
            pentry = pentry->pNext;
        } while (pentry != pSentinel);
        return 0;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    CombatEventEntry* pSentinel;
    uint64_t allocPad;
    CombatEventEntry* pEntries;
};

class CombatEventSource {
protected:
    void Unregister(unsigned int auiEventID, const CombatPtr& arObjectPtr);

    CombatEventMap Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

void CombatEventSource::Unregister(unsigned int auiEventID, const CombatPtr& arObjectPtr) {
    BSAutoLock<BSSpinLock> lock(Lock);
    CombatDelegateArray* pdelegates;
    ArrayEqualFunctor<CombatDelegateBase, CombatPtr> functor;
    if (Map.GetAt(auiEventID, pdelegates) && pdelegates) {
        if (RemoveAllEqual(*pdelegates, arObjectPtr, functor)
            && pdelegates->size == 0) {
            Map.Remove(auiEventID);
            pdelegates->~CombatDelegateArray();
            GetMemoryManager().Deallocate(pdelegates, false);
            uiRegisteredEvents &= ~(1 << auiEventID);
            ++uiModifiedCount;
        }
    }
}
}   // namespace f4m_14087ecd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

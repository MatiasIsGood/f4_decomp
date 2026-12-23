// src/f4staging/f4blk_142890000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14289b830
namespace f4m_14289b830 {

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};
namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
private:
    BSStringPool::Entry* pData;
};
template<class T> struct BSTListNode {
    BSTListNode* next;
    BSTListNode* previous;
    T value;
};
template<class T> class BSTListHeapAllocator {
protected:
    static BSTListNode<T>* AllocateNode() {
        return static_cast<BSTListNode<T>*>(MemoryManager::GetSingleton()->Allocate(sizeof(BSTListNode<T>), 0, false));
    }
};
template<class T, template<class> class A> class BSTList : public A<T> {
public:
    bool AddBack(const T& aValue);
private:
    BSTListNode<T>* pList;
};
// src: PC_PDB_2019 0x14289b830
template<> bool BSTList<BSFixedString, BSTListHeapAllocator>::AddBack(const BSFixedString& aValue) {
    bool added = false;
    if (!pList) {
        pList = AllocateNode();
        if (pList) {
            pList->next = pList;
            pList->previous = pList;
        }
    }

    if (pList) {
        auto* entry = AllocateNode();
        if (entry) {
            new (&entry->value) BSFixedString(aValue);
            entry->next = pList;
            entry->previous = pList->previous;
            pList->previous->next = entry;
            pList->previous = entry;
            added = true;
        }
    }
    return added;
}
}   // namespace f4m_14289b830

// src/f4staging/f4blk_141bd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bda990
namespace f4m_141bda990 {
void NiFree(void* p);
extern volatile long DAT_145c08e70;   // NiRefObject::ms_uiObjects
class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
    volatile long m_uiRefCount;   // 08
};
class NiObject : public NiRefObject {};
class NiAccumulator : public NiObject {
public:
    void* m_pkCamera;   // 10
};
class BSPointerAllocator {
public:
    void Deallocate(void* p);
    uint32_t m_uiCount;
};
template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};
template <class T>
class NiTPointerList {
public:
    typedef NiTListItem<T> Item;
    ~NiTPointerList() { RemoveAll(); }
    uint32_t GetSize() const { return m_kAllocator.m_uiCount; }
    void DeleteItem(Item* p) {
        p->m_element = 0;
        m_kAllocator.Deallocate(p);
    }
    T RemoveHead() {
        Item* pkNode = m_pkHead;
        m_pkHead = m_pkHead->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        DeleteItem(pkNode);
        --m_kAllocator.m_uiCount;
        return element;
    }
    void RemoveAll() {
        Item* pkCurr = m_pkHead;
        while (pkCurr) {
            Item* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            DeleteItem(pkDel);
        }
        m_kAllocator.m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    Item* m_pkHead;                   // 00
    Item* m_pkTail;                   // 08
    BSPointerAllocator m_kAllocator;  // 10
};
class BSGeometry;
class NiBackToFrontAccumulator : public NiAccumulator {
public:
    virtual ~NiBackToFrontAccumulator();
    NiTPointerList<BSGeometry*> m_kItems;   // 18
    int m_iNumItems;                        // 30
    int m_iMaxItems;                        // 34
    BSGeometry** m_ppkItems;                // 38
    float* m_pfDepths;                      // 40
    int m_iCurrItem;                        // 48
};

// src: PC_PDB_2019 0x141bda990
NiBackToFrontAccumulator::~NiBackToFrontAccumulator() {
    NiFree(m_ppkItems);
    NiFree(m_pfDepths);
    while (m_kItems.GetSize() != 0)
        m_kItems.RemoveHead();
}
}   // namespace f4m_141bda990

// BSSimpleList.h: the engine's singly linked list node (standards Q5: use this, do not redefine it).
// src: PC_PDB_2019 (class layout: BSSimpleList<T>, 16 bytes for a pointer T: m_item at +0, m_pkNext at +8)
#pragma once
#include "f4_common.h"

template <class T>
class BSSimpleList {
public:
    // 13 Dec 2026 (RedWatchWanderer, 0x140f064f0): the game calls RemoveAll out of line (49 kept copies in the PDB, e.g.
    // 0x140f1b910 for BSPointerHandle<Actor>); the shared map binds them, so a declaration is enough.
    typedef void (*DeallocateFunction)(BSSimpleList* apNode, void* apArgument);
    void RemoveAll(DeallocateFunction apDeallocateFn, void* apArg);
#if defined(BSSIMPLELIST_SPECIAL_MEMBERS)
    // 14 Dec 2026 (RedWatchWanderer, 0x141b67cc0): opt-in item constructor and AddHead, as PDB 1.10.155 lists them and the
    // game inlines them (AddHead's standalone copy e.g. 0x140fb5990). Off by default: with a constructor the class is no
    // longer an aggregate. A null item changes nothing; a node from apAllocateFn (or the global new) takes the old head.
    BSSimpleList(const T& item) : m_item(item), m_pkNext(0) {}
    void AddHead(const T& item, BSSimpleList<T>* (*apAllocateFn)(T, void*), void* apArg)
    {
        if (!item)
            return;
        if (!m_item)
        {
            m_item = item;
            return;
        }
        BSSimpleList<T>* pNode = apAllocateFn ? apAllocateFn(m_item, apArg) : new BSSimpleList<T>(m_item);
        pNode->m_pkNext = m_pkNext;
        m_pkNext = pNode;
        m_item = item;
    }
#endif

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

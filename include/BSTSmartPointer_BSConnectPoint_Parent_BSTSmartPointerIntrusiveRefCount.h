// BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h: BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>
// (bssystem/bstsmartpointer.h, class, 0x8), in the form of the other BSTSmartPointer_*.h headers (layout only).
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

namespace BSConnectPoint { class Parent; }
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSConnectPoint::Parent* pPtr;   // 0x0
};

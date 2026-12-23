// BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h: BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount>
// (bssystem/bstsmartpointer.h, class, 0x8), in the form of the other BSTSmartPointer_*.h headers (layout only).
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"

class BSPathingCell;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingCell* pPtr;   // 0x0
};

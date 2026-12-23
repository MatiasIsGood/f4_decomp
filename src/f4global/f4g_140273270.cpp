// The build's STL exception model: with exceptions off, <list>'s _Buynode0 has
// no EH state and the inliner folds it into _Buyheadnode (the target body).
#define _HAS_EXCEPTIONS 0

#include "f4_common.h"
#include <list>
#include <utility>

// Bethesda's memory-manager front end for operator new (inlined into the
// target; this is its out-of-line body).  src: PC_PDB_2019 0x1400030d0
extern "C" void FUN_141b0f450(char* apMemoryManager, int* apiState);
extern "C" void* FUN_141b0efd0(char* apMemoryManager, uint64_t auiSize,
                               unsigned int auiFlags, bool abFlag);
extern "C" char DAT_1438cc980[];   // memory-manager singleton storage
extern "C" int DAT_1438cce00;      // its initialization state

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

// std::list<std::pair<double,double>>'s allocator base.
// src: PC_PDB_2019 0x140273270 (std::_List_alloc<0,...>::_Buyheadnode)
typedef std::pair<double, double> PairDD;
typedef std::_List_base_types<PairDD, std::allocator<PairDD> > TypesDD;
typedef std::_List_alloc<false, TypesDD> AllocDD;
typedef AllocDD::_Nodeptr (AllocDD::*BuyFn)();

// Taking the address emits _Buyheadnode out of line; the checker selects it as
// the one 86-byte COMDAT function.
BuyFn g_pBuyHeadnode = &AllocDD::_Buyheadnode;

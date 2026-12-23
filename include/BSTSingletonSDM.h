// BSTSingletonSDM.h: BSTSingletonSDM<T, Op> (bscore, struct, 1 byte, no fields): the empty base of the engine's
// static-buffer singletons, e.g. UISaveLoadManager. Header wave, 10 Dec 2026: from the PC_PDB_2019 facts (credit: mathisto).
// Its base chain is the PDB's: BSTSingletonSDMBase<BSTSDMTraits<T, Op<T>>>, whose two empty bases sit at offsets 0 and 1.
// That second empty base is why VS2012 gives the base a byte of its own in a derived class (UISaveLoadManager: vfptr 0,
// base 8, first field 0x10), as the PDB records; a plain empty base would be folded away. No members are declared.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt).
#pragma once
#include "f4_common.h"

template<class T0> struct BSTSingletonSDMOpStaticBuffer
{
};

template<class T0, class T1> struct BSTSDMTraits
{
};

template<class T0> struct BSTSingletonSDMBase;

template<class T0, class T1> struct BSTSingletonSDMBase<BSTSDMTraits<T0, T1> > : public BSTSDMTraits<T0, T1>, public T1
{
};

template<class T0, template<class> class T1> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, T1<T0> > >
{
};

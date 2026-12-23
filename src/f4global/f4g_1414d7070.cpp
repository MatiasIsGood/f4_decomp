extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct hknpAction : hkReferencedObject
{
};

// src: PC_PDB_2019 0x1414d7070
template void hkArrayBase<hkRefPtr<hknpAction> >::removeAtAndCopy(int);

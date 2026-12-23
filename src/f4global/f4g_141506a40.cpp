extern "C" unsigned char DAT_145b070b0[];
#define s_instance DAT_145b070b0
#include "hkPlanarPrelude.h"

struct hkDefaultClassNameRegistry : hkReferencedObject
{
};

// src: PC_PDB_2019 0x141506a40
template void hkSingleton<hkDefaultClassNameRegistry>::replaceInstance(hkDefaultClassNameRegistry *);

#define hkVector4Comparison_maskToLastIndex DAT_142dcab90
#define DAT_142ea18b0 DAT_142e06b80
extern "C" __declspec(align(16)) const __int64 DAT_142e06b80[8];
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aaf6a0

int getIndexOfMaxAbsComponent3(const hkVector4d& vector)
{
    return vector.getIndexOfMaxAbsComponent<3>();
}

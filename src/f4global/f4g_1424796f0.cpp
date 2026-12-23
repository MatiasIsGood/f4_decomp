#include "f4_common.h"

struct B_;

struct A_ {
    char pad0[0x440];
    void (*m_pfn440)(A_*, B_*);
};

struct B_ { char pad0[0x10]; };

extern "C" { void FUN_142937666(B_*); }

// src: PC_PDB_2019 0x1424796f0
void FUN_1424796f0(A_* apA, B_* apB) {
    if (apA == 0) {
        return;
    }
    if (apB == 0) {
        return;
    }
    if (apA->m_pfn440 != 0) {
        apA->m_pfn440(apA, apB);
        return;
    }
    FUN_142937666(apB);
}

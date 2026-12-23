// PowerUtils_GridConnection.h: PowerUtils::GridConnection (shared/misc/workshop.cpp.h, struct, 0x8)
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset
// and the size. Layout only: the PDB links none of its four methods to a 1.10.163 address.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiConnection;   // 0x0
        unsigned int uiConnector;   // 0x4
    };
}

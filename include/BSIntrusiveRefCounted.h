// BSIntrusiveRefCounted.h: BSIntrusiveRefCounted (bscore, struct, 0x4)
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB: uiRefCount at 0, size 4.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
// Members: the two the PDB links to a 1.10.163 address. DecRef is out of line (0x140003ed0: lock xadd, returns the new count);
// the protected destructor is empty in the game (0x14000d6e0 is a single ret), so it is written inline.
#pragma once
#include "f4_common.h"
#if defined(BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS)
#include <intrin.h>
#endif

struct BSIntrusiveRefCounted
{
public:
#if defined(BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS)
    // 15 Dec 2026 (RedWatchWanderer, kit 2026-12-15.2): opt-in inline DecRef, the body of its kept copy 0x140003ed0. The
    // game inlines it, e.g. in BGSObjectInstance's destructor (0x140010cd0) and BSTSmartPointer<TBO_InstanceData>'s
    // (0x14000d520). Off by default: the tree's units were matched with the call.
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<volatile long*>(&uiRefCount)); }   // 0x140003ed0
#else
    unsigned int DecRef();   // 0x140003ed0
#endif

protected:
    ~BSIntrusiveRefCounted() {}   // 0x14000d6e0 (empty)

public:
    unsigned int uiRefCount;   // 0x0
};

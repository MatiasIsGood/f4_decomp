// NiPoint4.h: the engine's 4-float vector, the row type of NiMatrix3 (10 Dec 2026, kit 2026-12-10.2; for RedWatchWanderer's
// NiMatrix3 / NiTransform request). Layout from PC_PDB_2019: class NiPoint4, 16 bytes, a union of NiPoint4Struct {x, y, z, w}
// and float m_pt[4]. 16-byte aligned: the game reads NiMatrix3 and NiTransform rows with movaps (0x14000ae10).
#pragma once
#include "f4_common.h"

class __declspec(align(16)) NiPoint4 {
public:
    struct NiPoint4Struct {
        float x;   // 0x0
        float y;   // 0x4
        float z;   // 0x8
        float w;   // 0xc
    };
    union {
        NiPoint4Struct v;   // 0x0
        float m_pt[4];      // 0x0
    };
    bool CloseEnough(const NiPoint4& kPt, float fEps) const;   // 0x14026ffa0
#if defined(NIPOINT4_EMPTY_CTOR)
    // 22 Dec 2026 (RedWatchWanderer, kit 2026-12-22.1): opt-in empty default constructor, as in PC_PDB_2019. Off by default:
    // with a user constructor cl copies and builds a NiPoint4 differently.
    NiPoint4() {}
#endif
#if defined(NIPOINT4_SPECIAL_MEMBERS)
    // 15 Dec 2026 (RedWatchWanderer, kit 2026-12-15.2): opt-in Set and operator=, as the game inlines them (NiMatrix3's
    // operator= 0x140042ab0 copies each row through Set); the out-of-line operator= compiles to 0x140042b20 (38 B).
    // Off by default: with a user operator= a plain copy of a NiPoint4 is no longer a 16-byte move.
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }
#endif
};

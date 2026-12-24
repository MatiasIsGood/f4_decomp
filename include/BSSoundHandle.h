// BSSoundHandle.h: BSSoundHandle, the handle a caller keeps on a sound it started (header of 23 Dec 2026; standards Q5: use it,
// do not redefine it).
// src: PC_PDB_2019 (class BSSoundHandle, 8 bytes), with the field names the matched copy of BSFaceGenAnimationData::UpdateMorphsFromLip
// (0x140667e50, src: PC_PDB_2019) carries: iSoundID, bAssumeSuccess, eState. Bytes 0x6..0x8 are padding.
// Members: the ones the tree binds at a 1.10.163 address. The constructor is opt-in, as in BSFixedString.h: #define
// BSSOUNDHANDLE_SPECIAL_MEMBERS before the first #include. It is the game's inlined form, as BSFaceGenAnimationData's
// constructor (0x140668430) writes it: no sound (0xffffffff), then both bytes zero.
#pragma once
#include "f4_common.h"

class BSSoundHandle {
public:
#if defined(BSSOUNDHANDLE_SPECIAL_MEMBERS)
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
#endif
    bool IsPlaying() const;   // 0x141ac8150

    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;   // 0x4
    unsigned char eState;   // 0x5
};

// hkbGeneratorOutput.h: hkbGeneratorOutput (havok/behavior/behavior/generator/hkbgeneratoroutput.h, class, 0x10)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
// hkbGeneratorOutput::Tracks (struct, 0x20) is declared, not defined.
#pragma once
#include "f4_common.h"

class hkbGeneratorOutput
{
public:
    struct Tracks;

    Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};

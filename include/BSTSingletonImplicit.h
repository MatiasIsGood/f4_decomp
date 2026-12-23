// BSTSingletonImplicit.h: BSTSingletonImplicit<T> (bscore, class template, 1 byte, no fields)
// Header wave, 10 Dec 2026: from the PC_PDB_2019 facts (credit: mathisto). QInstance returns the one instance of T.
// For ActorValue it is out of line at 0x14006b1f0 (?QInstance@?$BSTSingletonImplicit@VActorValue@@@@SAAEAVActorValue@@XZ, in
// the shared map). For another T, check the map for its QInstance before you call it.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

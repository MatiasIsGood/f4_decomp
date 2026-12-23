// ActorPackage.h: ActorPackage (game/ai/actorpackage.h, class, 0x30)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"

class ActorPackageData;
class TESObjectREFR;
class TESPackage;

class ActorPackage
{
public:
    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
};

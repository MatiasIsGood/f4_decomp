// src/f4staging/f4blk_140720000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1407241c0
namespace f4m_1407241c0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class UseWeaponData;
void FUN_1407293e0(UseWeaponData* data);

// Anything a package data owns through a pointer it deletes.
class PackageDataTarget {
public:
    virtual ~PackageDataTarget();
};

// Package data base.  src: RTTI
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// Package data of the use-weapon procedure.  src: RTTI
class TESUseWeaponPackageData : public TESPackageData {
public:
    virtual ~TESUseWeaponPackageData();

    UseWeaponData* weaponData;
    PackageDataTarget* target;
};

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    if (UseWeaponData* data = weaponData) {
        FUN_1407293e0(data);
        GetMemoryManager().Deallocate(data, false);
    }
    weaponData = 0;
    delete target;
    target = 0;
}
}   // namespace f4m_1407241c0

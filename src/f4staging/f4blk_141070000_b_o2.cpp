// src/f4staging/f4blk_141070000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14107b000
namespace f4m_14107b000 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067ff0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067ff0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b000

// @f4 0x14107b050
namespace f4m_14107b050 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410680f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410680f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b050

// @f4 0x14107b0a0
namespace f4m_14107b0a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410681f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410681f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b0a0

// @f4 0x14107b0f0
namespace f4m_14107b0f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410682f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410682f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b0f0

// @f4 0x14107b140
namespace f4m_14107b140 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410683f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410683f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b140

// @f4 0x14107b190
namespace f4m_14107b190 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410684f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410684f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b190

// @f4 0x14107b1e0
namespace f4m_14107b1e0 {
struct MemoryManager;
struct MenuInstance;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
MenuInstance* FUN_1410685f0(void* storage);

MenuInstance* FUN_14107b1e0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    return storage ? FUN_1410685f0(storage) : 0;
}
}   // namespace f4m_14107b1e0

// @f4 0x14107b230
namespace f4m_14107b230 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410686f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410686f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b230

// @f4 0x14107b280
namespace f4m_14107b280 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410687f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410687f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b280

// @f4 0x14107b2d0
namespace f4m_14107b2d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410688f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410688f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b2d0

// @f4 0x14107b320
namespace f4m_14107b320 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410689f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410689f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b320

// @f4 0x14107b370
namespace f4m_14107b370 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068af0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068af0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b370

// @f4 0x14107b3c0
namespace f4m_14107b3c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068bf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068bf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b3c0

// @f4 0x14107b410
namespace f4m_14107b410 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068cf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068cf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b410

// @f4 0x14107b460
namespace f4m_14107b460 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068df0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068df0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b460

// @f4 0x14107b4b0
namespace f4m_14107b4b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068ef0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068ef0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b4b0

// @f4 0x14107b500
namespace f4m_14107b500 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141068ff0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141068ff0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b500

// @f4 0x14107b550
namespace f4m_14107b550 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410690f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410690f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b550

// @f4 0x14107b5a0
namespace f4m_14107b5a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410691f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410691f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b5a0

// @f4 0x14107b5f0
namespace f4m_14107b5f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410692f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410692f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107b5f0

// @f4 0x14107b640
namespace f4m_14107b640 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d6c8[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b640 {
    MagicCasterScript14107b640()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d6c8;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b640 {
    MagicCasterScript14107b640* FUN_14107b640();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b640* Creator14107b640::FUN_14107b640()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b640), 0, false);
    return memory ? new (memory) MagicCasterScript14107b640 : NULL;
}
}   // namespace f4m_14107b640

// @f4 0x14107b6b0
namespace f4m_14107b6b0 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d628[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b6b0 {
    MagicCasterScript14107b6b0()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d628;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b6b0 {
    MagicCasterScript14107b6b0* FUN_14107b6b0();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b6b0* Creator14107b6b0::FUN_14107b6b0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b6b0), 0, false);
    return memory ? new (memory) MagicCasterScript14107b6b0 : NULL;
}
}   // namespace f4m_14107b6b0

// @f4 0x14107b720
namespace f4m_14107b720 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d588[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b720 {
    MagicCasterScript14107b720()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d588;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b720 {
    MagicCasterScript14107b720* FUN_14107b720();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b720* Creator14107b720::FUN_14107b720()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b720), 0, false);
    return memory ? new (memory) MagicCasterScript14107b720 : NULL;
}
}   // namespace f4m_14107b720

// @f4 0x14107b790
namespace f4m_14107b790 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d3c8[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b790 {
    MagicCasterScript14107b790()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d3c8;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b790 {
    MagicCasterScript14107b790* FUN_14107b790();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b790* Creator14107b790::FUN_14107b790()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b790), 0, false);
    return memory ? new (memory) MagicCasterScript14107b790 : NULL;
}
}   // namespace f4m_14107b790

// @f4 0x14107b800
namespace f4m_14107b800 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d338[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b800 {
    MagicCasterScript14107b800()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d338;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b800 {
    MagicCasterScript14107b800* FUN_14107b800();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b800* Creator14107b800::FUN_14107b800()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b800), 0, false);
    return memory ? new (memory) MagicCasterScript14107b800 : NULL;
}
}   // namespace f4m_14107b800

// @f4 0x14107b870
namespace f4m_14107b870 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d4e8[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b870 {
    MagicCasterScript14107b870()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d4e8;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b870 {
    MagicCasterScript14107b870* FUN_14107b870();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b870* Creator14107b870::FUN_14107b870()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b870), 0, false);
    return memory ? new (memory) MagicCasterScript14107b870 : NULL;
}
}   // namespace f4m_14107b870

// @f4 0x14107b8e0
namespace f4m_14107b8e0 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d458[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b8e0 {
    MagicCasterScript14107b8e0()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d458;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b8e0 {
    MagicCasterScript14107b8e0* FUN_14107b8e0();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b8e0* Creator14107b8e0::FUN_14107b8e0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b8e0), 0, false);
    return memory ? new (memory) MagicCasterScript14107b8e0 : NULL;
}
}   // namespace f4m_14107b8e0

// @f4 0x14107b950
namespace f4m_14107b950 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatFormObject : public CombatObjectBase {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatInventoryItemMagic;
class MagicItem;
class CombatMagicCaster : public CombatFormObject {
    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
public:
    CombatMagicCaster() {}
};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
class CombatMagicCasterOffensive : public CombatMagicCaster {
    AITimer CastTimer, WaitTimer;
public:
    virtual ~CombatMagicCasterOffensive();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14107b950
CombatObjectBase* BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatMagicCasterOffensive), 0, false);
    return new (storage) CombatMagicCasterOffensive;
}
}   // namespace f4m_14107b950

// @f4 0x14107b9e0
namespace f4m_14107b9e0 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d898[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107b9e0 {
    MagicCasterScript14107b9e0()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d898;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107b9e0 {
    MagicCasterScript14107b9e0* FUN_14107b9e0();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107b9e0* Creator14107b9e0::FUN_14107b9e0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107b9e0), 0, false);
    return memory ? new (memory) MagicCasterScript14107b9e0 : NULL;
}
}   // namespace f4m_14107b9e0

// @f4 0x14107ba50
namespace f4m_14107ba50 {
// src: RTTI. BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>, virtual slot 1: creates a new
// reanimate caster (MemoryManager-allocated NiRefObject, counted in the live-object total, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
extern volatile long DAT_145c08e70;     // NiRefObject live object count
void FUN_141b0f450(MemoryManager* singleton, int* state);

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatObjectBase)
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:
};

// src: RTTI (CombatMagicCaster)
class __declspec(novtable) CombatMagicCaster : public CombatObjectBase
{
public:
    CombatMagicCaster() : unk10(0) {}

    void* unk10;    // 10
    void* unk18;    // 18
};

// src: RTTI (CombatMagicCasterReanimate)
class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    CombatMagicCasterReanimate() {}
    virtual ~CombatMagicCasterReanimate();

    struct Ptr { Ptr() : p(0) {} void* p; } unk20;          // 20
    struct Count { Count() : n(0) {} uint32_t n; } unk28;   // 28
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>;
}   // namespace f4m_14107ba50

// @f4 0x14107bad0
namespace f4m_14107bad0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatMagicCaster : public CombatObjectBase {
public:
    CombatMagicCaster() : item(0) {}
    virtual ~CombatMagicCaster();

    void* item;
};

// A combat magic caster that restores health.  src: RTTI (vtable name); layout src: reasoned
class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    CombatMagicCasterRestore()
    {
    }
    ~CombatMagicCasterRestore();

    uint64_t unknown18;
    Timestamp lastCastTime;
    uint8_t unknown24[0xc];
};

// Allocates and constructs a new CombatMagicCasterRestore.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x30, 0, false);  // sizeof(CombatMagicCasterRestore)
    return memory ? new (memory) CombatMagicCasterRestore : 0;
}
}   // namespace f4m_14107bad0

// @f4 0x14107bb50
namespace f4m_14107bb50 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d938[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107bb50 {
    MagicCasterScript14107bb50()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d938;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107bb50 {
    MagicCasterScript14107bb50* FUN_14107bb50();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107bb50* Creator14107bb50::FUN_14107bb50()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107bb50), 0, false);
    return memory ? new (memory) MagicCasterScript14107bb50 : NULL;
}
}   // namespace f4m_14107bb50

// @f4 0x14107bbc0
namespace f4m_14107bbc0 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d298[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107bbc0 {
    MagicCasterScript14107bbc0()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d298;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107bbc0 {
    MagicCasterScript14107bbc0* FUN_14107bbc0();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107bbc0* Creator14107bbc0::FUN_14107bbc0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107bbc0), 0, false);
    return memory ? new (memory) MagicCasterScript14107bbc0 : NULL;
}
}   // namespace f4m_14107bbc0

// @f4 0x14107bc30
namespace f4m_14107bc30 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d208[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107bc30 {
    MagicCasterScript14107bc30()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d208;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107bc30 {
    MagicCasterScript14107bc30* FUN_14107bc30();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107bc30* Creator14107bc30::FUN_14107bc30()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107bc30), 0, false);
    return memory ? new (memory) MagicCasterScript14107bc30 : NULL;
}
}   // namespace f4m_14107bc30

// @f4 0x14107bca0
namespace f4m_14107bca0 {
// vftables (src: RTTI): NiRefObject and CombatMagicCasterScript.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5d758[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatMagicCasterScript.
struct MagicCasterScript14107bca0 {
    MagicCasterScript14107bca0()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        script = NULL;
        vftable = DAT_142d5d758;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* script;                // 10
    char pad18[8];
};

struct Creator14107bca0 {
    MagicCasterScript14107bca0* FUN_14107bca0();
};

// src: RTTI - BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>, virtual function slot 1: a new caster.
MagicCasterScript14107bca0* Creator14107bca0::FUN_14107bca0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript14107bca0), 0, false);
    return memory ? new (memory) MagicCasterScript14107bca0 : NULL;
}
}   // namespace f4m_14107bca0

// @f4 0x14107bd10
namespace f4m_14107bd10 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;

struct FUN_14107bd10_Range {
    FUN_14107bd10_Range()
    {
        low = -3.402823466e+38f;
        high = -3.402823466e+38f;
    }

    float low;
    float high;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CasterTarget {
    CasterTarget()
    {
        value = 0;
    }

    void* value;
};

class CombatMagicCaster : public NiRefObject {
public:
    CombatMagicCaster()
    {
    }

    virtual void Slot1();

    CasterTarget target;
};

class CombatMagicCasterWard : public CombatMagicCaster {
public:
    CombatMagicCasterWard()
    {
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot2();

    char unknown18[8];
    FUN_14107bd10_Range range;
};

// Creates a magic caster ward from the pool, or returns null when the allocation fails.
CombatMagicCasterWard* FUN_14107bd10()
{
    return new CombatMagicCasterWard;
}
}   // namespace f4m_14107bd10

// @f4 0x14107bd90
namespace f4m_14107bd90 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d6c8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107bd90(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d6c8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107bd90

// @f4 0x14107be40
namespace f4m_14107be40 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d628;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107be40(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d628;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107be40

// @f4 0x14107bef0
namespace f4m_14107bef0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d588;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107bef0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d588;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107bef0

// @f4 0x14107bfa0
namespace f4m_14107bfa0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d3c8;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* FUN_14107bfa0(RefOwner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeldObject* object = static_cast<HeldObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false));
    if (object) {
        object->vtable = &DAT_142c4cc38;
        object->refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        object->vtable = &DAT_142d5cfb8;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &DAT_142d5d3c8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107bfa0

// src/f4staging/f4blk_141070000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141073030
namespace f4m_141073030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073030

// @f4 0x141073080
namespace f4m_141073080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073080

// @f4 0x1410730d0
namespace f4m_1410730d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemStaff;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410730d0

// @f4 0x141073120
namespace f4m_141073120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterArmor@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterArmor, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073120

// @f4 0x141073170
namespace f4m_141073170 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterBoundItem@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterBoundItem, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073170

// @f4 0x1410731c0
namespace f4m_1410731c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterChameleon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterChameleon, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410731c0

// @f4 0x141073210
namespace f4m_141073210 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterCloak@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterCloak, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073210

// @f4 0x141073260
namespace f4m_141073260 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterDisarm@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterDisarm, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073260

// @f4 0x1410732b0
namespace f4m_1410732b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterInvisibility@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterInvisibility, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410732b0

// @f4 0x141073300
namespace f4m_141073300 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterLight@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterLight, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073300

// @f4 0x141073350
namespace f4m_141073350 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterOffensive@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterOffensive, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073350

// @f4 0x1410733a0
namespace f4m_1410733a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterParalyze@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterParalyze, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410733a0

// @f4 0x1410733f0
namespace f4m_1410733f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterReanimate@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410733f0

// @f4 0x141073440
namespace f4m_141073440 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterRestore@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterRestore, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073440

// @f4 0x141073490
namespace f4m_141073490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterScript@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterScript, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073490

// @f4 0x1410734e0
namespace f4m_1410734e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterStagger@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterStagger, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410734e0

// @f4 0x141073530
namespace f4m_141073530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterSummon@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterSummon, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073530

// @f4 0x141073580
namespace f4m_141073580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterTargetEffect@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterTargetEffect, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141073580

// @f4 0x1410735d0
namespace f4m_1410735d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMagicCasterWard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMagicCasterWard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410735d0

// @f4 0x141073620
namespace f4m_141073620 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_141073620(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141073620

// @f4 0x141073670
namespace f4m_141073670 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073670(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073670

// @f4 0x1410736f0
namespace f4m_1410736f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410736f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410736f0

// @f4 0x141073770
namespace f4m_141073770 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073770(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073770

// @f4 0x1410737f0
namespace f4m_1410737f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410737f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410737f0

// @f4 0x141073870
namespace f4m_141073870 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073870(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073870

// @f4 0x1410738f0
namespace f4m_1410738f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410738f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410738f0

// @f4 0x141073970
namespace f4m_141073970 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073970(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073970

// @f4 0x1410739f0
namespace f4m_1410739f0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1410739f0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1410739f0

// @f4 0x141073a70
namespace f4m_141073a70 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073a70(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073a70

// @f4 0x141073af0
namespace f4m_141073af0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073af0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073af0

// @f4 0x141073b70
namespace f4m_141073b70 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073b70(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073b70

// @f4 0x141073bf0
namespace f4m_141073bf0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t*, int*);
struct OwnedObject;
void FUN_141b0f2e0(uint64_t*, OwnedObject*, int);
void FUN_14108a530(ManagedObject*);

ManagedObject* FUN_141073bf0(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)object, 0);
    }

    return object;
}
}   // namespace f4m_141073bf0

// @f4 0x141073c70
namespace f4m_141073c70 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073c70(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073c70

// @f4 0x141073cf0
namespace f4m_141073cf0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073cf0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073cf0

// @f4 0x141073d70
namespace f4m_141073d70 {
struct ReferencedObject
{
    virtual ~ReferencedObject();
    volatile long referenceCount;
};

struct Object : ReferencedObject
{
    uint64_t objectState;
    ReferencedObject* retainedObject;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14108a530(ReferencedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

Object* FUN_141073d70(Object* object, uint32_t flags)
{
    ReferencedObject* retained = object->retainedObject;
    if (retained && !_InterlockedDecrement(&retained->referenceCount))
        delete retained;

    FUN_14108a530(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141073d70

// @f4 0x141073df0
namespace f4m_141073df0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073df0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073df0

// @f4 0x141073e70
namespace f4m_141073e70 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073e70(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073e70

// @f4 0x141073ef0
namespace f4m_141073ef0 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073ef0(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073ef0

// @f4 0x141073f70
namespace f4m_141073f70 {
// Heap singleton and its initialisation state.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void FUN_14108a530(FunctorObject* object);
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_141073f70(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    FUN_14108a530(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_141073f70

// @f4 0x141073ff0
namespace f4m_141073ff0 {
struct RefCounted {
  virtual ~RefCounted();
  long refCount;
};

class CombatInventoryItemPotion;
class CombatMagicCasterCloak;

template <class Item, class Caster> struct CombatInventoryItemMagicT {
  void *vtable;
  uint64_t unk08;
  uint64_t unk10;
  RefCounted *caster;
};

typedef CombatInventoryItemMagicT<CombatInventoryItemPotion,
                                  CombatMagicCasterCloak>
    TargetItem;

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_14108a530(TargetItem *item);
void FUN_141b0f450(char *manager, int *counter);
void FUN_141b0f2e0(char *manager, void *memory, unsigned int flags);

// src: RTTI class and reasoned name for scalar deleting destruction.
void *DestroyCombatInventoryItemMagicT(TargetItem *item, unsigned int flags) {
  RefCounted *caster = item->caster;
  if (caster) {
    if (_InterlockedDecrement(&caster->refCount) == 0) {
      delete caster;
    }
  }
  FUN_14108a530(item);
  if (flags & 1) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, item, 0);
  }
  return item;
}
}   // namespace f4m_141073ff0

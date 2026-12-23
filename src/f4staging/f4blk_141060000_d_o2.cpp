// src/f4staging/f4blk_141060000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14106d040
namespace f4m_14106d040 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106d040(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d040

// @f4 0x14106d0a0
namespace f4m_14106d0a0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106d0a0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d0a0

// @f4 0x14106d100
namespace f4m_14106d100 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106d100(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d100

// @f4 0x14106d160
namespace f4m_14106d160 {
// src: RTTI -- IBSTCreator<CombatObjectBase> vftable is the vtable installed into the created object.
class CombatObjectBase {};
template <class T> class IBSTCreator {
public:
    virtual void Create();
};

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* a, void* b, int c);

// src: RTTI -- ?$AutoRegisterCombatMagicCaster@VCombatMagicCasterTargetEffect@@@?A0x359f1483, virtual slot 0.
extern "C" void* FUN_14106d160(char* self, int reg)
{
    IBSTCreator<CombatObjectBase> tmp;
    void* vt = *(void**)&tmp;
    *(void**)(self + 0x20) = vt;
    *(void**)(self + 0x18) = vt;
    *(void**)(self + 0x10) = vt;
    *(void**)(self + 8) = vt;
    *(void**)self = vt;
    if (reg & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14106d160

// @f4 0x14106d1c0
namespace f4m_14106d1c0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* FUN_14106d1c0(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d1c0

// @f4 0x14106d220
namespace f4m_14106d220 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d220

// @f4 0x14106d270
namespace f4m_14106d270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d270

// @f4 0x14106d2c0
namespace f4m_14106d2c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d2c0

// @f4 0x14106d310
namespace f4m_14106d310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d310

// @f4 0x14106d360
namespace f4m_14106d360 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d360

// @f4 0x14106d3b0
namespace f4m_14106d3b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterInvisibility@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d3b0

// @f4 0x14106d400
namespace f4m_14106d400 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d400

// @f4 0x14106d450
namespace f4m_14106d450 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d450

// @f4 0x14106d4a0
namespace f4m_14106d4a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d4a0

// @f4 0x14106d4f0
namespace f4m_14106d4f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d4f0

// @f4 0x14106d540
namespace f4m_14106d540 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d540

// @f4 0x14106d590
namespace f4m_14106d590 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d590

// @f4 0x14106d5e0
namespace f4m_14106d5e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d5e0

// @f4 0x14106d630
namespace f4m_14106d630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterSummon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d630

// @f4 0x14106d680
namespace f4m_14106d680 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d680

// @f4 0x14106d6d0
namespace f4m_14106d6d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d6d0

// @f4 0x14106d720
namespace f4m_14106d720 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d720

// @f4 0x14106d770
namespace f4m_14106d770 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d770

// @f4 0x14106d7c0
namespace f4m_14106d7c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d7c0

// @f4 0x14106d810
namespace f4m_14106d810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d810

// @f4 0x14106d860
namespace f4m_14106d860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d860

// @f4 0x14106d8b0
namespace f4m_14106d8b0 {
class CombatObjectBase;

template <class Object>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
};

template <class Object>
IBSTCreator<Object>::~IBSTCreator() {}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<CombatObjectBase>* FUN_14106d8b0(IBSTCreator<CombatObjectBase>* creator,
                                           uint32_t deletionFlags) {
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (deletionFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_14106d8b0

// @f4 0x14106d900
namespace f4m_14106d900 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d900

// @f4 0x14106d950
namespace f4m_14106d950 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d950

// @f4 0x14106d9a0
namespace f4m_14106d9a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d9a0

// @f4 0x14106d9f0
namespace f4m_14106d9f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106d9f0

// @f4 0x14106da40
namespace f4m_14106da40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106da40

// @f4 0x14106da90
namespace f4m_14106da90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106da90

// @f4 0x14106dae0
namespace f4m_14106dae0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dae0

// @f4 0x14106db30
namespace f4m_14106db30 {
struct MemoryManager;
class CombatObjectBase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    IBSTCreator* FUN_14106db30(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: destroys the creator and frees it when bit 0 of the flags is set.
template <class T>
IBSTCreator<T>* IBSTCreator<T>::FUN_14106db30(uint32_t flags)
{
    this->IBSTCreator<T>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_14106db30

// @f4 0x14106db80
namespace f4m_14106db80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterTargetEffect@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106db80

// @f4 0x14106dbd0
namespace f4m_14106dbd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dbd0

// @f4 0x14106dc20
namespace f4m_14106dc20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterArmor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dc20

// @f4 0x14106dc70
namespace f4m_14106dc70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterBoundItem@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dc70

// @f4 0x14106dcc0
namespace f4m_14106dcc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterChameleon@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dcc0

// @f4 0x14106dd10
namespace f4m_14106dd10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterCloak@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dd10

// @f4 0x14106dd60
namespace f4m_14106dd60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterDisarm@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dd60

// @f4 0x14106ddb0
namespace f4m_14106ddb0 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_14106ddb0(uint8_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace f4m_14106ddb0

// @f4 0x14106de00
namespace f4m_14106de00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterLight@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106de00

// @f4 0x14106de50
namespace f4m_14106de50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterOffensive@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106de50

// @f4 0x14106dea0
namespace f4m_14106dea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterParalyze@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dea0

// @f4 0x14106def0
namespace f4m_14106def0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterReanimate@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106def0

// @f4 0x14106df40
namespace f4m_14106df40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterRestore@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106df40

// @f4 0x14106df90
namespace f4m_14106df90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106df90

// @f4 0x14106dfe0
namespace f4m_14106dfe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterStagger@@@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>> : public AutoRegisterCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14106dfe0

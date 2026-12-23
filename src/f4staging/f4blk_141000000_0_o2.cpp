// src/f4staging/f4blk_141000000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"

// @f4 0x141000210
namespace f4m_141000210 {
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_Area;  // BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141000210();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray::FUN_141000210()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141000210

// @f4 0x141000300
namespace f4m_141000300 {
void FUN_140c2fee0(void* apThis, void* apA, void* apB);

int FUN_141000300(char** apThis, void* apA)
{
	FUN_140c2fee0(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_141000300

// @f4 0x141000320
namespace f4m_141000320 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void FUN_140c2fee0(uint8_t* field, void* source, void* other);

int FUN_141000320(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    FUN_140c2fee0(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_141000320

// @f4 0x141000340
namespace f4m_141000340 {
struct Set_141000340
{
    void FUN_140c2fee0(void* key, void* value); // inserts
};

struct Owner_141000340
{
    uint64_t      unk00;
    Set_141000340 set; // 0x08
};

struct Visitor_141000340
{
    uint32_t FUN_141000340(void* item);

    Owner_141000340** owner; // 0x00
};

// Adds the item to the owner's set; always returns 1.
uint32_t Visitor_141000340::FUN_141000340(void* item)
{
    (*owner)->set.FUN_140c2fee0(item, item);
    return 1;
}
}   // namespace f4m_141000340

// @f4 0x141000360
namespace f4m_141000360 {
void FUN_140ffe210(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141000360(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    FUN_140ffe210(value2, &out1);
}
}   // namespace f4m_141000360

// @f4 0x141000380
namespace f4m_141000380 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaHoldPosition@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaHoldPosition@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaHoldPosition> : public AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaHoldPosition>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaHoldPosition>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaHoldPosition>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000380

// @f4 0x1410003d0
namespace f4m_1410003d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaReference@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaReference@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaReference> : public AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaReference>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaReference>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaReference>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410003d0

// @f4 0x141000420
namespace f4m_141000420 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaShape@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaShape@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaShape> : public AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaShape>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaShape>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaShape>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000420

// @f4 0x141000470
namespace f4m_141000470 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAreaStandard@@@@)
template <>
class AutoRegisterCombatObject<CombatAreaStandard> : public AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAreaStandard>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAreaStandard>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAreaStandard>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000470

// @f4 0x1410004c0
namespace f4m_1410004c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaHoldPosition@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaHoldPosition, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410004c0

// @f4 0x141000510
namespace f4m_141000510 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaReference@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaReference, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000510

// @f4 0x141000560
namespace f4m_141000560 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaShape@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaShape, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000560

// @f4 0x1410005b0
namespace f4m_1410005b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAreaStandard@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAreaStandard, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410005b0

// @f4 0x141000600
namespace f4m_141000600 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000600

// @f4 0x141000650
namespace f4m_141000650 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaReference, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaReference, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000650

// @f4 0x1410006a0
namespace f4m_1410006a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaShape, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaShape, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410006a0

// @f4 0x1410006f0
namespace f4m_1410006f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410006f0

// @f4 0x141000740
namespace f4m_141000740 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaHoldPosition@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000740

// @f4 0x141000790
namespace f4m_141000790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaReference;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaReference@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaReference, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaReference, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaReference, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000790

// @f4 0x1410007e0
namespace f4m_1410007e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaShape;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaShape@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaShape, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaShape, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaShape, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410007e0

// @f4 0x141000830
namespace f4m_141000830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaStandard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAreaStandard@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAreaStandard, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000830

// @f4 0x141000880
namespace f4m_141000880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_140c2c9e0(void*, int);

void* FUN_141000880(void* apArg1, int apArg2)
{
    FUN_140c2c9e0((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141000880

// @f4 0x1410008e0
namespace f4m_1410008e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTScatterTableDefaultHashPolicy;

class TESObjectREFR;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T> class CombatBlackboardKey;

void FUN_141001390(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardKey@V?$BSTSet@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410008e0

// @f4 0x141000940
namespace f4m_141000940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BSTScatterTableDefaultHashPolicy;

class CombatBlackboardMemberBase;

class TESObjectREFR;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T0, class T1> class CombatBlackboardMember;

void FUN_141001390(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@V?$BSTSet@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    FUN_141001390(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141000940

// @f4 0x1410009a0
namespace f4m_1410009a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

void FUN_140ffcdd0(CombatAreaHoldPosition* object);  // CombatAreaHoldPosition's destructor

// src: RTTI (slot 0 of CombatAreaHoldPosition's vtable, .?AVCombatAreaHoldPosition@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatAreaHoldPosition* object, unsigned int flags)
{
    FUN_140ffcdd0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410009a0

// @f4 0x141000a00
namespace f4m_141000a00 {
struct MemoryManager;
class CombatArea;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, uint32_t);
void FUN_14108a530(CombatArea*);

class CombatArea {
public:
    virtual ~CombatArea() { FUN_14108a530(this); }
    CombatArea* FUN_141000a00(uint32_t deleteFlags);
};

CombatArea* CombatArea::FUN_141000a00(uint32_t deleteFlags)
{
    this->CombatArea::~CombatArea();
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141000a00

// @f4 0x141000a60
namespace f4m_141000a60 {
extern const void* const DAT_142d0e418;   // CombatArea vtable
extern int DAT_1438cce00;                 // memory manager initialisation state
extern uint8_t DAT_1438cc980[];           // memory manager
void FUN_14108a530(void* area);           // releases the area's members
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// src: RTTI CombatArea (vtable slot 0, the scalar deleting destructor)
void* CombatArea_ScalarDeletingDestructor(const void** area, uint32_t flags)
{
    *area = &DAT_142d0e418;
    FUN_14108a530(area);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, area, 0);
    }
    return area;
}
}   // namespace f4m_141000a60

// @f4 0x141000ac0
namespace f4m_141000ac0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

struct Functor_141000ac0 {
    void* vftable;
    void* m_o08;
};

struct Elem_141000ac0 {
    uint32_t m_o00;
    uint32_t m_o04;
    uint8_t m_o08[0xb0];
};

struct Array_141000ac0 {
    Elem_141000ac0* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[1];
};

extern uint32_t FUN_141b10d80(void* a1, Functor_141000ac0* a2, uint32_t a3, uint32_t a4);
extern void FUN_140fffeb0(void* a1, const void* a2);

uint32_t FUN_141000ac0(Array_141000ac0* a1, const Elem_141000ac0* a2) {
    Functor_141000ac0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = a1;
    uint32_t idx = FUN_141b10d80(a1->m_o10, &functor, a1->m_o08, 0xb8);
    functor.vftable = &DAT_142c496c8;
    Elem_141000ac0* dst = a1->m_o00 + idx;
    if (dst) {
        dst->m_o00 = a2->m_o00;
        FUN_140fffeb0(dst->m_o08, a2->m_o08);
    }
    return idx;
}
}   // namespace f4m_141000ac0

// @f4 0x141000b40
namespace f4m_141000b40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141000b40();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141000b40()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 184);
}
}   // namespace f4m_141000b40

// @f4 0x141000ba0
namespace f4m_141000ba0 {
// A pair of floats (x, y).
struct FloatPair
{
    FloatPair(float x, float y) : x(x), y(y) {}

    float x;
    float y;
};

float FUN_1410ae940(void* source, void* context);
float FUN_1410b6a90(void* source, void* context);

// Returns the two values the source gives for the context.
FloatPair FUN_141000ba0(void* source, void* context)
{
    return FloatPair(FUN_1410b6a90(source, context), FUN_1410ae940(source, context));
}
}   // namespace f4m_141000ba0

// @f4 0x141000c00
namespace f4m_141000c00 {
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_Area;  // BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>

// BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>, BSTArrayHeapAllocator>
struct BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleCombatAreaHoldPosition_HOLD_AREACombatAreaHoldPosition_AreaArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141000c00

// @f4 0x141000c60
namespace f4m_141000c60 {
class CombatAreaHoldPosition
{
public:
    enum HOLD_AREA { };

    struct ReferenceHandle
    {
        unsigned int index;     // 0: no reference

        ReferenceHandle() : index(0) {}
    };

    struct ShapeData
    {
        unsigned short unk00;
        unsigned char shapeType;     // 0x02: 0xff when no shape is set
        unsigned char unk03;
        unsigned int unk04;
        uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;

        ShapeData() : shapeType(0xff) {}
    };

    class Area
    {
    public:
        ShapeData shape;                 // 0x00
        void* space;                     // 0xa0: the space the reference is in
        ReferenceHandle reference;       // 0xa8

        Area() : space(nullptr) {}
    };
};

template<class First, class Second> struct BSTTuple
{
    First first;
    Second second;

    BSTTuple() {}
};

typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> HoldAreaEntry;

struct HoldAreaArrayData
{
    HoldAreaEntry* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>>::SetSize when the array grows.
void FUN_141000c60(HoldAreaArrayData* areas, unsigned int first, unsigned int count)
{
    HoldAreaEntry* entry = areas->items + first;
    for (unsigned int i = 0; i < count; ++i, ++entry)
        new (entry) HoldAreaEntry();
}
}   // namespace f4m_141000c60

// @f4 0x141000cb0
namespace f4m_141000cb0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_140ffffc0(void* memory);  // CombatAreaHoldPosition's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatAreaHoldPosition on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return FUN_140ffffc0(memory);
    }
    return 0;
}
}   // namespace f4m_141000cb0

// @f4 0x141000d00
namespace f4m_141000d00 {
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

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatArea : public CombatObjectBase {
public:
    CombatArea() : minDistance(-3.402823466e+38f), maxDistance(-3.402823466e+38f), index(-1) {}
    virtual ~CombatArea();

    uint8_t unknown10[0x10];
    float minDistance;
    float maxDistance;
    uint8_t unknown28[0xa];
    int8_t index;
};

// A combat area around a reference.  src: RTTI (vtable name); layout src: reasoned
class CombatAreaReference : public CombatArea {
public:
    CombatAreaReference()
    {
    }
    ~CombatAreaReference();

    uint8_t unknown38[0xa0];
    Counter flags;
    FloatRange distance;
};

// Allocates and constructs a new CombatAreaReference.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatAreaReference, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0xE8, 0, false);  // sizeof(CombatAreaReference)
    return memory ? new (memory) CombatAreaReference : 0;
}
}   // namespace f4m_141000d00

// @f4 0x141000da0
namespace f4m_141000da0 {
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

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

class AITimeStamp {
    float value;
public:
    AITimeStamp() : value(-FLT_MAX) {}
};

class CombatArea : public CombatObject {
    unsigned char areaState[0x10];
    AITimeStamp firstTimeStamp, secondTimeStamp;

};

class CombatAreaShape : public CombatArea {
    unsigned char shapeState[10];
    unsigned char shapeIndex;
    unsigned char shapeData[0xa5];
public:
    CombatAreaShape() : shapeIndex(0xff) {}
    virtual ~CombatAreaShape();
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

template<class Derived, class Base>
// src: PC_PDB_2019 0x141000da0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatAreaShape, CombatObjectBase>::Create() const;
}   // namespace f4m_141000da0

// @f4 0x141000e20
namespace f4m_141000e20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton
extern volatile long DAT_145c08e70; // NiRefObject live object count

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool alignedBlock);

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);

    unsigned int m_uiRefCount;  // 08
};

// src: RTTI (CombatObjectBase, CombatAreaStandard).
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:


    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    struct Range { Range() : minX(-3.402823466e+38f), minY(-3.402823466e+38f) {} float minX; float minY; } range;  // 20
    uint64_t unk28;     // 28
    uint16_t unk30;     // 30
    struct Index { Index() : value(-1) {} int8_t value; } index;  // 32
};

class CombatAreaStandard : public CombatObjectBase
{
public:
    virtual ~CombatAreaStandard();

    char pad38[0xe0 - 0x38];
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI. BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>, virtual slot 1.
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

template class BSTDerivedCreator<CombatAreaStandard, CombatObjectBase>;
}   // namespace f4m_141000e20

// @f4 0x141000ea0
namespace f4m_141000ea0 {
// The static value stored in the member's +0x18 slot.  src: reasoned name
extern "C" char DAT_143784f0c;

// The blackboard member being initialised.  src: reasoned name
#pragma pack(push, 4)
struct Object
{
    uint8_t  pad000[0xc];
    uint64_t field0c;    // +0x0c
    uint32_t field14;    // +0x14
    uint64_t field18;    // +0x18
    uint8_t  pad020[8];
    uint64_t field28;    // +0x28
};
#pragma pack(pop)

// Copies the source object into the destination.  src: reasoned name
extern "C" void FUN_140ffe370(void* dst, Object* src);

// Initialises the member and copies it to the destination.  src: reasoned name
void FUN_141000ea0(void* unused, Object* self, void* out)
{
    if (self == NULL)
        return;
    self->field0c = 0;
    self->field14 = 0;
    self->field18 = (uint64_t)&DAT_143784f0c;
    self->field28 = 0;
    FUN_140ffe370(out, self);
}
}   // namespace f4m_141000ea0

// @f4 0x141000ed0
namespace f4m_141000ed0 {
extern char DAT_143784f0c[];
struct StringSlot_141000ed0 { char pad[0xc]; uint32_t a, b, c; const char* str; uint64_t pad2; void* d; };
void ConstructStringSlot_141000ed0(void* self, StringSlot_141000ed0* p) { if (p) { p->a = 0; p->b = 0; p->c = 0; p->str = DAT_143784f0c; p->d = 0; } }
}   // namespace f4m_141000ed0

// @f4 0x141000ef0
namespace f4m_141000ef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAreaHoldPosition;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVCombatObjectBase@@)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<CombatAreaHoldPosition, CombatObjectBase>* creator, CombatObjectBase* object)
{
    delete object;
}
}   // namespace f4m_141000ef0

// @f4 0x141000f10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141000f10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141000f10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141000f10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141000f30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141000f30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141000f30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141000f50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141000f50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141000f50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141000f70
namespace f4m_141000f70 {
void FUN_140c2c9e0(void* object);

// src: reasoned — tail call on a sub-object at offset 8
void FUN_141000f70(void* self, void* object)
{
    FUN_140c2c9e0((char*)object + 8);
}
}   // namespace f4m_141000f70

// @f4 0x141000f80
namespace f4m_141000f80 {
// Does nothing (an empty override or callback).
void FUN_141000f80()
{
}
}   // namespace f4m_141000f80

// @f4 0x141000f90
namespace f4m_141000f90 {
extern uint32_t DAT_145ad738c;
extern const char DAT_142d59c90[];
extern uint32_t DAT_145ad7388;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_141000f90()
{
    if ((DAT_145ad738c & 1) == 0) {
        DAT_145ad738c |= 1;
        DAT_145ad7388 = FUN_14108a550(DAT_142d59c90);
    }
    return DAT_145ad7388;
}
}   // namespace f4m_141000f90

// @f4 0x141000fd0
namespace f4m_141000fd0 {
extern uint32_t DAT_145ad7384;
extern const char DAT_142d59c00[];
extern uint32_t DAT_145ad7380;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_141000fd0()
{
    if ((DAT_145ad7384 & 1) == 0) {
        DAT_145ad7384 |= 1;
        DAT_145ad7380 = FUN_14108a550(DAT_142d59c00);
    }
    return DAT_145ad7380;
}
}   // namespace f4m_141000fd0

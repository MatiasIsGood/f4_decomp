// src/f4staging/f4blk_141070000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14107e000
namespace f4m_14107e000 {
// Stand-in for the staff-type inventory item the caster is built from.  src: RTTI
// (??_R0?AVCombatInventoryItemStaff@@@8).  Only the refcount at +0x8 and the virtual
// slot at 0xb0 are used by this factory.
class CombatInventoryItemStaff {
public:
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void* vm22();       // slot 0xb0: the object the caster keeps
    volatile long refCount;     // +0x8
};

// Counted pointer to a refcounted object: the constructor stores the pointer and then
// takes a reference.  src: reasoned (Gamebryo counted-pointer idiom)
template <class T>
class NiPointer {
public:
    NiPointer(T* a_object) : object(a_object)
    {
        if (a_object)
            _InterlockedIncrement(&a_object->refCount);
    }
    T* object;  // +0x0
};

extern volatile long DAT_145c08e70;  // live refcounted-object counter
extern unsigned char DAT_1438cc980;  // shared memory heap
extern unsigned int DAT_1438cce00;   // heap init state (2 = ready)

void FUN_141b0f450(void* heap, unsigned int* state);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int align, unsigned int flags);

// src: RTTI (??_7NiRefObject@@6B@)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void vm00();
    unsigned int refCount;  // +0x8
};

// src: RTTI (??_7CombatMagicCaster@@6B@)
class CombatMagicCaster : public NiRefObject {
public:
    CombatMagicCaster(CombatInventoryItemStaff* a_item) : item(a_item)
    {
        caster = item.object->vm22();
    }
    virtual void vm00();
    NiPointer<CombatInventoryItemStaff> item;  // +0x10
    void* caster;                              // +0x18
};

// src: RTTI (??_7CombatMagicCasterParalyze@@6B@)
class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    CombatMagicCasterParalyze(CombatInventoryItemStaff* a_item) : CombatMagicCaster(a_item) {}
    virtual void vm00();
};

// src: RTTI (owner ?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@)
CombatMagicCasterParalyze* FUN_14107e000(CombatInventoryItemStaff* item)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CombatMagicCasterParalyze* mem =
        (CombatMagicCasterParalyze*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (mem)
    {
        mem->CombatMagicCasterParalyze::CombatMagicCasterParalyze(item);
        return mem;
    }
    return 0;
}
}   // namespace f4m_14107e000

// @f4 0x14107e0b0
namespace f4m_14107e0b0 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141058b00(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107e0b0(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141058b00(result, object);
    }
}
}   // namespace f4m_14107e0b0

// @f4 0x14107e110
namespace f4m_14107e110 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141055e30(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107e110(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_141055e30(result, object);
    }
}
}   // namespace f4m_14107e110

// @f4 0x14107e170
namespace f4m_14107e170 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d938;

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
HeldObject* FUN_14107e170(RefOwner* owner)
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
        object->vtable = &DAT_142d5d938;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107e170

// @f4 0x14107e220
namespace f4m_14107e220 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d298;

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
HeldObject* FUN_14107e220(RefOwner* owner)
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
        object->vtable = &DAT_142d5d298;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107e220

// @f4 0x14107e2d0
namespace f4m_14107e2d0 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d208;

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
HeldObject* FUN_14107e2d0(RefOwner* owner)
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
        object->vtable = &DAT_142d5d208;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107e2d0

// @f4 0x14107e380
namespace f4m_14107e380 {
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;
extern char DAT_142c4cc38;
extern char DAT_142d5cfb8;
extern char DAT_142d5d758;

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
HeldObject* FUN_14107e380(RefOwner* owner)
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
        object->vtable = &DAT_142d5d758;
        return object;
    }
    return 0;
}
}   // namespace f4m_14107e380

// @f4 0x14107e430
namespace f4m_14107e430 {

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141069f80(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_14107e430(void* object)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 40, 0, 0);
    if (result != 0) {
        FUN_141069f80(result, object);
    }
}
}   // namespace f4m_14107e430

// @f4 0x14107e490
namespace f4m_14107e490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14107e490(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14107e490

// @f4 0x14107e4d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e4d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e4d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e4d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e4f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e4f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e4f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e4f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e510
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e510 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e510(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e510
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e530
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e530 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e530(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e530
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e550
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e550 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e550(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e550
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e570
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e570 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e570(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e570
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e590
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e590 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e590(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e590
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e5b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e5b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e5b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e5d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e5d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e5d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e5f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e5f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e5f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e610
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e610 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e610(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e610
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e630
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e630 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e630(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e630
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e650
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e650 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e650(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e650
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e670
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e670 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e670(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e670
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e690
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e690 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e690(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e690
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e6b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e6b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e6b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e6d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e6d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e6d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6f0
namespace f4m_14107e6f0 {
// A polymorphic object whose deleting destructor occupies vtable slot 0.
struct Something {
    virtual ~Something();
};

// Deletes the carried object when one is present. The first parameter is part of the
// caller's uniform signature and is not used here.
void FUN_14107e6f0(void* a1, Something* a2) {
    if (a2 != 0) {
        delete a2;
    }
}
}   // namespace f4m_14107e6f0

// @f4 0x14107e710
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e710(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e710
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e730
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e730 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e730(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e730
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e750
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e750 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e750(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e750
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e770
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e770 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e770(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e770
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e790
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e790 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e790(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e790
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e7b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e7b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e7b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e7d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e7d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e7d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e7f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e7f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e7f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e810
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e810 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e810(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e810
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e830
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e830 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e830(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e830
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e850
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e850 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e850(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e850
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e870
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e870 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e870(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e870
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e890
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e890 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e890(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e890
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e8b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e8b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e8b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e8d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e8d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e8d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e8f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e8f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e8f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e910
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e910 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e910(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e910
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e930
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e930 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e930(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e930
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e950
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e950 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e950(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e950
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e970
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e970 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e970(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e970
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e990
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e990 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e990(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e990
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e9b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e9b0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e9b0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e9d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e9d0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e9d0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107e9f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107e9f0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107e9f0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ea10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ea10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ea10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ea30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ea30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ea30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ea50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ea50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ea50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ea70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ea70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ea70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ea90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ea90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ea90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eab0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eab0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eab0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eab0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ead0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ead0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ead0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ead0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eaf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eaf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eaf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eaf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eb10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eb10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eb10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eb30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eb30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eb30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eb50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eb50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eb50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eb70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eb70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eb70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eb90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eb90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eb90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ebb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ebb0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ebb0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ebd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ebd0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ebd0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ebf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ebf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ebf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ec10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ec10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ec10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ec30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ec30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ec30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ec50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ec50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ec50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ec70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ec70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ec70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ec90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ec90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ec90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ecb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ecb0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ecb0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ecd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ecd0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ecd0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ecf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ecf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ecf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ed10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ed10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ed10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ed30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ed30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ed30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ed50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ed50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ed50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ed70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ed70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ed70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ed90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ed90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ed90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107edb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107edb0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107edb0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107edd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107edd0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107edd0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107edf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107edf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107edf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ee10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ee10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ee10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ee30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ee30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ee30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ee50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ee50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ee50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ee70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ee70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ee70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107ee90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107ee90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107ee90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eeb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14107eeb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14107eeb0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14107eeb0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eed0
namespace f4m_14107eed0 {
struct Self14107eed0 {
    void* f0;
    void* f1;
    void* value;
};

void FUN_14107eed0(Self14107eed0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_14107eed0

// @f4 0x14107eee0
namespace f4m_14107eee0 {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107eee0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_14107eee0

// @f4 0x14107eef0
namespace f4m_14107eef0 {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107eef0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_14107eef0

// @f4 0x14107ef00
namespace f4m_14107ef00 {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef00(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace f4m_14107ef00

// @f4 0x14107ef10
namespace f4m_14107ef10 {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef10(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace f4m_14107ef10

// @f4 0x14107ef20
namespace f4m_14107ef20 {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef20(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace f4m_14107ef20

// @f4 0x14107ef30
namespace f4m_14107ef30 {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef30(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace f4m_14107ef30

// @f4 0x14107ef40
namespace f4m_14107ef40 {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef40(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace f4m_14107ef40

// @f4 0x14107ef50
namespace f4m_14107ef50 {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef50(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace f4m_14107ef50

// @f4 0x14107ef60
namespace f4m_14107ef60 {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef60(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace f4m_14107ef60

// @f4 0x14107ef70
namespace f4m_14107ef70 {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef70(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace f4m_14107ef70

// @f4 0x14107ef80
namespace f4m_14107ef80 {
class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef80(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>* object)
{
}
}   // namespace f4m_14107ef80

// @f4 0x14107ef90
namespace f4m_14107ef90 {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107ef90(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace f4m_14107ef90

// @f4 0x14107efa0
namespace f4m_14107efa0 {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107efa0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace f4m_14107efa0

// @f4 0x14107efb0
namespace f4m_14107efb0 {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107efb0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace f4m_14107efb0

// @f4 0x14107efc0
namespace f4m_14107efc0 {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107efc0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace f4m_14107efc0

// @f4 0x14107efd0
namespace f4m_14107efd0 {
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107efd0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}
}   // namespace f4m_14107efd0

// @f4 0x14107efe0
namespace f4m_14107efe0 {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107efe0(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_14107efe0

// @f4 0x14107eff0
namespace f4m_14107eff0 {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14107eff0(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_14107eff0

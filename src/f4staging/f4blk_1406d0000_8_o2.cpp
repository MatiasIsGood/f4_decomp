// src/f4staging/f4blk_1406d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1406d80d0
namespace f4m_1406d80d0 {
extern "C" void FUN_1406d84d0(void* self);

struct RefCounted_1406d80d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    volatile long refCount;
};

extern "C" RefCounted_1406d80d0** FUN_1406d80d0(RefCounted_1406d80d0** self, RefCounted_1406d80d0** other)
{
    RefCounted_1406d80d0* incoming = *other;
    RefCounted_1406d80d0* current = *self;
    if (current != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            FUN_1406d84d0(current);
        }
    }
    return self;
}
}   // namespace f4m_1406d80d0

// @f4 0x1406d8120
namespace f4m_1406d8120 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406d8120

// @f4 0x1406d8170
namespace f4m_1406d8170 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d8170(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406d8170

// @f4 0x1406d81c0
namespace f4m_1406d81c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406d81c0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406d81c0

// @f4 0x1406d8220
namespace f4m_1406d8220 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d8220(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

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
}   // namespace f4m_1406d8220

// @f4 0x1406d8270
namespace f4m_1406d8270 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(Object*);
void* FUN_141b11250(Object*);

Object* FUN_1406d8270(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        if (apArg1->m0 != 0)
        {
            FUN_141b111f0(apArg1);
            apArg1->m10 = 0;
        }
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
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
}   // namespace f4m_1406d8270

// @f4 0x1406d8300
namespace f4m_1406d8300 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFlee, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlee_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406d8300

// @f4 0x1406d8350
namespace f4m_1406d8350 {
extern const unsigned char DAT_142cf3f48[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_140010cf0(void* p);
extern void FUN_141b0f2e0(void* mgr, void* p, bool release);
extern void FUN_141b0f450(void* mgr, unsigned* state);

// BGSProcedureFlee: only the vtable pointer is needed here. // src: PDB 1.10.155
struct BGSProcedureFlee {
    const void* vftable;
};

// Scalar deleting destructor for BGSProcedureFlee. // src: PDB 1.10.155
BGSProcedureFlee* FUN_1406d8350(BGSProcedureFlee* self, int flags)
{
    self->vftable = DAT_142cf3f48;
    FUN_140010cf0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1406d8350

// @f4 0x1406d83b0
namespace f4m_1406d83b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406d4660(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406d83b0(void* apArg1, int apArg2)
{
    FUN_1406d4660(apArg1, apArg2);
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
}   // namespace f4m_1406d83b0

// @f4 0x1406d84d0
namespace f4m_1406d84d0 {
struct BSPathingAvoidNode;

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* pool, uint32_t* initState);
extern "C" void FUN_141b0f2e0(void* pool, void* block, int flags);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* allocator);

struct BSTArrayRefCounted1406d84d0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    uint8_t pad18[4];
    uint32_t m_uiRefCount;
};

// src: PC_PDB_2019 0x1406d84d0
void FUN_1406d84d0(BSTArrayRefCounted1406d84d0* obj)
{
    if (_InterlockedDecrement((long*)&obj->m_uiRefCount) == 0) {
        if (obj) {
            if (*(void**)obj) {
                FUN_141b111f0(&obj->allocator);
                obj->count.size = 0;
            }
            if (*(void**)obj) {
                FUN_141b111f0(&obj->allocator);
                obj->count.size = 0;
            }
            FUN_141b10fc0(&obj->count);
            FUN_141b11250(&obj->allocator);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        }
    }
}
}   // namespace f4m_1406d84d0

// @f4 0x1406d8560
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406d8560 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406d8560(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406d8560
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d8580
namespace f4m_1406d8580 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
};

unsigned int FUN_1406d8580(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1406d8580

// @f4 0x1406d8590
namespace f4m_1406d8590 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void FUN_1406d8590(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_1406d8590

// @f4 0x1406d85a0
namespace f4m_1406d85a0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d370[];

uint8_t FUN_1406d85a0(const void*, uint32_t index)
{
    return DAT_14373d370[index].type;
}
}   // namespace f4m_1406d85a0

// @f4 0x1406d85c0
namespace f4m_1406d85c0 {
// Atomically bumps the reference count at +0x18 of the object.
// src: reasoned name

class RefCountedObject
{
public:
    void AddRef();

    char pad00[0x18];
    long m_refCount;   // +0x18
};

void RefCountedObject::AddRef()
{
    _InterlockedIncrement(&m_refCount);
}
}   // namespace f4m_1406d85c0

// @f4 0x1406d85d0
namespace f4m_1406d85d0 {
// src: reasoned name

extern unsigned char DAT_1465948e0[];

void* FUN_1406d85d0()
{
    return DAT_1465948e0;
}
}   // namespace f4m_1406d85d0

// @f4 0x1406d85e0
namespace f4m_1406d85e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d370[];

const char* FUN_1406d85e0(const void*, uint32_t index)
{
    return DAT_14373d370[index].name;
}
}   // namespace f4m_1406d85e0

// @f4 0x1406d8600
namespace f4m_1406d8600 {
extern "C" {
    extern void* DAT_14373d378[];
}

extern "C" void* FUN_1406d8600(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d378[index];
}
}   // namespace f4m_1406d8600

// @f4 0x1406d8620
namespace f4m_1406d8620 {
// FUN_1406d8620: calls virtual function 1 of the object in entry a_index of the table DAT_14373d378.
// src: reasoned (name unknown)
class Inner_1406d8620 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406d8620 {
    Inner_1406d8620* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406d8620 DAT_14373d378[];

struct Object_1406d8620 {
    uint64_t unk00;  // 00

    void FUN_1406d8620(uint32_t a_index);
};

void Object_1406d8620::FUN_1406d8620(uint32_t a_index)
{
    DAT_14373d378[a_index].object->Unk01();
}
}   // namespace f4m_1406d8620

// @f4 0x1406d8640
namespace f4m_1406d8640 {
struct ObjectHandle
{
    uint32_t value;
};

struct HandleSource
{
    void* dispatch;
    void* owner;
    void* context;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint32_t stateAt58;
    ObjectHandle handle;

    ObjectHandle* FUN_1406d8640(ObjectHandle* result) const;
};

ObjectHandle* HandleSource::FUN_1406d8640(ObjectHandle* result) const
{
    *result = handle;
    return result;
}
}   // namespace f4m_1406d8640

// @f4 0x1406d8650
namespace f4m_1406d8650 {
// FUN_1406d8650: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406d8650 {
    Handle_1406d8650(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406d8650 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint32_t handle;  // 58

    Handle_1406d8650 FUN_1406d8650();
};

Handle_1406d8650 Object_1406d8650::FUN_1406d8650()
{
    return Handle_1406d8650(handle);
}
}   // namespace f4m_1406d8650

// @f4 0x1406d8660
namespace f4m_1406d8660 {
class BSFixedString;
extern BSFixedString DAT_145a03110;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes> {
public:
    virtual const BSFixedString& FUN_1406d8660() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>::FUN_1406d8660() const
{
    return DAT_145a03110;
}
}   // namespace f4m_1406d8660

// @f4 0x1406d8670
namespace f4m_1406d8670 {
class BSFixedString;
extern BSFixedString DAT_145a03118;

class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406d8670() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::FUN_1406d8670() const
{
    return DAT_145a03118;
}
}   // namespace f4m_1406d8670

// @f4 0x1406d8680
namespace f4m_1406d8680 {
// src: reasoned name

extern unsigned char DAT_145a03110[];

void* FUN_1406d8680()
{
    return DAT_145a03110;
}
}   // namespace f4m_1406d8680

// @f4 0x1406d8690
namespace f4m_1406d8690 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406d8690(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406d8690

// @f4 0x1406d86b0
namespace f4m_1406d86b0 {
void FUN_1406d84d0(void* object);

// Reasoned: hands the object on when there is one (the owner is not used).
struct FUN_1406d86b0_Owner
{
    void FUN_1406d86b0(void* object);
};

void FUN_1406d86b0_Owner::FUN_1406d86b0(void* object)
{
    if (object)
        FUN_1406d84d0(object);
}
}   // namespace f4m_1406d86b0

// @f4 0x1406d86c0
namespace f4m_1406d86c0 {
struct RefCounted_1406d86c0 {
    uint8_t unk00[0x18];
    long refCount;
};

struct Owner_1406d86c0 {
    uint8_t unk00[0x98];
    RefCounted_1406d86c0* ptr;
};

extern "C" void FUN_1406d84d0(RefCounted_1406d86c0* self);

extern "C" void FUN_1406d86c0(Owner_1406d86c0* self, RefCounted_1406d86c0** src)
{
    RefCounted_1406d86c0* incoming = *src;
    RefCounted_1406d86c0* old = self->ptr;

    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr = incoming;
        if (old != nullptr) {
            FUN_1406d84d0(old);
        }
    }
}
}   // namespace f4m_1406d86c0

// @f4 0x1406d86f0
namespace f4m_1406d86f0 {
extern "C" void FUN_1406d86f0(void* self, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0xd8];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)self;
    uint32_t mask_bits = (r8 != 0) ? 8 : 12;

    target->flags &= 0xFFFFFFF3;
    target->flags |= mask_bits;
}
}   // namespace f4m_1406d86f0

// @f4 0x1406d8710
namespace f4m_1406d8710 {
// An object with a byte field at 0x60; the words below it are not read here.
struct ByteSetter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t value;   // 0x60
};

// Stores a byte into the object's field at 0x60.
void FUN_1406d8710(ByteSetter* target, uint8_t value)
{
    target->value = value;
}
}   // namespace f4m_1406d8710

// @f4 0x1406d8720
namespace f4m_1406d8720 {
// stand-in: only the flag byte at 0x3A is known; the fields before it are placeholders at their offsets
class UnknownFlagsOwner {
public:
    void FUN_1406d8720();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint8_t flags3A;
};

// sets bit 1 of the flag byte at 0x3A
void UnknownFlagsOwner::FUN_1406d8720()
{
    flags3A |= 2;
}
}   // namespace f4m_1406d8720

// @f4 0x1406d8730
namespace f4m_1406d8730 {
void FUN_1406d8730(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}
}   // namespace f4m_1406d8730

// @f4 0x1406d8740
namespace f4m_1406d8740 {
struct Record_1406d8740
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned short unk80;
    unsigned char flags;
};
void FUN_1406d8740(Record_1406d8740* record)
{
    record->flags |= 0x2u;
}
}   // namespace f4m_1406d8740

// @f4 0x1406d8750
namespace f4m_1406d8750 {
// Sets bit 0x2 of a byte located at offset 0x2a in the object passed in rcx.
void FUN_1406d8750(uint8_t* arg)
{
    arg[0x2a] |= 2;
}
}   // namespace f4m_1406d8750

// @f4 0x1406d8760
namespace f4m_1406d8760 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406d8760(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406d8760

// @f4 0x1406d8780
namespace f4m_1406d8780 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406d8780(void **item);
};

bool HolderStub::FUN_1406d8780(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406d8780

// @f4 0x1406d87c0
namespace f4m_1406d87c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406d87c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d87c0

// @f4 0x1406d87d0
namespace f4m_1406d87d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d87d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d87d0

// @f4 0x1406d8820
namespace f4m_1406d8820 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406d8820(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406d8820

// @f4 0x1406d8870
namespace f4m_1406d8870 {
// src: RTTI .?AVBGSProcedureFlightGrab@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFlightGrab {
public:
    virtual uint32_t FUN_1406d8870();  // vtable slot 17
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureFlightGrab::FUN_1406d8870()
{
    return 2;
}
}   // namespace f4m_1406d8870

// @f4 0x1406d8880
namespace f4m_1406d8880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x1f];
    unsigned char m1f; // +0x1f
    unsigned char m20; // +0x20
};

struct Object2
{
    Object5* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object8* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0xd0];
    float md0; // +0xd0
    float md4; // +0xd4
    float md8; // +0xd8
};

struct Object5
{
    Object7* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x97];
    void* mb8; // +0xb8
};

struct Object7
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf105();
    virtual void vf104();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf152();
    virtual void vf151();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf185();
    virtual void vf184();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual float vf199();
};

struct Object8
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj40
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};


extern void* DAT_145ac64f0;
void* FUN_14000ab60(void*, void*);
void* FUN_14040c060(void*, void*);
void* FUN_14040d170(void*, void*, void*);
void* FUN_14040f290(void*);
void* FUN_1406d8ba0(void*, Object2*, Object*);
void* FUN_140d5b990(void*, void*, void*, void*, float, unsigned char, unsigned char);
void* FUN_140dac770(void*, int);

void FUN_1406d8880(void* apArg1, Object2* apArg2, Object* apArg3)
{
    Object4* tmp;
    StackObj40 tmp2;
    if (apArg3->m1f != 0)
    {
        apArg3->m20 = 0;
        return;
    }
    Object3* value = apArg2->m8;
    FUN_1406d8ba0(apArg1, apArg2, apArg3);
    tmp = 0;
    FUN_14000ab60(&value->m8, &tmp);
    unsigned __int64 value23 = (unsigned __int64)apArg2;
    void* value24 = tmp;
    if (tmp != 0)
    {
        Object7* value5 = apArg2->m0->m0;
        Object6* value8 = (Object6*)tmp;
        tmp2.m0 = tmp->md0;
        tmp2.m4 = tmp->md4;
        tmp2.m8 = tmp->md8 + 1e+03f;
        
        FUN_14040c060(value5, &tmp2);
        void* value10 = value8->mb8;
        void* result4 = FUN_14040f290(value8);
        void* value12 = DAT_145ac64f0;
        float result5 = value5->vf199();
        FUN_140d5b990(value12, value5, value10, &tmp2, result5, 0, 0);
        FUN_140dac770(value5, 2);
        FUN_14040d170(value5, value10, result4);
        union { Object6* value19; unsigned char pad_1[4]; }; value19 = value8;
        if (value->m10 != 0)
        {
            Object8* value17 = value->m10;
            value->m10 = 0;
            if (_InterlockedDecrement((long*)&value17->m8) == 0)
            {
                value17->vf0(-1 + 2);
            }
            value19 = (Object6*)tmp;
        }
        Object9* sub = (Object9*)&value19->m20;
        long result10 = _InterlockedDecrement((long*)&sub->m8);
        if (((result10) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value23 = result10;
        value24 = value19;
    }
}
}   // namespace f4m_1406d8880

// @f4 0x1406d8a10
namespace f4m_1406d8a10 {
extern "C" {
    bool FUN_140d71a40(void* param1);
}

void FUN_1406d8a10(void* param1, void** param2) {
    void* arg_rax_ptr = *param2;
    void* arg_rbx_ptr = param2;

    void* arg_rcx_ptr = *(void**)arg_rax_ptr;
    if (FUN_140d71a40(arg_rcx_ptr)) {
        void* arg_rax_offset8 = *(void**)((uint8_t*)arg_rbx_ptr + 8);
        ((uint8_t*)arg_rax_offset8)[0x18] = 1;
    }
}
}   // namespace f4m_1406d8a10

// @f4 0x1406d8a40
namespace f4m_1406d8a40 {
struct FUN_1406d8a40_Data
{
    uint8_t unk00[0x2c];
    int32_t state; // 0x2c
};

struct FUN_1406d8a40_Object;
void FUN_1406d8d40(FUN_1406d8a40_Object* object, FUN_1406d8a40_Data** data);
void FUN_1406d91a0(FUN_1406d8a40_Object* object, FUN_1406d8a40_Data** data);

// Reasoned: dispatches on the data's state: 0-1 and 2-3.
struct FUN_1406d8a40_Object
{
    void FUN_1406d8a40(FUN_1406d8a40_Data** data);
};

void FUN_1406d8a40_Object::FUN_1406d8a40(FUN_1406d8a40_Data** data)
{
    switch ((*data)->state)
    {
    case 0:
    case 1:
        FUN_1406d8d40(this, data);
        break;
    case 2:
    case 3:
        FUN_1406d91a0(this, data);
        break;
    }
}
}   // namespace f4m_1406d8a40

// @f4 0x1406d8a70
namespace f4m_1406d8a70 {
class BGSProcedureFlightGrab; // src: RTTI
class IProcedure;             // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>   ProcedureFlightGrabCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03120;
extern "C" uint64_t      DAT_145a05360;
extern "C" uint32_t      DAT_145a05368;
extern "C" void          DAT_142bba110();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureFlightGrabFactory() // src: RTTI
{
    DAT_145a03120.Assign( "FlightGrab" );

    if ( ( DAT_145a05368 & 1 ) == 0 )
    {
        DAT_145a05368 |= 1;
        void* self = new ( &DAT_145a05360 )
            AutoRegisterFactory<ProcedureFlightGrabCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03120.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03120, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05360 )
            AutoRegisterCreator<BGSProcedureFlightGrab, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba110 );
    }
}
}   // namespace f4m_1406d8a70

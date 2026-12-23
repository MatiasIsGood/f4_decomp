// src/f4staging/f4blk_1420f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1420fa020
namespace f4m_1420fa020 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa020(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa020(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa020

// @f4 0x1420fa060
namespace f4m_1420fa060 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa060(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa060(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa060

// @f4 0x1420fa0a0
namespace f4m_1420fa0a0 {
uint64_t FUN_1421e3eb0(uint64_t);
class DispatchInterface1420fa0a0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_1420fa0a0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        *reinterpret_cast<uint32_t*>(arg2) = (*reinterpret_cast<const uint32_t*>(arg2) + 1);
    }
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value281 == 0)) {
        *reinterpret_cast<uint32_t*>(value281) = (*reinterpret_cast<const uint32_t*>(value281) - 1);
        const uint32_t value381 = *reinterpret_cast<const uint32_t*>(value281);
        if (!(static_cast<int32_t>(value381) > static_cast<int32_t>(0))) {
            FUN_1421e3eb0(value281);
            const uint64_t value511 = DAT_146577eb0;
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value511);
            reinterpret_cast<DispatchInterface1420fa0a0_40*>(value511)->Invoke(value281);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    return arg1;
}
}   // namespace f4m_1420fa0a0

// @f4 0x1420fa110
namespace f4m_1420fa110 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa110(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa110(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa110

// @f4 0x1420fa150
namespace f4m_1420fa150 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa150(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa150(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa150

// @f4 0x1420fa190
namespace f4m_1420fa190 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa190(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa190(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa190

// @f4 0x1420fa1d0
namespace f4m_1420fa1d0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420fa1d0(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420fa1d0

// @f4 0x1420fa210
namespace f4m_1420fa210 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa210(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420fa210(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa210

// @f4 0x1420fa250
namespace f4m_1420fa250 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa250(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa250(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa250

// @f4 0x1420fa290
namespace f4m_1420fa290 {
struct Object_1420fa290
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

void FUN_14210ecb0(Object_1420fa290* object); // releases a reference

// A counted pointer.
struct Ptr_1420fa290
{
    Ptr_1420fa290& FUN_1420fa290(Object_1420fa290* other);

    Object_1420fa290* object;
};

// Assignment from a raw pointer: takes a reference to the new object and releases the current one.
Ptr_1420fa290& Ptr_1420fa290::FUN_1420fa290(Object_1420fa290* other)
{
    if (other)
    {
        ++other->refCount;
    }
    if (object)
    {
        FUN_14210ecb0(object);
    }
    object = other;
    return *this;
}
}   // namespace f4m_1420fa290

// @f4 0x1420fa2e0
namespace f4m_1420fa2e0 {
struct Object;
void FUN_1421281b0(Object* object);
void FUN_142128e20(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa2e0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420fa2e0(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa2e0

// @f4 0x1420fa320
namespace f4m_1420fa320 {
struct Object;
void FUN_142128e20(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa320(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa320(Object* other)
{
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa320

// @f4 0x1420fa360
namespace f4m_1420fa360 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa360(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa360(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa360

// @f4 0x1420fa3a0
namespace f4m_1420fa3a0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa3a0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420fa3a0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa3a0

// @f4 0x1420fa3e0
namespace f4m_1420fa3e0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa3e0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa3e0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa3e0

// @f4 0x1420fa420
namespace f4m_1420fa420 {
struct Object;
void FUN_1421281b0(Object* object);
void FUN_142128e20(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa420(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420fa420(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa420

// @f4 0x1420fa460
namespace f4m_1420fa460 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420fa460(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420fa460

// @f4 0x1420fa4a0
namespace f4m_1420fa4a0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa4a0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa4a0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa4a0

// @f4 0x1420fa4e0
namespace f4m_1420fa4e0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa4e0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420fa4e0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa4e0

// @f4 0x1420fa520
namespace f4m_1420fa520 {
extern "C" void FUN_142141350(void* self);

struct RefCounted_1420fa520 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t refCount;
};

struct Holder_1420fa520 {
    RefCounted_1420fa520* ptr;
};

extern "C" Holder_1420fa520* FUN_1420fa520(Holder_1420fa520* self, RefCounted_1420fa520* value)
{
    RefCounted_1420fa520* old = self->ptr;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            FUN_142141350(old);
        }
    }
    self->ptr = value;
    return self;
}
}   // namespace f4m_1420fa520

// @f4 0x1420fa570
namespace f4m_1420fa570 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_142141350(RefCounted* object);

Holder* FUN_1420fa570(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        FUN_142141350(previous);
        holder->object = replacement;
        return holder;
    }

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1420fa570

// @f4 0x1420fa5c0
namespace f4m_1420fa5c0 {
extern "C" void FUN_142141350(void* self);

struct RefCounted_1420fa520 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t refCount;
};

struct Holder_1420fa520 {
    RefCounted_1420fa520* ptr;
};

extern "C" Holder_1420fa520* FUN_1420fa5c0(Holder_1420fa520* self, RefCounted_1420fa520* value)
{
    RefCounted_1420fa520* old = self->ptr;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            FUN_142141350(old);
        }
    }
    self->ptr = value;
    return self;
}
}   // namespace f4m_1420fa5c0

// @f4 0x1420fa610
namespace f4m_1420fa610 {
struct Counted_1420fa610
{
    char pad00[8];
    int64_t refCount;       // 0x08
};

void FUN_142141350(Counted_1420fa610* object);

struct Handle_1420fa610
{
    Handle_1420fa610* Assign(Counted_1420fa610* other);

    Counted_1420fa610* object;
};

Handle_1420fa610* Handle_1420fa610::Assign(Counted_1420fa610* other)
{
    if (other)
        ++other->refCount;
    Counted_1420fa610* old = object;
    if (old && --old->refCount == 0)
        FUN_142141350(old);
    object = other;
    return this;
}
}   // namespace f4m_1420fa610

// @f4 0x1420fa660
namespace f4m_1420fa660 {
extern "C" void FUN_142141350(void* self);

struct RefCounted_142070f60 {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder_142070f60 {
    RefCounted_142070f60* ptr;
};

extern "C" Holder_142070f60* FUN_1420fa660(Holder_142070f60* self, Holder_142070f60* other)
{
    RefCounted_142070f60* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142070f60* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            FUN_142141350(current);
        }
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace f4m_1420fa660

// @f4 0x1420fa6b0
namespace f4m_1420fa6b0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int64_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_142141350(RefCounted* object);

Holder* FUN_1420fa6b0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL && --previous->refCount == 0)
    {
        FUN_142141350(previous);
        holder->object = replacement;
        return holder;
    }

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1420fa6b0

// @f4 0x1420fa700
namespace f4m_1420fa700 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420fa700(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420fa700(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420fa700

// @f4 0x1420fa740
namespace f4m_1420fa740 {
// src: reasoned
struct MemoryHeap {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x1420fa740
struct WeakPtrProxy {
    int32_t RefCount;
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
};

struct PtrWeakPtrProxy {
    WeakPtrProxy* pObject;
    const PtrWeakPtrProxy& operator=(const PtrWeakPtrProxy& src);
};

const PtrWeakPtrProxy& PtrWeakPtrProxy::operator=(const PtrWeakPtrProxy& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}
}   // namespace f4m_1420fa740

// @f4 0x1420fa790
namespace f4m_1420fa790 {
// Assignment of a counted pointer to a Scaleform weak-reference proxy (plain reference count first; the last
// release frees the proxy through Memory::pGlobalHeap). Real names unknown.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy1420fa790
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }

    int32_t RefCount;
};

struct ProxyPtr1420fa790
{
    ProxyPtr1420fa790& operator=(const ProxyPtr1420fa790& src);

    WeakProxy1420fa790* pObject;
};

ProxyPtr1420fa790& ProxyPtr1420fa790::operator=(const ProxyPtr1420fa790& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}

}   // Scaleform
}   // namespace f4m_1420fa790

// @f4 0x1420fa850
namespace f4m_1420fa850 {
struct Arg1;
struct Object;

struct Member90_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x90];
	Member90_Arg1 k90;
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x90];
	Member90_Object k90;
};

void FUN_142071eb0();
void FUN_1421ccdb0(void*, void*);

Object* FUN_1420fa850(Object* apThis, Arg1* apArg1)
{
	FUN_142071eb0();
	FUN_1421ccdb0(&apThis->k90, &apArg1->k90);
	return apThis;
}
}   // namespace f4m_1420fa850

// @f4 0x1420fa890
namespace f4m_1420fa890 {
struct Block_1420fa890 {
    uint64_t unk00, unk08;
};

struct Record_1420fa890 {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    Block_1420fa890 block90;
    uint32_t unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc, unkc0, unkc4, unkc8, unkcc;
};

void FUN_142071eb0(Record_1420fa890* dst, const Record_1420fa890* src);
void FUN_1421ccdb0(Block_1420fa890* dst, const Block_1420fa890* src);

Record_1420fa890* FUN_1420fa890(Record_1420fa890* dst, const Record_1420fa890* src)
{
    FUN_142071eb0(dst, src);
    FUN_1421ccdb0(&dst->block90, &src->block90);
    dst->unka0 = src->unka0;
    dst->unka4 = src->unka4;
    dst->unka8 = src->unka8;
    dst->unkac = src->unkac;
    dst->unkb0 = src->unkb0;
    dst->unkb4 = src->unkb4;
    dst->unkb8 = src->unkb8;
    dst->unkbc = src->unkbc;
    dst->unkc0 = src->unkc0;
    dst->unkc4 = src->unkc4;
    dst->unkc8 = src->unkc8;
    dst->unkcc = src->unkcc;
    return dst;
}
}   // namespace f4m_1420fa890

// @f4 0x1420fa960
namespace f4m_1420fa960 {
struct Referenced
{
    void FUN_14210ebf0() const;
    void FUN_14210ec90() const;
};
struct Handle
{
    Referenced* object;
    void FUN_1420fa960(const Handle& other);
};
void Handle::FUN_1420fa960(const Handle& other)
{
    if (other.object)
        other.object->FUN_14210ebf0();
    if (object)
        object->FUN_14210ec90();
    object = other.object;
}
}   // namespace f4m_1420fa960

// @f4 0x1420fa9a0
namespace f4m_1420fa9a0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420fa9a0(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1420fa9a0

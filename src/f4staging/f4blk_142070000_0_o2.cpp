// src/f4staging/f4blk_142070000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142070070
namespace f4m_142070070 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_142071d30();

Object* FUN_142070070(Object* apThis, Arg1* apArg1)
{
	FUN_142071d30();
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_142070070

// @f4 0x1420700a0
namespace f4m_1420700a0 {
struct Arg1;
struct Type1_8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_142071d30(Object*, unsigned __int64);

void FUN_1420700a0(Object* apThis, Arg1* apArg1)
{
	FUN_142071d30(apThis, apArg1->u0);
	Type1_8* v0 = apArg1->p8;
	apThis->u10 = apArg1->p8->u0;
}
}   // namespace f4m_1420700a0

// @f4 0x1420700d0
namespace f4m_1420700d0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
};

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

void FUN_142071dc0();

Object* FUN_1420700d0(Object* apThis, Arg1* apArg1)
{
	FUN_142071dc0();
	apThis->u10 = (unsigned char)apArg1->u10;
	return apThis;
}
}   // namespace f4m_1420700d0

// @f4 0x142070100
namespace f4m_142070100 {
struct Arg1;
struct Type1_8;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	Type1_8* p8;
};

struct Type1_8
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

void FUN_142071dc0(Object*, unsigned __int64);

void FUN_142070100(Object* apThis, Arg1* apArg1)
{
	FUN_142071dc0(apThis, apArg1->u0);
	Type1_8* v0 = apArg1->p8;
	apThis->u10 = (unsigned char)apArg1->p8->u0;
}
}   // namespace f4m_142070100

// @f4 0x142070130
namespace f4m_142070130 {
extern "C" void FUN_1421aca00(void* self);

struct RefCounted_142070130 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

struct Ptr_142070130 {
    RefCounted_142070130* ptr;
    uint32_t unk08;
};

extern "C" Ptr_142070130* FUN_142070130(Ptr_142070130* self, Ptr_142070130* other)
{
    RefCounted_142070130* incoming = other->ptr;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142070130* current = self->ptr;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            FUN_1421aca00(current);
        }
    }
    self->ptr = other->ptr;
    self->unk08 = other->unk08;
    return self;
}
}   // namespace f4m_142070130

// @f4 0x142070180
namespace f4m_142070180 {
// Scaleform::GFx::ASStringNode layout used by the hash table.
struct ASStringNode  // src: PDB 1.10.155
{
    char pad[0x18];
    int RefCount;           // 0x18
    unsigned int HashFlags; // 0x1c
};

// Scaleform::Ptr<Scaleform::GFx::ASStringNode>
struct StringNodePtr  // src: PDB 1.10.155
{
    ASStringNode* pObject; // 0x00
};

// Scaleform::HashNode<...>::NodeRef
struct NodeRef  // src: PDB 1.10.155
{
    const StringNodePtr* pFirst;  // 0x00
    const unsigned long* pSecond; // 0x08
};

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>
struct StringNodeHashNode  // src: PDB 1.10.155
{
    StringNodePtr First;    // 0x00
    unsigned long Second;   // 0x08
};

// Releases a string node when its reference count reaches zero.
void FUN_1421aca00(ASStringNode* aNode);

// Scaleform::HashNode<Scaleform::Ptr<Scaleform::GFx::ASStringNode>,unsigned long,Scaleform::GFx::AS3::ASStringNodePtrHashFunc>::operator=  // src: PDB 1.10.155
void FUN_142070180(StringNodeHashNode* aNode, const NodeRef* aSrc)
{
    const StringNodePtr* pFirst = aSrc->pFirst;
    ASStringNode* pObject = pFirst->pObject;
    if (pObject)
        ++pObject->RefCount;
    ASStringNode* pOld = aNode->First.pObject;
    if (pOld)
    {
        if (--pOld->RefCount == 0)
            FUN_1421aca00(pOld);
    }
    aNode->First = *pFirst;
    aNode->Second = *aSrc->pSecond;
}
}   // namespace f4m_142070180

// @f4 0x1420701e0
namespace f4m_1420701e0 {
// A reference-counted object; the count lives at offset 0x18.
struct RefCountedObject {
    char padding[0x18];
    int32_t refCount;
};

// A 16-byte handle holding the object pointer and an auxiliary pointer.
struct RefHandle {
    RefCountedObject* object;
    void* auxiliary;
};

// Releases a reference-counted object when its count reaches zero.
void FUN_1421aca00(RefCountedObject* object);

// Assigns one handle from another, transferring a reference.
RefHandle* FUN_1420701e0(RefHandle* thisHandle, const RefHandle* source) {
    RefCountedObject* newObject = source->object;
    ++newObject->refCount;

    RefCountedObject* oldObject = thisHandle->object;
    if (--oldObject->refCount == 0) {
        FUN_1421aca00(oldObject);
    }

    thisHandle->object = newObject;
    thisHandle->auxiliary = source->auxiliary;
    return thisHandle;
}
}   // namespace f4m_1420701e0

// @f4 0x142070230
namespace f4m_142070230 {
// A reference-counted object; the count lives at +0x18.  src: reasoned name
struct RefObject
{
    uint8_t  pad000[0x18];
    uint32_t count;   // +0x18
};

// The source operand pair: each member points at a wrapper holding the value.
// src: reasoned name
struct Source
{
    RefObject** first;    // +0x00
    void**      second;   // +0x08
};

// The destination object.  src: reasoned name
struct Object
{
    RefObject* first;    // +0x00
    void*      second;   // +0x08
};

extern "C" void FUN_1421aca00(RefObject* object);

// Copies the two operand references, releasing the old first reference.
// src: reasoned name
void FUN_142070230(Object* self, const Source* source)
{
    RefObject* first = *source->first;
    ++first->count;

    RefObject* old = self->first;
    if (--old->count == 0)
        FUN_1421aca00(old);

    self->first = first;
    self->second = *source->second;
}
}   // namespace f4m_142070230

// @f4 0x142070280
namespace f4m_142070280 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_142080fd0(void* a, void* b);

struct Cls_142070280 {
    void* ptr00;
    uint8_t unk08[0x10];
};

extern "C" Cls_142070280* FUN_142070280(Cls_142070280* self, Cls_142070280* other)
{
    void* rdi = other->ptr00;
    ++*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    void* rcx = self->ptr00;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) == 0) {
        FUN_1421aca00(rcx);
    }
    self->ptr00 = rdi;
    FUN_142080fd0(&self->unk08[0], &other->unk08[0]);
    return self;
}
}   // namespace f4m_142070280

// @f4 0x1420702d0
namespace f4m_1420702d0 {
extern "C" void FUN_1421aca00(void* self);
extern "C" void FUN_142080fd0(void* self, void* ptr);

struct RefCounted_1420702d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Handle_1420702d0 {
    RefCounted_1420702d0* ptr;
    void* unk08;
};

extern "C" void FUN_1420702d0(Handle_1420702d0* self, Handle_1420702d0* other)
{
    RefCounted_1420702d0* obj = *reinterpret_cast<RefCounted_1420702d0**>(other->ptr);
    ++obj->refCount;
    RefCounted_1420702d0* old = self->ptr;
    if (--old->refCount == 0) {
        FUN_1421aca00(old);
    }
    self->ptr = obj;
    void* p = other->unk08;
    FUN_142080fd0(&self->unk08, p);
}
}   // namespace f4m_1420702d0

// @f4 0x142070320
namespace f4m_142070320 {
extern "C" void FUN_1420c6790(void* self);

struct Ref_14206fcb0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Obj_14206fcb0 {
    uint32_t unk00;
    Ref_14206fcb0* ref;
};

extern "C" Obj_14206fcb0* FUN_142070320(Obj_14206fcb0* self, Obj_14206fcb0* other)
{
    self->unk00 = other->unk00;
    Ref_14206fcb0** src = &other->ref;
    Ref_14206fcb0** dst = &self->ref;
    if (src != dst) {
        Ref_14206fcb0* s = *src;
        if (s != nullptr) {
            s->flags = (s->flags + 1) & 0x8fbfffff;
        }
        Ref_14206fcb0* d = *dst;
        if (d != nullptr) {
            if ((reinterpret_cast<uintptr_t>(d) & 1) != 0) {
                *dst = reinterpret_cast<Ref_14206fcb0*>(reinterpret_cast<uintptr_t>(d) - 1);
            } else {
                uint32_t f = d->flags;
                if ((f & 0x3fffff) != 0) {
                    d->flags = f - 1;
                    FUN_1420c6790(d);
                }
            }
        }
        *dst = *src;
    }
    return self;
}
}   // namespace f4m_142070320

// @f4 0x1420703a0
namespace f4m_1420703a0 {
void FUN_1420c6790();

void FUN_1420703a0(uint32_t *argument1,uint64_t *argument2)



{

  uint64_t *destination1;

  uint64_t *value2;

  uint64_t value3;

  

  destination1 = (uint64_t *)(argument1 + 2);

  *argument1 = *(uint32_t *)*argument2;

  value2 = (uint64_t *)argument2[1];

  if (value2 != destination1) {

    value3 = *value2;

    if (value3 != 0) {

      *(uint32_t *)(value3 + 0x20) = *(int *)(value3 + 0x20) + 1U & 0x8fbfffff;

    }

    value3 = *destination1;

    if (value3 != 0) {

      if ((value3 & 1) != 0) {

        *destination1 = value3 - 1;

        *destination1 = *value2;

        return;

      }

      if ((*(uint32_t *)(value3 + 0x20) & 0x3fffff) != 0) {

        *(uint32_t *)(value3 + 0x20) = *(uint32_t *)(value3 + 0x20) - 1;

        FUN_1420c6790();

      }

    }

    *destination1 = *value2;

  }

  return;

}
}   // namespace f4m_1420703a0

// @f4 0x142070580
namespace f4m_142070580 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142070580(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_142070580

// @f4 0x1420705c0
namespace f4m_1420705c0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420705c0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420705c0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420705c0

// @f4 0x142070600
namespace f4m_142070600 {
extern "C" void FUN_1421aca00(void* self);

struct RefCounted_142070600 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

extern "C" RefCounted_142070600** FUN_142070600(RefCounted_142070600** self, RefCounted_142070600** other)
{
    RefCounted_142070600* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142070600* current = *self;
    if (current != nullptr) {
        if (--current->refCount == 0) {
            FUN_1421aca00(current);
        }
    }
    *self = *other;
    return self;
}
}   // namespace f4m_142070600

// @f4 0x142070650
namespace f4m_142070650 {
// src: reasoned name from the reference count and release path.
struct IntrusiveRefTarget {
    uintptr_t opaqueWord0;
    uintptr_t opaqueWord1;
    uintptr_t opaqueWord2;
    uint32_t refCount;
};

void FUN_1421aca00(IntrusiveRefTarget* target);

// src: reasoned name from the stored pointer and its ownership behavior.
struct IntrusiveRefPtr {
    IntrusiveRefTarget* target;

    IntrusiveRefPtr& Assign(IntrusiveRefTarget* replacement);
};

// src: reasoned name from replacing the stored reference.
IntrusiveRefPtr& IntrusiveRefPtr::Assign(IntrusiveRefTarget* replacement)
{
    if (replacement) {
        ++replacement->refCount;
    }

    IntrusiveRefTarget* previous = target;
    if (previous && --previous->refCount == 0) {
        FUN_1421aca00(previous);
    }

    target = replacement;
    return *this;
}
}   // namespace f4m_142070650

// @f4 0x1420706a0
namespace f4m_1420706a0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420706a0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420706a0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420706a0

// @f4 0x1420706e0
namespace f4m_1420706e0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420706e0(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_1420706e0

// @f4 0x142070720
namespace f4m_142070720 {
struct FUN_142070720_Object;

struct FUN_142070720_Pointer {
    FUN_142070720_Object* object;
};

void FUN_14210ebf0(FUN_142070720_Object* object);
void FUN_14210ec90(FUN_142070720_Object* object);

// Smart pointer assignment: takes a reference on the other's object, releases the current one and copies the pointer.
FUN_142070720_Pointer* FUN_142070720(FUN_142070720_Pointer* pointer, const FUN_142070720_Pointer* other)
{
    if (other->object) {
        FUN_14210ebf0(other->object);
    }
    if (pointer->object) {
        FUN_14210ec90(pointer->object);
    }
    pointer->object = other->object;
    return pointer;
}
}   // namespace f4m_142070720

// @f4 0x142070760
namespace f4m_142070760 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070760(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070760(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142070760

// @f4 0x1420707a0
namespace f4m_1420707a0 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420707a0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_1420707a0(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_1420707a0

// @f4 0x1420707e0
namespace f4m_1420707e0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1420707e0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1420707e0

// @f4 0x142070830
namespace f4m_142070830 {
struct Object_142070830
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

void FUN_14210ecb0(Object_142070830* object); // releases a reference

// A counted pointer.
struct Ptr_142070830
{
    Ptr_142070830& FUN_142070830(const Ptr_142070830& other);

    Object_142070830* object;
};

// Assignment: takes a reference to the other object and releases the current one.
Ptr_142070830& Ptr_142070830::FUN_142070830(const Ptr_142070830& other)
{
    if (other.object)
    {
        ++other.object->refCount;
    }
    if (object)
    {
        FUN_14210ecb0(object);
    }
    object = other.object;
    return *this;
}
}   // namespace f4m_142070830

// @f4 0x142070870
namespace f4m_142070870 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142070870(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142070870

// @f4 0x1420708c0
namespace f4m_1420708c0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1420708c0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1420708c0

// @f4 0x142070910
namespace f4m_142070910 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070910(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070910(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142070910

// @f4 0x142070950
namespace f4m_142070950 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070950(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070950(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142070950

// @f4 0x142070990
namespace f4m_142070990 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070990(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142070990(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142070990

// @f4 0x1420709d0
namespace f4m_1420709d0 {
struct RefCounted_1420709d0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Release();
};

struct Holder_1420709d0 {
    RefCounted_1420709d0* ptr;
};

extern "C" Holder_1420709d0* FUN_1420709d0(Holder_1420709d0* self, RefCounted_1420709d0* value)
{
    RefCounted_1420709d0* old = self->ptr;
    if (old != nullptr) {
        old->Release();
    }
    self->ptr = value;
    return self;
}
}   // namespace f4m_1420709d0

// @f4 0x142070a10
namespace f4m_142070a10 {
struct Cls_142070a10 {
    void* ptr;
};

extern "C" Cls_142070a10* FUN_142070a10(Cls_142070a10* self, Cls_142070a10* other)
{
    void* p = other->ptr;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[1])(p);
    }
    void* q = self->ptr;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*)>(vt[2])(q);
    }
    self->ptr = other->ptr;
    return self;
}
}   // namespace f4m_142070a10

// @f4 0x142070a50
namespace f4m_142070a50 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* FUN_142070a50(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_142070a50

// @f4 0x142070a90
namespace f4m_142070a90 {
struct Object;
void FUN_1421281b0(Object* object);
void FUN_142128e20(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070a90(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142070a90(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_142070a90

// @f4 0x142070ad0
namespace f4m_142070ad0 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070ad0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070ad0(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142070ad0

// @f4 0x142070b10
namespace f4m_142070b10 {
extern "C" void FUN_14210ecb0(void* self);

struct RefCounted_142050850 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted_142050850* FUN_142070b10(RefCounted_142050850** self, RefCounted_142050850** other)
{
    RefCounted_142050850* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted_142050850* current = *self;
    if (current != nullptr) {
        FUN_14210ecb0(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted_142050850*>(self);
}
}   // namespace f4m_142070b10

// @f4 0x142070b50
namespace f4m_142070b50 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142070b50(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142070b50

// @f4 0x142070ba0
namespace f4m_142070ba0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142070ba0(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_142070ba0

// @f4 0x142070be0
namespace f4m_142070be0 {
struct Object;
void FUN_142128e20(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070be0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070be0(Object* other)
{
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_142070be0

// @f4 0x142070c20
namespace f4m_142070c20 {
void FUN_1421281b0(void* object);
void FUN_142128e20(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142070c20(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_1421281b0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_142128e20(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142070c20

// @f4 0x142070c60
namespace f4m_142070c60 {
struct Object;
void FUN_1421281b0(Object* object);
void FUN_142128e20(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070c60(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142070c60(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    if (object)
        FUN_142128e20(object);
    object = other;
    return this;
}
}   // namespace f4m_142070c60

// @f4 0x142070ca0
namespace f4m_142070ca0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070ca0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070ca0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142070ca0

// @f4 0x142070ce0
namespace f4m_142070ce0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142070ce0(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_142070ce0

// @f4 0x142070d20
namespace f4m_142070d20 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070d20(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_142070d20(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142070d20

// @f4 0x142070d60
namespace f4m_142070d60 {
void FUN_1421281b0(void* object);
void FUN_142128e20(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142070d60(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_1421281b0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_142128e20(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142070d60

// @f4 0x142070da0
namespace f4m_142070da0 {
struct Intf_142070da0
{
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct Obj_142070da0
{
    char pad[0x10];
    Intf_142070da0 intf;
};

struct Ptr_142070da0
{
    Obj_142070da0* p;

    Ptr_142070da0* FUN_142070da0(Ptr_142070da0* other);
};

Ptr_142070da0* Ptr_142070da0::FUN_142070da0(Ptr_142070da0* other)
{
    if (other->p)
        other->p->intf.AddRef();
    if (p)
        p->intf.Release();
    p = other->p;
    return this;
}
}   // namespace f4m_142070da0

// @f4 0x142070df0
namespace f4m_142070df0 {
// The managed object's vtable sits at +0x10; slot 1 adds a reference and
// slot 2 releases one. The holder keeps a single pointer at offset 0.
struct RefCountedPrimary {
    virtual void primary() {}
    unsigned long long refCount;
};

struct RefCountedInterface {
    virtual void query() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;
};

struct RefCountedObject : RefCountedPrimary, RefCountedInterface {};

struct RefCountedHandle {
    RefCountedObject* object;
};

// FUN_142070df0: reference-counted pointer assignment.
RefCountedHandle& FUN_142070df0(RefCountedHandle* self, RefCountedObject* value) {
    if (value)
        value->addRef();
    if (self->object)
        self->object->release();
    self->object = value;
    return *self;
}
}   // namespace f4m_142070df0

// @f4 0x142070e40
namespace f4m_142070e40 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070e40(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070e40(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142070e40

// @f4 0x142070e80
namespace f4m_142070e80 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142070e80(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142070e80

// @f4 0x142070ed0
namespace f4m_142070ed0 {
struct Object;
void FUN_14210ecb0(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142070ed0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142070ed0(Object* other)
{
    if (object)
        FUN_14210ecb0(object);
    object = other;
    return this;
}
}   // namespace f4m_142070ed0

// @f4 0x142070f10
namespace f4m_142070f10 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142070f10(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142070f10

// @f4 0x142070f60
namespace f4m_142070f60 {
extern "C" void FUN_142141350(void* self);

struct RefCounted_142070f60 {
    uint64_t unk00;
    uint64_t refCount;
};

struct Holder_142070f60 {
    RefCounted_142070f60* ptr;
};

extern "C" Holder_142070f60* FUN_142070f60(Holder_142070f60* self, Holder_142070f60* other)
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
}   // namespace f4m_142070f60

// @f4 0x142070fb0
namespace f4m_142070fb0 {
struct FUN_142070fb0_Counted {
    uint8_t base[8];
    int64_t refCount;
};

struct FUN_142070fb0_Pointer {
    FUN_142070fb0_Counted* object;
};

void FUN_142141350(FUN_142070fb0_Counted* object);

// Assigns a new object to the pointer, releasing the previous one and freeing it when its count reaches zero.
FUN_142070fb0_Pointer* FUN_142070fb0(FUN_142070fb0_Pointer* pointer, FUN_142070fb0_Counted* object)
{
    FUN_142070fb0_Counted* previous = pointer->object;
    if (previous && --previous->refCount == 0) {
        FUN_142141350(previous);
    }
    pointer->object = object;
    return pointer;
}
}   // namespace f4m_142070fb0

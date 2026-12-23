// src/f4staging/f4blk_1420f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420f9020
namespace f4m_1420f9020 {
extern "C" void FUN_1421e3eb0(void* self);
extern "C" void* DAT_146577eb0;

extern "C" void FUN_1420f9020(void** self)
{
    void* obj = *self;
    if (obj == nullptr) {
        return;
    }
    int32_t* refcount = reinterpret_cast<int32_t*>(obj);
    --(*refcount);
    if (*refcount > 0) {
        return;
    }
    FUN_1421e3eb0(obj);
    void* mgr = DAT_146577eb0;
    void** vtable = *reinterpret_cast<void***>(mgr);
    typedef void (*FreeFunc)(void*, void*);
    FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
    func(mgr, obj);
}
}   // namespace f4m_1420f9020

// @f4 0x1420f9260
namespace f4m_1420f9260 {
struct ScrapItemManager_1420f8b80;

struct Counted_1420f9260 {
    int refCount;                       
};

struct LargeCounted_1420f9260 {
    uint64_t unk00;                     
    uint64_t refCount;                  
};

struct Owner_1420f9260 {
    LargeCounted_1420f9260* shared;     
    void** items;                       
    uint64_t itemCount;                 
    uint64_t unk18;                     
    uint64_t unk20;                     
    Counted_1420f9260* cached;          
    Counted_1420f9260* root;            
};

class Allocator_1420f9260 {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* memory) = 0;
};

extern ScrapItemManager_1420f8b80* DAT_146577eb0;
void FUN_1421e3eb0(Counted_1420f9260* object);
void FUN_14210ecb0(void* item);
void FUN_142141350(LargeCounted_1420f9260* object);

void FUN_1420f9260(Owner_1420f9260* owner)
{
    Counted_1420f9260* root = owner->root;
    if (root != 0) {
        --root->refCount;
        if (root->refCount <= 0) {
            FUN_1421e3eb0(root);
            (*reinterpret_cast<Allocator_1420f9260**>(&DAT_146577eb0))->unk60(root);
        }
    }

    Counted_1420f9260* cached = owner->cached;
    if (cached != 0 && --cached->refCount == 0) {
        (*reinterpret_cast<Allocator_1420f9260**>(&DAT_146577eb0))->unk60(cached);
    }

    uint64_t count = owner->itemCount;
    void** cursor = &owner->items[count - 1];
    for (uint64_t i = count; i != 0; --i) {
        void* item = *cursor;
        if (item != 0)
            FUN_14210ecb0(item);
        --cursor;
    }

    (*reinterpret_cast<Allocator_1420f9260**>(&DAT_146577eb0))->unk60(owner->items);

    LargeCounted_1420f9260* shared = owner->shared;
    if (shared != 0 && --shared->refCount == 0) {
        FUN_142141350(shared);
    }
}
}   // namespace f4m_1420f9260

// @f4 0x1420f9320
namespace f4m_1420f9320 {
extern "C" {
    void FUN_142128e20(void* param);
}

void FUN_1420f9320(void* param) {
    void* sub_ptr = *(void**)((uint8_t*)param + 0x8);
    if (sub_ptr != nullptr) {
        FUN_142128e20(sub_ptr);
    }
    void* first_ptr = *reinterpret_cast<void**>(param);
    if (first_ptr != nullptr) {
        FUN_142128e20(first_ptr);
    }
}
}   // namespace f4m_1420f9320

// @f4 0x1420f9350
namespace f4m_1420f9350 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_14210eae0(void* self);
extern "C" void* DAT_142eae6e8;

struct Cls_1420f9350 {
    uint8_t unk00[0x10];
    void* vtable10;
    void* ptr18;
    void* ptr20;
    void* ptr28;
    void* ptr30;
};

extern "C" void FUN_1420f9350(Cls_1420f9350* self)
{
    if (self->ptr30 != nullptr) {
        FUN_14210ec90(self->ptr30);
    }
    if (self->ptr28 != nullptr) {
        FUN_14210ec90(self->ptr28);
    }
    if (self->ptr20 != nullptr) {
        FUN_14210ec90(self->ptr20);
    }
    if (self->ptr18 != nullptr) {
        FUN_14210ec90(self->ptr18);
    }
    self->vtable10 = &DAT_142eae6e8;
    FUN_14210eae0(self);
}
}   // namespace f4m_1420f9350

// @f4 0x1420f93b0
namespace f4m_1420f93b0 {
void FUN_14210ecb0(void* object) throw();

struct Counted_1420f93b0
{
    uint64_t pad;
    int64_t refCount;       // 0x08
};

void FUN_142141350(void* object) throw();

struct Handle_1420f93b0
{
    Counted_1420f93b0* a;
    void* b;
    void* c;

    void FUN_1420f93b0();
};

void Handle_1420f93b0::FUN_1420f93b0()
{
    if (c)
        FUN_14210ecb0(c);
    if (b)
        FUN_14210ecb0(b);
    Counted_1420f93b0* p = a;
    if (p && --p->refCount == 0)
        FUN_142141350(p);
}
}   // namespace f4m_1420f93b0

// @f4 0x1420f9420
namespace f4m_1420f9420 {
class MemoryHeap_1420f9420 {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* p);     // 0x60
};

extern MemoryHeap_1420f9420* DAT_146577eb0;

struct SharedData_1420f9420 {
    int refCount;
};

struct SharedPtr_1420f9420 {
    SharedData_1420f9420* data;
    ~SharedPtr_1420f9420() throw()
    {
        SharedData_1420f9420* p = data;
        if (p && --p->refCount == 0)
            DAT_146577eb0->Free(p);
    }
};

struct Member_FUN_1420f8b10 {
    ~Member_FUN_1420f8b10() throw();
    uint8_t state[8];
};

class Owner_FUN_1420f9420 {
public:
    ~Owner_FUN_1420f9420() throw();

    SharedPtr_1420f9420 first;      // 0x00
    SharedPtr_1420f9420 second;     // 0x08
    SharedPtr_1420f9420 third;      // 0x10
    Member_FUN_1420f8b10 member;    // 0x18
};

Owner_FUN_1420f9420::~Owner_FUN_1420f9420() throw()
{
}
}   // namespace f4m_1420f9420

// @f4 0x1420f9490
namespace f4m_1420f9490 {
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_142eb45e0;
extern "C" void* DAT_142eb4800;
extern "C" void* DAT_142eae6e8;

extern "C" void FUN_1420f9490(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142eb45e0;
    *reinterpret_cast<void**>(p + 0x10) = &DAT_142eb4800;
    void* ptr = *reinterpret_cast<void**>(p + 0x18);
    if (ptr != nullptr) {
        FUN_14210ec90(ptr);
    }
    *reinterpret_cast<void**>(p + 0x10) = &DAT_142eae6e8;
    FUN_14210ead0(self);
}
}   // namespace f4m_1420f9490

// @f4 0x1420f9c70
namespace f4m_1420f9c70 {
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);
extern "C" void* DAT_146577eb0;

struct FUN_1420f8e00_Struct
{
    uint64_t unk00[8];
    uint64_t unk40;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void FUN_1420f9c70(FUN_1420f8e00_Struct* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(DAT_146577eb0);
        }
    }
    if (self->unk40 != 0) {
        FUN_1421cc050(&self->unk40);
    }
    FUN_14213e730(self);
}
}   // namespace f4m_1420f9c70

// @f4 0x1420f9cc0
namespace f4m_1420f9cc0 {
extern "C" void FUN_1421cc050(void* self);
extern "C" void FUN_14213e730(void* self);
extern "C" void* DAT_146577eb0;

struct FUN_1420f8e00_Struct
{
    uint64_t unk00[8];
    uint64_t unk40;
    uint64_t unk48[9];
    uint64_t unk90;
};

extern "C" void FUN_1420f9cc0(FUN_1420f8e00_Struct* self)
{
    if ((static_cast<uint8_t>(self->unk90) & 1) != 0) {
        long* refCount = reinterpret_cast<long*>(self->unk90 & 0xFFFFFFFFFFFFFFFEULL);
        if (_InterlockedDecrement(refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(DAT_146577eb0);
            typedef void (*FUN_VTABLE_FUNC)(void*);
            FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[0x60 / 8]);
            func(DAT_146577eb0);
        }
    }
    if (self->unk40 != 0) {
        FUN_1421cc050(&self->unk40);
    }
    FUN_14213e730(self);
}
}   // namespace f4m_1420f9cc0

// @f4 0x1420f9d20
namespace f4m_1420f9d20 {
// The manager's vtable: slot 12 detaches the object.  src: reasoned name
struct ManagerVtbl {
    void* m_pad00[0x0c];
    void (*slot12)(void* self, void* pObject);   // +0x60
};

// The global manager.  src: reasoned name
struct Manager {
    ManagerVtbl* m_pVtable;   // +0x00
};

// The global manager pointer.  src: data in the executable
extern "C" Manager* DAT_146577eb0;

// Releases the object's extra data.  src: traced callee
extern "C" void FUN_1420f8be0(void* pData);

// The object holding the payload and the extra data.  src: reasoned name
struct Self {
    void* m_pField00;      // +0x00
    uint8_t m_pad08[0x08];
    uint8_t m_kField10[1]; // +0x10
};

// Detaches the payload from the manager and releases the extra data.
// src: reasoned name
void FUN_1420f9d20(Self* self)
{
    void* pObject = self->m_pField00;
    if (pObject != NULL)
    {
        Manager* pManager = DAT_146577eb0;
        pManager->m_pVtable->slot12(pManager, pObject);
    }

    FUN_1420f8be0(self->m_kField10);
}
}   // namespace f4m_1420f9d20

// @f4 0x1420f9d50
namespace f4m_1420f9d50 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char* p18;
	unsigned __int64 u20;
	Member28_Object k28;
	Member30_Object k30;
};

extern char DAT_142eb4840[];
extern char DAT_142eb4848[];
extern char DAT_142eb4870[];
extern char DAT_142eb4830[];
extern char DAT_142eae6e8[];
void FUN_14211e360(void*);
void FUN_1420f8ea0(void*);
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

void FUN_1420f9d50(Object* apThis)
{
	apThis->p0 = DAT_142eb4840;
	apThis->p10 = DAT_142eb4848;
	apThis->p18 = DAT_142eb4870;
	FUN_14211e360(&apThis->k30);
	FUN_1420f8ea0(&apThis->k28);
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->p18 = DAT_142eb4830;
	apThis->p10 = DAT_142eae6e8;
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1420f9d50

// @f4 0x1420f9e80
namespace f4m_1420f9e80 {
void FUN_142071eb0(void* apThis);

void* FUN_1420f9e80(void* apThis)
{
	FUN_142071eb0(apThis);
	return apThis;
}
}   // namespace f4m_1420f9e80

// @f4 0x1420f9ea0
namespace f4m_1420f9ea0 {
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

Object* FUN_1420f9ea0(Object* apThis, Arg1* apArg1)
{
	FUN_142071eb0();
	FUN_1421ccdb0(&apThis->k90, &apArg1->k90);
	return apThis;
}
}   // namespace f4m_1420f9ea0

// @f4 0x1420f9ee0
namespace f4m_1420f9ee0 {
struct Referenced
{
    void FUN_14210ebf0() const;
    void FUN_14210ec90() const;
};
struct Handle
{
    Referenced* object;
    void FUN_1420f9ee0(const Handle& other);
};
void Handle::FUN_1420f9ee0(const Handle& other)
{
    if (other.object)
        other.object->FUN_14210ebf0();
    if (object)
        object->FUN_14210ec90();
    object = other.object;
}
}   // namespace f4m_1420f9ee0

// @f4 0x1420f9f20
namespace f4m_1420f9f20 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420f9f20(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_1420f9f20

// @f4 0x1420f9f60
namespace f4m_1420f9f60 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f9f60(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420f9f60(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420f9f60

// @f4 0x1420f9fa0
namespace f4m_1420f9fa0 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1420f9fa0(ObjectSlot* destination, ObjectSlot* source)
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
}   // namespace f4m_1420f9fa0

// @f4 0x1420f9fe0
namespace f4m_1420f9fe0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_14210ec90(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f9fe0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_1420f9fe0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_1420f9fe0

// src/f4staging/f4blk_1423a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423ad060
namespace f4m_1423ad060 {
// FUN_1423ad060: runs FUN_142454380 on its part at +0x58, then FUN_142219160 on itself.
// src: reasoned (name unknown)
struct Inner_1423ad060 {
    uint64_t unk00;  // 00

    void FUN_142454380();
};

struct Object_1423ad060 {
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
    Inner_1423ad060 part;  // 58

    void FUN_142219160();
    void FUN_1423ad060();
};

void Object_1423ad060::FUN_1423ad060()
{
    part.FUN_142454380();
    FUN_142219160();
}
}   // namespace f4m_1423ad060

// @f4 0x1423ad080
namespace f4m_1423ad080 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad080(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad080

// @f4 0x1423ad0f0
namespace f4m_1423ad0f0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad0f0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad0f0

// @f4 0x1423ad160
namespace f4m_1423ad160 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad160(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad160

// @f4 0x1423ad1e0
namespace f4m_1423ad1e0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad1e0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad1e0

// @f4 0x1423ad250
namespace f4m_1423ad250 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad250(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad250

// @f4 0x1423ad2c0
namespace f4m_1423ad2c0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad2c0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad2c0

// @f4 0x1423ad330
namespace f4m_1423ad330 {
struct Self_1423ad7e0;

struct Value_1423ad330
{
    uint32_t flags;       
    uint8_t unk04[0x1c];  
};

void FUN_1420c6b30(Value_1423ad330* value);
void FUN_1420c6890(Value_1423ad330* value);

static inline void releaseValue_1423ad330(Value_1423ad330* value)
{
    uint32_t flags = value->flags;
    int32_t type = (int32_t)(flags & 0x1f);
    if (type > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

struct RefObject_1423ad330
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint32_t refCount;  
};

void FUN_1420c6790(RefObject_1423ad330* object);

struct TextFormat_1423ad330
{
    uint8_t unk00[0x40];       
    Value_1423ad330 value40;   
    Value_1423ad330 value60;   
    Value_1423ad330 value80;   
    Value_1423ad330 valuea0;   
    Value_1423ad330 valuec0;   
    Value_1423ad330 valuee0;   
    Value_1423ad330 value100;  
    Value_1423ad330 value120;  
    Value_1423ad330 value140;  
    Value_1423ad330 value160;  
    Value_1423ad330 value180;  
    Value_1423ad330 value1a0;  
    Value_1423ad330 value1c0;  
    Value_1423ad330 value1e0;  
    uintptr_t weakTarget;      
    Value_1423ad330 value208;  
    Value_1423ad330 value228;  
    Value_1423ad330 value248;  
};
void FUN_14206c290(Self_1423ad7e0*);

void FUN_1423ad330(TextFormat_1423ad330* self)
{
    releaseValue_1423ad330(&self->value248);
    releaseValue_1423ad330(&self->value228);
    releaseValue_1423ad330(&self->value208);

    uintptr_t target = self->weakTarget;
    if (target != 0)
    {
        if ((target & 1) != 0)
        {
            self->weakTarget = target - 1;
        }
        else
        {
            RefObject_1423ad330* object = (RefObject_1423ad330*)target;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }

    releaseValue_1423ad330(&self->value1e0);
    releaseValue_1423ad330(&self->value1c0);
    releaseValue_1423ad330(&self->value1a0);
    releaseValue_1423ad330(&self->value180);
    releaseValue_1423ad330(&self->value160);
    releaseValue_1423ad330(&self->value140);
    releaseValue_1423ad330(&self->value120);
    releaseValue_1423ad330(&self->value100);
    releaseValue_1423ad330(&self->valuee0);
    releaseValue_1423ad330(&self->valuec0);
    releaseValue_1423ad330(&self->valuea0);
    releaseValue_1423ad330(&self->value80);
    releaseValue_1423ad330(&self->value60);
    releaseValue_1423ad330(&self->value40);

    FUN_14206c290((Self_1423ad7e0*)self);
}
}   // namespace f4m_1423ad330

// @f4 0x1423ad610
namespace f4m_1423ad610 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad610(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad610

// @f4 0x1423ad680
namespace f4m_1423ad680 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad680(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad680

// @f4 0x1423ad700
namespace f4m_1423ad700 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad700(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad700

// @f4 0x1423ad770
namespace f4m_1423ad770 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ad770(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ad770

// @f4 0x1423ad7e0
namespace f4m_1423ad7e0 {
struct Manager_1423ad7e0 {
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
    virtual void unk60() = 0;
};

extern Manager_1423ad7e0* DAT_146577eb0;

struct RefTarget_1423ad7e0 {
    void* unk00;               
    long refCount;             
};

struct Self_1423ad7e0 {
    void* unk00;               
    void* unk08;               
    void* unk10;               
    void* unk18;               
    void* unk20;               
    void* unk28;               
    void* unk30;               
    void* unk38;               
    uint64_t unk40;            
    void* unk48;               
    void* unk50;               
    uintptr_t taggedRef;       
};

void FUN_1422fe250(void* self);
void FUN_14206c290(Self_1423ad7e0* self);

void FUN_1423ad7e0(Self_1423ad7e0* self)
{
    RefTarget_1423ad7e0* target = (RefTarget_1423ad7e0*)(self->taggedRef & ~3ull);
    void* slot = &self->unk40;
    if (_InterlockedDecrement(&target->refCount) == 0) {
        DAT_146577eb0->unk60();
    }
    FUN_1422fe250(slot);
    FUN_14206c290(self);
}
}   // namespace f4m_1423ad7e0

// @f4 0x1423ad860
namespace f4m_1423ad860 {
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator= // src: PDB 1.10.155

struct Scaleform_Render_Text_ParagraphFormat // src: PDB 1.10.155
{
    void *vtable;       // +0x0
    int RefCount;       // +0x8
};

struct ConstPtr_ParagraphFormat // src: PDB 1.10.155
{
    Scaleform_Render_Text_ParagraphFormat *pObject;
};

typedef void (__fastcall *FreeFunc)(void *heap, void *pObj);

struct Scaleform_Memory_Heap // src: reasoned
{
    void *vtable;
};

extern void __fastcall FUN_14226e9b0(Scaleform_Render_Text_ParagraphFormat *pObj);
extern Scaleform_Memory_Heap *DAT_146577eb0;

ConstPtr_ParagraphFormat *__fastcall FUN_1423ad860(
    ConstPtr_ParagraphFormat *thisPtr,
    const ConstPtr_ParagraphFormat *__that)
{
    if (__that->pObject != nullptr)
        ++__that->pObject->RefCount;
    Scaleform_Render_Text_ParagraphFormat *pObject = thisPtr->pObject;
    if (thisPtr->pObject != nullptr && --pObject->RefCount == 0)
    {
        FUN_14226e9b0(pObject);
        FreeFunc freeFn = (FreeFunc)((void **)DAT_146577eb0->vtable)[0x60 / 8];
        freeFn(DAT_146577eb0, pObject);
    }
    thisPtr->pObject = __that->pObject;
    return thisPtr;
}
}   // namespace f4m_1423ad860

// @f4 0x1423ad8c0
namespace f4m_1423ad8c0 {
struct Heap_1423ad8c0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

struct Object_1423ad8c0
{
    uint64_t pad;
    uint32_t refCount;
};

extern Heap_1423ad8c0* DAT_146577eb0;

void FUN_14226ea00(Object_1423ad8c0* object);

struct Ref_1423ad8c0
{
    Object_1423ad8c0* ptr;
    Ref_1423ad8c0* FUN_1423ad8c0(Ref_1423ad8c0* other);
};

Ref_1423ad8c0* Ref_1423ad8c0::FUN_1423ad8c0(Ref_1423ad8c0* other)
{
    Object_1423ad8c0* p = other->ptr;
    if (p)
        ++p->refCount;
    Object_1423ad8c0* old = ptr;
    if (old && --old->refCount == 0) {
        FUN_14226ea00(old);
        DAT_146577eb0->Free(old);
    }
    ptr = other->ptr;
    return this;
}
}   // namespace f4m_1423ad8c0

// @f4 0x1423ad920
namespace f4m_1423ad920 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423ad920(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423ad920

// @f4 0x1423ad9a0
namespace f4m_1423ad9a0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void FUN_1420c6790(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* FUN_1423ad9a0(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    FUN_1420c6790(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423ad9a0

// @f4 0x1423ade00
namespace f4m_1423ade00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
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
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
void FUN_140003110(Object*);

Object* FUN_1423ade00(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1423ade00

// @f4 0x1423ade50
namespace f4m_1423ade50 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423ade50(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423ade50

// @f4 0x1423adec0
namespace f4m_1423adec0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423adec0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423adec0

// @f4 0x1423adf00
namespace f4m_1423adf00 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423adf00(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423adf00

// @f4 0x1423adf70
namespace f4m_1423adf70 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423adf70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423adf70

// @f4 0x1423adfb0
namespace f4m_1423adfb0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423adfb0(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423adfb0

// @f4 0x1423adff0
namespace f4m_1423adff0 {
// Releases the pointed-to shared object.  src: reasoned name
extern "C" void FUN_1420c6790(void* p);

// Destroys the member at +8.  src: reasoned name
extern "C" void FUN_1423ac040(void* member);

// Vtable installed by this destructor.  src: RTTI (class key)
extern "C" char DAT_142f04b50[];

// Allocator singleton used for the deleting destructor.  src: reasoned name
extern "C" void* DAT_146577eb0;

// Allocator vtable: the release slot is at +0x60.  src: reasoned name
struct ManagerVtbl {
    void* pad000[12];
    void (*release)(void* self, void* obj);     // +0x60
};

struct Manager {
    ManagerVtbl* vtable;
};

// Object destroyed here.  src: reasoned name
struct Obj {
    void* vtable;       // +0
    char pad008[0x20];
    void* ptr28;        // +0x28
};

// Scalar deleting destructor.  src: reasoned name
void* FUN_1423adff0(Obj* self, uint32_t flags)
{
    void* p = self->ptr28;
    if (p) {
        if ((uintptr_t)p & 1) {
            self->ptr28 = (char*)p - 1;
        } else {
            uint32_t count = *(uint32_t*)((char*)p + 0x20);
            if (count & 0x3fffff) {
                *(uint32_t*)((char*)p + 0x20) = count - 1;
                FUN_1420c6790(p);
            }
        }
    }

    *(void**)self = DAT_142f04b50;
    FUN_1423ac040((char*)self + 8);

    if (flags & 1) {
        Manager* mgr = (Manager*)DAT_146577eb0;
        mgr->vtable->release(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423adff0

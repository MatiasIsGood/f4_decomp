// src/f4staging/f4blk_140dc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x140dcf0d0
namespace f4m_140dcf0d0 {
struct Form_140dcf0d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140dcf0d0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140dcf0d0** form);

struct Functor_140dcf0d0
{
    const uint8_t* formType;
    Collector_140dcf0d0** collector;

    uint32_t operator()(Form_140dcf0d0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140dcf0d0(Functor_140dcf0d0* self, Form_140dcf0d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140dcf0d0

// @f4 0x140dcf210
namespace f4m_140dcf210 {
void FUN_140e6f680(uint64_t, uint64_t);

uint64_t FUN_140dcf210(uint64_t *argument1,int64_t *argument2)



{

  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {

    FUN_140e6f680((uint64_t)(argument2[4]),(uint64_t)(*(uint8_t *)**(uint64_t **)argument1[1]));

  }

  return 1;

}
}   // namespace f4m_140dcf210

// @f4 0x140dcf270
namespace f4m_140dcf270 {
uint64_t FUN_140e6f5d0(uint64_t, uint64_t, uint64_t);

uint32_t FUN_140dcf270(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    FUN_140e6f5d0(value5, arg2, value2);
    return 1;
}
}   // namespace f4m_140dcf270

// @f4 0x140dcf2c0
namespace f4m_140dcf2c0 {
void FUN_140e6f680(uint64_t, uint8_t);

uint64_t FUN_140dcf2c0(uint64_t *argument1,int64_t *argument2)

{
  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {
    FUN_140e6f680((uint64_t)(argument2[4]),(uint8_t)(1));
  }
  return 1;
}
}   // namespace f4m_140dcf2c0

// @f4 0x140dcf360
namespace f4m_140dcf360 {
void FUN_1408422f0(char*, float);
extern float DAT_145b5b6d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcf360(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = DAT_145b5b6d0;
        FUN_1408422f0(value2, value3);
    }
    return 1;
}
}   // namespace f4m_140dcf360

// @f4 0x140dcf410
namespace f4m_140dcf410 {
struct Actor;
struct ItemInstance;
struct EquippedObject;
struct InventoryManager;

struct ActorReference
{
    Actor* actor;
};

extern InventoryManager* DAT_1459d75c8;

EquippedObject* FUN_14013f6b0(ItemInstance* instance, uint32_t slot);
void FUN_140e1c0b0(InventoryManager* manager, Actor* actor, ItemInstance* instance, uint32_t count,
                  EquippedObject* equipped, int32_t slot, bool silent, bool force,
                  bool playSound, bool defer, void* request);

struct EquipVisitor
{
    ActorReference* target;
    ItemInstance* instance;

    uint32_t FUN_140dcf410(uint32_t slot);
};

uint32_t EquipVisitor::FUN_140dcf410(uint32_t slot)
{
    EquippedObject* equipped = FUN_14013f6b0(instance, slot);
    FUN_140e1c0b0(DAT_1459d75c8, target->actor, instance, 1, equipped, -1,
                  false, false, true, false, nullptr);
    return 1;
}
}   // namespace f4m_140dcf410

// @f4 0x140dcf4a0
namespace f4m_140dcf4a0 {
void FUN_140dfd140(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcf4a0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>((arg1 + 0x20));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        char* value9 = *reinterpret_cast<char**>(value8);
        char* value10 = *reinterpret_cast<char**>((value9 + 0xE0));
        char* value11 = *reinterpret_cast<char**>((value6 + 0x10));
        if (value11 == value10) {
            char* value12 = *reinterpret_cast<char**>((value7 + 0x8));
            uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
            char* value14 = *reinterpret_cast<char**>(value12);
            char* result15 = (*reinterpret_cast<char* (***)(char*, char*, uint8_t, char*)>(value12))[162](value12, arg1, value3, value2);
            char* value16 = *reinterpret_cast<char**>((value7 + 0x8));
            FUN_140dfd140(value16, result15, value13, 0);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140dcf4a0

// @f4 0x140dcf650
namespace f4m_140dcf650 {
// EquippedWeaponData::ReleaseSounds  // src: PDB 1.10.155
void __fastcall FUN_140e6f680(void* pEquippedWeaponData, bool a2);

// Low byte of an object's vtable pointer.  // src: PDB 1.10.155
struct ObjectVtable {
    unsigned char lowByte;
};

// An equipped item keeps its object pointer as its first field.  // src: PDB 1.10.155
struct EquippedItem {
    ObjectVtable* pObject;
};

// Form type of an equipped weapon lives at offset 0x1a.  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad_00[0x1a];
    unsigned char formType;
};

// Actor.obj lambda operator()  // src: PDB 1.10.155
__int64 __fastcall FUN_140dcf650(EquippedItem* arEquippedItem, EquippedWeaponData** a2)
{
    EquippedWeaponData* pWeapon = a2[0];
    unsigned char itemFormType = arEquippedItem->pObject->lowByte;

    if (pWeapon->formType == itemFormType) {
        FUN_140e6f680(a2[4], false);
    }
    return 1;
}
}   // namespace f4m_140dcf650

// @f4 0x140dcf700
namespace f4m_140dcf700 {
struct Form
{
    unsigned char stateBeforeType[0x1a];
    uint8_t type;
};

struct BoundForm : Form {};

struct ObjectReference;
struct ProcessManager;
extern ProcessManager* DAT_145ac64f0;

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x10];
    uint32_t count;
};

struct QueueContext
{
    ObjectReference* reference;
    const bool* immediate;
};

struct FormVisitor
{
    const uint8_t* formType;
    const QueueContext* const* context;
};

void FUN_140d5b120(ProcessManager* manager, ObjectReference* reference, BoundForm* form,
                   uint32_t count, bool immediate);

inline void QueueForm(const QueueContext& context, BoundForm* form, const FormEntry& entry)
{
    if (form)
        FUN_140d5b120(DAT_145ac64f0, context.reference, form, entry.count, *context.immediate);
}

uint32_t FUN_140dcf700(const FormVisitor* visitor, const FormEntry& entry)
{
    Form* form = entry.form;
    if (form->type == *visitor->formType)
        QueueForm(**visitor->context, static_cast<BoundForm*>(entry.form), entry);
    return 1;
}
}   // namespace f4m_140dcf700

// @f4 0x140dcf7e0
namespace f4m_140dcf7e0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;
struct Type4_8;
struct Type5_0;

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Arg1
{
	Type3_0* p0;
	char pad08[0x10];
	unsigned int u18;
};

struct Type2_0
{
	unsigned char u0;
};

struct Type3_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Type4_8
{
	Type5_0* p0;
};

struct Type5_0
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_145ac64f0;
void FUN_140d5b120(unsigned __int64, unsigned __int64, Type3_0*, unsigned int, unsigned char);

unsigned int FUN_140dcf7e0(Object* apThis, Arg1* apArg1)
{
	Type3_0* v0 = apArg1->p0;
	if (apArg1->p0->u1a == (unsigned char)apThis->p0->u0)
	{
	if (v0)
	{
	FUN_140d5b120(DAT_145ac64f0, apThis->p8->p0->u0, v0, apArg1->u18, 0);
	}
	}
	return 1;
}
}   // namespace f4m_140dcf7e0

// @f4 0x140dcf850
namespace f4m_140dcf850 {
void FUN_140d979b0(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcf850(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        char* value8 = *reinterpret_cast<char**>(value7);
        FUN_140d979b0(value8, value6, value3, value2);
    }
    return 1;
}
}   // namespace f4m_140dcf850

// @f4 0x140dcf920
namespace f4m_140dcf920 {
uint64_t FUN_1408422f0(uint64_t, float, uint64_t);

extern float DAT_145b5b6d0;

uint32_t FUN_140dcf920(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x20);
    if (value6 == 0) {
        return 1;
    }
    const float value7 = DAT_145b5b6d0;
    FUN_1408422f0(value6, value7, value2);
    return 1;
}
}   // namespace f4m_140dcf920

// @f4 0x140dcfc80
namespace f4m_140dcfc80 {
struct FUN_140dcfc80_Element {
    uint8_t base[8];
    volatile long refCount;
};

struct FUN_140dcfc80_Pointer {
    FUN_140dcfc80_Pointer(FUN_140dcfc80_Element* element) : object(element)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    FUN_140dcfc80_Element* object;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    FUN_140dcfc80_Pointer* data;
    uint32_t capacity;
};

struct FUN_140dcfc80_Array {
    FUN_140dcfc80_Pointer& operator[](uint32_t index) { return allocator.data[index]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a smart pointer to the scrap-allocated array, taking a reference on the element; returns the new index.
uint32_t FUN_140dcfc80(FUN_140dcfc80_Array* array, FUN_140dcfc80_Element* element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        FUN_140dcfc80_Pointer* slot = &(*array)[index];
        if (slot) {
            slot->object = element;
            if (element) {
                _InterlockedIncrement(&element->refCount);
            }
        }
    }
    return index;
}
}   // namespace f4m_140dcfc80

// @f4 0x140dcfcf0
namespace f4m_140dcfcf0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_140dcfcf0(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_140dcfcf0

// @f4 0x140dcfd60
namespace f4m_140dcfd60 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcfd60(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcfd60

// @f4 0x140dcfdd0
namespace f4m_140dcfdd0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcfdd0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcfdd0

// @f4 0x140dcfe40
namespace f4m_140dcfe40 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcfe40(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcfe40

// @f4 0x140dcfeb0
namespace f4m_140dcfeb0 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcfeb0(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcfeb0

// @f4 0x140dcff20
namespace f4m_140dcff20 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcff20(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcff20

// @f4 0x140dcff90
namespace f4m_140dcff90 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t FUN_140dcff90(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140dcff90

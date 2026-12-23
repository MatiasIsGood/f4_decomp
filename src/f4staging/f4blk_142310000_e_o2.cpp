// src/f4staging/f4blk_142310000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14231e1d0
namespace f4m_14231e1d0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14231e1d0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14231e1d0

// @f4 0x14231e210
namespace f4m_14231e210 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14231e210(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14231e210

// @f4 0x14231e250
namespace f4m_14231e250 {
// src: PC_PDB_2019 0x14231e250 (declaration types; members are read and written at byte offsets)
// Constructor of Scaleform::GFx::ButtonDef (??0ButtonDef@GFx@Scaleform@@QEAA@XZ): Resource and CharacterDef bases inline.

extern uint8_t DAT_142eafc20[];
extern uint8_t DAT_142eeaa40[];

struct AtomicInt14231e250
{
    volatile int32_t Value;

    void Store_Release(int32_t val)
    {
        Value;
        Value;
        Value = val;
    }
};

class Resource14231e250
{
public:
    Resource14231e250()
    {
        vtbl = DAT_142eafc20;
        RefCount.Store_Release(1);
        pLib = 0;
    }

    void* vtbl;
    AtomicInt14231e250 RefCount;
    void* pLib;
};

class CharacterDef14231e250 : public Resource14231e250
{
public:
    CharacterDef14231e250() { Id = 0x40000; }

    uint32_t Id;
};

template <class T>
struct ArrayLH14231e250
{
    void Init()
    {
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

struct ButtonRecord14231e250;
struct ButtonAction14231e250;
struct ButtonSoundDef14231e250;

class FUN_14231e250 : public CharacterDef14231e250
{
public:
    FUN_14231e250();

    ArrayLH14231e250<ButtonRecord14231e250> ButtonRecords;
    ArrayLH14231e250<ButtonAction14231e250> ButtonActions;
    ButtonSoundDef14231e250* pSound;
    bool Menu;
};

FUN_14231e250::FUN_14231e250()
{
    vtbl = DAT_142eeaa40;
    ButtonRecords.Init();
    ButtonActions.Init();
    pSound = 0;
    Menu = false;
}
}   // namespace f4m_14231e250

// @f4 0x14231e2b0
namespace f4m_14231e2b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

void FUN_14210ebf0(unsigned __int64);

Object* FUN_14231e2b0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	unsigned __int64 v0 = apArg1->u40;
	if (v0)
	{
	FUN_14210ebf0(v0);
	}
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u4c = (unsigned short)apArg1->u4c;
	apThis->u50 = apArg1->u50;
	apThis->u54 = (unsigned char)apArg1->u54;
	return apThis;
}
}   // namespace f4m_14231e2b0

// @f4 0x14231e350
namespace f4m_14231e350 {
struct UVTransformBlock {
    float row0[4];
    float row1[4];
    uint8_t member20[0x20];
    void* data;
    uint32_t flags;
    uint32_t unknown4c;
    uint32_t unknown50;
    bool dirty;
};

void FUN_1421ad990(void* member);

// src: reasoned name (initializes the two identity rows, the embedded member and the default flags)
UVTransformBlock* UVTransformBlock_Init(UVTransformBlock* block)
{
    block->row0[0] = 1.0f;
    block->row0[1] = 0.0f;
    block->row0[2] = 0.0f;
    block->row0[3] = 0.0f;
    block->row1[0] = 0.0f;
    block->row1[1] = 1.0f;
    block->row1[2] = 0.0f;
    block->row1[3] = 0.0f;
    FUN_1421ad990(block->member20);
    block->data = 0;
    block->flags = 0x40000;
    block->dirty = false;
    return block;
}
}   // namespace f4m_14231e350

// @f4 0x14231e3a0
namespace f4m_14231e3a0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e3a0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_14231e3a0

// @f4 0x14231e410
namespace f4m_14231e410 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e410(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_14231e410

// @f4 0x14231e480
namespace f4m_14231e480 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e480(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_14231e480

// @f4 0x14231e4e0
namespace f4m_14231e4e0 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void FUN_14210ec90(); /* Release */ };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    C* pObject;
};
namespace GFx {
class CharacterDef : public RefCountVImpl {};
struct ButtonRecord { uint8_t m_data[0x40]; Ptr<CharacterDef> pCharacterDef; uint64_t m_unk48, m_unk50, m_unk58; };
}
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef GFx::ButtonRecord TFRange;

// src: PC_PDB_2019 0x14231e4e0
template <>
ArrayDataBase<TFRange, AllocatorLH<TFRange, 258>, ArrayDefaultPolicy>::~ArrayDataBase() {
    AllocatorLH<TFRange, 258>::DestructArray(Data, Size);
    AllocatorLH<TFRange, 258>::Free(Data);
}
}   // namespace f4m_14231e4e0

// @f4 0x14231e550
namespace f4m_14231e550 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_14231e550(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_14231e550

// @f4 0x14231e5d0
namespace f4m_14231e5d0 {
struct Allocator_14231e5d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

struct Object_14231e5d0 {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void** items;
    uint64_t count;
    uint8_t unk48[8];
    void* unk50;
};

extern void* DAT_142eeaa40;
extern void* DAT_142eafc20;
extern Allocator_14231e5d0* DAT_146577eb0;

void FUN_14210ec90(void* ptr);
void FUN_14231e4e0(void* obj);

void FUN_14231e5d0(Object_14231e5d0* obj)
{
    obj->vtable = &DAT_142eeaa40;
    DAT_146577eb0->unk60(obj->unk50);

    uint64_t count = obj->count;
    void** items = obj->items;
    void** end = items + (count - 1);
    for (uint64_t i = count; i != 0; i--)
    {
        void* item = *end;
        if (item != 0)
            FUN_14210ec90(item);
        end--;
    }

    DAT_146577eb0->unk60(obj->items);
    FUN_14231e4e0(&obj->unk20);
    obj->vtable = &DAT_142eafc20;
}
}   // namespace f4m_14231e5d0

// @f4 0x14231e680
namespace f4m_14231e680 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_14231e680(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_14231e680

// @f4 0x14231e6c0
namespace f4m_14231e6c0 {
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
void FUN_14231e5d0(void* apThis);

void* FUN_14231e6c0(void* apThis, unsigned int auiFlags)
{
	FUN_14231e5d0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14231e6c0

// @f4 0x14231e700
namespace f4m_14231e700 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_14231e700(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_14231e700

// @f4 0x14231e740
namespace f4m_14231e740 {
struct GFxRefCounted14231e740;
void FUN_14210ebf0(GFxRefCounted14231e740* object) throw();
void FUN_14210ec90(GFxRefCounted14231e740* object) throw();

// A reference-holding pointer: adds a reference on copy and drops it on destruction.
struct GFxRefPtr14231e740 {
    GFxRefCounted14231e740* object;

    GFxRefPtr14231e740(GFxRefCounted14231e740* p) : object(p)
    {
        if (p)
            FUN_14210ebf0(p);
    }
    GFxRefPtr14231e740(const GFxRefPtr14231e740& other)
    {
        if (other.object)
            FUN_14210ebf0(other.object);
        object = other.object;
    }
    ~GFxRefPtr14231e740()
    {
        if (object)
            FUN_14210ec90(object);
    }
};

struct GFxRefPtrArray14231e740;
void FUN_14231f620(GFxRefPtrArray14231e740* array, const void* heapAddr, uint64_t newSize) throw();

struct GFxRefPtrArray14231e740 {
    GFxRefPtr14231e740* data;
    uint64_t size;
    uint64_t capacity;

    void PushBack(const GFxRefPtr14231e740& value)
    {
        FUN_14231f620(this, this, size + 1);
        new (&data[size - 1]) GFxRefPtr14231e740(value);
    }
};

struct GFxObjectOwner14231e740 {
    char unk00[0x38];
    GFxRefPtrArray14231e740 objects;

    void AddObject(GFxRefCounted14231e740* object);
};

// src: reasoned name (appends a referenced object to the owner's array)
void GFxObjectOwner14231e740::AddObject(GFxRefCounted14231e740* object)
{
    GFxRefPtr14231e740 ref(object);
    objects.PushBack(ref);
}
}   // namespace f4m_14231e740

// @f4 0x14231e7b0
namespace f4m_14231e7b0 {
void FUN_14210ebf0(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void FUN_14231e7b0(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        FUN_14210ebf0(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_14231e7b0

// @f4 0x14231e910
namespace f4m_14231e910 {
void FUN_14210ec90(void* p) throw();

void FUN_14231e910(void** items, uint64_t count)
{
    uint64_t i = count;
    void** p = items + (count - 1);
    while (i != 0)
    {
        if (*p)
            FUN_14210ec90(*p);
        --p;
        --i;
    }
}
}   // namespace f4m_14231e910

// @f4 0x14231e960
namespace f4m_14231e960 {
struct Resource;
struct ResourceEntry;

void FUN_14210ec90(Resource* resource);

struct EntryReference
{
    Resource* resource;
};

void FUN_14231e960(ResourceEntry* entries, size_t count)
{
    const size_t entrySize = 0x60;
    const size_t referenceOffset = 0x40;

    if (count != 0)
    {
        uintptr_t address = reinterpret_cast<uintptr_t>(entries) -
                            (entrySize - referenceOffset) + count * entrySize;
        size_t remaining = count;
        do
        {
            Resource* resource = reinterpret_cast<const EntryReference*>(address)->resource;
            if (resource)
                FUN_14210ec90(resource);
            address -= entrySize;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14231e960

// @f4 0x14231e9b0
namespace f4m_14231e9b0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Object* FUN_14231e9b0(void* context, Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = 0;
    return object;
}
}   // namespace f4m_14231e9b0

// @f4 0x14231e9c0
namespace f4m_14231e9c0 {
// FUN_14231e9c0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_14231e9c0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_14231e9c0

// @f4 0x14231e9d0
namespace f4m_14231e9d0 {
// Stand-in for the object this getter reads; only the accessed field is known.
struct Unk14231e9d0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the pointer-sized field at offset 0x10.
void* FUN_14231e9d0(Unk14231e9d0* obj) {
    return obj->unk10;
}
}   // namespace f4m_14231e9d0

// @f4 0x14231e9e0
namespace f4m_14231e9e0 {
int FUN_14231e9e0(void* self) { return 33024; }
}   // namespace f4m_14231e9e0

// @f4 0x14231e9f0
namespace f4m_14231e9f0 {
int FUN_14231e9f0(void* self) { return 6; }
}   // namespace f4m_14231e9f0

// @f4 0x14231eae0
namespace f4m_14231eae0 {
struct RefCounted;

void FUN_14210ebf0(RefCounted* object) throw();

// Counted reference: copying it adds a reference to the target.
struct RefPtr
{
    RefCounted* object;

    RefPtr(const RefPtr& other)
    {
        if (other.object)
            FUN_14210ebf0(other.object);
        object = other.object;
    }
};

// Growable array of counted references.
struct RefPtrArray
{
    RefPtr* data;
    uint64_t size;  // 0x08
};

void FUN_14231f620(RefPtrArray* array, RefPtrArray* allocator, uint64_t newSize);

// Appends a copy of the reference to the end of the array.
void FUN_14231eae0(RefPtrArray* array, const RefPtr& value)
{
    FUN_14231f620(array, array, array->size + 1);
    new (&array->data[array->size - 1]) RefPtr(value);
}
}   // namespace f4m_14231eae0

// @f4 0x14231eb40
namespace f4m_14231eb40 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_14231f620(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_14231eb40(Object* object, void* const& source)
{
    FUN_14231f620(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_14231eb40

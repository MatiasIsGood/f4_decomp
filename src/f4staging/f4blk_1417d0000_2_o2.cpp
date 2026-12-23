// src/f4staging/f4blk_1417d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1417d2000
namespace f4m_1417d2000 {
class Target_1417d2000 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Entry_1417d2000 {
    void* unk00;            // 00
    Target_1417d2000* target;      // 08
};

struct Inner_1417d2000 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d2000* entries;        // 10
};

int FUN_1417d0b20(void* inner);

struct View_1417d2000 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d2000* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 21 of the current entry target (FUN_1417d0b20 picks it) with this view index. Name unknown.
void* FUN_1417d2000(const View_1417d2000* view)
{
    int current = FUN_1417d0b20(view->inner);
    return view->inner->entries[current].target->Slot21(view->index);
}
}   // namespace f4m_1417d2000

// @f4 0x1417d2040
namespace f4m_1417d2040 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d2040 {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* FUN_1417d2040(const Array_1417d2040* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2040

// @f4 0x1417d2050
namespace f4m_1417d2050 {
extern "C" void* (__stdcall* DAT_142c175d0)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(DAT_142c175d0(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0000) {}
    virtual ~hkReferencedObject() {}
    uint32_t m_memSizeAndRefCount;   // 08 (low 16: reference count, high 16: memory size)
    int m_externalCount;             // 0c (hkDataObjectImpl's count, packed into the base's tail)
};
class hkDataObjectImpl : public hkReferencedObject {
public:
    hkDataObjectImpl() { m_externalCount = 0; }
    virtual ~hkDataObjectImpl() {}
};
class StructArrayImplementation {
public:
    virtual hkDataObjectImpl* asObject(int i) const;
    class Object : public hkDataObjectImpl {
    public:
        static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        static void operator delete(void* p, size_t nbytes);
        Object(const StructArrayImplementation* impl, int index) : m_impl(impl), m_index(index) {}
        virtual ~Object();
        const StructArrayImplementation* m_impl;   // 10
        int m_index;                               // 18
    };
};

// src: PC_PDB_2019 0x1417d2050
hkDataObjectImpl* StructArrayImplementation::asObject(int i) const {
    return new Object(this, i);
}
}   // namespace f4m_1417d2050

// @f4 0x1417d20c0
namespace f4m_1417d20c0 {
// src: reasoned; the object the view forwards to
class Target_1417d20c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* Slot21(int index);
};

struct Owner_1417d20c0 {
    char unk00[0x18];
    Target_1417d20c0* target;  // 18
};

struct View_1417d20c0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d20c0* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 21 of the owner target with the index offset by this view base. Name unknown.
void* FUN_1417d20c0(const View_1417d20c0* view, int index)
{
    return view->owner->target->Slot21(index + view->base);
}
}   // namespace f4m_1417d20c0

// @f4 0x1417d20e0
namespace f4m_1417d20e0 {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual hkDataObjectImpl* asObject(int index) const;
};

// The base data array holds no objects.
// src: PC_PDB_2019 0x1417d20e0
hkDataObjectImpl* hkDataArrayImpl::asObject(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d20e0

// @f4 0x1417d20f0
namespace f4m_1417d20f0 {
struct LookupResult_1417d20f0 {
    uint64_t unk00;    
    int32_t index;     
};

struct Owner_1417d20f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    void** table;      
};

void FUN_1417d0df0(Owner_1417d20f0* owner, LookupResult_1417d20f0* result, void* key, int count);

void* FUN_1417d20f0(Owner_1417d20f0* owner, void* key)
{
    LookupResult_1417d20f0 result;
    FUN_1417d0df0(owner, &result, key, 6);
    int64_t index = result.index;
    return owner->table[index * 2 + 1];
}
}   // namespace f4m_1417d20f0

// @f4 0x1417d2130
namespace f4m_1417d2130 {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[15])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t FUN_1417d0b20(StructArray* array, const PropertyName& name);

void FUN_1417d2130(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = FUN_1417d0b20(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace f4m_1417d2130

// @f4 0x1417d2170
namespace f4m_1417d2170 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d2170 {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; float element i. Name unknown.
float FUN_1417d2170(const Array_1417d2170* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2170

// @f4 0x1417d2180
namespace f4m_1417d2180 {
// src: reasoned layout: an element array at +0x18
struct Array_1417d2180 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; float element i. Name unknown.
float FUN_1417d2180(const Array_1417d2180* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d2180

// @f4 0x1417d2190
namespace f4m_1417d2190 {
struct IndexedStore;


struct IndexedStoreDispatch
{
    void (*otherOperations[15])();
    void (*SelectEntry)(IndexedStore* store, uint32_t index);
};

struct IndexedStore
{
    const IndexedStoreDispatch* dispatch;
};

struct StoreBinding
{
    void* owner;
    void* source;
    void* runtime;
    IndexedStore* store;
};

struct StoreRange
{
    void* owner;
    void* descriptor;
    StoreBinding* binding;
    uint32_t firstIndex;
};

void FUN_1417d2190(StoreRange* range, uint32_t index)
{
    StoreBinding* binding = range->binding;
    index += range->firstIndex;
    IndexedStore* store = binding->store;
    return store->dispatch->SelectEntry(store, index);
}
}   // namespace f4m_1417d2190

// @f4 0x1417d21b0
namespace f4m_1417d21b0 {
// src: PC_PDB_2019 0x1417d21b0  hkDataArrayImpl::asReal
struct hkDataArrayImpl
{
    void** vtbl;              // 0x00
    float asReal(int index) const;
};

float hkDataArrayImpl::asReal(int index) const
{
    return 0.0f;
}
}   // namespace f4m_1417d21b0

// @f4 0x1417d21c0
namespace f4m_1417d21c0 {
struct LookupResult_1417d20f0;
struct Owner_1417d20f0;

struct MatchResult_1417d21c0 {
    uint64_t unk00;    
    int32_t index;     
    uint32_t unk0c;    
};

struct Element_1417d21c0 {
    uint64_t unk00;    
    float value;       
    uint32_t unk0c;    
};

struct Object_1417d21c0 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    Element_1417d21c0* elements;    
};
void FUN_1417d0df0(Owner_1417d20f0*,LookupResult_1417d20f0*,void*,int);

float FUN_1417d21c0(Object_1417d21c0* self, void* arg)
{
    MatchResult_1417d21c0 result;
    FUN_1417d0df0((Owner_1417d20f0*)self, (LookupResult_1417d20f0*)&result, arg, 3);
    int64_t index = result.index;
    return self->elements[index].value;
}
}   // namespace f4m_1417d21c0

// @f4 0x1417d2200
namespace f4m_1417d2200 {
// A four-byte result returned through memory.
struct Result_1417d2200
{
    Result_1417d2200(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2200
{
    Result_1417d2200 FUN_1417d2200();
};

// Always returns 1.
Result_1417d2200 Object_1417d2200::FUN_1417d2200()
{
    return Result_1417d2200(1);
}
}   // namespace f4m_1417d2200

// @f4 0x1417d2210
namespace f4m_1417d2210 {
// A four-byte result returned through memory.
struct Result_1417d2210
{
    Result_1417d2210(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2210
{
    Result_1417d2210 FUN_1417d2210();
};

// Always returns 1.
Result_1417d2210 Object_1417d2210::FUN_1417d2210()
{
    return Result_1417d2210(1);
}
}   // namespace f4m_1417d2210

// @f4 0x1417d2220
namespace f4m_1417d2220 {
struct Arg2;
struct Object;
struct Arg1;

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_1417d2220(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = 4;
	unsigned int v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u10 = v0;
	unsigned __int64 v1 = apThis->u10;
	apArg2->u4 = 1;
	apArg2->u8 = v1;
	apArg2->u14 = 1;
	return apArg1;
}
}   // namespace f4m_1417d2220

// @f4 0x1417d2250
namespace f4m_1417d2250 {
// A four-byte result returned through memory.
struct Result_1417d2250
{
    Result_1417d2250(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2250
{
    Result_1417d2250 FUN_1417d2250();
};

// Always returns 1.
Result_1417d2250 Object_1417d2250::FUN_1417d2250()
{
    return Result_1417d2250(1);
}
}   // namespace f4m_1417d2250

// @f4 0x1417d2260
namespace f4m_1417d2260 {
// A four-byte result returned through memory.
struct Result_1417d2260
{
    Result_1417d2260(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d2260
{
    Result_1417d2260 FUN_1417d2260();
};

// Always returns 1.
Result_1417d2260 Object_1417d2260::FUN_1417d2260()
{
    return Result_1417d2260(1);
}
}   // namespace f4m_1417d2260

// @f4 0x1417d2270
namespace f4m_1417d2270 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Arg1* FUN_1417d2270(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u18;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u0 = 0xb;
	apArg2->u4 = 1;
	return apArg1;
}
}   // namespace f4m_1417d2270

// @f4 0x1417d22a0
namespace f4m_1417d22a0 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};



Arg1* FUN_1417d22a0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned __int64 v0 = apThis->u18;
	apArg1->u0 = 0;
	apArg2->u8 = v0;
	unsigned int v1 = apThis->u20;
	apArg2->u14 = 4;
	apArg2->u10 = v1;
	apArg2->u4 = 1;
	apArg2->u0 = 0xb;
	return apArg1;
}
}   // namespace f4m_1417d22a0

// @f4 0x1417d22d0
namespace f4m_1417d22d0 {
// A four-byte result returned through memory.
struct Result_1417d22d0
{
    Result_1417d22d0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d22d0
{
    Result_1417d22d0 FUN_1417d22d0();
};

// Always returns 1.
Result_1417d22d0 Object_1417d22d0::FUN_1417d22d0()
{
    return Result_1417d22d0(1);
}
}   // namespace f4m_1417d22d0

// @f4 0x1417d22e0
namespace f4m_1417d22e0 {
struct Source_1417d22e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint32_t unk38;
};

struct Result_1417d22e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t value;
    uint32_t unk10;
    uint32_t unk14;
};

Result_1417d22e0* FUN_1417d22e0(Source_1417d22e0* source, Result_1417d22e0* out, Result_1417d22e0* result)
{
    if (source->unk18 == 0) {
        result->unk00 = 7;
        result->unk10 = source->unk28;
        result->value = source->unk20;
        result->unk14 = 4;
    } else {
        result->unk00 = 9;
        result->unk10 = source->unk38;
        result->value = source->unk30;
        result->unk14 = 8;
    }
    result->unk04 = 1;
    out->unk00 = 0;
    return out;
}
}   // namespace f4m_1417d22e0

// @f4 0x1417d2340
namespace f4m_1417d2340 {
struct Source_FUN_1417d2340 {
    void* field00;
    void* field08;
    void* data10;
    int32_t total18;
    uint32_t field1c;
    void* field20;
    void* group28;
};

struct Info_FUN_1417d2340 {
    uint32_t kind00;
    uint32_t count04;
    void* data08;
    uint32_t perItem10;
    uint32_t bytes14;
};

int32_t FUN_141935b60(void* group) throw();

uint32_t* FUN_1417d2340(Source_FUN_1417d2340* self, uint32_t* result, Info_FUN_1417d2340* info)
{
    info->data08 = self->data10;
    int32_t total = self->total18;
    info->perItem10 = total / FUN_141935b60(self->group28);
    info->bytes14 = FUN_141935b60(self->group28) << 2;
    info->kind00 = 0xb;
    info->count04 = FUN_141935b60(self->group28);
    *result = 0;
    return result;
}
}   // namespace f4m_1417d2340

// @f4 0x1417d23c0
namespace f4m_1417d23c0 {
// A four-byte result returned through memory.
struct Result_1417d23c0
{
    Result_1417d23c0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_1417d23c0
{
    Result_1417d23c0 FUN_1417d23c0();
};

// Always returns 1.
Result_1417d23c0 Object_1417d23c0::FUN_1417d23c0()
{
    return Result_1417d23c0(1);
}
}   // namespace f4m_1417d23c0

// @f4 0x1417d23d0
namespace f4m_1417d23d0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d23d0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void** elements;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* FUN_1417d23d0(const Array_1417d23d0* array, int i)
{
    return array->elements[i];
}
}   // namespace f4m_1417d23d0

// @f4 0x1417d23e0
namespace f4m_1417d23e0 {
struct PropertyColumn
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(PropertyColumn*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[13])(this, index);
    }
};

struct Property
{
    const char* name;
    PropertyColumn* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArray
{
    void* context;
    void* schema;
    Property* properties;
};

struct ArrayObject
{
    const void* dispatch;
    void* owner;
    StructArray* array;
    uint32_t index;
};

int32_t FUN_1417d0b20(StructArray* array, const PropertyName& name);

void FUN_1417d23e0(ArrayObject* object, const PropertyName& name)
{
    const int32_t property = FUN_1417d0b20(object->array, name);
    return object->array->properties[property].column->AccessValue(object->index);
}
}   // namespace f4m_1417d23e0

// @f4 0x1417d2420
namespace f4m_1417d2420 {
// A tuple-access interface.  src: RTTI (ArrayOfTuplesImplementation vtable)
struct TupleAccess {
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
    virtual void unk60();
    virtual void GetTuple(int index);
};

// Holds the tuple-access interface.  src: reasoned layout (tuple array implementation)
struct TupleAccessHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    TupleAccess* access;
};

struct ArrayOfTuplesImplementation {
    // A bounded view over the tuple array.  src: RTTI (??_7View@ArrayOfTuplesImplementation@@6B@)
    struct View {
        void* vtable;
        void* unk08;
        TupleAccessHolder* holder;
        int firstIndex;

        void GetTuple(int index);
    };
};

// Forwards a tuple lookup to the underlying array, shifted by the view's start.
// src: RTTI (View vtable slot 13), reasoned name from the forwarded tuple index.
void ArrayOfTuplesImplementation::View::GetTuple(int index)
{
    holder->access->GetTuple(index + firstIndex);
}
}   // namespace f4m_1417d2420

// @f4 0x1417d2440
namespace f4m_1417d2440 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const char* asString(int index) const;
};

// The base data array holds no strings.
// src: PC_PDB_2019 0x1417d2440
const char* hkDataArrayImpl::asString(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d2440

// @f4 0x1417d2450
namespace f4m_1417d2450 {
struct Result_1417d2450 {
    uint64_t unk00;       
    int32_t index;        
};

struct Owner_1417d2450 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t* entries;    
};

void FUN_1417d0df0(Owner_1417d2450* self, Result_1417d2450* result, void* arg, int count);

uint64_t FUN_1417d2450(Owner_1417d2450* self, void* arg)
{
    Result_1417d2450 result;
    FUN_1417d0df0(self, &result, arg, 5);
    int64_t index = result.index;
    uint64_t* entries = self->entries;
    return entries[index * 2 + 1];
}
}   // namespace f4m_1417d2450

// @f4 0x1417d2490
namespace f4m_1417d2490 {
class Target_1417d2490 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Entry_1417d2490 {
    void* unk00;            // 00
    Target_1417d2490* target;      // 08
};

struct Inner_1417d2490 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d2490* entries;        // 10
};

int FUN_1417d0b20(void* inner);

struct View_1417d2490 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d2490* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 11 of the current entry target (FUN_1417d0b20 picks it) with this view index. Name unknown.
void* FUN_1417d2490(const View_1417d2490* view)
{
    int current = FUN_1417d0b20(view->inner);
    return view->inner->entries[current].target->Slot11(view->index);
}
}   // namespace f4m_1417d2490

// @f4 0x1417d24d0
namespace f4m_1417d24d0 {
int FUN_141935b60(void* layout);

// Vector array: element data at 0x10, layout description at 0x28.
struct VecArrayImplementation
{
    virtual void Unk00();
    void* unk08;
    float* data;    // 0x10
    void* unk18;
    void* unk20;
    void* layout;   // 0x28

    float* FUN_1417d24d0(int index);
};

// Returns the first component of the vector at index.
float* VecArrayImplementation::FUN_1417d24d0(int index)
{
    return &data[FUN_141935b60(layout) * index];
}
}   // namespace f4m_1417d24d0

// @f4 0x1417d2510
namespace f4m_1417d2510 {
// src: reasoned; the object the view forwards to
class Target_1417d2510 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void* Slot11(int index);
};

struct Owner_1417d2510 {
    char unk00[0x18];
    Target_1417d2510* target;  // 18
};

struct View_1417d2510 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d2510* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 11 of the owner target with the index offset by this view base. Name unknown.
void* FUN_1417d2510(const View_1417d2510* view, int index)
{
    return view->owner->target->Slot11(index + view->base);
}
}   // namespace f4m_1417d2510

// @f4 0x1417d2530
namespace f4m_1417d2530 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const float* asVec(int index) const;
};

// The base data array holds no vectors.
// src: PC_PDB_2019 0x1417d2530
const float* hkDataArrayImpl::asVec(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d2530

// @f4 0x1417d2540
namespace f4m_1417d2540 {
// addr: 0x1417d2540
// src: reasoned; reads vector member handle from dictionary object and returns vector data pointer

struct MemberAccess_1417d2540
{
    uint64_t unk00;
    int32_t index;
    int32_t unk0C;
};

struct MemberEntry_1417d2540
{
    uint64_t unk00;
    uintptr_t value;
};

struct ObjectDict_1417d2540
{
    uint8_t unk00[0x18];
    MemberEntry_1417d2540* entries;
};

extern "C" void FUN_1417d0df0(ObjectDict_1417d2540* self, MemberAccess_1417d2540* out, const void* handle, int32_t subType);
extern "C" __declspec(noalias) const float* FUN_1417cbf70(uintptr_t value, int32_t count);

const float* FUN_1417d2540(ObjectDict_1417d2540* self, const void* handle, int32_t count)
{
    MemberAccess_1417d2540 access;
    FUN_1417d0df0(self, &access, handle, 9);
    return FUN_1417cbf70(self->entries[access.index].value, count);
}
}   // namespace f4m_1417d2540

// @f4 0x1417d2590
namespace f4m_1417d2590 {
extern "C" int32_t FUN_1417d0b20(void* self);
extern "C" void FUN_1419381b0(void* self, uint32_t index, void* out);

struct FUN_1417d2590_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void FUN_1417d2590(FUN_1417d2590_Struct* self, void* unused, void* out)
{
    int32_t index = FUN_1417d0b20(self->unk10);
    uint32_t count = self->unk18;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + (static_cast<int64_t>(index) * 2) * 8 + 8);
    FUN_1419381b0(entry, count, out);
}
}   // namespace f4m_1417d2590

// @f4 0x1417d25e0
namespace f4m_1417d25e0 {
extern "C" int32_t FUN_1417d0b20(void* self);

struct FUN_1417d25e0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void FUN_1417d25e0(FUN_1417d25e0_Struct* self, int32_t unused, int8_t flag)
{
    int32_t index = FUN_1417d0b20(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    int64_t idx = static_cast<int64_t>(index);
    void* obj = *reinterpret_cast<void**>(table + (idx * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, int32_t, int32_t);
    Func func = reinterpret_cast<Func>(vtable[0x90 / 8]);
    func(obj, self->unk18, flag);
}
}   // namespace f4m_1417d25e0

// @f4 0x1417d2630
namespace f4m_1417d2630 {
extern "C" int FUN_1417d0b20(void* self);

struct Cls_1417d2630 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t unk18;
};

extern "C" void FUN_1417d2630(Cls_1417d2630* self, uint32_t a2, int16_t a3)
{
    int idx = FUN_1417d0b20(self->ptr10);
    void* p = self->ptr10;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* obj = table[idx * 2 + 1];
    uint32_t edx = self->unk18;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void (*fn)(void*, uint32_t, int) = reinterpret_cast<void (*)(void*, uint32_t, int)>(vtbl[0x90 / 8]);
    fn(obj, edx, a3);
}
}   // namespace f4m_1417d2630

// @f4 0x1417d2680
namespace f4m_1417d2680 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1417d0b20(uint64_t);

void FUN_1417d2680(int64_t argument1,uint64_t argument2,uint32_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(FUN_1417d0b20((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2680

// @f4 0x1417d26d0
namespace f4m_1417d26d0 {
struct Elem {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void Apply(uint32_t a, float c);
};

struct Pair { void* a; Elem* e; };

struct Inner {
    char pad[0x10];
    Pair* items;
};

int FUN_1417d0b20(Inner* p);

struct Outer {
    char pad[0x8];
    Inner* inner;
    uint32_t value;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void FUN_1417d26d0(uint64_t unused, float x);
};

void Outer::FUN_1417d26d0(uint64_t unused, float x)
{
    int idx = FUN_1417d0b20(inner);
    inner->items[idx].e->Apply(value, x);
}
}   // namespace f4m_1417d26d0

// @f4 0x1417d2720
namespace f4m_1417d2720 {
extern "C" int32_t FUN_1417d0b20(void* self);

struct FUN_1417d2720_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void FUN_1417d2720(FUN_1417d2720_Struct* self, void* param_rdx, void* param_r8)
{
    int32_t index = FUN_1417d0b20(self->unk10);
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->unk10) + 0x10);
    void* obj = *reinterpret_cast<void**>(base + (static_cast<int64_t>(index) * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = self->unk18;
    reinterpret_cast<void(*)(void*, uint32_t, void*)>(vtable[0x18])(obj, value, param_r8);
}
}   // namespace f4m_1417d2720

// @f4 0x1417d2770
namespace f4m_1417d2770 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1417d0b20(uint64_t);

void FUN_1417d2770(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(FUN_1417d0b20((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb0)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2770

// @f4 0x1417d27c0
namespace f4m_1417d27c0 {
struct MemberValue;

// One column of a struct array: slot 14 writes the value of one element.
class MemberColumn
{
public:
    virtual ~MemberColumn();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool SetElementValue(uint32_t element, MemberValue* value);
};

// Column table entry: name key, column.
struct ColumnEntry
{
    uint64_t key;
    MemberColumn* column;  // 0x08
};

// Shared implementation of a struct array: the column table.
struct StructArrayData
{
    uint8_t unk00[0x10];
    ColumnEntry* columns;  // 0x10
};

// One element of a struct array (StructArrayImplementation::Object).
struct StructArrayObject
{
    void* vtable;
    uint64_t unk08;
    StructArrayData* array;  // 0x10
    uint32_t element;        // 0x18

    bool FUN_1417d27c0(const char* name, MemberValue* value);
};

int FUN_1417d0b20(StructArrayData* array, const char* name);

// Sets the named member of this element.
bool StructArrayObject::FUN_1417d27c0(const char* name, MemberValue* value)
{
    int column = FUN_1417d0b20(array, name);
    return array->columns[column].column->SetElementValue(element, value);
}
}   // namespace f4m_1417d27c0

// @f4 0x1417d2810
namespace f4m_1417d2810 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1417d0b20(uint64_t);

void FUN_1417d2810(int64_t argument1,uint64_t argument2,uint64_t argument3)

{
  int64_t *value1;
  int value2;
  
  value2 = (int)(FUN_1417d0b20((uint64_t)(*(uint64_t *)(argument1 + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x10) + 8 + (int64_t)value2 * 0x10);
                    
                    
  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(argument1 + 0x18)), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_1417d2810

// @f4 0x1417d2860
namespace f4m_1417d2860 {
struct Options_1417d2860 { uint16_t value; };

class Element_1417d2860
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void Apply(uint32_t index, Options_1417d2860 options);
};

struct Slot_1417d2860 { uint64_t pad; Element_1417d2860* element; };

struct Table_1417d2860
{
    char pad[0x10];
    Slot_1417d2860* slots;      // 0x10
};

int FUN_1417d0b20(Table_1417d2860* table);

class Object_1417d2860
{
public:
    char pad[0x10];
    Table_1417d2860* table;     // 0x10
    uint32_t index;             // 0x18
    void FUN_1417d2860(void* unused, Options_1417d2860 options);
};

void Object_1417d2860::FUN_1417d2860(void* unused, Options_1417d2860 options)
{
    int slot = FUN_1417d0b20(table);
    table->slots[slot].element->Apply(index, options);
}
}   // namespace f4m_1417d2860

// @f4 0x1417d28b0
namespace f4m_1417d28b0 {
struct DispatchTable_1417d28b0
{
    uint8_t unk00[0x10];
    void* entries;
};

struct DispatchEntry_1417d28b0
{
    uint8_t unk00[8];
    void* object;
};

struct DispatchObjectVtbl_1417d28b0
{
    uint8_t unk00[0xa0];
    void* (*dispatch)(void* self, uint32_t value, void* arg);
};

struct DispatchObject_1417d28b0
{
    DispatchObjectVtbl_1417d28b0* vtbl;
};

struct DispatchHolder_1417d28b0
{
    uint8_t unk00[0x10];
    DispatchTable_1417d28b0* table;
    uint32_t value;
};

int FUN_1417d0b20(void* table, void* key);

void* FUN_1417d28b0(DispatchHolder_1417d28b0* self, void* key, void* arg)
{
    int index = FUN_1417d0b20(self->table, key);

    DispatchEntry_1417d28b0* entries = (DispatchEntry_1417d28b0*)self->table->entries;
    DispatchObject_1417d28b0* object = (DispatchObject_1417d28b0*)entries[index].object;

    return object->vtbl->dispatch(object, self->value, arg);
}
}   // namespace f4m_1417d28b0

// @f4 0x1417d2900
namespace f4m_1417d2900 {
// src: PC_PDB_2019 0x1417d2900

struct _hkDataObject_MemberHandle;
class hkDataObject_Value;

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subtype;                         // 0x00
    };
}

// hkDataClass::MemberDecl: declared member type lives at +0x10.
struct hkDataClass_MemberDecl
{
    void* unk00;                                   // 0x00
    void* unk08;                                   // 0x08
    hkTypeManager::Type* m_type;                   // 0x10
};

// Reference-counted base of Havok data dictionary objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { m_referenceCount++; }

    unsigned short m_externalReferenceCount;       // 0x08
    unsigned short unk0A;                          // 0x0A
    mutable int m_referenceCount;                  // 0x0C
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
};

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;                      // 0x00
    const _hkDataObject_MemberHandle* m_handle;    // 0x08
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClass_MemberDecl* m_decl;      // 0x00
        int m_offset;                              // 0x08
    };

    // Tagged-union payload stored in each member slot (Havok Union in hkDataObjectDict.cpp).
    union MemberValue
    {
        hkInt64 i;
        hkReal r;
        const char* s;
        hkDataRefCounted* rc;
    };

    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_handle; // 0x00
        MemberValue m_value;                        // 0x08
    };

    // Q14: In hkDataObjectDict.cpp, _readAccess and _writeAccess are defined in the same translation unit, so the
    // compiler knows their hidden return-value buffers (&src and &dst) do not escape. Declaring them noalias here
    // preserves that intra-TU non-escape information (and drops out once all three share a unit).
    __declspec(noalias) MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    __declspec(noalias) MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);

    void* m_class;                                 // 0x10 hkRefPtr<hkDataClassDict const>
    hkArrayBase<MemberData> m_memberData;          // 0x18
    unsigned int m_createdDuringPatching;          // 0x28
};

// src: PC_PDB_2019 0x1417d2900
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value)
{
    hkDataObjectDict* srcObject = static_cast<hkDataObjectDict*>(value.m_impl);
    MemberAccess src = srcObject->_readAccess(value.m_handle, hkTypeManager::SUB_TYPE_VOID);
    MemberAccess dst = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    // Q14: Reading the source union value before the type pointers keeps it in rax while the member decls use rcx.
    MemberValue srcValue = srcObject->m_memberData[src.m_offset].m_value;
    hkTypeManager::Type* srcType = src.m_decl->m_type;
    hkTypeManager::Type* dstType = dst.m_decl->m_type;

    if (srcType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || srcType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
    {
        if (dstType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || dstType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
        {
            if (srcValue.rc)
            {
                srcValue.rc->addReference();
            }
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_POINTER && dstType->m_subtype == hkTypeManager::SUB_TYPE_POINTER)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_CLASS && srcType == dstType)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }

    m_memberData[dst.m_offset].m_value = srcObject->m_memberData[src.m_offset].m_value;
}
}   // namespace f4m_1417d2900

// @f4 0x1417d29d0
namespace f4m_1417d29d0 {
// src: PC_PDB_2019 0x1417d29d0

struct _hkDataObject_MemberHandle;
struct hkDataClassDict;

namespace hkTypeManager
{
	enum SubType
	{
		SUB_TYPE_INVALID = 0,
	};
}

class hkDataObjectImpl
{
public:
	virtual ~hkDataObjectImpl();
	void* m_impl;
};

template <typename T>
class hkRefPtr
{
public:
	T* m_p;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		void* m_member;
		uint64_t m_value;
	};

	struct MemberAccess
	{
		_hkDataObject_MemberHandle* m_handle;
		int m_index;
		int _pad;
	};

	hkRefPtr<const hkDataClassDict> m_class;      // +0x10
	MemberData* m_memberData;                       // +0x18
	int m_memberDataSize;                           // +0x20
	int m_memberDataCapacity;                       // +0x24
	uint32_t m_createdDuringPatching;               // +0x28
	uint32_t _pad2c;                                // +0x2C

	virtual void assign(const _hkDataObject_MemberHandle* handle, int valueIn);
	MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, int valueIn)
{
	MemberAccess mem = _writeAccess(handle, (hkTypeManager::SubType)1);
	int subType = *(int*)(*(uintptr_t*)((char*)mem.m_handle + 0x10));
	MemberData* data = &m_memberData[mem.m_index];
	switch (subType)
	{
	case 2:
	case 4:
		data->m_value = (int64_t)valueIn;
		break;
	case 3:
		*(float*)&data->m_value = (float)valueIn;
		break;
	}
}
}   // namespace f4m_1417d29d0

// @f4 0x1417d2a40
namespace f4m_1417d2a40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkTypeManager {
enum SubType {
    TYPE_FLOAT = 3
};
}

struct _hkDataObject_MemberHandle;

struct Entry {
    uint64_t unknown000;
    float value;
};

class hkDataObjectDict {
public:
    struct MemberAccess {
        uint8_t unknown000[0x8];
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    uint8_t unknown000[0x18];
    Entry* unknown018;

    void assign(const _hkDataObject_MemberHandle* handle, float value);
};

void FUN_1417d2a40(hkDataObjectDict* object, const _hkDataObject_MemberHandle* handle, float value)
{
    hkDataObjectDict::MemberAccess access = object->_writeAccess(handle, hkTypeManager::TYPE_FLOAT);
    object->unknown018[access.index].value = value;
}
}   // namespace f4m_1417d2a40

// @f4 0x1417d2a90
namespace f4m_1417d2a90 {
struct hkTypeManager {
    enum SubType { SUB_TYPE_ARRAY = 1 };
    struct Type {
        int m_subType;
        hkBool isEqual(const Type* other) const;
    };
};
const char* FUN_141935b80(const hkTypeManager::Type* t);   // hkTypeManager::Type::getTypeName (not in the symbol map)

struct hkDataRefCounted {
    virtual void dtor0();
    virtual const hkTypeManager::Type* getType();
    int pad;
    int m_refCount;
    void addReference() { ++m_refCount; }
};
struct hkDataArrayImpl : hkDataRefCounted {};
struct _hkDataObject_MemberHandle;

struct MemberInfo { void* a; const hkTypeManager::Type* type; };
struct MemberEntry { void* a; void* b; MemberInfo* info; };

struct hkDataObjectImpl { virtual void v0(); char pad[8]; };

struct hkDataObjectDict : hkDataObjectImpl {
    struct MemberAccess { MemberEntry* entry; int index; };
    struct MemberData { void* name; hkDataRefCounted* value; };
    void* m_class;
    MemberData* m_memberData;
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType st);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
};

// src: PC_PDB_2019 0x1417d2a90
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value)
{
    value->addReference();
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_ARRAY);
    const hkTypeManager::Type* vt = value->getType();
    const hkTypeManager::Type* mt = mem.entry->info->type;
    if (mt->isEqual(vt))
    {
        m_memberData[mem.index].value = value;
    }
    else if (mt->m_subType == 6 && FUN_141935b80(mt) == 0 && vt->m_subType == 6)
    {
        m_memberData[mem.index].value = value;
    }
}
}   // namespace f4m_1417d2a90

// @f4 0x1417d2b30
namespace f4m_1417d2b30 {
struct RefCounter_1417d2b30
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t count;      
};

struct MatchResult_1417d2b30
{
    uint64_t unk00;      
    int32_t index;       
};

struct Owner_1417d2b30
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    void** entries;      
};

void FUN_1417d1840(Owner_1417d2b30* self, MatchResult_1417d2b30* result, void* value, int mode);

void FUN_1417d2b30(Owner_1417d2b30* self, void* value, RefCounter_1417d2b30* counted)
{
    if (counted != 0)
        ++counted->count;

    MatchResult_1417d2b30 result;
    FUN_1417d1840(self, &result, value, 6);

    int index = result.index;
    self->entries[index * 2 + 1] = counted;
}
}   // namespace f4m_1417d2b30

// @f4 0x1417d2cb0
namespace f4m_1417d2cb0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_REAL = 3
    };
};

struct _hkDataObject_MemberHandle;
class hkDataClassDict;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d2cb0
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkHalf value)
{
    const MemberAccess access = _writeAccess(handle, hkTypeManager::SUB_TYPE_REAL);
    hkReal real;
    value.store(&real);
    m_members[access.m_index].m_real = real;
}
}   // namespace f4m_1417d2cb0

// @f4 0x1417d2d00
namespace f4m_1417d2d00 {
struct MatchResult_1417d2b30;
struct Owner_1417d2b30;

struct TypeInfo_1417d2d00
{
    int32_t type;                       
};

struct Node_1417d2d00
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    TypeInfo_1417d2d00* typeInfo;       
};

struct LookupResult_1417d2d00
{
    Node_1417d2d00* node;               
    int32_t index;                      
};

struct Object_1417d2d00
{
    uint64_t unk00;                     
    uint64_t value;                     
};

struct Owner_1417d2d00
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    Object_1417d2d00* entries;           
};
void FUN_1417d1840(Owner_1417d2b30*,MatchResult_1417d2b30*,void*,int);

void FUN_1417d2d00(Owner_1417d2d00* owner, void* arg, int64_t value)
{
    LookupResult_1417d2d00 result;
    FUN_1417d1840((Owner_1417d2b30*)owner, (MatchResult_1417d2b30*)&result, arg, 1);

    int32_t type = result.node->typeInfo->type;
    Object_1417d2d00* entry = &owner->entries[result.index];

    switch (type)
    {
    case 2:
    case 4:
        entry->value = (uint64_t)value;
        break;
    case 3:
        *(float*)&entry->value = (float)value;
        break;
    }
}
}   // namespace f4m_1417d2d00

// @f4 0x1417d2d90
namespace f4m_1417d2d90 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d2d90(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2d90

// @f4 0x1417d2da0
namespace f4m_1417d2da0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d2da0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2da0

// @f4 0x1417d2db0
namespace f4m_1417d2db0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d2db0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2db0

// @f4 0x1417d2dc0
namespace f4m_1417d2dc0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d2dc0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2dc0

// @f4 0x1417d2dd0
namespace f4m_1417d2dd0 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d2dd0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d2dd0

// @f4 0x1417d2de0
namespace f4m_1417d2de0 {
// src: REASONED sets the field to the observed constant.
void FUN_1417d2de0(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1417d2de0

// @f4 0x1417d2df0
namespace f4m_1417d2df0 {
struct Object_1417d2df0
{
    void FUN_1417d2df0();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_1417d2df0::FUN_1417d2df0()
{
    value = 0;
}
}   // namespace f4m_1417d2df0

// @f4 0x1417d2e00
namespace f4m_1417d2e00 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0_1417d2e00(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1417d2e00

// @f4 0x1417d2e10
namespace f4m_1417d2e10 {
// FUN_1417d2e10: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e10 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e10();
};

void Object_1417d2e10::FUN_1417d2e10()
{
    value = 0;
}
}   // namespace f4m_1417d2e10

// @f4 0x1417d2e20
namespace f4m_1417d2e20 {
// FUN_1417d2e20: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e20 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e20();
};

void Object_1417d2e20::FUN_1417d2e20()
{
    value = 0;
}
}   // namespace f4m_1417d2e20

// @f4 0x1417d2e30
namespace f4m_1417d2e30 {
// FUN_1417d2e30: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e30 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e30();
};

void Object_1417d2e30::FUN_1417d2e30()
{
    value = 0;
}
}   // namespace f4m_1417d2e30

// @f4 0x1417d2e40
namespace f4m_1417d2e40 {
struct Object_1417d2e40
{
    void FUN_1417d2e40();

    uint64_t unk00;
    uint32_t count; // 0x08
};

// Resets the count.
void Object_1417d2e40::FUN_1417d2e40()
{
    count = 0;
}
}   // namespace f4m_1417d2e40

// @f4 0x1417d2e50
namespace f4m_1417d2e50 {
// FUN_1417d2e50: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e50 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e50();
};

void Object_1417d2e50::FUN_1417d2e50()
{
    value = 0;
}
}   // namespace f4m_1417d2e50

// @f4 0x1417d2e60
namespace f4m_1417d2e60 {
// FUN_1417d2e60: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e60 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e60();
};

void Object_1417d2e60::FUN_1417d2e60()
{
    value = 0;
}
}   // namespace f4m_1417d2e60

// @f4 0x1417d2e70
namespace f4m_1417d2e70 {
// FUN_1417d2e70: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e70 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e70();
};

void Object_1417d2e70::FUN_1417d2e70()
{
    value = 0;
}
}   // namespace f4m_1417d2e70

// @f4 0x1417d2e80
namespace f4m_1417d2e80 {
// FUN_1417d2e80: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e80 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e80();
};

void Object_1417d2e80::FUN_1417d2e80()
{
    value = 0;
}
}   // namespace f4m_1417d2e80

// @f4 0x1417d2e90
namespace f4m_1417d2e90 {
// FUN_1417d2e90: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2e90 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2e90();
};

void Object_1417d2e90::FUN_1417d2e90()
{
    value = 0;
}
}   // namespace f4m_1417d2e90

// @f4 0x1417d2ea0
namespace f4m_1417d2ea0 {
struct Object_1417d2ea0
{
    void FUN_1417d2ea0();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object_1417d2ea0::FUN_1417d2ea0()
{
    value = 0;
}
}   // namespace f4m_1417d2ea0

// @f4 0x1417d2eb0
namespace f4m_1417d2eb0 {
// FUN_1417d2eb0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_1417d2eb0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_1417d2eb0();
};

void Object_1417d2eb0::FUN_1417d2eb0()
{
    value = 0;
}
}   // namespace f4m_1417d2eb0

// @f4 0x1417d2ec0
namespace f4m_1417d2ec0 {
void FUN_1416dc6e0();

void FUN_1417d2ec0(void)
{
    FUN_1416dc6e0();
    return;
}
}   // namespace f4m_1417d2ec0

// @f4 0x1417d2ed0
namespace f4m_1417d2ed0 {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned int u20;
};
void FUN_1416dc6e0(void* apThis);

void FUN_1417d2ed0(Object* apThis)
{
	apThis->u8 = 0;
	FUN_1416dc6e0(&apThis->k10);
	apThis->u20 = 0xffffffff;
}
}   // namespace f4m_1417d2ed0

// @f4 0x1417d2f00
namespace f4m_1417d2f00 {
struct Cls_1417d2f00 {
    uint8_t unk00[0x10];
    void** items;
    int32_t count;
};

struct RefObj_1417d2f00 {
    void** vtable;
    uint32_t unk08;
    uint32_t refCount;
};

extern "C" void FUN_1417d2f00(Cls_1417d2f00* self)
{
    int32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        RefObj_1417d2f00* obj = static_cast<RefObj_1417d2f00*>(self->items[i]);
        if (obj != nullptr) {
            if (--obj->refCount == 0) {
                void** vt = obj->vtable;
                typedef void (*DtorFn)(RefObj_1417d2f00*, int);
                reinterpret_cast<DtorFn>(vt[0])(obj, 1);
            }
        }
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_1417d2f00

// @f4 0x1417d2f60
namespace f4m_1417d2f60 {
// FUN_1417d2f60: calls virtual function 2 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_1417d2f60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object_1417d2f60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_1417d2f60* inner;  // 18

    void FUN_1417d2f60();
};

void Object_1417d2f60::FUN_1417d2f60()
{
    inner->Unk02();
}
}   // namespace f4m_1417d2f60

// @f4 0x1417d2f70
namespace f4m_1417d2f70 {
// The reference word: a 16-bit count with 16 bits of flags.  src: reasoned name
union RefWord
{
    volatile long m_iWord;
    struct
    {
        unsigned short m_uCount;
        unsigned short m_uFlags;
    };
};

// A reference-counted object.  src: reasoned name
struct RefObject
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();
    virtual void m_vfunc10();
    virtual void m_vfunc18();

    RefWord m_uRef;  // 0x08
};

// The object holding the reference.  src: reasoned name
struct RefHolder
{
    RefObject* m_pField0;  // 0x00
};

extern "C" RefObject DAT_143830478;

// Adds one to the low 16 bits, preserving the high 16.  src: reasoned name
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// Subtracts one from the low 16 bits, preserving the high 16.  src: reasoned name
inline long DecrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
    return next;
}

// src: reasoned name — releases the held object and stores the empty sentinel.
void FUN_1417d2f70(RefHolder* self)
{
    if (DAT_143830478.m_uRef.m_uFlags != 0)
        IncrementRef(&DAT_143830478.m_uRef.m_iWord);

    RefObject* target = self->m_pField0;
    if (target && target->m_uRef.m_uFlags != 0)
    {
        long next = DecrementRef(&target->m_uRef.m_iWord);
        if ((unsigned short)next == 0)
            target->m_vfunc18();
    }

    self->m_pField0 = &DAT_143830478;
}
}   // namespace f4m_1417d2f70

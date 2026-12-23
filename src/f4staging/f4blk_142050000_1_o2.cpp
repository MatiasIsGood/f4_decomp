// src/f4staging/f4blk_142050000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420513d0
namespace f4m_1420513d0 {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Data
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Entry
{
    Node* unknown000;
    Data* unknown008;
};

struct Holder
{
    Entry* unknown000;
};

void FUN_142056e20(void* object, void* source, Holder* context, uint64_t hash);

void FUN_1420513d0(void* object, void* source, Holder* context)
{
    Entry* entry = context->unknown000;
    Data* data = entry->unknown008;
    Node* firstNode = data->unknown038;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->unknown01c & 0xffffffu) << 2);
    Node* secondNode = entry->unknown000;
    hash ^= (uint64_t)(secondNode->unknown01c & 0xffffffu);
    FUN_142056e20(object, source, context, hash);
}
}   // namespace f4m_1420513d0

// @f4 0x142051470
namespace f4m_142051470 {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Data
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Entry
{
    Node* unknown000;
    Data* unknown008;
};

struct Holder
{
    Entry* unknown000;
};

void FUN_142057030(void* object, void* source, Holder* context, uint64_t hash);

void FUN_142051470(void* object, void* source, Holder* context)
{
    Entry* entry = context->unknown000;
    Data* data = entry->unknown008;
    Node* firstNode = data->unknown038;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->unknown01c & 0xffffffu) << 2);
    Node* secondNode = entry->unknown000;
    hash ^= (uint64_t)(secondNode->unknown01c & 0xffffffu);
    FUN_142057030(object, source, context, hash);
}
}   // namespace f4m_142051470

// @f4 0x1420518a0
namespace f4m_1420518a0 {
// src: PC_PDB_2019 0x1420518a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct GlobalObjectCPP518;
struct SPtr518 { GlobalObjectCPP518* volatile pObject; };
struct GASObj518 { uint8_t pad[0x20]; volatile uint32_t refCount; };

struct Value518
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    uint64_t Bonus;            // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    void AssignUnsafe(SPtr518& v);
};

struct Uninitialized518
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized518() {}
};

void Value518::AssignUnsafe(SPtr518& v)
{
    Uninitialized518 u;
    uint64_t p = (uint64_t)v.pObject;
    uint32_t f = Flags;
    value0 = p;
    Flags = (f & 0xffffffec) | 0xc;
    uint64_t saved = u.x;
    value1 = saved;
    if (p)
    {
        GASObj518* o = (GASObj518*)p;
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420518a0

// @f4 0x142051a90
namespace f4m_142051a90 {
extern "C" void* DAT_142eaff20[];
extern "C" void FUN_142061c50(void* self, int mode);
struct Object { void* vtable; unsigned char pad08[0x88]; void* field90; unsigned int field98; };
Object* FUN_142051a90(Object* self)
{
    Object* result = NULL;
    if (self != NULL) {
        FUN_142061c50(self, 3);
        void*& vtable = self->vtable;
        vtable = DAT_142eaff20;
        self->field90 = NULL;
        self->field98 = 0;
        result = self;
    }
    return result;
}
}   // namespace f4m_142051a90

// @f4 0x142051ba0
namespace f4m_142051ba0 {
// A reference-counted subobject of the payload.  src: reasoned name
struct RefCounted
{
    virtual void Unknown0();  // +0x00
    virtual void IncRef();    // +0x08
};

// The payload reached through the source's pointer.  src: reasoned name
struct Payload
{
    unsigned char unknown00[0x10];
    RefCounted object;  // +0x10
};

// The object being copy-constructed and the object copied from.  src: reasoned name
struct Self
{
    void* vtable;              // +0x00
    unsigned char unknown08[0x88];
    Payload* payload;          // +0x90
    uint32_t count;            // +0x98
};

extern "C" unsigned char DAT_142eaff20[];  // src: RTTI - vtable
extern "C" void FUN_142061b30(Self* self, const Self* other);

// Copy-constructs a Self into the supplied storage.  src: reasoned name
Self* Self_Copy(Self* self, const Self* other)
{
    if (self)
    {
        FUN_142061b30(self, other);
        self->vtable = DAT_142eaff20;
        if (other->payload)
            other->payload->object.IncRef();
        self->payload = other->payload;
        self->count = other->count;
        return self;
    }
    return 0;
}
}   // namespace f4m_142051ba0

// @f4 0x142051c10
namespace f4m_142051c10 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_142051c10(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_142051c10

// @f4 0x142051c70
namespace f4m_142051c70 {
struct Data
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct Target
{
    uint32_t unknown000 : 5;
    uint8_t unknown004[0x0c];
    Data unknown010;
};

void FUN_142051c70(Target* object, const uint32_t& value)
{
    uint32_t copy = value;
    object->unknown000 = 2;
    Data data;
    data.unknown000 = copy;
    object->unknown010 = data;
}
}   // namespace f4m_142051c70

// @f4 0x142051ca0
namespace f4m_142051ca0 {
struct FUN_142051ca0Node;

// Target pointer plus an extra word, copied as one unit.
struct FUN_142051ca0Ref {
    FUN_142051ca0Node* target;
    uint64_t value;
};

struct FUN_142051ca0Handle {
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    FUN_142051ca0Ref ref;
};

struct FUN_142051ca0Node {
    uint64_t pad00;
    FUN_142051ca0Node* owner;
    uint64_t pad10;
    int32_t useCount;
};

void FUN_142051ca0(FUN_142051ca0Handle* out, FUN_142051ca0Node** pp)
{
    FUN_142051ca0Ref ref;
    if (reinterpret_cast<char*>(*pp) == reinterpret_cast<char*>((*pp)->owner) + 0x68) {
        out->flags = (out->flags & ~0x13u) | 0xcu;
        ref.target = 0;
        out->ref = ref;
    } else {
        out->flags = (out->flags & ~0x15u) | 0xau;
        ref.target = *pp;
        out->ref = ref;
        out->ref.target->useCount++;
    }
}
}   // namespace f4m_142051ca0

// @f4 0x142051d00
namespace f4m_142051d00 {
extern "C" {
void FUN_142061c50(void* object, uint32_t mode);
void* FUN_142141270(void* owner, void* object);
extern char DAT_142eaff20;
}

// Source of per-object storage; the allocation entry is virtual slot 10.
struct StorageProvider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void* allocate(uint32_t size, uint32_t alignment) = 0;
};

struct Owner {
    StorageProvider* storage;
};

struct Item {
    void* vtable;
    __declspec(align(0x80)) void* anchor;
    void* tailField88;
    void* trailingLink;
    uint32_t trailingCount;
};

// Creates one item from the owner's storage provider and registers it.
void* FUN_142051d00(Owner* owner) {
    StorageProvider* storage = owner->storage;
    Item* item = static_cast<Item*>(storage->allocate(0xa0, 0));
    if (item) {
        FUN_142061c50(item, 3);
        item->vtable = &DAT_142eaff20;
        item->trailingLink = nullptr;
        item->trailingCount = 0;
    }
    return FUN_142141270(owner, item);
}
}   // namespace f4m_142051d00

// @f4 0x142051de0
namespace f4m_142051de0 {
// src: PC_PDB_2019 0x142051de0

struct Manager { void** vtable; };
extern Manager* DAT_146577eb0;
void FUN_1420c6890(void*);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    int32_t Flags;       // 0x00
    void* Bonus;         // 0x08
    uint64_t value[2];   // 0x10, 0x18
};

template <class T> void Destruct(char* addr);

template <> void Destruct<Value>(char* addr)
{
    Value* v = (Value*)addr;
    int32_t flags = v->Flags;
    int32_t type = flags & 0x1f;
    if (type <= 9)
        return;
    if (((uint8_t)((uint32_t)flags >> 9) & 1) != 0)
    {
        void* p = v->Bonus;
        if (--*(uint32_t*)p == 0)
        {
            Manager* mgr = DAT_146577eb0;
            ((void(*)(Manager*, void*))mgr->vtable[12])(mgr, p);
        }
        v->Bonus = 0;
        v->Flags &= 0xfffffde0;
        v->value[0] = 0;
        v->value[1] = 0;
    }
    else
    {
        FUN_1420c6890(v);
    }
}

}}}
}   // namespace f4m_142051de0

// @f4 0x142051e40
namespace f4m_142051e40 {
// src: PC_PDB_2019 0x142051e40

struct Manager { void** vtable; };
extern Manager* DAT_146577eb0;
void FUN_1420c6890(void*);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    int32_t Flags;       // 0x00
    void* Bonus;         // 0x08
    uint64_t value[2];   // 0x10, 0x18
};

}}}

namespace Scaleform {

template <class T> void Destruct(GFx::AS3::Value* pobj);

template <> void Destruct<GFx::AS3::Value>(GFx::AS3::Value* pobj)
{
    GFx::AS3::Value* v = pobj;
    int32_t flags = v->Flags;
    int32_t type = flags & 0x1f;
    if (type <= 9)
        return;
    if (((uint8_t)((uint32_t)flags >> 9) & 1) != 0)
    {
        void* p = v->Bonus;
        if (--*(uint32_t*)p == 0)
        {
            Manager* mgr = DAT_146577eb0;
            ((void(*)(Manager*, void*))mgr->vtable[12])(mgr, p);
        }
        v->Bonus = 0;
        v->Flags &= 0xfffffde0;
        v->value[0] = 0;
        v->value[1] = 0;
    }
    else
    {
        FUN_1420c6890(v);
    }
}

}
}   // namespace f4m_142051e40

// @f4 0x142051ea0
namespace f4m_142051ea0 {
extern "C" int64_t FUN_142058500(void* self, void* key, uint64_t hash);

struct Cls_142051ea0 {
    void* unk00;
    uint64_t unk08;
};

struct Result_142051ea0 {
    void* owner;
    int64_t index;
};

extern "C" Result_142051ea0* FUN_142051ea0(Cls_142051ea0* self, Result_142051ea0* result, void** key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*key) + 0x1c)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = FUN_142058500(self, key, hash);
        if (idx >= 0) {
            result->index = idx;
            result->owner = self;
            return result;
        }
    }
    result->owner = nullptr;
    result->index = 0;
    return result;
}
}   // namespace f4m_142051ea0

// @f4 0x142051f10
namespace f4m_142051f10 {
extern "C" int64_t FUN_142058b00(void* self, void* key, uint64_t hash);

struct Cls_142051ea0 {
    void* unk00;
    uint64_t unk08;
};

struct Result_142051ea0 {
    void* owner;
    int64_t index;
};

extern "C" Result_142051ea0* FUN_142051f10(Cls_142051ea0* self, Result_142051ea0* result, void** key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*key) + 0x1c)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = FUN_142058b00(self, key, hash);
        if (idx >= 0) {
            result->index = idx;
            result->owner = self;
            return result;
        }
    }
    result->owner = nullptr;
    result->index = 0;
    return result;
}
}   // namespace f4m_142051f10

// @f4 0x142051f80
namespace f4m_142051f80 {
typedef void (*Visitor_142051f80)(void* context, uint64_t* pointer);

void FUN_142051f80(uint64_t* self, void* context, Visitor_142051f80 visitor)
{
    if (*self)
    {
        int tag = *self & 6;
        uint64_t pointer = *self & ~6ull;
        visitor(context, &pointer);
        *self = pointer | tag;
    }
}
}   // namespace f4m_142051f80

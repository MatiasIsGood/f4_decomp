// src/f4staging/f4blk_1420f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f6210
namespace f4m_1420f6210 {
struct Value
{
    uint8_t unknown000[0x10];
    uint32_t identifier;
};

struct Node
{
    uint64_t next;
    uint64_t key;
    Value* value;
};

struct NodeArray
{
    uint8_t unknown000[0x10];
    Node nodes[1];
};

struct Container
{
    NodeArray* entries;
};

struct Item
{
    Value* object;
};

uint64_t FUN_1420f6210(Container* container, Item* item, uint64_t index)
{
    NodeArray* entries = container->entries;
    uint64_t current = index;
    if (entries->nodes[index].next == (uint64_t)-2)
        return (uint64_t)-1;
    Node* node = &entries->nodes[index];
    if (node->key != index)
        return (uint64_t)-1;
    while (true)
    {
        if (node->key == index)
        {
            Value* target = item->object;
            Value* value = node->value;
            if (value->identifier == target->identifier)
                return current;
        }
        uint64_t next = node->next;
        if (next == (uint64_t)-1)
            return (uint64_t)-1;
        node = &entries->nodes[next];
        current = next;
    }
}
}   // namespace f4m_1420f6210

// @f4 0x1420f6800
namespace f4m_1420f6800 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142061b30(ConstructedObject* object);

extern const char DAT_142eb4490;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1420f6800(ConstructedObject* object)
{
    FUN_142061b30(object);
    object->vtable = &DAT_142eb4490;
    return object;
}
}   // namespace f4m_1420f6800

// @f4 0x1420f6830
namespace f4m_1420f6830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142eb4490[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1420f6830();
};
// Base class constructor.
void FUN_142061c50(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1420f6830()
{
    FUN_142061c50(this);
    vftable = DAT_142eb4490;
    return this;
}
}   // namespace f4m_1420f6830

// @f4 0x1420f6860
namespace f4m_1420f6860 {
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
	char* p0;
	char pad08[0x88];
	Member90_Object k90;
};

extern char DAT_142eb44e0[];
extern char DAT_142eb4530[];
void FUN_142061b30();
void FUN_1421cca60(void*, void*);

Object* FUN_1420f6860(Object* apThis, Arg1* apArg1)
{
	FUN_142061b30();
	apThis->p0 = DAT_142eb44e0;
	FUN_1421cca60(&apThis->k90, &apArg1->k90);
	apThis->p0 = DAT_142eb4530;
	return apThis;
}
}   // namespace f4m_1420f6860

// @f4 0x1420f68b0
namespace f4m_1420f68b0 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
};
void FUN_142061c50(Object* apThis);
extern void* DAT_142eb4530[];

Object* FUN_1420f68b0(Object* apThis)
{
	FUN_142061c50(apThis);
	apThis->u98 = 0;
	apThis->u90 = 0;
	apThis->pVtable = DAT_142eb4530;
	return apThis;
}
}   // namespace f4m_1420f68b0

// @f4 0x1420f68f0
namespace f4m_1420f68f0 {
void FUN_14213e300(void* apThis);

void* FUN_1420f68f0(void* apThis)
{
	FUN_14213e300(apThis);
	return apThis;
}
}   // namespace f4m_1420f68f0

// @f4 0x1420f6990
namespace f4m_1420f6990 {
extern "C" void FUN_14210ebf0(void* ptr);

struct FUN_1420f6990_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_1420f6990_Struct* FUN_1420f6990(FUN_1420f6990_Struct* self, void** src, void* value)
{
    self->unk00 = value;
    void* ptr = *src;
    if (ptr != nullptr) {
        FUN_14210ebf0(ptr);
    }
    self->unk10 = *src;
    return self;
}
}   // namespace f4m_1420f6990

// @f4 0x1420f69d0
namespace f4m_1420f69d0 {
extern "C" void FUN_14210ebf0(void* self);

struct FUN_1420f69d0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" FUN_1420f69d0_Struct* FUN_1420f69d0(FUN_1420f69d0_Struct* self, FUN_1420f69d0_Struct* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    if (src->unk10 != 0) {
        FUN_14210ebf0(reinterpret_cast<void*>(src->unk10));
    }
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_1420f69d0

// @f4 0x1420f6a20
namespace f4m_1420f6a20 {
void FUN_14210ebf0(void* object) throw();

struct Handle_1420f6a20
{
    uint64_t a;
    uint64_t b;
    void* object;
};

Handle_1420f6a20* FUN_1420f6a20(Handle_1420f6a20* self, const Handle_1420f6a20* src)
{
    self->a = src->a;
    self->b = src->b;
    if (src->object)
        FUN_14210ebf0(src->object);
    self->object = src->object;
    return self;
}
}   // namespace f4m_1420f6a20

// @f4 0x1420f6a70
namespace f4m_1420f6a70 {
extern "C" void FUN_14210ebf0(void* ptr);

struct FUN_1420f6990_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" FUN_1420f6990_Struct* FUN_1420f6a70(FUN_1420f6990_Struct* self, void** src, void* value)
{
    self->unk00 = value;
    void* ptr = *src;
    if (ptr != nullptr) {
        FUN_14210ebf0(ptr);
    }
    self->unk10 = *src;
    return self;
}
}   // namespace f4m_1420f6a70

// @f4 0x1420f6c30
namespace f4m_1420f6c30 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6c30(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f6c30(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f6c30

// @f4 0x1420f6c70
namespace f4m_1420f6c70 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6c70(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6c70(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6c70

// @f4 0x1420f6cc0
namespace f4m_1420f6cc0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6cc0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6cc0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6cc0

// @f4 0x1420f6d70
namespace f4m_1420f6d70 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6d70(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6d70(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6d70

// @f4 0x1420f6dd0
namespace f4m_1420f6dd0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6dd0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f6dd0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f6dd0

// @f4 0x1420f6e10
namespace f4m_1420f6e10 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6e10(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6e10(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6e10

// @f4 0x1420f6ec0
namespace f4m_1420f6ec0 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6ec0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1420f6ec0(const ObjectPtr& other)
{
    if (other.object)
        FUN_1421281b0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1420f6ec0

// @f4 0x1420f6f40
namespace f4m_1420f6f40 {
struct Object;
void FUN_1421281b0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6f40(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6f40(Object* other)
{
    if (other)
        FUN_1421281b0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6f40

// @f4 0x1420f6fb0
namespace f4m_1420f6fb0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1420f6fb0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1420f6fb0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1420f6fb0
